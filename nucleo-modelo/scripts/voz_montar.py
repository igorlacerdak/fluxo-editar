r"""Monta e limpa a narração gerada (vozes.md): tomadas escolhidas -> um WAV só, pronto para a transcrição.
Ordem: voz_montar.py -> transcrever.py (palavras.json do WhisperX) -> voz_limpar.py (silencia o que fica fora das palavras).
Monta as tomadas escolhidas numa narração (pausas, crossfade no silêncio).

uso:  python voz_montar.py <plano.json> --versao v01 [--escolhas escolhas.json]
  escolhas.json (opcional): {"t05": "t05_serio_ab12cd_s7.wav", ...}: a escolha de ouvido do usuário vence a do Whisper.
Passos:
 1) cada tomada: apara o silêncio das pontas (30 ms antes, 100 ms de ar depois), fade curto;
    pausa interna > 0,8 s (silêncio < -50 dBFS) encurta para 0,5 s, cortando no meio do silêncio com fades;
 2) pausa do plano entre trechos, preenchida com piso de -90 dBFS (sem silêncio digital);
 3) cortes secos suavizados (queda > 24 dB em 10 ms depois de som forte: fade cúbico de 80 ms);
 4) limpeza: afftdn nr 10 / nf -50, de-esser, respirações (sem tom, -56 a -24 dBFS, centróide 2–3,5 kHz, >= 120 ms,
    silêncio antes) trocadas pelo piso com fades de 15 ms (o ruído fora das palavras é com o voz_limpar.py, depois da transcrição);
 5) ganho linear até -15 LUFS (os tempos não mudam).
Saídas ao lado do plano: narracao_montada_<v>.wav, montagem_<v>.json (trechos com início/fim, tomada, erros, pausas encurtadas,
respirações, cortes suavizados, loudness). Não sobrescreve. A narracao_final_<v>.wav sai do voz_limpar.py.
Python: o do .venv do núcleo."""
import os, sys, json, re, subprocess, argparse
from pathlib import Path
os.environ.setdefault("HF_HOME", str(Path(__file__).resolve().parent.parent / "modelos" / "hf")); os.environ["HF_HUB_OFFLINE"] = "1"
import numpy as np, soundfile as sf
sys.path.insert(0, str(Path(__file__).parent))
from voz_gerar import carregar, SR

PISO = 10 ** (-90 / 20)

def db_jan(y, h):
    n = len(y) // h; return 20 * np.log10(np.sqrt((y[:n * h].reshape(n, h) ** 2).mean(1)) + 1e-9)

def apara(y, lim=-50):
    h = int(0.01 * SR); db = db_jan(y, h); ok = np.where(db > lim)[0]
    a = max(0, ok[0] * h - int(0.03 * SR)); b = min(len(y), (ok[-1] + 1) * h + int(0.10 * SR))
    y = y[a:b].copy(); fi = int(0.01 * SR); fo = int(0.06 * SR)
    y[:fi] *= np.linspace(0, 1, fi, dtype=np.float32); y[-fo:] *= np.linspace(1, 0, fo, dtype=np.float32) ** 2
    return y

def ar(d, semente): return np.random.default_rng(semente).standard_normal(int(d * SR)).astype(np.float32) * PISO

def encurta_pausas(y, maximo=0.8, alvo=0.5, lim=-50, semente=0):
    """silêncio interno > maximo vira alvo: tira o miolo e põe o piso, com fades de 20 ms nas bordas da fala"""
    h = int(0.01 * SR); db = db_jan(y, h); sil = db < lim; achados = []; k = 0; n = len(sil)
    while k < n:
        if sil[k]:
            j = k
            while j < n and sil[j]: j += 1
            if k > 0 and j < n and (j - k) * 0.01 > maximo: achados.append((k * h, j * h))
            k = j
        else: k += 1
    feitos = []
    for a, b in reversed(achados):
        f = int(0.02 * SR); antes, depois = y[:a + f].copy(), y[b - f:].copy()
        antes[-f:] *= np.linspace(1, 0, f, dtype=np.float32); depois[:f] *= np.linspace(0, 1, f, dtype=np.float32)
        y = np.concatenate([antes, ar(max(0.05, alvo - 2 * 0.02), semente + a), depois])
        feitos.append(dict(t=round(a / SR, 2), de=round((b - a) / SR, 2), para=alvo))
    return y, feitos[::-1]

def suaviza_cortes(y, lim=24.0, piso=-38.0, voltas=4):
    y = y.copy(); w = int(SR * 0.005); feitos = []
    for _ in range(voltas):
        db = db_jan(y, w); n = len(db); k = 4; achou = 0
        while k < n - 4:
            if db[k - 4:k].mean() > piso and db[k - 4:k].mean() - db[k:k + 2].mean() > lim:
                fim = k * w; ini = max(0, fim - int(0.08 * SR))
                y[ini:fim] *= np.linspace(1, 0, fim - ini, dtype=np.float32) ** 3; y[fim:fim + 2 * w] *= 0.0
                feitos.append(round(k * w / SR, 2)); achou += 1; k += 8
            else: k += 1
        if not achou: break
    return y, feitos

