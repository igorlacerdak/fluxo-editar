#!/usr/bin/env python3
r"""Compara a fala transcrita com o texto esperado (ed-preparar, narrado). Só lista: nunca troca o falado pelo texto.

  .venv\Scripts\python.exe -I -B scripts\comparar_roteiro.py <palavras.json> <esperado> <saida.json>
    <esperado>: plano.json da voz gerada (usa trechos[].texto, volta/junta/equivalencias)
                ou um .md/.txt de roteiro (texto corrido; linhas com # e [tags] saem)

Normaliza dos dois lados: minúsculas, sem acento, números por extenso ("100%" = "cem por cento",
"1899" = "mil oitocentos e noventa e nove"), "por que" = "porque".
Saída: {"palavras_esperadas", "palavras_ouvidas", "iguais_pct", "diferencas":[{tipo, esperado, ouvido, ini, fim}]}
com o tempo do áudio transcrito (da narração final, no narrado).
"""
import sys, json, re, difflib, unicodedata
from pathlib import Path

UNI = "zero um dois tres quatro cinco seis sete oito nove dez onze doze treze quatorze quinze dezesseis dezessete dezoito dezenove".split()
DEZ = "_ _ vinte trinta quarenta cinquenta sessenta setenta oitenta noventa".split()
CEM = "_ cento duzentos trezentos quatrocentos quinhentos seiscentos setecentos oitocentos novecentos".split()

def extenso(n):
    if n < 20: return UNI[n]
    if n < 100: d, u = divmod(n, 10); return DEZ[d] + ("" if not u else " e " + UNI[u])
    if n == 100: return "cem"
    if n < 1000: c, r = divmod(n, 100); return CEM[c] + ("" if not r else " e " + extenso(r))
    if n < 10000:
        m, r = divmod(n, 1000); s = "mil" if m == 1 else extenso(m) + " mil"
        return s + ("" if not r else (" e " if r < 100 or r % 100 == 0 else " ") + extenso(r))
    return str(n)

def sem_acento(t): return "".join(c for c in unicodedata.normalize("NFKD", t) if not unicodedata.combining(c))

class Norm:
    def __init__(s, P=None):
        P = P or {}
        s.volta = [(a, b) for a, b in P.get("volta", [])]
        s.junta = [(sem_acento(a.lower()), b) for a, b in P.get("junta", [])]
        s.eq = {k.lower(): v for k, v in P.get("equivalencias", {}).items()}
    def limpo(s, t):
        t = re.sub(r"\[[^\]]*\]", " ", t)
        for a, b in s.volta: t = re.sub(re.escape(a), b, t, flags=re.I)
        return t
    def tokens(s, t):
        """lista de tokens normalizados de um trecho"""
        t = sem_acento(t.lower()).replace("%", " por cento ")
        for a, b in s.junta: t = t.replace(a, b)
        out = []
        for w in re.findall(r"[a-z0-9]+", t):
            if w in s.eq: out += s.eq[w].split()
            elif w.isdigit(): out += extenso(int(w)).split()
            else: out.append(w)
        # "por que" e "porque" contam igual
        res = []
        for w in out:
            if w == "que" and res and res[-1] == "por": res[-1] = "porque"
            else: res.append(w)
        return res

def main():
    pal_f, esp_f, saida = sys.argv[1:4]
    W = json.loads(Path(pal_f).read_text(encoding="utf-8"))["palavras"]
    if esp_f.lower().endswith(".json"):
        P = json.loads(Path(esp_f).read_text(encoding="utf-8")); N = Norm(P)
        esperado = " ".join(N.limpo(t["texto"]) for t in P["trechos"])
    else:
        N = Norm()
        linhas = [l for l in Path(esp_f).read_text(encoding="utf-8").splitlines() if l.strip() and not l.lstrip().startswith("#")]
        esperado = N.limpo(" ".join(linhas))
    A = N.tokens(esperado)
    B, idx = [], []                       # token ouvido -> índice da palavra no palavras.json
    for i, w in enumerate(W):
        for tk in N.tokens(w["w"]):
            if tk == "que" and B and B[-1] == "por": B[-1] = "porque"
            else: B.append(tk); idx.append(i)
    # junta de duas palavras ("hollow earth" -> "hollowearth"): no ouvido elas vêm em palavras separadas
    for a, b in N.junta:
        p = a.split()
        if len(p) != 2: continue
        k = 0
        while k < len(B) - 1:
            if B[k] == p[0] and B[k + 1] == p[1]: B[k:k + 2] = [b]; idx[k:k + 2] = [idx[k]]
            k += 1
    sm = difflib.SequenceMatcher(None, A, B, autojunk=False)
    difs = []
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == "equal": continue
        if j2 > j1: ini, fim = W[idx[j1]]["s"], W[idx[j2 - 1]]["e"]
        else:
            k = idx[min(j1, len(idx) - 1)]; ini = fim = W[k]["s"]
        difs.append({"tipo": {"replace": "trocou", "delete": "pulou", "insert": "a_mais"}[op],
                     "esperado": " ".join(A[i1:i2]), "ouvido": " ".join(B[j1:j2]),
                     "ini": round(ini, 2), "fim": round(fim, 2)})
    iguais = sum(b.size for b in sm.get_matching_blocks())
    out = {"palavras_esperadas": len(A), "palavras_ouvidas": len(B),
           "iguais_pct": round(100 * iguais / max(1, len(A)), 1), "diferencas": difs}
    Path(saida).write_text(json.dumps(out, ensure_ascii=False, indent=1), encoding="utf-8")
    print(f"ok: {out['iguais_pct']}% igual, {len(difs)} diferenças -> {saida}")
    for d in difs: print(f"  {d['ini']:7.2f}-{d['fim']:7.2f} {d['tipo']:7} '{d['esperado']}' -> '{d['ouvido']}'")

if __name__ == "__main__":
    main()
