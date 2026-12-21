#!/usr/bin/env python3
"""Conversão única segundos <-> quadro (regras comuns §5). Todo script do núcleo importa daqui.

Sempre com a taxa REAL da fonte (60, 30, 30000/1001...). Aceita número ou fração em texto ("30000/1001").

  from tempo import fps, quadro, segundos, tc
  quadro(1.5, 60) -> 90        segundos(90, 60) -> 1.5      tc(75.25) -> '01:15.250'

Linha de comando:  tempo.py <segundos> <fps>   |   tempo.py --q <quadro> <fps>
"""
from fractions import Fraction
import sys


def fps(v):
    """'30000/1001', '60', 29.97 -> Fraction exata."""
    if isinstance(v, Fraction): return v
    if isinstance(v, str) and "/" in v:
        n, d = v.split("/"); return Fraction(int(n), int(d))
    f = Fraction(str(v))
    # 29.97 / 59.94 / 23.976 digitados são NTSC
    for ntsc in (24, 30, 60):
        if abs(float(f) - ntsc * 1000 / 1001) < 0.01: return Fraction(ntsc * 1000, 1001)
    return f


def quadro(seg, taxa, modo="perto"):
    """Segundos -> número do quadro. modo: 'perto' (arredonda), 'baixo' (início de corte), 'cima' (fim)."""
    x = Fraction(str(seg)) * fps(taxa)
    if modo == "baixo": return int(x.__floor__())
    if modo == "cima": return int(x.__ceil__())
    return int(round(x))


def segundos(q, taxa):
    """Quadro -> segundos (float)."""
    return float(Fraction(int(q)) / fps(taxa))


def converter(seg, de, para):
    """Tempo da fonte (taxa 'de') arredondado para o quadro mais perto na taxa 'para'."""
    return segundos(quadro(seg, para), para)


def duracao_hf(n_quadros, taxa):
    """Duração da raiz no HyperFrames para ocupar exatamente N quadros: (N - 0,5) / fps."""
    return float((Fraction(int(n_quadros)) - Fraction(1, 2)) / fps(taxa))


def tc(seg):
    """75.25 -> '01:15.250' (ou 'h:mm:ss.mmm' acima de 1 h)."""
    ms = int(round(float(seg) * 1000)); h, ms = divmod(ms, 3600000); m, ms = divmod(ms, 60000); s, ms = divmod(ms, 1000)
    return f"{h}:{m:02d}:{s:02d}.{ms:03d}" if h else f"{m:02d}:{s:02d}.{ms:03d}"


if __name__ == "__main__":
    a = sys.argv[1:]
    if len(a) == 3 and a[0] == "--q": print(segundos(a[1], a[2]))
    elif len(a) == 2: print(quadro(float(a[0]), a[1]), tc(float(a[0])))
    else: sys.exit(__doc__)