def respiros(y):
    import librosa
    y16 = librosa.resample(y, orig_sr=SR, target_sr=16000); hop = 320
    d = 20 * np.log10(librosa.feature.rms(y=y16, frame_length=640, hop_length=hop)[0] + 1e-9)
    cen = librosa.feature.spectral_centroid(y=y16, sr=16000, n_fft=640, hop_length=hop)[0]
    _, vo, _ = librosa.pyin(y16, fmin=60, fmax=400, sr=16000, frame_length=1024, hop_length=hop)
    n = min(len(d), len(vo)); d, cen, vo = d[:n], cen[:n], vo[:n]
    cand = (~vo) & (d > -56) & (d < -24) & (cen < 3500); out = []; k = 0
    while k < n:
        if cand[k]:
            j = k
            while j < n and cand[j]: j += 1
            if (j - k) * 0.02 >= 0.12 and d[max(0, k - 8):k].min() < -60 and cen[k:j].mean() > 2000:
                out.append((k * 0.02, j * 0.02, float(d[k:j].max())))
            k = j
        else: k += 1
    return out

def tira_respiros(y, achados):
    y = y.copy(); f = int(0.015 * SR); rng = np.random.default_rng(7)
    for a, b, _ in achados:
        i0, i1 = int(a * SR), int(b * SR)
        if i1 - i0 <= 2 * f: continue
        g = np.zeros(i1 - i0, np.float32); g[:f] = np.linspace(1, 0, f); g[-f:] = np.linspace(0, 1, f)
        y[i0:i1] = y[i0:i1] * g + rng.standard_normal(i1 - i0).astype(np.float32) * PISO * (1 - g)
    return y

def lufs_tp(f):
    m = subprocess.run(["ffmpeg", "-hide_banner", "-i", str(f), "-af", "ebur128=peak=true", "-f", "null", "-"], capture_output=True, text=True, errors="ignore").stderr
    return float(re.findall(r"I:\s+(-?[\d.]+) LUFS", m)[-1]), float(re.findall(r"Peak:\s+(-?[\d.]+) dBFS", m)[-1])

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("plano"); ap.add_argument("--versao", required=True); ap.add_argument("--escolhas")
    a = ap.parse_args()
    PL = Path(a.plano).resolve(); P = json.loads(PL.read_text(encoding="utf-8")); D = PL.parent
    LOG = json.loads((D / "log.json").read_text(encoding="utf-8"))
    esc = json.loads(Path(a.escolhas).read_text(encoding="utf-8")) if a.escolhas else {}
    final = D / f"narracao_montada_{a.versao}.wav"; rel_f = D / f"montagem_{a.versao}.json"
    if final.exists() or rel_f.exists(): sys.exit(f"{final.name} já existe: use outra versão")
    partes, marcas, t, pausas_enc = [], [], 0.0, []
    for k, tr in enumerate(P["trechos"]):
        e = LOG.get(tr["id"]); assert e and e["texto"] == tr["texto"] and e["emocao"] == tr["emocao"], f"{tr['id']} mudou no plano ou não foi gerado"
        arq = esc.get(tr["id"], e["escolhida"]); y = apara(carregar(D / "tomadas" / arq))
        y, enc = encurta_pausas(y, semente=k * 1000)
        for x in enc: pausas_enc.append(dict(trecho=tr["id"], t_final=round(t + x["t"], 2), de=x["de"], para=x["para"]))
        tk = next((x for x in e["tomadas"] if x["arquivo"] == arq), {})
        marcas.append(dict(id=tr["id"], bloco=tr.get("bloco"), emocao=tr["emocao"], inicio=round(t, 3), fim=round(t + len(y) / SR, 3),
                           tomada=arq, por=("usuário" if tr["id"] in esc else "Whisper"), erros=tk.get("erros"), lista_erros=tk.get("lista_erros")))
        partes.append(y); t += len(y) / SR
        p = tr.get("pausa", 0.4)
        if p > 0: g = max(0.12, p - 0.13); partes.append(ar(g, k)); t += g
    y, cortes = suaviza_cortes(np.concatenate(partes))
    tmp = D / f"_tmp_{a.versao}.wav"; sf.write(tmp, y, SR, subtype="FLOAT")
    tmp2 = D / f"_tmp2_{a.versao}.wav"
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(tmp), "-af", "afftdn=nr=10:nf=-50:tn=1,deesser=i=0.35:m=0.5:f=0.5:s=o",
                    "-ar", str(SR), "-ac", "1", "-c:a", "pcm_f32le", str(tmp2)], check=True)
    y1 = carregar(tmp2); r1 = respiros(y1); y2 = tira_respiros(y1, r1)
    sf.write(tmp, y2, SR, subtype="FLOAT"); g = 10 ** ((-15.0 - lufs_tp(tmp)[0]) / 20)
    y2, cortes2 = suaviza_cortes(np.clip(y2 * g, -0.95, 0.95))
    sf.write(final, y2, SR, subtype="PCM_16"); tmp.unlink(); tmp2.unlink()
    L, TP = lufs_tp(final)
    rel = dict(arquivo=final.name, duracao_s=round(len(y2) / SR, 2), lufs=L, pico_dbfs=TP, trechos=marcas, pausas_encurtadas=pausas_enc,
               respiros_tirados=[(round(a_, 2), round(b_ - a_, 2)) for a_, b_, _ in r1], cortes_suavizados=cortes + cortes2)
    rel_f.write_text(json.dumps(rel, ensure_ascii=False, indent=1), encoding="utf-8")
    print(json.dumps({k: (v if not isinstance(v, list) else len(v)) for k, v in rel.items()}, ensure_ascii=False))
    print(f"próximo: transcrever.py {final.name} -> palavras.json; depois voz_limpar.py {final.name} <palavras.json> narracao_final_{a.versao}.wav")

if __name__ == "__main__":
    main()
