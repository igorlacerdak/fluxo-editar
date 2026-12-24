r"""Acha e realinha trechos da narração que têm voz mas ficaram sem palavra na transcrição (vozes.md, Limpeza).
O WhisperX às vezes deixa segundos de fala sem palavra ("energia sem fala"); o voz_limpar
silenciaria esse trecho. Rodar ANTES do voz_limpar: transcrever.py -> voz_realinhar.py -> voz_limpar.py.

  python voz_realinhar.py <pasta_projeto> <palavras.json> <montagem.json> <narracao.wav> [--trechos t52,t53] [--listar]
         [--saida palavras_realinhado.json] [--min 0.8] [--lingua pt]

- Sem --trechos: acha sozinho os trechos da montagem (1) com voz (> -42 dBFS) sem palavra por mais de --min s (padrão 0,8)
  ou (2) com 2+ palavras seguidas do texto do plano faltando na transcrição (engolidas e espremidas). Números contam como um bloco só ("três mil e sete" = "3.007").
- --listar: só mostra os trechos achados (não carrega o WhisperX).
- Realinha com o WhisperX (align, wav2vec2 pt) usando o TEXTO DO PLANO (_CLAUDE\narracao\plano.json, com "volta" das
  grafias fonéticas), troca as palavras desses trechos e grava num palavras novo (nunca sobrescreve; padrão
  <palavras>_realinhado.json). Número/sigla sem tempo é interpolado. Feito para português (a lista de números e o alinhador);
  outra língua: --lingua en usa o alinhador padrão do WhisperX (baixa na 1ª vez), sem juntar números por extenso.
- montagem.json: {"trechos":[{"id","inicio","fim"}...]} (saída do voz_montar.py): dá a ordem dos trechos. As janelas de
  tempo saem da transcrição (texto do plano ligado às palavras), não da montagem."""
import os, sys, json, pathlib, re
import numpy as np, soundfile as sf
sys.stdout.reconfigure(encoding="utf-8")
a_ = sys.argv[1:]
if len(a_) < 4: sys.exit(__doc__)
P, PW, MONT, AUD = pathlib.Path(a_[0]), pathlib.Path(a_[1]), pathlib.Path(a_[2]), pathlib.Path(a_[3])
op = lambda k, d=None: a_[a_.index(k) + 1] if k in a_ else d
MIN = float(op("--min", 0.8))
saida = pathlib.Path(op("--saida", str(PW.with_name(PW.stem + "_realinhado.json"))))
C = P / "_CLAUDE" if (P / "_CLAUDE").is_dir() else P
mont = json.loads(MONT.read_text(encoding="utf-8"))["trechos"]
d = json.loads(PW.read_text(encoding="utf-8")); W = d["palavras"] if isinstance(d, dict) else d

plano = json.loads((C / "narracao" / "plano.json").read_text(encoding="utf-8"))
texto = {t["id"]: t["texto"] for t in plano["trechos"]}
volta = [(a, b) for a, b in plano.get("volta", [])]
def limpo(t):
    t = re.sub(r"\[[^\]]*\]", " ", t)
    for a, b in volta: t = re.sub(re.escape(a), b.upper() if b.startswith("gta") else b, t, flags=re.I)
    return re.sub(r"\s+", " ", t).strip()
import unicodedata, difflib
NUM = set("zero um uma dois duas tres quatro cinco seis sete oito nove dez onze doze treze quatorze catorze quinze dezesseis dezessete "
          "dezoito dezenove vinte trinta quarenta cinquenta sessenta setenta oitenta noventa cem cento duzentos trezentos quatrocentos "
          "quinhentos mil milhao milhoes".split())
def norm(txt):
    out = []
    for w in txt.split():
        w = "".join(c for c in unicodedata.normalize("NFD", w.lower()) if unicodedata.category(c) != "Mn")
        w = re.sub(r"[^\w]", "", w)
        if not w: continue
        num = w.isdigit() or any(ch.isdigit() for ch in w) or w in NUM or (w in ("e", "ponto", "virgula") and out and out[-1] == "#")
        if num:
            if out and out[-1] == "#": continue
            w = "#"
        out.append(w)
    return out
def janelas():
    """Liga o texto do plano (trecho a trecho, na ordem da montagem) à transcrição inteira e devolve, por trecho:
    a janela de tempo pela transcrição (não confia nos tempos da montagem) e as palavras do plano que faltam (2+ seguidas)."""
    toks, dono = [], []                       # tokens do plano e o trecho de cada um
    for t in mont:
        for w in norm(limpo(texto.get(t["id"], ""))):
            if w == "#" and toks and toks[-1] == "#" and dono[-1] == t["id"]: continue
            toks.append(w); dono.append(t["id"])
    tw, ti = [], []                           # tokens da transcrição e o índice da palavra
    for k, w in enumerate(W):
        for x in norm(w["w"]):
            if x == "#" and tw and tw[-1] == "#": continue
            tw.append(x); ti.append(k)
    sm = difflib.SequenceMatcher(None, toks, tw, autojunk=False)
    casa = {}                                  # token do plano -> palavra da transcrição
    falta = {}
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == "equal":
            for a, b in zip(range(i1, i2), range(j1, j2)): casa[a] = ti[b]
        elif op in ("delete", "replace") and (i2 - i1) - (j2 - j1) >= 2:
            falta.setdefault(dono[i1], []).append(" ".join(toks[i1:i2]))
    jan = {}
    for t in mont:
        idx = [k for k, d_ in enumerate(dono) if d_ == t["id"]]
        if not idx: continue
        antes = [casa[k] for k in range(idx[0] - 1, -1, -1) if k in casa][:1]
        depois = [casa[k] for k in range(idx[-1] + 1, len(toks)) if k in casa][:1]
        dentro = [casa[k] for k in idx if k in casa]
        a = W[antes[0]]["e"] if antes else (W[dentro[0]]["s"] - 0.3 if dentro else t["inicio"])
        b = W[depois[0]]["s"] if depois else (W[dentro[-1]]["e"] + 0.3 if dentro else t["fim"])
        jan[t["id"]] = (round(a, 3), round(b, 3))
    return jan, falta
