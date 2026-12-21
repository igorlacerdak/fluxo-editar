r"""Gera a narração no OmniVoice (Voice Studio, localhost:3900) trecho a trecho, pelo plano do vídeo (vozes.md).
Gera a narração no OmniVoice (Voice Studio) com referência de emoção, pelo vozes.md.

uso:  python voz_gerar.py <plano.json> [--teste] [--so t01,t05] [--de t10 --ate t20] [--forcar t03]
  --teste   gera só os "testes" de pronúncia do plano (2 seeds: 42 e 7)
Saída ao lado do plano: tomadas\ (ou testes\), log.json (ou log_testes.json).

Plano (json): idioma, servidor, ref_prefixo (nome dos arquivos de referência: <prefixo>_<emoção>.wav, padrão "voz"), steps, seeds, seeds_extras, seeds_lista, ref_dir, gta_ref{arquivo,limite_dtw},
  prompt_whisper, volta [[fonético, normal]], junta [[a, b]], equivalencias {palavra: palavra}, testes[], trechos[{id, emocao, texto, pausa, lista?}].
Números contam por extenso dos dois lados ("três" = "3", "cem por cento" = "100%", "1899"), como no comparar_roteiro.py.
Cada tomada é conferida pelo Whisper (medium, CPU int8, em paralelo com a geração: a GPU fica com o Voice Studio).
Fica a com menos erros; empate: menos GTA ruim, depois mais variação de tom. Trecho com erro ganha as seeds extras.
Lista (lista: true) ganha as seeds_lista. Retoma de onde parou; trecho com texto ou emoção novos começa do zero.
Python: o do .venv do núcleo (faster-whisper, librosa)."""
import os, sys, re, json, subprocess, unicodedata, difflib, threading, queue, hashlib, argparse, time
from pathlib import Path
RAIZ = Path(__file__).resolve().parents[1]
os.environ.setdefault("HF_HOME", str(Path(__file__).resolve().parent.parent / "modelos" / "hf")); os.environ["HF_HUB_OFFLINE"] = "1"
import numpy as np, librosa
sys.path.insert(0, str(Path(__file__).parent))
from comparar_roteiro import extenso  # noqa: E402  (números por extenso: "3" = "três", "100%" = "cem por cento")

SR = 48000

def carregar(f, sr=SR):
    pcm = subprocess.run(["ffmpeg", "-v", "error", "-i", str(f), "-ac", "1", "-ar", str(sr), "-f", "f32le", "-"], capture_output=True).stdout
    return np.frombuffer(pcm, np.float32).copy()

class Texto:
    def __init__(s, P):
        s.volta = [(a.lower(), b) for a, b in P.get("volta", [])]
        s.junta = [(a.lower(), b) for a, b in P.get("junta", [])]
        s.eq = {k.lower(): v for k, v in P.get("equivalencias", {}).items()}
    @staticmethod
    def sem_acento(t):
        return "".join(c for c in unicodedata.normalize("NFKD", t) if not unicodedata.combining(c))
    def limpo(s, t):
        """texto esperado: sem tags, grafia fonética de volta à normal"""
        t = re.sub(r"\[[^\]]*\]", " ", t)
        for a, b in s.volta: t = re.sub(re.escape(a), b, t, flags=re.I)
        return re.sub(r"\s+", " ", t).strip()
    def norm(s, t):
        t = t.lower().replace("%", " por cento ")
        for a, b in s.junta: t = t.replace(a, b)
        t = s.sem_acento(t)
        for a, b in s.junta: t = t.replace(s.sem_acento(a), b)
        out = []
        for w in re.findall(r"[a-z0-9]+", t):
            if w in s.eq: out += s.eq[w].split()
            elif w.isdigit(): out += extenso(int(w)).split()
            else: out.append(w)
        res = []   # "por que" e "porque" contam igual
        for w in out:
            if w == "que" and res and res[-1] == "por": res[-1] = "porque"
            else: res.append(w)
        return res
    def erros(s, esp, got):
        A, B = s.norm(esp), s.norm(got); out = []
        for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, A, B, autojunk=False).get_opcodes():
            if op != "equal": out.append(f"{op}: '{' '.join(A[i1:i2])}' -> '{' '.join(B[j1:j2])}'")
        return out, len(A)

