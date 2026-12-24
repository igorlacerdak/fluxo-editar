# Camera do tipo narrado (ed-camera): movimento lento sobre clipes de gameplay e fotos, por plano.
# uso: camera_narrado.py <pasta_projeto> <plano.json> [--versao vNN]
#
# Plano (escrito pelo Claude): lista de planos camNN, cada um com clipe (prefixo do arquivo em gameplay\)
#   ou arquivo (caminho de um video fora de gameplay\, ex.: print renderizado com camera propria; relativo ao projeto ou ao _CLAUDE),
# ini (s no arquivo), dur (s na saida), taxa (velocidade do clipe), base e eventos.
#   base zoom : {"tipo":"zoom","de":s0,"ate":s1,"ancora":[x,y]}   ponto da tela que fica parado (linear)
#   base pan_x/pan_y : {"tipo":"pan_x","s":s,"de":k0,"ate":k1}     olhar de -1 (esquerda/cima) a 1 (direita/baixo), em fracao da margem
#   eventos   : punch (t), acelera (t = inicio), chegada_dentro, chegada_fora, assenta (t = 0)
#   congela   : {"em": s, "dur": s}  a montagem congela o clipe ai: a camera para junto e depois retoma de onde parou
# A escala total = escala da base x escala do evento (camadas separadas); a posicao vem da ancora da base.
# Transformacao: CSS translate(tx,ty) scale(s) com origem no centro, sobre o video em "cover" no quadro de saida.
# Saida: _CLAUDE\camera\camera_vNN.json (quadros [s,tx,ty] por plano), eventos_som_vNN.json e avisos.
import json, math, os, subprocess, sys, glob

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
try:
    from tempo import quadro as _quadro  # funcao unica de conversao
    def seg_para_quadro(s, fps):
        return _quadro(s, fps)
except Exception:  # pragma: no cover
    def seg_para_quadro(s, fps):
        return int(round(s * fps))

def expo_out(u): return 1.0 if u >= 1 else 1 - 2 ** (-10 * u)
def power4_in(u): return u ** 4
def power2_out(u): return 1 - (1 - u) ** 2
def power2_inout(u): return 2 * u * u if u < 0.5 else 1 - (-2 * u + 2) ** 2 / 2
def clamp01(u): return max(0.0, min(1.0, u))

def info_clipe(pasta, nome=None, arquivo=None):
    if arquivo:   # video fora de gameplay\ (print renderizado etc.): o caminho fica como o plano escreveu
        arqs = [c for c in (os.path.join(pasta, arquivo), os.path.join(pasta, "_CLAUDE", arquivo)) if os.path.isfile(c)]
    else:
        arqs = glob.glob(os.path.join(pasta, "gameplay", nome + "_*.mp4"))
    if not arqs:
        return None
    a = arqs[0]
    r = subprocess.run(["ffprobe", "-v", "error", "-select_streams", "v:0", "-show_entries", "stream=height:format=duration",
                        "-of", "json", a], capture_output=True, text=True)
    j = json.loads(r.stdout)
    return {"arquivo": arquivo or os.path.relpath(a, pasta).replace("\\", "/"), "altura": j["streams"][0]["height"], "dur": float(j["format"]["duration"])}

def escala_evento(ev, t, perfil, dur):
    tp = ev["tipo"]
    if tp == "punch":
        p = perfil["punch"]; t0 = ev["t"]
        if t < t0: return 1.0
        if t < t0 + p["sobe"]: return 1 + p["pico"] * power2_out((t - t0) / p["sobe"])
        u = clamp01((t - t0 - p["sobe"]) / p["assenta"])
        return 1 + p["pico"] + (p["fica"] - p["pico"]) * power2_inout(u)
    if tp == "acelera":
        p = perfil["acelera"]; t0 = ev["t"]; d = max(1e-3, dur - t0)
        return 1 + p["ganho"] * power4_in(clamp01((t - t0) / d))
    if tp in ("chegada_dentro", "chegada_fora", "assenta"):
        p = perfil[tp]; u = clamp01(t / p["dur"])
        return p["de"] + (1 - p["de"]) * expo_out(u)
    raise ValueError(tp)

