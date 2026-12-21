#!/usr/bin/env python3
r"""Pausas sem fala (ed-preparar, todos os canais). Só mapeia, não corta.

  python -B scripts\silencios.py <palavras.json> <audio16k.wav> <silencios.json> [--minimo 0.3]

Pausa = intervalo entre palavras >= minimo (início e fim do arquivo incluídos). Para cada pausa mede o pico de
energia: acima do piso + 25 dB marca "som" (respiração alta, estalo, ruído ou fala não transcrita: conferir).
Só biblioteca padrão + numpy.
"""
import sys, json, wave, argparse
import numpy as np


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("palavras"); ap.add_argument("wav"); ap.add_argument("saida")
    ap.add_argument("--minimo", type=float, default=0.3); a = ap.parse_args()
    P = json.load(open(a.palavras, encoding="utf-8")); ws = P["palavras"]; dur = P["duracao"]
    with wave.open(a.wav) as w:
        sr = w.getframerate(); x = np.frombuffer(w.readframes(w.getnframes()), np.int16).astype(np.float32) / 32768
    jan = int(sr * 0.05); k = len(x) // jan
    db = 20 * np.log10(np.sqrt((x[:k * jan].reshape(k, jan) ** 2).mean(1) + 1e-12))
    piso = float(np.percentile(db, 10))
    pausas = []; fim_ant = 0.0
    for i, wd in enumerate(ws + [{"s": dur, "e": dur, "w": ""}]):
        if wd["s"] - fim_ant >= a.minimo:
            a0, b0 = int(fim_ant / 0.05), max(int(fim_ant / 0.05) + 1, int(wd["s"] / 0.05))
            pico = float(db[a0:b0].max()) if b0 <= len(db) and b0 > a0 else piso
            pausas.append({"s": round(fim_ant, 3), "e": round(wd["s"], 3), "dur": round(wd["s"] - fim_ant, 3),
                           "antes": ws[i - 1]["w"] if i > 0 else None, "depois": wd["w"] or None,
                           "pico_db": round(pico, 1), "som": pico > piso + 25})
        fim_ant = max(fim_ant, wd["e"])
    json.dump({"minimo": a.minimo, "piso_db": round(piso, 1), "pausas": pausas}, open(a.saida, "w", encoding="utf-8"),
              ensure_ascii=False, indent=1)
    print(f"ok: {len(pausas)} pausas >= {a.minimo}s, {sum(p['dur'] for p in pausas):.1f}s no total, "
          f"{sum(p['som'] for p in pausas)} com som")


if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"): sys.stdout.reconfigure(encoding="utf-8")
    main()
