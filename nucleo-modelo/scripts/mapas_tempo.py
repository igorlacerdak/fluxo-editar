r"""Mapas de tempo por animação depois de refazer frases (vozes.md, "Refazer frases depois da animação aprovada").
Liga as palavras da narração nova às da antiga (difflib) dentro dos trechos refeitos e escreve, para cada animação tocada,
pares [tempo novo, tempo antigo] relativos ao início do item: a composição troca o tempo dela pelo interpolado entre os pares, e os
elementos caem na fala nova. Os eventos de som passam pelo mesmo mapa (inverso).

  python mapas_tempo.py <palavras_antigas.json> <palavras_novas.json> <montagem_base.json> <t51,t53> <projeto.json> <saida.json>
         [--min_desvio 0.1]

- montagem_base: a montagem da narração antiga (os trechos não mudam de lugar: voz_encaixar.py).
- projeto.json: lê animacoes.itens (id, inicio, fim) no tempo da narração.
- Só entra no mapa a animação com desvio >= --min_desvio s (padrão 0,1) e com palavra refeita dentro dela.
- Saída: {"<item>": {"mapa": [[novo, antigo], ...], "dev": s, "inicio": s, "fim": s}}. Nunca sobrescreve."""
import json, difflib, re, sys, os
sys.stdout.reconfigure(encoding="utf-8")
a_ = sys.argv[1:]
if len(a_) < 6: sys.exit(__doc__)
pa, pb, mt_arq, ids, proj, sai = a_[:6]
mind = float(a_[a_.index("--min_desvio") + 1]) if "--min_desvio" in a_ else 0.1
if os.path.exists(sai): sys.exit(f"já existe: {sai}")
def W(p):
    w = json.load(open(p, encoding="utf-8")); return w["palavras"] if isinstance(w, dict) else w
a, b = W(pa), W(pb)
n = lambda s: re.sub(r"[^\wà-ú]", "", s.lower())
sm = difflib.SequenceMatcher(None, [n(x["w"]) for x in a], [n(x["w"]) for x in b], autojunk=False)
par = []   # (novo_s, antigo_s, novo_e, antigo_e)
for op, i1, i2, j1, j2 in sm.get_opcodes():
    if op == "equal": par += [(b[j]["s"], a[i]["s"], b[j]["e"], a[i]["e"]) for i, j in zip(range(i1, i2), range(j1, j2))]
    elif op == "replace": par += [(b[j1]["s"], a[i1]["s"], b[j2 - 1]["e"], a[i2 - 1]["e"])]
mt = json.load(open(mt_arq, encoding="utf-8"))["trechos"]; ordem = [t["id"] for t in mt]; T = {t["id"]: t for t in mt}
ids = ids.split(",")
pj = json.load(open(proj, encoding="utf-8")); it = pj["animacoes"]["itens"]
anc, mud_w = [], []
for tid in ordem:
    t = T[tid]; anc.append((t["inicio"], t["inicio"]))
    if tid in ids:
        ws = [p for p in par if t["inicio"] - 0.02 <= p[0] <= t["fim"] + 0.3 and t["inicio"] - 0.02 <= p[1] <= t["fim"] + 0.3]
        anc += [(p[0], p[1]) for p in ws]
        if ws:
            anc.append((ws[-1][2], ws[-1][3])); fim = ws[-1][2] + 0.4
            k = ordem.index(tid)
            if k + 1 < len(ordem) and fim < T[ordem[k + 1]]["inicio"] - 0.05: anc.append((fim, fim))
            mud_w.extend(p[0] for p in ws)
anc.append((T[ordem[-1]]["fim"] + 5,) * 2); anc.sort()
lim = [anc[0]]
for x in anc[1:]:   # âncoras monotônicas, sem esticar mais que 2x nem apertar mais que 0,5x
    da = x[0] - lim[-1][0]; db = x[1] - lim[-1][1]
    if da > 0.03 and db > 0.03 and 0.5 <= db / da <= 2.0: lim.append(x)
def warp(x):
    for i in range(1, len(lim)):
        if x <= lim[i][0]: a0, b0 = lim[i - 1]; a1, b1 = lim[i]; return b0 + (x - a0) * (b1 - b0) / (a1 - a0)
    return x
out = {}
for x in it:
    i0, i1 = x["inicio"], x["fim"]
    m = [(round(u - i0, 3), round(v - i0, 3)) for u, v in lim if i0 - 0.5 <= u <= i1 + 0.5]
    dev = max(abs(warp(i0 + k / 30) - (i0 + k / 30)) for k in range(int((i1 - i0) * 30) + 1))
    if dev >= mind and any(i0 <= w < i1 for w in mud_w): out[x["id"]] = dict(mapa=[[u, v] for u, v in m], dev=round(dev, 2), inicio=i0, fim=i1)
for k, v in out.items(): print(k, "desvio máx", v["dev"], "âncoras", len(v["mapa"]))
json.dump(out, open(sai, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
print(len(out), "mapas ->", sai)
