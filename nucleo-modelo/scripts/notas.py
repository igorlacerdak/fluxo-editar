#!/usr/bin/env python3
r"""Notas de edição faladas (ed-preparar, tipo rosto): "nota de edição" … "fim da nota".

  python -B scripts\notas.py <palavras.json> <silencios.json> <notas.json>

Tolera variações de transcrição ("nota da edição", "anota de edição", "nota edição", "fim de nota", "fim nota",
"fecha a nota"…) por semelhança. Sem fechamento: a nota termina na próxima pausa >= 1 s (confiança baixa).
Grava id, s/e (da nota inteira, com as expressões), expressões encontradas, texto de dentro, confiança.
Interpretação e etapa ficam vazias: quem preenche é o Claude lendo o texto.
"""
import sys, json, re, unicodedata, difflib

INICIO = ["nota de edicao", "nota da edicao", "nota edicao", "anota de edicao", "nota pra edicao", "nota para edicao"]
FIM = ["fim da nota", "fim de nota", "fim nota", "fecha a nota", "fechou a nota", "acabou a nota", "final da nota"]


def norm(s):
    s = unicodedata.normalize("NFD", s.lower()); s = "".join(c for c in s if unicodedata.category(c) != "Mn")
    return re.sub(r"[^a-z0-9 ]", "", s).strip()


def acha(ws, padroes, de=0, limiar=0.82):
    """[(i_ini, i_fim_exclusivo, expressão, nota)] em janelas de 2 a 4 palavras."""
    out = []; i = de
    while i < len(ws):
        melhor = None
        for n in (2, 3, 4):
            if i + n > len(ws): break
            txt = " ".join(norm(w["w"]) for w in ws[i:i + n])
            for p in padroes:
                r = difflib.SequenceMatcher(None, txt, p).ratio()
                if r >= limiar and (not melhor or r > melhor[3]): melhor = (i, i + n, " ".join(w["w"] for w in ws[i:i + n]), r)
        if melhor:
            a0, b0, _, r0 = melhor;
            # não deixar a janela começar numa palavra de fora ("canal, Nota de edição")
            while b0 - a0 > 2 and max(difflib.SequenceMatcher(None, norm(ws[a0]["w"]), p.split()[0]).ratio() for p in padroes) < 0.75:
                a0 += 1
            melhor = (a0, b0, " ".join(w["w"] for w in ws[a0:b0]), r0)
            out.append(melhor); i = melhor[1]
        else: i += 1
    return out


def main():
    pw, ps, saida = sys.argv[1:4]
    ws = json.load(open(pw, encoding="utf-8"))["palavras"]
    pausas = json.load(open(ps, encoding="utf-8"))["pausas"]
    inis = acha(ws, INICIO); fins = acha(ws, FIM); notas = []
    for k, (a, b, expr, r) in enumerate(inis):
        prox_ini = inis[k + 1][0] if k + 1 < len(inis) else len(ws)
        fim = next((f for f in fins if f[0] >= b and f[0] < prox_ini), None)
        if fim:
            dentro = ws[b:fim[0]]; e = ws[fim[1] - 1]["e"]; conf = "alta" if min(r, fim[3]) > 0.9 else "média"; expr_f = fim[2]
        else:
            pausa = next((p for p in pausas if p["s"] >= ws[b - 1]["e"] - 0.01 and p["dur"] >= 1.0), None)
            corte = pausa["s"] if pausa else ws[-1]["e"]
            dentro = [w for w in ws[b:prox_ini] if w["e"] <= corte + 0.01]; e = corte; conf = "baixa"; expr_f = None
        notas.append({"id": f"n{len(notas) + 1:02d}", "s": ws[a]["s"], "e": round(e, 3), "expressao_inicio": expr,
                      "expressao_fim": expr_f, "texto": " ".join(w["w"] for w in dentro), "confianca": conf,
                      "interpretacao": "", "etapa": ""})
    json.dump({"notas": notas}, open(saida, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print(f"ok: {len(notas)} notas"); [print(f"  {n['id']} {n['s']:.2f}-{n['e']:.2f} [{n['confianca']}] {n['texto'][:90]}") for n in notas]


if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"): sys.stdout.reconfigure(encoding="utf-8")
    main()
