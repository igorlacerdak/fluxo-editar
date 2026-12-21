#!/usr/bin/env python3
r"""Rascunho do corte (ed-cortes, todos os canais): junta os segmentos em 960x540 (ou 540x960) 30 fps,
com crossfade de áudio de 2 quadros em cada junção e os marcadores desenhados no canto.

  python rascunho_corte.py <pasta_projeto> <cortes.json> <saida.mp4> [--vertical] [--fps 30]

- Vídeo: trim por segmento no tempo da fonte, fps 30 (pega o quadro certo da fonte de 60), concat.
- Áudio: cada segmento ganha 1 quadro de cada lado e as junções viram acrossfade de 2 quadros:
  a duração total fica igual à do vídeo (sem dessincronizar) e não estala.
- Etiquetas: segmento atual (id + tempo da fonte) no canto de baixo; marcadores no canto de cima
  (id + tipo). Marcador que caiu num trecho cortado aparece 2,5 s no começo do segmento seguinte.
- Nunca sobrescreve: se a saída existir, para.
"""
import sys, os, json, argparse, subprocess, pathlib, tempfile

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from tempo import tc

FONTE = "C\\:/Windows/Fonts/consola.ttf"


def esc(t):
    return t.replace("\\", "\\\\").replace(":", "\\:").replace("'", "’").replace("%", "\\%").replace(",", "\\,")


def mmss(s):
    m, r = divmod(float(s), 60); return f"{int(m)}:{r:04.1f}".replace(".", ",")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pasta"); ap.add_argument("cortes"); ap.add_argument("saida")
    ap.add_argument("--vertical", action="store_true"); ap.add_argument("--fps", default="30")
    a = ap.parse_args()
    if os.path.exists(a.saida): sys.exit(f"já existe: {a.saida} (use a próxima versão)")
    c = json.load(open(a.cortes, encoding="utf-8"))
    src = os.path.join(a.pasta, c["arquivo"])
    W, H = (540, 960) if a.vertical else (960, 540)
    fps = float(eval(str(a.fps))); h = 1 / fps
    segs = c["segmentos"]; n = len(segs)

    # tempo do rascunho de cada segmento
    t = 0.0
    for sg in segs: sg["_t"] = t; t += sg["e"] - sg["s"]
    total = t

    f = []
    for i, sg in enumerate(segs):
        f.append(f"[0:v]trim=start={sg['s']:.4f}:end={sg['e']:.4f},setpts=PTS-STARTPTS,fps={a.fps},"
                 f"scale={W}:{H}:flags=bicubic,setsar=1[v{i}]")
        sa = sg["s"] - (h if i > 0 else 0); ea = sg["e"] + (h if i < n - 1 else 0)
        f.append(f"[0:a]atrim=start={max(0, sa):.4f}:end={ea:.4f},asetpts=PTS-STARTPTS,aresample=48000[a{i}]")
    f.append("".join(f"[v{i}]" for i in range(n)) + f"concat=n={n}:v=1:a=0[vc]")
    prev = "a0"
    for i in range(1, n):
        out = f"x{i}"
        f.append(f"[{prev}][a{i}]acrossfade=d={2*h:.5f}:c1=tri:c2=tri[{out}]"); prev = out

    # etiquetas
    dt = []
    fs = 16 if not a.vertical else 15
    for sg in segs:
        txt = esc(f"{sg['id']}  fonte {mmss(sg['s'])}")
        dt.append(f"drawtext=fontfile='{FONTE}':text='{txt}':x=12:y=h-th-12:fontsize={fs}:fontcolor=white:"
                  f"box=1:boxcolor=black@0.55:boxborderw=5:enable='between(t,{sg['_t']:.3f},{sg['_t']+sg['e']-sg['s']-0.001:.3f})'")
    linhas = {}
    for m in c.get("marcadores", []):
        janelas = []
        for sg in segs:
            s, e = max(m["s"], sg["s"]), min(m["e"], sg["e"])
            if e > s: janelas.append((sg["_t"] + s - sg["s"], sg["_t"] + e - sg["s"]))
        if not janelas:
            prox = next((sg for sg in segs if sg["s"] >= m["e"]), None) or next((sg for sg in segs if sg["e"] > m["s"]), segs[-1])
            janelas.append((prox["_t"], prox["_t"] + 2.5))
        for (s, e) in janelas:
            e = max(e, s + 1.5)
            # empilha marcadores que se sobrepõem
            k = 0
            while any(not (e <= s2 or s >= e2) for (s2, e2) in linhas.get(k, [])): k += 1
            linhas.setdefault(k, []).append((s, e))
            txt = esc(f"{m['id']} · {m['tipo']}")
            dt.append(f"drawtext=fontfile='{FONTE}':text='{txt}':x=w-tw-12:y={12 + k*28}:fontsize={fs}:fontcolor=0xFFE81F:"
                      f"box=1:boxcolor=black@0.65:boxborderw=5:enable='between(t,{s:.3f},{e:.3f})'")
    f.append("[vc]" + ",".join(dt) + "[vo]")

    script = tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False, encoding="utf-8")
    script.write(";\n".join(f)); script.close()
    os.makedirs(os.path.dirname(os.path.abspath(a.saida)), exist_ok=True)
    cmd = ["ffmpeg", "-hide_banner", "-loglevel", "error", "-i", src, "-/filter_complex", script.name,
           "-map", "[vo]", "-map", f"[{prev}]", "-c:v", "libx264", "-preset", "veryfast", "-crf", "23",
           "-pix_fmt", "yuv420p", "-r", str(a.fps), "-c:a", "aac", "-b:a", "160k", "-movflags", "+faststart", a.saida]
    r = subprocess.run(cmd)
    os.unlink(script.name)
    if r.returncode: sys.exit(r.returncode)
    print(f"ok {a.saida} · {n} segmentos · {total:.2f}s ({tc(total)})")


if __name__ == "__main__":
    main()
