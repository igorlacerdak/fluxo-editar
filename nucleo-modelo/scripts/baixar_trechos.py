# baixar_trechos.py — baixa só os trechos de vídeo de terceiros (gameplay, trailer, B-roll) listados num JSON,
# grava CREDITOS.txt na pasta de saída e as linhas do _CLAUDE\fontes.json.
#
# uso: python -I baixar_trechos.py <pasta_do_projeto> <lista.json> [--saida gameplay] [--max 1440]
# lista.json: [{"nome":"A1","id":"<youtube id>","ini":20,"fim":30,"audio":false,"desc":"o que mostra","jogo":"GTA 6"}, ...]
#   audio=true só onde o canal.md permite (ex.: respiro com som do jogo); o resto vem sem áudio.
# Nunca sobrescreve: arquivo existente é pulado. Nunca baixa o vídeo inteiro.
# Com áudio: confere a duração do áudio contra a do vídeo; se vier curto (acontece em trailer),
#   baixa o áudio sozinho (-f ba) no mesmo trecho e junta, atrasado pela sobra do quadro-chave. Conferir a sincronia.
# Grava start_time do vídeo (pts do 1º quadro) no fontes.json: com start_time ≠ 0, o ini se conta em pts.
import json, os, subprocess, sys, glob, re, datetime
sys.stdout.reconfigure(encoding="utf-8")

args = sys.argv[1:]
if len(args) < 2: sys.exit(__doc__ if __doc__ else "uso: baixar_trechos.py <projeto> <lista.json> [--saida gameplay] [--max 1440]")
proj, lista = args[0], args[1]
saida = args[args.index("--saida") + 1] if "--saida" in args else "gameplay"
maxh = int(args[args.index("--max") + 1]) if "--max" in args else 1440
G = os.path.join(proj, saida); os.makedirs(G, exist_ok=True)
Y = ["--no-warnings", "--js-runtimes", "node", "--remote-components", "ejs:github"]
SORT = ["-S", f"res:{maxh},fps,vcodec:vp9"]
itens = json.load(open(lista, encoding="utf-8"))

def slug(s): return re.sub(r"[^a-z0-9]+", "-", s.lower()).strip("-")[:24] or "canal"
def mmss(t): return f"{int(t)//60:02d}{int(t)%60:02d}"
def faixas(f):   # duração e start_time de cada faixa
    r = subprocess.run(["ffprobe", "-v", "error", "-show_entries", "stream=codec_type,duration,start_time", "-of", "json", f], capture_output=True, text=True)
    d = {}
    for st in json.loads(r.stdout or "{}").get("streams", []):
        d.setdefault(st.get("codec_type"), {"dur": float(st.get("duration") or 0), "ini": float(st.get("start_time") or 0)})
    return d
def probe(f):
    r = subprocess.run(["ffprobe", "-v", "error", "-show_entries", "format=duration:stream=codec_type,width,height,codec_name,r_frame_rate",
                        "-of", "json", f], capture_output=True, text=True)
    return json.loads(r.stdout or "{}")

meta = {}
for vid in sorted({i["id"] for i in itens}):
    r = subprocess.run(["yt-dlp", *Y, "--skip-download", "--print", "%(channel)s\t%(title)s\t%(age_limit)s\t%(license)s",
                        f"https://www.youtube.com/watch?v={vid}"], capture_output=True, text=True)
    canal, titulo, idade, lic = (r.stdout.strip().split("\t") + ["", "", "", ""])[:4]
    meta[vid] = {"canal": canal, "titulo": titulo, "idade": idade, "licenca": lic}

