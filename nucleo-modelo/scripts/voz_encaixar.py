r"""Encaixa frases refeitas numa narração cujas animações já foram aprovadas, SEM mudar os tempos (vozes.md, "Refazer frases
depois da animação aprovada"). Cada trecho novo entra no início do mesmo trecho da narração base; a sobra vira pausa (piso
-90 dBFS); se passar do espaço (até o próximo trecho - 0,12 s), é comprimido com rubberband só o necessário. Ganho casado
pela mediana do RMS de 20 trechos não mexidos.

  python voz_encaixar.py <montada_base.wav> <montagem_base.json> <montada_nova.wav> <montagem_nova.json> <t51,t53> <saida.wav>
         [--aperto_max 0.07]

- montada_nova/montagem_nova: o voz_montar.py com as tomadas novas (os tempos dela não importam; só o áudio de cada trecho).
- Aperto acima de --aperto_max (padrão 7%) vira AVISO: a frase nova não cabe; encurtar o texto ou aceitar o deslocamento.
- Saída: <saida>.wav e <saida>_encaixe.json (ganho, e por trecho: duração base/nova, espaço, fator). Nunca sobrescreve.
Depois: transcrever.py na saída -> mapas_tempo.py (mapa de tempo por animação) -> voz_limpar.py."""
import sys, json, os, subprocess, tempfile, numpy as np, soundfile as sf
sys.stdout.reconfigure(encoding="utf-8")
a_ = sys.argv[1:]
if len(a_) < 6: sys.exit(__doc__)
a7, m7, a8, m8, ids, sai = a_[:6]
amax = float(a_[a_.index("--aperto_max") + 1]) if "--aperto_max" in a_ else 0.07
rel_arq = os.path.splitext(sai)[0] + "_encaixe.json"
for x in (sai, rel_arq):
    if os.path.exists(x): sys.exit(f"já existe: {x}")
y7, sr = sf.read(a7, dtype="float32"); y8, sr8 = sf.read(a8, dtype="float32"); assert sr == sr8 and y7.ndim == 1 and y8.ndim == 1
L7 = json.load(open(m7, encoding="utf-8"))["trechos"]; T7 = {t["id"]: t for t in L7}
T8 = {t["id"]: t for t in json.load(open(m8, encoding="utf-8"))["trechos"]}
ordem = [t["id"] for t in L7]; ids = ids.split(",")
falta = [i for i in ids if i not in T7 or i not in T8]
if falta: sys.exit(f"trecho fora de uma das montagens: {falta}")
S = lambda x: int(round(x * sr))
def rms(y): return float(np.sqrt((y ** 2).mean()) + 1e-12)
ref = [i for i in ordem if i not in ids and i in T8][:20]
g = float(np.median([rms(y7[S(T7[i]["inicio"]):S(T7[i]["fim"])]) / rms(y8[S(T8[i]["inicio"]):S(T8[i]["fim"])]) for i in ref])) if ref else 1.0
PISO = 10 ** (-90 / 20)
out = y7.copy(); rel = []; avisos = []
for i in ids:
    o, n = T7[i], T8[i]; k = ordem.index(i)
    lim = (T7[ordem[k + 1]]["inicio"] if k + 1 < len(ordem) else len(y7) / sr) - 0.12
    seg = y8[S(n["inicio"]):S(n["fim"])] * g
    esp = lim - o["inicio"]; d = len(seg) / sr; fator = 1.0
    if d > esp:
        fator = esp / d
        if 1 - fator > amax: avisos.append(f"{i}: aperto de {100 * (1 - fator):.1f}% (> {100 * amax:.0f}%): a frase nova não cabe bem")
        with tempfile.TemporaryDirectory() as td:
            fi, fo = os.path.join(td, "i.wav"), os.path.join(td, "o.wav"); sf.write(fi, seg, sr)
            subprocess.run(["ffmpeg", "-v", "error", "-i", fi, "-af", f"rubberband=tempo={1 / fator:.5f}:pitchq=quality", "-ar", str(sr), fo], check=True)
            seg, _ = sf.read(fo, dtype="float32")
    a = S(o["inicio"]); fim_old = S(lim + 0.12) if k + 1 < len(ordem) else len(out)
    piso = (np.random.default_rng(k).standard_normal(fim_old - a) * PISO).astype(np.float32)
    out[a:fim_old] = piso; out[a:a + len(seg)] = seg[:fim_old - a]
    rel.append(dict(id=i, inicio=o["inicio"], dur_base=round(o["fim"] - o["inicio"], 2), dur_nova=round(d, 2), espaco=round(esp, 2), fator=round(fator, 3)))
    print(rel[-1])
sf.write(sai, out, sr, subtype="PCM_16")
json.dump(dict(base=os.path.basename(a7), nova=os.path.basename(a8), ganho=round(g, 4), trechos=rel, avisos=avisos),
          open(rel_arq, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
print("ganho", round(g, 3), "->", sai)
for x in avisos: print("AVISO", x)
