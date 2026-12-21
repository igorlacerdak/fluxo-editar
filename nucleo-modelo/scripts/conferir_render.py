#!/usr/bin/env python3
r"""Confere um render (ed-render §5). Todos os canais. Só FFmpeg/ffprobe e biblioteca padrão.

  python -B conferir_render.py <video.mp4> [--res 960x540] [--fps 30] [--min <s>] [--final] [--folha <saida.jpg>] [--json <saida.json>]

Checa: resolução, taxa, número de quadros = duração × taxa (±1), áudio presente, decodificação completa sem erro,
trechos pretos (blackdetect ≥ 0,5 s), congelados (freezedetect ≥ 1 s; congelamento de propósito aparece também: conferir),
loudness integrado e pico verdadeiro (ebur128). Com --final: exige −14 LUFS (±1) e pico ≤ −1 dBTP.
--folha: 1 quadro por segundo numa grade de 6 colunas com o tempo escrito (várias folhas se passar de 48 quadros).
Sai com código 1 se algo obrigatório falhar.
"""
import sys, json, re, subprocess, pathlib


def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")


def main():
    a = sys.argv[1:]
    if not a: sys.exit(__doc__)
    v = pathlib.Path(a[0])
    opt = lambda k, d=None: a[a.index(k) + 1] if k in a else d
    res, fps, dmin, final = opt("--res"), float(opt("--fps", 30)), float(opt("--min", 0)), "--final" in a
    pr = json.loads(run(["ffprobe", "-v", "error", "-show_streams", "-show_format", "-of", "json", str(v)]).stdout)
    vs = next(s for s in pr["streams"] if s["codec_type"] == "video")
    au = [s for s in pr["streams"] if s["codec_type"] == "audio"]
    dur = float(pr["format"]["duration"])
    n, d = map(int, vs["r_frame_rate"].split("/")); taxa = n / d
    nq = int(run(["ffprobe", "-v", "error", "-count_packets", "-select_streams", "v:0", "-show_entries", "stream=nb_read_packets",
                  "-of", "csv=p=0", str(v)]).stdout.strip())
    R, falhas = {}, []
    R["resolucao"] = f"{vs['width']}x{vs['height']}"
    if res and R["resolucao"] != res: falhas.append(f"resolução {R['resolucao']} (esperado {res})")
    R["fps"] = round(taxa, 3)
    if abs(taxa - fps) > 0.01: falhas.append(f"taxa {taxa:.3f} (esperado {fps})")
    vdur = float(vs.get("duration", dur))
    R["quadros"], R["duracao_s"] = nq, round(vdur, 3)
    if abs(nq - round(vdur * taxa)) > 1: falhas.append(f"{nq} quadros para {vdur:.3f}s")
    R["audio"] = f"{au[0]['codec_name']} {au[0].get('sample_rate')} Hz {au[0].get('channels')} canais" if au else None
    if not au: falhas.append("sem áudio")
    if dur < dmin: falhas.append(f"duração {dur:.1f}s abaixo do mínimo {dmin}s")
    # decodificação completa + preto + congelado + loudness numa passada
    fc = "blackdetect=d=0.5:pix_th=0.10,freezedetect=n=0.003:d=1"
    cmd = ["ffmpeg", "-hide_banner", "-v", "info", "-i", str(v), "-vf", fc]
    if au: cmd += ["-af", "ebur128=peak=true"]
    cmd += ["-f", "null", "-"]
    out = run(cmd).stderr
    erros = [l for l in out.splitlines() if re.search(r"error|corrupt|invalid", l, re.I) and "Parsed_" not in l]
    R["erros_decodificacao"] = erros[:5]
    if erros: falhas.append(f"{len(erros)} erros ao decodificar")
    R["preto"] = [(round(float(x), 2), round(float(y), 2)) for x, y in re.findall(r"black_start:([\d.]+) black_end:([\d.]+)", out)]
    fz_s = [float(x) for x in re.findall(r"freeze_start: ([\d.]+)", out)]
    fz_e = [float(x) for x in re.findall(r"freeze_end: ([\d.]+)", out)]
    R["congelado"] = [(round(x, 2), round(y, 2) if y else None) for x, y in zip(fz_s, fz_e + [None] * (len(fz_s) - len(fz_e)))]
    m = re.findall(r"I:\s+(-?[\d.]+) LUFS", out); p = re.findall(r"Peak:\s+(-?[\d.]+) dBFS", out)
    R["lufs"] = float(m[-1]) if m else None; R["pico_dbtp"] = float(p[-1]) if p else None
    if final:
        if R["lufs"] is None or abs(R["lufs"] + 14) > 1: falhas.append(f"loudness {R['lufs']} LUFS (alvo −14)")
        if R["pico_dbtp"] is None or R["pico_dbtp"] > -1: falhas.append(f"pico {R['pico_dbtp']} dBTP (máx −1)")
    # folha
    folha = opt("--folha")
    if folha:
        fo = pathlib.Path(folha); tw = 320 if vs["width"] >= vs["height"] else 180
        npor = 48; total = int(dur) + 1; R["folhas"] = []
        for k in range(0, total, npor):
            alvo = fo if total <= npor else fo.with_name(f"{fo.stem}_{k // npor + 1}{fo.suffix}")
            linhas = -(-min(npor, total - k) // 6)
            vf = (f"select='isnan(prev_selected_t)+gte(t-prev_selected_t\\,1)',scale={tw}:-2,"
                  f"drawtext=text='%{{pts\\:hms\\:{k}}}':x=w-tw-6:y=h-th-6:fontsize=14:fontcolor=white:box=1:boxcolor=black@0.6,"
                  f"tile=6x{linhas}:padding=4:color=0x111111")
            r = run(["ffmpeg", "-hide_banner", "-v", "error", "-y", "-ss", str(k), "-t", str(npor), "-i", str(v), "-vf", vf,
                     "-frames:v", "1", "-q:v", "3", str(alvo)])
            if r.returncode: falhas.append(f"folha falhou: {r.stderr[:200]}")
            else: R["folhas"].append(str(alvo))
    R["falhas"] = falhas; R["ok"] = not falhas
    if opt("--json"): json.dump(R, open(opt("--json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    for k, x in R.items(): print(f"{k}: {x}")
    sys.exit(0 if R["ok"] else 1)


if __name__ == "__main__":
    main()