def main():
    pasta, plano_arq = sys.argv[1], sys.argv[2]
    versao = sys.argv[sys.argv.index("--versao") + 1] if "--versao" in sys.argv else "v01"
    plano = json.load(open(plano_arq, encoding="utf-8"))
    fps = plano.get("fps", 30); W, H = plano.get("saida", [1920, 1080]); cx, cy = W / 2, H / 2
    perfil = plano["perfil"]; lim = perfil["limite_escala"]
    saida = {"versao": versao, "fps": fps, "saida": [W, H], "transformacao": "translate(tx,ty) scale(s), origem no centro, video em cover", "planos": []}
    eventos, avisos = [], []
    anterior = None; fim_anterior = None
    for p in plano["planos"]:
        cid = p["id"]; dur = p["dur"]; taxa = p.get("taxa", 1.0)
        info = info_clipe(pasta, p.get("clipe"), p.get("arquivo"))
        if info is None:
            avisos.append(f"{cid}: {'arquivo ' + p['arquivo'] if 'arquivo' in p else 'clipe ' + p['clipe']} nao achado"); continue
        fim_arq = p["ini"] + dur * taxa
        if fim_arq > info["dur"] + (0.02 if "arquivo" in p else -0.05):   # o print tem a duracao exata do plano
            avisos.append(f"{cid}: o clipe acaba antes do plano ({fim_arq:.2f} s > {info['dur']:.2f} s): baixar a taxa ou o ini")
        limite = lim["1440p"] if info["altura"] >= 1440 else lim["1080p"]
        n = seg_para_quadro(dur, fps)
        b = p["base"]; quadros = []; s_max = 0; borda = 0
        for f in range(n):
            t = f / fps; u = f / max(1, n - 1)
            se = 1.0
            for ev in p.get("eventos", []):
                se *= escala_evento(ev, t, perfil, dur)
            if b["tipo"] == "zoom":
                sb = b["de"] + (b["ate"] - b["de"]) * u
                s = sb * se; ax, ay = b["ancora"]
                tx, ty = (1 - s) * (ax - cx), (1 - s) * (ay - cy)
            else:
                s = b["s"] * se; k = b["de"] + (b["ate"] - b["de"]) * u
                mx, my = (s - 1) * cx, (s - 1) * cy
                tx, ty = (-k * mx, 0.0) if b["tipo"] == "pan_x" else (0.0, -k * my)
            mx, my = (s - 1) * cx, (s - 1) * cy
            if s < 1 - 1e-6 or abs(tx) > mx + 0.5 or abs(ty) > my + 0.5:
                borda += 1
                s = max(1.0, s); mx, my = (s - 1) * cx, (s - 1) * cy
                tx, ty = max(-mx, min(mx, tx)), max(-my, min(my, ty))
            s_max = max(s_max, s)
            quadros.append([round(s, 5), round(tx, 2), round(ty, 2)])
        c = p.get("congela")
        if c:   # a camera fica parada nos quadros congelados e retoma de onde parou (sem pular); o plano mantem n quadros
            f0 = min(len(quadros) - 1, seg_para_quadro(c["em"], fps)); nc = seg_para_quadro(c["dur"], fps)
            quadros = quadros[:f0] + [quadros[f0]] * nc + quadros[f0:f0 + max(0, len(quadros) - f0 - nc)]
        if borda:
            avisos.append(f"{cid}: {borda} quadros mostrariam a borda (corrigido para o limite)")
        if s_max > limite:
            avisos.append(f"{cid}: escala {s_max:.3f} acima do limite de nitidez ({limite}) para fonte {info['altura']}p")
        # salto de escala entre quadros vizinhos (fora do punch e da aceleracao)
        rapidos = {e["tipo"] for e in p.get("eventos", [])}
        for i in range(1, len(quadros)):
            d = abs(quadros[i][0] - quadros[i - 1][0])
            if d > 0.02 and not rapidos & {"punch", "acelera", "chegada_dentro", "chegada_fora", "assenta"}:
                avisos.append(f"{cid}: salto de escala {d:.3f} no quadro {i}"); break
        # direcao: dois planos seguidos de zoom no mesmo sentido (so aviso; o mapa pode pedir)
        sentido = None
        if b["tipo"] == "zoom":
            sentido = "dentro" if b["ate"] > b["de"] else "fora"
        if fim_anterior is not None and p["t"] > fim_anterior + 0.3:
            anterior = None  # tela cheia no meio: a alternancia recomeca
        if anterior and sentido and anterior == sentido and not p.get("respiro"):
            avisos.append(f"{cid}: mesmo sentido de zoom do plano anterior ({sentido})")
        if not p.get("respiro"):
            anterior = sentido or b["tipo"]
        fim_anterior = p["t"] + dur
        for ev in p.get("eventos", []):
            forca = {"punch": 0.8, "acelera": 0.6, "chegada_dentro": 0.5, "chegada_fora": 0.5, "assenta": 0.4}[ev["tipo"]]
            t_ev = ev["t"] if ev["tipo"] != "acelera" else dur  # o som da aceleracao bate no corte
            eventos.append({"cam": cid, "item": p["item"], "tipo": ev["tipo"], "t_mapa": round(p["t"] + t_ev, 3),
                            "t_no_plano": round(t_ev, 3), "forca": forca, "palavra": ev.get("palavra")})
        saida["planos"].append({"id": cid, "item": p["item"], "t_mapa": p["t"], "dur": dur, "quadros_n": n,
                                "clipe": info["arquivo"], "ini": p["ini"], "taxa": taxa, "respiro": p.get("respiro", False),
                                "base": b, "eventos": p.get("eventos", []), "escala_max": round(s_max, 3), "nota": p.get("nota"),
                                **({"congela": p["congela"]} if p.get("congela") else {}), "quadros": quadros})
    out_dir = os.path.join(pasta, "_CLAUDE", "camera")
    os.makedirs(out_dir, exist_ok=True)
    arq = os.path.join(out_dir, f"camera_{versao}.json")
    if os.path.exists(arq):
        print(f"ja existe: {arq} (use outra --versao)"); sys.exit(1)
    json.dump(saida, open(arq, "w", encoding="utf-8"), ensure_ascii=False)
    json.dump({"versao": versao, "eventos": eventos}, open(os.path.join(out_dir, f"eventos_som_{versao}.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    json.dump(avisos, open(os.path.join(out_dir, f"avisos_{versao}.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print(f"{len(saida['planos'])} planos, {len(eventos)} eventos -> {arq}")
    for a in avisos:
        print("AVISO", a)

main()
