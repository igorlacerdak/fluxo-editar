#!/usr/bin/env python3
r"""A fala no tempo da sequência (ed-mapa §1). Tipos `rosto` e `corte`. Todos os canais.

  python -B scripts\seq_fala.py <pasta_do_video>                 -> _CLAUDE\mapa\fala_seq.txt (e imprime)
  python -B scripts\seq_fala.py <pasta_do_video> --palavras A B  -> palavras com tempo, de A a B s da SEQUÊNCIA

Lê: _CLAUDE\projeto.json (cortes.plano), o plano de cortes, prep\palavras.json, prep\rastreio.json, prep\notas.json.
Sequência = os segmentos do plano em ordem, colados (o crossfade do rascunho não muda a duração).
Uma frase por linha: [seq início–fim] (fonte m:ss,d) texto {gestos no tempo da sequência}.
No fim de cada segmento: CORTE em <tempo exato da sequência> (quadro). Marcadores do plano no segmento onde caem.
Tempos de seq em m:ss,dd; a conversão de quadro passa pelo tempo.py.
"""
import sys, json, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from tempo import quadro, segundos

MAO = {"D": "dir", "E": "esq", "DE": "2 mãos"}


def t(s, casas=2):
    m, r = divmod(max(0.0, s), 60)
    return f"{int(m)}:{r:0{3 + casas}.{casas}f}".replace(".", ",")


def carregar(pasta):
    P = pathlib.Path(pasta); C = P / "_CLAUDE"
    proj = json.load(open(C / "projeto.json", encoding="utf-8"))
    plano = proj.get("cortes", {}).get("plano") or sorted(C.glob("cortes_v*.json"))[-1].name
    plano = P / plano if not (C / pathlib.Path(plano).name).exists() else C / pathlib.Path(plano).name
    cortes = json.load(open(plano, encoding="utf-8"))
    fps = cortes.get("bordas", {}).get("fps", "30")
    ler = lambda n: json.load(open(C / "prep" / n, encoding="utf-8")) if (C / "prep" / n).exists() else {}
    return P, C, cortes, fps, ler("palavras.json").get("palavras", []), ler("rastreio.json"), ler("notas.json").get("notas", [])


def mapear(cortes, fps):
    """[(seg, fonte_s, fonte_e, seq_s, seq_e)] com bordas em quadros inteiros."""
    out, acc = [], 0
    for sg in cortes["segmentos"]:
        qs, qe = quadro(sg["s"], fps, "perto"), quadro(sg["e"], fps, "perto")
        n = qe - qs
        out.append((sg, sg["s"], sg["e"], segundos(acc, fps), segundos(acc + n, fps), acc, acc + n))
        acc += n
    return out


def para_seq(x, mapa):
    for sg, fs, fe, ss, se, *_ in mapa:
        if fs <= x <= fe: return ss + (x - fs)
    return None


def main():
    a = sys.argv[1:]
    if not a: sys.exit(__doc__)
    P, C, cortes, fps, ws, ra, notas = carregar(a[0]); mapa = mapear(cortes, fps)

    if "--palavras" in a:
        i = a.index("--palavras"); A, B = float(a[i + 1]), float(a[i + 2])
        for w in ws:
            x = para_seq(w["s"], mapa)
            if x is not None and A <= x <= B:
                y = para_seq(w["e"], mapa) or x
                print(f"{t(x)}–{t(y)}  {w['w']}{'?' if w.get('p', 1) < 0.5 else ''}")
        return

    gestos = ra.get("gestos", []); mr = ra.get("mao_no_rosto", []); so = ra.get("sorrisos", [])
    marc = cortes.get("marcadores", [])
    L = [f"# fala_seq · {len(mapa)} segmentos · {t(mapa[-1][4])} de sequência · {fps} fps",
         "# [seq] (fonte) texto {gestos em tempo de seq, recortados ao segmento} · CORTE = tempo exato do corte", ""]
    for sg, fs, fe, ss, se, q0, q1 in mapa:
        L.append(f"── {sg['id']}  seq {t(ss)}–{t(se)}  (fonte {t(fs,1)}–{t(fe,1)})  quadros {q0}–{q1}")
        dentro = [w for w in ws if fs <= w["s"] < fe]
        frases, cur = [], []
        for w in dentro:
            if cur and w["s"] - cur[-1]["e"] >= 0.6: frases.append(cur); cur = []
            cur.append(w)
            if w["w"].endswith((".", "?", "!", "…", ",")) and len(cur) >= 4: frases.append(cur); cur = []
        if cur: frases.append(cur)
        for f in frases:
            s0, e0 = f[0]["s"], min(f[-1]["e"], fe)
            txt = " ".join(w["w"] + ("?" if w.get("p", 1) < 0.5 else "") for w in f)
            L.append(f"   [{t(para_seq(s0, mapa))}–{t(para_seq(e0, mapa))}] ({t(s0,1)}) {txt}")
        g = []
        for x in gestos:
            if x["s"] < fe and x["e"] > fs:
                g.append((max(x["s"], fs), f"{x['tipo']} {MAO.get(x['mao'], x['mao'])} {t(para_seq(max(x['s'], fs), mapa))}–{t(para_seq(min(x['e'], fe), mapa))}"))
        for s_, e_ in mr:
            if s_ < fe and e_ > fs: g.append((max(s_, fs), f"mão no rosto {t(para_seq(max(s_, fs), mapa))}–{t(para_seq(min(e_, fe), mapa))}"))
        for s_, e_ in so:
            if s_ < fe and e_ > fs: g.append((max(s_, fs), f"sorri {t(para_seq(max(s_, fs), mapa))}"))
        if g: L.append("   gestos: " + " · ".join(x for _, x in sorted(g)))
        for m in marc:
            if fs <= m["s"] < fe or (m["s"] < fs and m["e"] > fs):
                L.append(f"   ! {m['id']} [{m['tipo']}] {m['texto']}")
        L.append(f"   CORTE em {t(se)} (quadro {q1})")
    fora = [m for m in marc if para_seq(m["s"], mapa) is None]
    if fora:
        L.append(""); L.append("# marcadores em trecho cortado:")
        for m in fora: L.append(f"   ! {m['id']} [{m['tipo']}] fonte {t(m['s'],1)}: {m['texto']}")
    for n in notas:
        L.append(f"# nota {n['id']} (fonte {t(n['s'],1)}): {n['texto']} → {n.get('interpretacao','')}")
    out = C / "mapa"; out.mkdir(exist_ok=True)
    (out / "fala_seq.txt").write_text("\n".join(L) + "\n", encoding="utf-8")
    sys.stdout.reconfigure(encoding="utf-8"); print("\n".join(L))


if __name__ == "__main__":
    main()
