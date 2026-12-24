#!/usr/bin/env python3
r"""Transcrição com tempo por palavra (ed-preparar, todos os canais). WhisperX + alinhamento forçado + VAD.

  .venv\Scripts\python.exe -B scripts\transcrever.py <audio16k.wav> <saida_pasta> --lingua pt [--termos "A, B, C"]
                                                   [--modelo large-v3] [--compute float16|int8] [--batch 4]

Grava em <saida_pasta>:
  palavras.json  {"lingua","modelo","duracao","segmentos":[{s,e,texto}], "palavras":[{w,s,e,p,seg,retr?}],
                  "retranscritos":[{s,e,texto_antes,texto_novo}]}
O tempo é o do arquivo de áudio (= tempo da fonte).

Armadilhas tratadas:
- contexto inicial (termos) às vezes inventa frase ou pula take repetido: todo trecho com energia de voz
  e sem palavra (>= 0,6 s) é retranscrito SEM o contexto e entra no lugar (marcado "retr").
- VRAM de 6 GB: float16 batch 4; sem memória cai sozinho para int8. Com menos de 3,5 GB livres o float16 enche a placa e
  trava sem dar erro: sem --compute, mede a memória livre antes e usa int8 com batch até 2.
- palavra sem tempo depois do alinhamento (número, sigla): herda o tempo interpolado dos vizinhos.
"""
import os, sys, json, argparse, gc, pathlib

RAIZ = pathlib.Path(__file__).resolve().parent.parent
os.environ.setdefault("HF_HOME", str(RAIZ / "modelos" / "hf"))
os.environ.setdefault("TORCH_HOME", str(RAIZ / "modelos" / "torch"))

import numpy as np

VRAM_MIN = 3.5   # GB livres para rodar em float16
ESTICADA = 1.2   # s: palavra mais longa que isso foi esticada pelo alinhamento sobre fala não transcrita


def energia(audio, sr=16000, jan=0.05):
    n = int(sr * jan); k = len(audio) // n
    rms = np.sqrt((audio[:k * n].reshape(k, n) ** 2).mean(1) + 1e-12)
    db = 20 * np.log10(rms + 1e-9)
    piso = np.percentile(db, 10)
    return db, piso, jan


def trechos_sem_palavra(audio, palavras, minimo=0.6, sr=16000):
    """Janelas com energia de voz (piso + 18 dB) não cobertas por nenhuma palavra (±0,15 s)."""
    db, piso, jan = energia(audio, sr)
    voz = db > max(piso + 18, -45)
    coberto = np.zeros_like(voz)
    for w in palavras:
        # palavra esticada pelo alinhamento (> 1,2 s) esconde fala engolida: cobre só 0,6 s
        e = w["e"] if w["e"] - w["s"] <= ESTICADA else w["s"] + 0.6
        a = max(0, int((w["s"] - 0.15) / jan)); b = min(len(voz), int((e + 0.15) / jan) + 1)
        coberto[a:b] = True
    livre = voz & ~coberto
    out, i = [], 0
    while i < len(livre):
        if livre[i]:
            j = i
            # tolera buracos de até 0,25 s dentro do trecho
            while j < len(livre) and (livre[j] or livre[j:j + 5].any()): j += 1
            if (j - i) * jan >= minimo: out.append((round(i * jan, 2), round(j * jan, 2)))
            i = j
        else: i += 1
    return out


