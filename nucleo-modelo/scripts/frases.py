#!/usr/bin/env python3
r"""Monta o frases.txt (o que o Claude lê) a partir das saídas da ed-preparar. Todos os canais.

  python -B scripts\frases.py <prep_pasta>

Lê em <prep_pasta>: palavras.json (obrigatório), silencios.json, notas.json, rastreio.json (opcionais).
Uma frase por linha: [início–fim] texto  {marcas}
  - frase quebra em ponto final/interrogação/exclamação ou pausa >= 0,6 s;
  - linha de pausa (>= 0,3 s) entre frases, com "som" e gestos que caem nela (pausa com gesto não se corta);
  - marcas: [NOTA nNN …], [gesto mão tempo], [mão no rosto], [sorri], palavra? (confiança < 0,5), «retranscrito».
Tempos em m:ss,d (tempo da fonte).
"""
import sys, json, pathlib


def t(s):
    m, r = divmod(max(0.0, s), 60); return f"{int(m)}:{r:04.1f}".replace(".", ",")


def faixa(s, e): return f"{t(s)}–{t(e)}"


def main():
    P = pathlib.Path(sys.argv[1]); ler = lambda n: json.load(open(P / n, encoding="utf-8")) if (P / n).exists() else None
    ws = ler("palavras.json")["palavras"]; si = (ler("silencios.json") or {}).get("pausas", [])
    no = (ler("notas.json") or {}).get("notas", []); ra = ler("rastreio.json") or {}
    gestos = ra.get("gestos", []); maorosto = ra.get("mao_no_rosto", []); sorr = ra.get("sorrisos", [])
    MAO = {"D": "dir", "E": "esq", "DE": "2 mãos"}

    frases, cur = [], []
    for i, w in enumerate(ws):
        if cur and w["s"] - cur[-1]["e"] >= 0.6: frases.append(cur); cur = []
        cur.append(w)
        if w["w"].endswith((".", "?", "!", "…")): frases.append(cur); cur = []
    if cur: frases.append(cur)

    def marcas(s, e):
        m = []
        for n in no:
            if n["s"] < e and n["e"] > s: m.append(f"[NOTA {n['id']} {faixa(n['s'], n['e'])}]")
        for g in gestos:
            if g["s"] < e and g["e"] > s: m.append(f"[{g['tipo']} {MAO.get(g['mao'], g['mao'])} {faixa(g['s'], g['e'])}]")
        for a, b in maorosto:
            if a < e and b > s: m.append(f"[mão no rosto {faixa(a, b)}]")
        for a, b in sorr:
            if a < e and b > s: m.append(f"[sorri {faixa(a, b)}]")
        return ("  " + " ".join(m)) if m else ""

    linhas = [f"# frases.txt · {len(frases)} frases · {len(ws)} palavras · tempo da fonte (m:ss,d)",
              "# palavra? = confiança baixa · «…» = retranscrito sem contexto · — pausa = sem fala", ""]
    for a, b in ra.get("sem_pessoa", []):
        linhas.append(f"[{faixa(a, b)}] " + ("(sem pessoa no quadro)" if a < 0.5 else "(rosto não detectado: encoberto ou fora)"))
    ant_fim = 0.0
    for k, f in enumerate(frases, 1):
        s, e = f[0]["s"], f[-1]["e"]
        for p in si:
            if p["s"] >= ant_fim - 0.01 and p["e"] <= s + 0.01:
                linhas.append(f"   — pausa {p['dur']:.1f}s {faixa(p['s'], p['e'])}{' (som)' if p['som'] else ''}{marcas(p['s'], p['e'])}")
        txt = []
        for w in f:
            x = w["w"] + ("?" if w.get("p", 1) < 0.5 and not w.get("sem_tempo") else "")
            txt.append(f"«{x}»" if w.get("retr") else x)
        dentro = [p for p in si if p["s"] >= s and p["e"] <= e]
        extra = (" (pausas internas: " + ", ".join(f"{p['dur']:.1f}s@{t(p['s'])}" for p in dentro) + ")") if dentro else ""
        linhas.append(f"f{k:03d} [{faixa(s, e)}] {' '.join(txt)}{extra}{marcas(s, e)}")
        ant_fim = e
    for p in si:
        if p["s"] >= ant_fim - 0.01:
            linhas.append(f"   — pausa {p['dur']:.1f}s {faixa(p['s'], p['e'])}{' (som)' if p['som'] else ''}{marcas(p['s'], p['e'])}")
    (P / "frases.txt").write_text("\n".join(linhas) + "\n", encoding="utf-8")
    print(f"ok: {len(frases)} frases -> {P / 'frases.txt'}")


if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"): sys.stdout.reconfigure(encoding="utf-8")
    main()
