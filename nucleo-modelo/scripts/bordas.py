#!/usr/bin/env python3
r"""Bordas dos cortes por energia do áudio + folga + gestos (ed-cortes, todos os canais).

  python bordas.py <plano.json> <audio16k.wav> [--rastreio rastreio.json] [--folga 0.1] [--fps 30]
                   [--ext-gesto 1.2] [--saida cortes.json]

plano.json: {"arquivo": "Brutos\\x.mp4", "segmentos": [{"id","s","e","texto", "fixo_s"?, "fixo_e"?}],
             "marcadores": [...]}   (s/e aproximados = início da 1ª palavra e fim da última, tempo da fonte)
Saída: o mesmo plano com s/e ajustados, "s_plano"/"e_plano", "ajustes" e marcadores novos (auto).

Por borda:
- início: anda para trás enquanto há energia de voz colada (até 0,35 s) e tira a folga;
  fim: anda para frente (até 0,5 s) e soma a folga. Voz ainda colada no limite = marcador "alerta"
  (muleta ou palavra mal alinhada: conferir de ouvido).
- gesto de interação (não "aberta"/"mão no rosto") cruzando a borda: a borda cresce até cobrir o gesto
  se a extensão for <= ext-gesto; senão, marcador "gesto". fixo_s/fixo_e = borda decidida, não mexe.
- nunca invade o segmento vizinho; arredonda para o quadro da saída (início para baixo, fim para cima)
  pelo tempo.py.
"""
import sys, json, wave, argparse, pathlib
import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from tempo import quadro, segundos, tc

HOP = 0.01
GENERICOS = {"aberta", "mão no rosto", "sorri"}


def energia(wav):
    w = wave.open(str(wav)); sr = w.getframerate()
    a = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).astype(float) / 32768
    if w.getnchannels() > 1: a = a.reshape(-1, w.getnchannels()).mean(1)
    jan = int(sr * 0.03); hop = int(sr * HOP)
    k = (len(a) - jan) // hop
    idx = np.arange(jan)[None, :] + hop * np.arange(k)[:, None]
    db = 20 * np.log10(np.sqrt((a[idx] ** 2).mean(1)) + 1e-9)
    piso = np.percentile(db, 10)
    return db, max(piso + 18, -55.0)


def voz(db, lim, t):
    i = int(round(t / HOP)); return 0 <= i < len(db) and db[i] > lim


def ajustar_inicio(db, lim, s, folga, maxv=0.35):
    t = s; colado = False
    while t > s - maxv and voz(db, lim, t - HOP): t -= HOP
    if t <= s - maxv + 1e-6 and voz(db, lim, t - HOP): colado = True
    return t - folga, colado


def ajustar_fim(db, lim, e, folga, maxv=0.5):
    t = e; colado = False
    while t < e + maxv and voz(db, lim, t + HOP): t += HOP
    if t >= e + maxv - 1e-6 and voz(db, lim, t + HOP): colado = True
    return t + folga, colado


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("plano"); ap.add_argument("wav")
    ap.add_argument("--rastreio"); ap.add_argument("--folga", type=float, default=0.1)
    ap.add_argument("--fps", default="30"); ap.add_argument("--ext-gesto", type=float, default=1.2)
    ap.add_argument("--saida")
    a = ap.parse_args()

    plano = json.load(open(a.plano, encoding="utf-8"))
    db, lim = energia(a.wav)
    gestos = []
    if a.rastreio:
        gestos = [g for g in json.load(open(a.rastreio, encoding="utf-8"))["gestos"] if g["tipo"] not in GENERICOS]
    segs = plano["segmentos"]; marc = plano.setdefault("marcadores", [])
    auto = [m for m in marc if m.get("auto")]
    for m in auto: marc.remove(m)
    n_auto = 0

    def novo(tipo, s, e, texto):
        nonlocal n_auto; n_auto += 1
        marc.append({"id": f"a{n_auto:02d}", "tipo": tipo, "s": round(s, 3), "e": round(e, 3), "texto": texto, "auto": True})

    for i, sg in enumerate(segs):
        sg["s_plano"], sg["e_plano"] = sg.get("s_plano", sg["s"]), sg.get("e_plano", sg["e"])
        s0, e0 = sg["s_plano"], sg["e_plano"]; aj = []
        if sg.get("fixo_s"): s = s0
        else:
            s, col = ajustar_inicio(db, lim, s0, a.folga)
            if col: novo("alerta", s, s0, "voz colada antes do início: muleta ou palavra mal alinhada?")
            for g in gestos:
                if g["s"] < s < g["e"]:
                    if s - g["s"] <= a.ext_gesto: aj.append(f"início -> {g['tipo']} {tc(g['s'])}"); s = g["s"] - 0.05
                    else: novo("gesto", g["s"], g["e"], f"{g['tipo']} começa antes do corte ({sg['id']})")
        if sg.get("fixo_e"): e = e0
        else:
            e, col = ajustar_fim(db, lim, e0, a.folga)
            if col: novo("alerta", e0, e, "voz colada depois do fim: muleta ou palavra mal alinhada?")
            for g in gestos:
                if g["s"] < e < g["e"]:
                    if g["e"] - e <= a.ext_gesto: aj.append(f"fim -> {g['tipo']} {tc(g['e'])}"); e = g["e"] + 0.05
                    else: novo("gesto", g["s"], g["e"], f"{g['tipo']} continua depois do corte ({sg['id']})")
        # vizinhos
        if i > 0: s = max(s, segs[i - 1]["e"])
        if i + 1 < len(segs): e = min(e, segs[i + 1].get("s_plano", segs[i + 1]["s"]) - 0.02)
        s = max(0.0, s)
        sg["s"] = segundos(quadro(s, a.fps, "baixo"), a.fps)
        sg["e"] = segundos(quadro(e, a.fps, "cima"), a.fps)
        sg["ajustes"] = aj

    plano["bordas"] = {"folga": a.folga, "fps": a.fps, "limiar_db": round(float(lim), 1), "ext_gesto": a.ext_gesto}
    plano["duracao_corte"] = round(sum(x["e"] - x["s"] for x in segs), 3)
    out = a.saida or a.plano
    json.dump(plano, open(out, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    for x in segs:
        print(f"{x['id']}  {tc(x['s'])}–{tc(x['e'])}  ({x['e']-x['s']:.2f}s)  plano {tc(x['s_plano'])}–{tc(x['e_plano'])}  {'; '.join(x['ajustes'])}")
    for m in marc:
        if m.get("auto"): print(f"  {m['id']} {m['tipo']} {tc(m['s'])}: {m['texto']}")
    print(f"corte: {plano['duracao_corte']:.1f}s · limiar {lim:.1f} dB")


if __name__ == "__main__":
    main()