fontes_p = os.path.join(proj, "_CLAUDE", "fontes.json")
fontes = json.load(open(fontes_p, encoding="utf-8")) if os.path.exists(fontes_p) else []
ja = {f.get("arquivo") for f in fontes}
feitos, falhas = [], []
for it in itens:
    vid, a, b, au = it["id"], it["ini"], it["fim"], bool(it.get("audio"))
    m = meta[vid]
    if m["idade"] not in ("0", "None", "NA", ""):
        falhas.append((it["nome"], f"restrição de idade {m['idade']}: fora")); continue
    nome = f'{it["nome"]}_{slug(m["canal"])}_{vid}_{mmss(a)}-{mmss(b)}{"_som" if au else ""}.mp4'
    out = os.path.join(G, nome)
    if os.path.exists(out):
        print("já existe:", nome)
    else:
        print(f"== {it['nome']} {vid} {a}-{b}{' +som' if au else ''}")
        fmt = "bv*+ba/bv*" if au else "bv*"
        tmp = out[:-4] + ".tmp"
        subprocess.run(["yt-dlp", *Y, "-q", "-f", fmt, *SORT, "--download-sections", f"*{a}-{b}",
                        "--merge-output-format", "mkv", "--no-continue", "-o", tmp + ".%(ext)s", f"https://www.youtube.com/watch?v={vid}"])
        got = [g for g in glob.glob(glob.escape(tmp) + ".*") if not g.endswith((".part", ".ytdl"))]
        if not got: falhas.append((it["nome"], "download falhou")); continue
        src = got[0]
        # sempre passa pelo ffmpeg (o remux direto do yt-dlp às vezes grava mp4 VP9 sem cabeçalho); sem permissão de som, sem áudio
        tem_video = lambda f: any(s.get("codec_type") == "video" and s.get("width") for s in probe(f).get("streams", []))
        cmd = ["ffmpeg", "-v", "error", "-y", "-i", src, "-map", "0:v:0"] + (["-map", "0:a:0?", "-c:a", "aac", "-b:a", "192k"] if au else ["-an"]) + ["-c:v", "copy", "-movflags", "+faststart", out]
        if subprocess.run(cmd).returncode != 0 or not tem_video(out):
            cmd = ["ffmpeg", "-v", "error", "-y", "-i", src, "-map", "0:v:0"] + (["-map", "0:a:0?", "-c:a", "aac", "-b:a", "192k"] if au else ["-an"]) + ["-c:v", "libx264", "-crf", "16", "-preset", "medium", "-pix_fmt", "yuv420p", out]
            subprocess.run(cmd)
        os.remove(src)
        if not tem_video(out): falhas.append((it["nome"], "arquivo sem vídeo válido")); os.remove(out); continue
        for g in glob.glob(glob.escape(tmp) + ".*"): os.remove(g)
        if au:   # áudio curto ou ausente: baixa o áudio sozinho e junta
            fx = faixas(out); V_, A_ = fx.get("video", {}), fx.get("audio", {})
            dv = V_.get("dur", 0)
            # o áudio cobre o vídeo? (começa até 1 s depois e termina até 1 s antes)
            da = max(0.0, min(A_.get("ini", 0) + A_.get("dur", 0), V_.get("ini", 0) + dv) - max(A_.get("ini", 0), V_.get("ini", 0))) if A_ else 0.0
            if da < dv - 1.0:
                print(f"  áudio curto ({da:.1f} s de {dv:.1f} s cobertos): baixando o áudio sozinho")
                ta = out[:-4] + ".aud"
                subprocess.run(["yt-dlp", *Y, "-q", "-f", "ba", "--download-sections", f"*{a}-{b}", "--no-continue",
                                "-o", ta + ".%(ext)s", f"https://www.youtube.com/watch?v={vid}"])
                ga = [g for g in glob.glob(glob.escape(ta) + ".*") if not g.endswith((".part", ".ytdl"))]
                if ga:
                    sobra = max(0.0, dv - (b - a))   # o vídeo começa no quadro-chave antes de a; o áudio, em a
                    fix = out[:-4] + ".fix.mp4"
                    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", out, "-i", ga[0], "-map", "0:v:0", "-map", "1:a:0", "-c:v", "copy",
                                    "-af", f"adelay={int(sobra * 1000)}:all=1", "-c:a", "aac", "-b:a", "192k", "-t", f"{dv:.3f}",
                                    "-movflags", "+faststart", fix])
                    for g in glob.glob(glob.escape(ta) + ".*"): os.remove(g)
                    if os.path.exists(fix) and faixas(fix).get("audio", {}).get("dur", 0) >= dv - 1.0:
                        os.replace(fix, out); print(f"  áudio refeito (atraso {sobra:.2f} s): conferir a sincronia")
                    else:
                        if os.path.exists(fix): os.remove(fix)
                        falhas.append((it["nome"], f"áudio continua curto ({da:.1f} s de {dv:.1f} s)"))
                else: falhas.append((it["nome"], f"áudio curto ({da:.1f} s de {dv:.1f} s) e o -f ba falhou"))
    p = probe(out); v = next((s for s in p.get("streams", []) if s.get("codec_type") == "video"), {})
    dur = float(p.get("format", {}).get("duration", 0) or 0)
    st0 = faixas(out).get("video", {}).get("ini", 0.0)
    info = f'{v.get("width")}x{v.get("height")} {v.get("codec_name")} {dur:.1f}s' + (f" · start_time {st0:.2f} s (ini em pts!)" if st0 > 0.05 else "")
    feitos.append((it["nome"], nome, info)); print("  ok", info)
    rel = os.path.relpath(out, proj).replace("\\", "/")
    if rel not in ja:
        lic = "CC BY (YouTube)" if m["licenca"].lower().startswith("creative") else "licença padrão do YouTube (trecho curto, ilustração, com crédito)"
        fontes.append({"arquivo": rel, "tipo": "video", "o_que_mostra": it.get("desc", ""), "jogo": it.get("jogo", ""),
                       "origem": f"https://www.youtube.com/watch?v={vid}&t={int(a)}s", "titulo": m["titulo"], "canal": m["canal"],
                       "trecho": f"{int(a)//60}:{int(a)%60:02d}-{int(b)//60}:{int(b)%60:02d}", "audio": "som do jogo" if au else "sem áudio",
                       "inicio_no_arquivo_s": round(max(0.0, dur - (b - a)), 2),  # o corte começa no quadro-chave anterior
                       "start_time_s": round(st0, 3),  # pts do 1º quadro: ≠ 0 → o ini se conta em pts, não do 1º quadro
                       "licenca": lic, "credito": f"Gameplay: {m['canal']}", "baixado": datetime.date.today().isoformat()})
        ja.add(rel)
json.dump(fontes, open(fontes_p, "w", encoding="utf-8"), ensure_ascii=False, indent=1)

cred_p = os.path.join(G, "CREDITOS.txt"); k = 2
while os.path.exists(cred_p): cred_p = os.path.join(G, f"CREDITOS_v{k:02d}.txt"); k += 1
linhas = ["CRÉDITOS DE GAMEPLAY", ""]
for vid, m in meta.items():
    linhas.append(f"Gameplay: {m['canal']} — {m['titulo']} — https://www.youtube.com/watch?v={vid}")
open(cred_p, "w", encoding="utf-8").write("\n".join(linhas) + "\n")
print(f"\nFIM: {len(feitos)} trechos, {len(falhas)} falhas; créditos em {os.path.basename(cred_p)}")
for n, e in falhas: print("  FALHA", n, e)