def mfcc13(y, a, b): return librosa.feature.mfcc(y=y[int(a * 16000):int(b * 16000)], sr=16000, n_mfcc=13)[1:]
def dtw(A, B): Dm, wp = librosa.sequence.dtw(A, B, metric="euclidean"); return float(Dm[-1, -1] / len(wp))

def tom_sd(y16):
    f0, vo, _ = librosa.pyin(y16, fmin=60, fmax=400, sr=16000, frame_length=1024)
    f0 = f0[vo & ~np.isnan(f0)]
    return (round(float((12 * np.log2(f0 / np.median(f0))).std()), 2), round(float(np.median(f0)), 1)) if len(f0) > 10 else (0.0, 0.0)

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("plano"); ap.add_argument("--teste", action="store_true")
    ap.add_argument("--so", default=""); ap.add_argument("--de"); ap.add_argument("--ate"); ap.add_argument("--forcar", default="")
    ap.add_argument("--sem-extras", action="store_true")
    a = ap.parse_args()
    PL = Path(a.plano).resolve(); P = json.loads(PL.read_text(encoding="utf-8")); D = PL.parent; TX = Texto(P)
    REF = Path(P["ref_dir"])
    itens = P["testes"] if a.teste else P["trechos"]
    ids = [t["id"] for t in itens]
    if a.so: sel = set(a.so.split(","))
    else:
        i0 = ids.index(a.de) if a.de else 0; i1 = ids.index(a.ate) if a.ate else len(ids) - 1; sel = set(ids[i0:i1 + 1])
    itens = [t for t in itens if t["id"] in sel]
    TOM = D / ("testes" if a.teste else "tomadas"); TOM.mkdir(exist_ok=True)
    LOG = D / ("log_testes.json" if a.teste else "log.json")
    log = json.loads(LOG.read_text(encoding="utf-8")) if LOG.exists() else {}
    forcar = set(a.forcar.split(",")) - {""}
    for t in itens:
        e = log.get(t["id"])
        if e and (e["texto"] != t["texto"] or e["emocao"] != t["emocao"] or t["id"] in forcar):
            print("refazendo", t["id"], flush=True); log.pop(t["id"])

    def ref(emo):
        nome = f"{P.get('ref_prefixo', 'voz')}_{emo}"
        return REF / "wav" / f"{nome}.wav", json.loads((REF / "legendas" / f"{nome}.json").read_text(encoding="utf-8"))["texto"]

    def arquivo(t, seed):
        h = hashlib.md5((t["emocao"] + "|" + t["texto"]).encode()).hexdigest()[:6]
        return TOM / f"{t['id']}_{t['emocao']}_{h}_s{seed}.wav"

    def gerar(t, seed):
        out = arquivo(t, seed)
        if out.exists() and out.stat().st_size > 10000: return out
        ra, rt = ref(t["emocao"]); tmp = out.with_suffix(".part")
        for tent in range(3):
            t0 = time.time()
            r = subprocess.run(["curl.exe", "-s", "-o", str(tmp), "-w", "%{http_code}", "-X", "POST", P["servidor"],
                                "--form-string", f"text={t['texto']}", "--form-string", f"language={P['idioma']}",
                                "-F", f"ref_audio=@{ra}", "--form-string", f"ref_text={rt}",
                                "--form-string", f"num_step={P.get('steps', 64)}", "--form-string", f"seed={seed}"],
                               capture_output=True, text=True, timeout=1800)
            if r.stdout == "200" and tmp.exists() and tmp.stat().st_size > 10000:
                tmp.replace(out); print(f"  gerado {out.name} em {time.time() - t0:.0f} s", flush=True); return out
            print(f"  {t['id']} seed {seed}: HTTP {r.stdout} {tmp.read_bytes()[:200] if tmp.exists() else ''}", flush=True)
            time.sleep(5)
        raise RuntimeError(f"falhou {t['id']} seed {seed}")

    from faster_whisper import WhisperModel
    wm = WhisperModel("medium", device="cpu", compute_type="int8")
    PROMPT = P.get("prompt_whisper", "")
    def pal(y):
        segs, _ = wm.transcribe(y, language="pt", word_timestamps=True, initial_prompt=PROMPT); segs = list(segs)
        return segs, [(w.word.strip(), w.start, w.end) for s_ in segs for w in s_.words]

    # GTA bom de referência (MFCC-DTW): cada GTA de uma tomada é comparado a ele; acima do limite soa soletrado
    MB = None; LIM = P.get("gta_ref", {}).get("limite_dtw", 95.0)
    gr = P.get("gta_ref", {}).get("arquivo")
    if gr and Path(gr).exists():
        yb = carregar(gr, 16000); _, wb = pal(yb)
        kb = next((k for k, w in enumerate(wb) if "gta" in w[0].lower()), None)
        if kb is not None:
            fim = wb[kb + 1][1] if kb + 1 < len(wb) and wb[kb + 1][0].strip(".,").lower() in ("6", "seis") else wb[kb][2]
            MB = mfcc13(yb, wb[kb - 1][2] if kb else wb[kb][1], fim)
    def gtas(y, ws):
        out = []
        for k, w in enumerate(ws):
            lw = w[0].lower()
            if "gta" in lw or lw.startswith("gê") or lw.startswith("gt"):
                a0 = ws[k - 1][2] if k else w[1]; b0 = w[2]
                if k + 1 < len(ws) and ws[k + 1][0].lower().strip(".,?") in ("6", "seis", "5", "cinco"): b0 = ws[k + 1][1]
                out.append(dict(t=round(a0, 2), dur=round(b0 - a0, 2), dtw=round(dtw(MB, mfcc13(y, a0, b0)), 1) if MB is not None else None))
        return out

    trava = threading.Lock(); fila = queue.Queue()
    def avaliar(t, seed, f):
        y = carregar(f, 16000); esp = TX.limpo(t["texto"])
        segs, ws = pal(y); n_gta = len(re.findall(r"gê tê á|\bgta\b", t["texto"], flags=re.I))  # 21/12: "GTA" escrito direto também
        g = gtas(y, ws) if n_gta else []
        gta_ruim = (max(0, n_gta - len(g)) + sum(1 for x in g if x["dtw"] and x["dtw"] > LIM)) if n_gta else 0
        got = " ".join(s.text.strip() for s in segs); err, n = TX.erros(esp, got); sd, med = tom_sd(y); dur = len(y) / 16000
        r = dict(arquivo=f.name, seed=seed, erros=len(err), lista_erros=err, ouvido=got, tom_sd_st=sd, tom_med_hz=med,
                 dur_s=round(dur, 2), pal_s=round(n / max(0.1, dur), 2), gta=g, gta_ruim=gta_ruim)
        with trava:
            e = log.setdefault(t["id"], dict(emocao=t["emocao"], texto=t["texto"], tomadas=[]))
            e["tomadas"] = [x for x in e["tomadas"] if x["arquivo"] != f.name] + [r]
            best = min(e["tomadas"], key=lambda x: (x["erros"], x["gta_ruim"], -x["tom_sd_st"]))
            e["escolhida"] = best["arquivo"]; e["erros"] = best["erros"]; e["gta_ruim"] = best["gta_ruim"]
            LOG.write_text(json.dumps(log, ensure_ascii=False, indent=1), encoding="utf-8")
        print(f"{t['id']} s{seed} [{t['emocao']}] {dur:.1f}s: {len(err)} erros {err} | tom {sd} st | GTA {g}", flush=True)

    def trabalhador():
        while True:
            x = fila.get()
            if x is None: fila.task_done(); break
            try: avaliar(*x)
            except Exception as ex: print("ERRO avaliando", x[0]["id"], x[1], ex, flush=True)
            fila.task_done()
    th = threading.Thread(target=trabalhador, daemon=True); th.start()

    def feito(t, seed):
        e = log.get(t["id"]); return bool(e) and any(x["seed"] == seed for x in e["tomadas"])
    seeds = [42, 7] if a.teste else P["seeds"]
    for t in itens:
        for s in (P.get("seeds_lista", seeds) if t.get("lista") and not a.teste else seeds):
            if not feito(t, s): fila.put((t, s, gerar(t, s)))
    fila.join()
    if not a.teste and not a.sem_extras:
        for t in itens:
            for s in P.get("seeds_extras", []):
                e = log[t["id"]]
                if e["erros"] == 0 and e["gta_ruim"] == 0: break
                if not feito(t, s): fila.put((t, s, gerar(t, s))); fila.join()
    fila.put(None); th.join()
    ruins = {k: log[k]["erros"] for k in sorted(log) if k in sel and (log[k]["erros"] or log[k]["gta_ruim"])}
    print("FIM.", len(sel), "itens; com erro ou GTA ruim:", ruins, flush=True)

if __name__ == "__main__":
    main()
