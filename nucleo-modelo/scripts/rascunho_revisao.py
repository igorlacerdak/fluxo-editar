#!/usr/bin/env python3
r"""Rascunho de revisão (ed-render, modo rascunho). Todos os canais.

  python -B rascunho_revisao.py <pasta_do_video> <entrada.mp4> <saida.mp4> [--vertical] [--sem-etiqueta] [--itens itens.json]

Reduz o vídeo montado para 960×540 (ou 540×960 com --vertical), 30 fps, H.264 CRF 23, AAC 48 kHz 160 kbps (o áudio da
entrada, que no rascunho é só a voz), e desenha no canto a etiqueta de revisão: "mm:ss · s008 · in08 · cam14"
(tempo da sequência, segmento do corte, itens do mapa e movimentos de câmera ativos naquele instante).
Lê: projeto.json (mapa.itens com s/e no tempo da sequência; camera.arquivo), o plano de cortes. Escreve o .ass ao lado da saída.
--itens: JSON {"itens": [{id, s, e}]} no tempo da saída, no lugar do mapa.itens (quando o corte mudou depois do mapa e o
gerador da animação converte os tempos; ex.: motion\itens_saida.json do gerar_hf.py).
Não sobrescreve a saída.
"""
import sys, json, pathlib, subprocess
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from tempo import segundos  # noqa: E402
import camera_base as cb  # noqa: E402


def tc(t): return f"{int(t // 60):02d}:{int(t % 60):02d}"


def ass_t(t):
    cs = int(round(t * 100)); h, cs = divmod(cs, 360000); m, cs = divmod(cs, 6000); s, cs = divmod(cs, 100)
    return f"{h}:{m:02d}:{s:02d}.{cs:02d}"


def main():
    a = sys.argv[1:]
    if len(a) < 3: sys.exit(__doc__)
    pasta, ent, sai = pathlib.Path(a[0]), pathlib.Path(a[1]), pathlib.Path(a[2])
    if sai.exists(): sys.exit(f"já existe: {sai}")
    vert = "--vertical" in a
    W, H = (540, 960) if vert else (960, 540)
    P, C, proj, cortes, ra = cb.carregar(pasta)
    mapa, nseq = cb.mapear(cortes, 30)
    dur = float(subprocess.run(["ffprobe", "-v", "error", "-show_entries", "format=duration", "-of", "csv=p=0", str(ent)],
                               capture_output=True, text=True).stdout.strip())
    faixas = [(segundos(m["q0"], 30), segundos(m["q1"], 30), m["id"]) for m in mapa]
    itens = proj.get("mapa", {}).get("itens", [])
    if "--itens" in a: itens = json.load(open(a[a.index("--itens") + 1], encoding="utf-8"))["itens"]
    faixas += [(i["s"], i["e"], i["id"]) for i in itens if i.get("s") is not None]
    camf = proj.get("camera", {}).get("arquivo")
    if camf and (P / camf).exists():
        for c in json.load(open(P / camf, encoding="utf-8"))["cams"]:
            fim = c.get("ate") or c["t"] + (c.get("dur") or 0.3)
            faixas.append((c["t"], max(fim, c["t"] + 0.4), c["id"].split("_")[0] if c["id"].startswith("cam") else c["id"]))
    marcas = sorted({0.0, dur} | {float(x) for x in range(int(dur) + 1)} | {round(x, 3) for f in faixas for x in f[:2] if 0 <= x <= dur})
    ordem = lambda i: (0 if i.startswith("s") else 1 if i.startswith(("mo", "in")) else 2)
    ev = []
    for x, y in zip(marcas, marcas[1:]):
        if y - x < 0.01: continue
        m = (x + y) / 2
        ids = sorted({f[2] for f in faixas if f[0] <= m < f[1]}, key=lambda i: (ordem(i), i))
        txt = " · ".join([tc(x)] + ids)
        if ev and ev[-1][2] == txt: ev[-1][1] = y
        else: ev.append([x, y, txt])
    fs = 22 if not vert else 20
    ass = ["[Script Info]", "ScriptType: v4.00+", f"PlayResX: {W}", f"PlayResY: {H}", "", "[V4+ Styles]",
           "Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, "
           "ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding",
           f"Style: E,Consolas,{fs},&H00FFFFFF,&H00FFFFFF,&H00000000,&H99000000,1,0,0,0,100,100,0,0,3,4,0,7,10,10,8,1",
           "", "[Events]", "Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text"]
    ass += [f"Dialogue: 0,{ass_t(x)},{ass_t(y)},E,,0,0,0,,{t}" for x, y, t in ev]
    sai.parent.mkdir(parents=True, exist_ok=True)
    fass = sai.with_suffix(".ass")
    fass.write_text("\n".join(ass), encoding="utf-8")
    vf = f"scale={W}:{H}:flags=lanczos,fps=30"
    if "--sem-etiqueta" not in a:
        vf += ",ass=" + fass.name
    cmd = ["ffmpeg", "-hide_banner", "-v", "error", "-i", str(ent.resolve()), "-vf", vf, "-c:v", "libx264", "-crf", "23", "-preset", "medium",
           "-pix_fmt", "yuv420p", "-c:a", "aac", "-ar", "48000", "-b:a", "160k", "-movflags", "+faststart", sai.name]
    r = subprocess.run(cmd, cwd=sai.parent)
    if r.returncode: sys.exit("ffmpeg falhou")
    print(f"{sai.name}: {W}x{H} · {dur:.2f}s · {len(ev)} etiquetas")


if __name__ == "__main__":
    main()