def preencher_tempos(ws):
    for i, w in enumerate(ws):
        if w.get("s") is None or w.get("e") is None:
            ant = next((ws[j]["e"] for j in range(i - 1, -1, -1) if ws[j].get("e") is not None), 0.0)
            pos = next((ws[j]["s"] for j in range(i + 1, len(ws)) if ws[j].get("s") is not None), ant + 0.3)
            w["s"], w["e"], w["p"], w["sem_tempo"] = round(ant, 3), round(max(ant + 0.05, pos), 3), 0.0, True
    return ws


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("wav"); ap.add_argument("saida")
    ap.add_argument("--lingua", default="pt"); ap.add_argument("--termos", default="")
    ap.add_argument("--modelo", default="large-v3"); ap.add_argument("--compute", default=None)
    ap.add_argument("--batch", type=int, default=4)
    a = ap.parse_args()
    import torch, whisperx
    dev = "cuda" if torch.cuda.is_available() else "cpu"
    if dev == "cpu": print("AVISO: PyTorch sem CUDA, vai rodar na CPU (lento).", flush=True)
    audio = whisperx.load_audio(a.wav); dur = len(audio) / 16000
    prompt = (f"Vocabulário: {a.termos}." if a.termos else None)

    def carregar(compute, com_prompt):
        opts = {"initial_prompt": prompt if com_prompt else None}
        return whisperx.load_model(a.modelo_dir, dev, compute_type=compute, language=a.lingua, asr_options=opts)

    # Windows sem privilégio de symlink quebra o cache do Hugging Face: baixar como arquivos comuns (local_dir)
    from huggingface_hub import snapshot_download
    def baixar(repo):
        destino = RAIZ / "modelos" / repo.split("/")[-1]
        if not (destino / ".pronto").exists():
            snapshot_download(repo, local_dir=str(destino)); (destino / ".pronto").write_text("ok")
        return str(destino)
    REPO_ASR = {"large-v3": "Systran/faster-whisper-large-v3", "medium": "Systran/faster-whisper-medium"}
    a.modelo_dir = baixar(REPO_ASR.get(a.modelo, a.modelo))
    ALIN = {"pt": "jonatasgrosman/wav2vec2-large-xlsr-53-portuguese", "en": None}
    alin_dir = baixar(ALIN[a.lingua]) if ALIN.get(a.lingua) else None

    compute = (a.compute or "float16") if dev == "cuda" else "int8"
    if dev == "cuda":
        livre = torch.cuda.mem_get_info()[0] / 1024**3
        if a.compute is None and livre < VRAM_MIN: compute, a.batch = "int8", min(a.batch, 2)
        print(f"GPU: {livre:.1f} GB livres, usando {compute}, batch {a.batch}", flush=True)
    try:
        modelo = carregar(compute, True)
        res = modelo.transcribe(audio, batch_size=a.batch, language=a.lingua)
    except (RuntimeError, MemoryError) as e:
        print("faltou memória, tentando int8:", str(e)[:120], flush=True)
        gc.collect(); torch.cuda.empty_cache(); compute = "int8"
        modelo = carregar(compute, True)
        res = modelo.transcribe(audio, batch_size=a.batch, language=a.lingua)
    del modelo; gc.collect(); torch.cuda.empty_cache()

    alin, meta = whisperx.load_align_model(language_code=a.lingua, device=dev, model_name=alin_dir)

    def alinhar(segs, aud, desloc=0.0):
        r = whisperx.align(segs, alin, meta, aud, dev, return_char_alignments=False)
        segs_o, ws = [], []
        for si, s in enumerate(r["segments"]):
            segs_o.append({"s": round(s["start"] + desloc, 3), "e": round(s["end"] + desloc, 3), "texto": s["text"].strip()})
            for w in s.get("words", []):
                ws.append({"w": w["word"].strip(), "s": None if w.get("start") is None else round(w["start"] + desloc, 3),
                           "e": None if w.get("end") is None else round(w["end"] + desloc, 3),
                           "p": round(w.get("score", 0) or 0, 3), "seg": si})
        return segs_o, preencher_tempos(ws)

    segmentos, palavras = alinhar(res["segments"], audio)
    print(f"passada 1: {len(segmentos)} segmentos, {len(palavras)} palavras", flush=True)

    # --- conferir o engolido: retranscrever sem contexto
    buracos = trechos_sem_palavra(audio, palavras)
    retr = []
    if buracos:
        modelo = carregar(compute, False)
        for (s, e) in buracos:
            s0, e0 = max(0, s - 0.3), min(dur, e + 0.3)
            pedaco = audio[int(s0 * 16000):int(e0 * 16000)]
            r2 = modelo.transcribe(pedaco, batch_size=1, language=a.lingua)
            if not r2["segments"]: retr.append({"s": s, "e": e, "texto_novo": "", "obs": "energia sem fala (ruído/respiração?)"}); continue
            sg, ws = alinhar(r2["segments"], pedaco, s0)
            # só entra o que cai dentro do buraco; a palavra esticada por cima dele é aparada
            ws = [w for w in ws if w["s"] >= s - 0.15 and w["s"] < e + 0.1 and w["e"] - w["s"] <= ESTICADA
                  and not any(abs(w["s"] - x["s"]) < 0.08 and w["w"].lower() == x["w"].lower() for x in palavras)]
            for x in palavras:
                if x["e"] - x["s"] > ESTICADA and x["s"] < e and x["e"] > s:
                    x["e_original"] = x["e"]; x["e"] = round(min(x["s"] + 0.6, ws[0]["s"] if ws else 1e9), 3); x["aparada"] = True
            sg = [x for x in sg if any(x["s"] - 0.05 <= w["s"] <= x["e"] + 0.05 for w in ws)]
            texto = " ".join(w["w"] for w in ws)
            retr.append({"s": s, "e": e, "texto_novo": texto})
            n0 = len(segmentos)
            for x in sg: segmentos.append(x)
            for w in ws: w["retr"] = True; w["seg"] = w["seg"] + n0; palavras.append(w)
        del modelo; gc.collect(); torch.cuda.empty_cache()
    palavras.sort(key=lambda w: w["s"]); segmentos.sort(key=lambda x: x["s"])
    # palavra ainda esticada: o fim vai para onde a voz acaba (0,3 s abaixo do piso + 18 dB); a pausa aparece
    db, piso, jan = energia(audio)
    for w in palavras:
        if w["e"] - w["s"] <= ESTICADA: continue
        i = int((w["s"] + 0.15) / jan); fim = int(w["e"] / jan); quieto = 0
        while i < fim:
            quieto = quieto + 1 if db[i] < piso + 18 else 0
            if quieto * jan >= 0.3: break
            i += 1
        novo = min(w["e"], (i - quieto + 1) * jan + 0.05)
        w["e_original"] = w["e"]; w["e"] = round(max(w["s"] + 0.15, novo), 3); w["aparada"] = True

    out = pathlib.Path(a.saida); out.mkdir(parents=True, exist_ok=True)
    dados = {"lingua": a.lingua, "modelo": a.modelo, "compute": compute, "dispositivo": dev, "duracao": round(dur, 3),
             "termos": a.termos, "segmentos": segmentos, "palavras": palavras, "retranscritos": retr}
    (out / "palavras.json").write_text(json.dumps(dados, ensure_ascii=False, indent=1), encoding="utf-8")
    print(f"ok: {len(palavras)} palavras, {len(retr)} trechos retranscritos -> {out / 'palavras.json'}")


if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"): sys.stdout.reconfigure(encoding="utf-8")
    main()