def achar():
    y, sr = sf.read(str(AUD), dtype="float32", always_2d=True); y = y.mean(1)
    h = int(0.005 * sr); n = len(y) // h
    db = 20 * np.log10(np.sqrt((y[:n * h].reshape(n, h) ** 2).mean(1)) + 1e-9)
    coberto = np.zeros(n, bool)
    for w in W:
        coberto[max(0, int(w["s"] / 0.005) - 10):min(n, int(w["e"] / 0.005) + 10)] = True   # folga de 50 ms
    voz_sem = (db > -42) & ~coberto
    jan, falta = janelas(); ach = []
    for t in mont:
        if t["id"] not in jan: continue
        a_, b_ = jan[t["id"]]; a, b = int(a_ / 0.005), min(n, int(b_ / 0.005))
        s = float(voz_sem[a:b].sum() * 0.005); f = falta.get(t["id"], [])
        if s >= MIN or f: ach.append((t["id"], round(s, 2), a_, b_, f))
    return ach, jan

ids = op("--trechos").split(",") if op("--trechos") else None
ach, jan = achar()
if not ids:
    for i, s, a, b, f in ach: print(f"{i} {a:.2f}-{b:.2f}: {s:.2f} s de voz sem palavra" + (f" · faltam: {' | '.join(f)}" if f else ""))
    if not ach: print("nenhum trecho com voz sem palavra"); sys.exit(0)
    ids = [x[0] for x in ach]
if "--listar" in a_: sys.exit(0)
if saida.exists(): sys.exit(f"já existe: {saida}")

RAIZ = pathlib.Path(__file__).resolve().parent.parent
LING = op("--lingua", d.get("lingua", "pt") if isinstance(d, dict) else "pt")
PT = RAIZ / "modelos" / "wav2vec2-large-xlsr-53-portuguese"   # baixado pelo transcrever.py
os.environ.setdefault("HF_HOME", str(RAIZ / "modelos" / "hf")); os.environ.setdefault("TORCH_HOME", str(RAIZ / "modelos" / "torch"))
import torch, whisperx
falta = [i for i in ids if i not in texto]
if falta: sys.exit(f"sem texto no plano: {falta}")
# janela pela transcrição (do fim da palavra anterior ao começo da seguinte); sem ela, o tempo da montagem
segs = [{"start": jan.get(t["id"], (t["inicio"], t["fim"]))[0], "end": jan.get(t["id"], (t["inicio"], t["fim"]))[1],
         "text": limpo(texto[t["id"]])} for t in mont if t["id"] in ids]
audio = whisperx.load_audio(str(AUD))
dev = "cuda" if torch.cuda.is_available() else "cpu"
alin, meta = whisperx.load_align_model(language_code=LING, device=dev, model_name=str(PT) if LING == "pt" and PT.is_dir() else None)
r = whisperx.align(segs, alin, meta, audio, dev, return_char_alignments=False)
novas = []
for s in r["segments"]:
    for w in s.get("words", []):
        novas.append({"w": w["word"].strip(), "s": None if w.get("start") is None else round(w["start"], 3),
                      "e": None if w.get("end") is None else round(w["end"], 3), "p": round(w.get("score", 0) or 0, 3), "realinhado": True})
for i, w in enumerate(novas):  # número/sigla sem tempo: interpola
    if w["s"] is None:
        ant = next((novas[j]["e"] for j in range(i - 1, -1, -1) if novas[j]["s"] is not None), segs[0]["start"])
        pos = next((novas[j]["s"] for j in range(i + 1, len(novas)) if novas[j]["s"] is not None), ant + 0.3)
        w["s"], w["e"] = ant, max(ant + 0.05, pos)
log = []
for sg in segs:   # troca trecho a trecho (os trechos podem não ser vizinhos)
    a, b = sg["start"] - 0.05, sg["end"] + 0.05
    antes = [w for w in W if a <= w["s"] < b]; nv = [w for w in novas if a <= w["s"] < b]
    for w in nv: w["seg"] = antes[0].get("seg", 0) if antes else 0
    W = [w for w in W if not (a <= w["s"] < b)] + nv
    log.append({"s": round(a, 3), "e": round(b, 3), "antes": " ".join(w["w"] for w in antes), "depois": " ".join(w["w"] for w in nv)})
    print(f"{sg['start']:.2f}-{sg['end']:.2f}\n  antes:  {log[-1]['antes']}\n  depois: {log[-1]['depois']}")
W.sort(key=lambda w: w["s"])
if isinstance(d, dict):
    d["palavras"] = W; d.setdefault("realinhados", []).append({"trechos": ids, "detalhe": log})
else: d = W
saida.write_text(json.dumps(d, ensure_ascii=False, indent=1), encoding="utf-8")
print("->", saida)
