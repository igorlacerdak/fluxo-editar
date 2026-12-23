#!/usr/bin/env python3
r"""Mede o ESTILO de referências em números (oficio\estilo-e-personagem.md): cores, traço, textura, cortes e movimento.

  estilo_medir.py <video ou imagem> [mais...] --saida <pasta> [--ini 5 --fim 60]     (Python do núcleo: OpenCV)

--ini/--fim (segundos) deixam de fora vinheta e créditos. Tela preta ou vazia não entra na paleta; se o vídeo muda de clima,
cada bloco de cenas ganha a própria paleta.

Escreve estilo_medidas.json, estilo_medidas.md e folha_<n>.png (até 24 quadros de cada vídeo) na pasta.
O que ele NÃO mede, e a IA olha na folha: lado da luz, número de tons da sombra, forma dos olhos, proporção do corpo,
enquadramento. Movimento de câmera em detalhe (escala, giro, tremor) é com o ref_medir.py.
"""
import argparse, json, sys
from pathlib import Path
import cv2
import numpy as np

EXT_IMG = {".png", ".jpg", ".jpeg", ".webp", ".bmp"}


def le_imagem(p): return cv2.imdecode(np.fromfile(str(p), np.uint8), cv2.IMREAD_COLOR)     # aceita acento no caminho


def grava(p, img): cv2.imencode(".png", img)[1].tofile(str(p))


def cores(quadros, n=8):
    px = np.concatenate([cv2.resize(q, (96, max(1, 96 * q.shape[0] // q.shape[1])), interpolation=cv2.INTER_AREA).reshape(-1, 3) for q in quadros])
    lab = cv2.cvtColor(px[None].astype(np.float32) / 255, cv2.COLOR_BGR2Lab)[0]; cv2.setRNGSeed(7)
    _, r, c = cv2.kmeans(lab, min(n, len(lab)), None, (3, 40, .5), 3, cv2.KMEANS_PP_CENTERS); peso = np.bincount(r.ravel(), minlength=len(c)) / len(r)
    rgb = np.clip(cv2.cvtColor(c[None].astype(np.float32), cv2.COLOR_Lab2BGR)[0] * 255 + .5, 0, 255).astype(int)
    return [{"cor": "#%02x%02x%02x" % (int(rgb[i][2]), int(rgb[i][1]), int(rgb[i][0])), "parte": round(float(peso[i]), 3)} for i in np.argsort(-peso)]


def traco(q):
    """Linha escura fina cercada de claro: grossura em px com o quadro em 1080 de largura (ou de altura, se deitado)."""
    k = 1080 / min(q.shape[:2]); g = cv2.cvtColor(cv2.resize(q, None, fx=k, fy=k, interpolation=cv2.INTER_AREA if k < 1 else cv2.INTER_CUBIC), cv2.COLOR_BGR2GRAY)
    linha = ((cv2.morphologyEx(g, cv2.MORPH_CLOSE, cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (41, 41))).astype(int) - g > 45) & (g < 90)).astype(np.uint8)
    d = cv2.distanceTransform(linha, cv2.DIST_L2, 5); eixo = (d >= cv2.dilate(d, np.ones((3, 3)))) & (d > .9)
    return float(linha.mean()), (d[eixo] * 2) if eixo.sum() > 200 else np.array([])


def textura(q):
    g = cv2.cvtColor(q, cv2.COLOR_BGR2GRAY).astype(np.float32); gx, gy = cv2.Sobel(cv2.GaussianBlur(g, (0, 0), 1.2), cv2.CV_32F, 1, 0), cv2.Sobel(cv2.GaussianBlur(g, (0, 0), 1.2), cv2.CV_32F, 0, 1); m = np.hypot(gx, gy)
    liso = m < 12; r = g - cv2.GaussianBlur(g, (0, 0), 1.5); return float((m < 3).mean()), float(r[liso].std()) if liso.any() else 0.


def climas(quadros, tempos):
    """Junta quadros vizinhos de cor parecida: cada clima (loja clara, cozinha azul, incêndio) com a própria paleta."""
    med = [cv2.cvtColor(cv2.resize(q, (4, 4), interpolation=cv2.INTER_AREA).astype(np.float32) / 255, cv2.COLOR_BGR2Lab).reshape(-1, 3).mean(0) for q in quadros]; g = []
    for q, t, m in zip(quadros, tempos, med):
        if g and np.linalg.norm(np.mean(g[-1][2], 0) - m) < 16: g[-1][0].append(q); g[-1][1].append(t); g[-1][2].append(m)
        else: g.append([[q], [t], [m]])
    return [{"de_s": round(b[1][0], 1), "ate_s": round(b[1][-1], 1), "paleta": cores(b[0], 6)} for b in g if len(b[0]) > 1]


def video(p, ini=0, fim=None):
    c = cv2.VideoCapture(str(p)); fps = c.get(cv2.CAP_PROP_FPS) or 30; total = int(c.get(cv2.CAP_PROP_FRAME_COUNT)); passo = max(1, round(fps / 12)); i0 = int(ini * fps); i1 = min(total, int(fim * fps)) if fim else total; amostra = set(np.linspace(i0, max(i0, i1 - 2), 24).astype(int).tolist()); tempos = []; ult = None; novos = []; repete = 0
    ant = histant = None; cortes = [i0 / fps]; mov = []; quadros = []; i = 0
    while i < i1 and c.grab():
        if i < i0: i += 1; continue
        ok, q = c.retrieve()
        if not ok: break
        m = cv2.resize(cv2.cvtColor(q, cv2.COLOR_BGR2GRAY), (480, max(8, 480 * q.shape[0] // q.shape[1])), interpolation=cv2.INTER_AREA).astype(np.int16); repete += 1
        if ult is None or (np.abs(m - ult) > 12).mean() > .0008:
            if ult is not None and repete <= 6: novos.append(repete)
            ult, repete = m, 0
        if i % passo == 0 or i in amostra:
            if i in amostra and q.std() > 12: quadros.append(q); tempos.append(i / fps)
            if i % passo == 0:
                p2 = cv2.resize(q, (160, max(8, 160 * q.shape[0] // q.shape[1])), interpolation=cv2.INTER_AREA); g = cv2.cvtColor(p2, cv2.COLOR_BGR2GRAY)
                h = cv2.normalize(cv2.calcHist([cv2.cvtColor(p2, cv2.COLOR_BGR2HSV)], [0, 1, 2], None, [12, 6, 6], [0, 180, 0, 256, 0, 256]), None, 1, 0, cv2.NORM_L1)
                if ant is not None:
                    troca = cv2.compareHist(h, histant, cv2.HISTCMP_BHATTACHARYYA) > .45 and float(cv2.absdiff(g, ant).mean()) > 14
                    if troca and i / fps - cortes[-1] > .25: cortes.append(i / fps)
                    elif not troca:
                        f = cv2.calcOpticalFlowFarneback(ant, g, None, .5, 2, 13, 2, 5, 1.1, 0); mov.append(float(np.median(np.hypot(f[..., 0], f[..., 1]))) / 160 * 100 * fps / passo)
                ant, histant = g, h
        i += 1
    dur = i / fps; novos = np.array(novos or [1]); planos = np.diff(cortes + [dur]); mov = np.array(mov or [0.])
    return quadros, {"duracao_s": round(dur - i0 / fps, 2), "fps": round(fps, 3), "planos": len(planos), "plano_mediano_s": round(float(np.median(planos)), 2), "plano_menor_s": round(float(planos.min()), 2), "plano_maior_s": round(float(planos.max()), 2),
                     "cortes_s": [round(x, 2) for x in cortes[1:]], "movimento_mediano_pct_largura_s": round(float(np.median(mov)), 1), "desenho_novo_a_cada_quadros": {str(k): round(100 * float((novos == k).mean())) for k in (1, 2, 3, 4)}, "climas": climas(quadros, tempos), "tempo_parado_pct": round(float((mov < .4).mean() * 100))}


def main():
    sys.stdout.reconfigure(encoding="utf-8"); a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); a.add_argument("refs", nargs="+"); a.add_argument("--saida", required=True); a.add_argument("--ini", type=float, default=0); a.add_argument("--fim", type=float); o = a.parse_args()
    out = Path(o.saida); out.mkdir(parents=True, exist_ok=True); res = []
    for n, r in enumerate(map(Path, o.refs), 1):
        if not r.exists(): sys.exit(f"ERRO: não achei {r}")
        quadros, m = ([le_imagem(r)], {}) if r.suffix.lower() in EXT_IMG else video(r, o.ini, o.fim)
        if not quadros or quadros[0] is None: sys.exit(f"ERRO: não consegui abrir {r}")
        hsv = np.concatenate([cv2.cvtColor(q, cv2.COLOR_BGR2HSV).reshape(-1, 3)[::37] for q in quadros]); ts = [traco(q) for q in quadros]; g = np.concatenate([t[1] for t in ts]); tx = [textura(q) for q in quadros]
        res.append({"arquivo": r.name, "tamanho": f"{quadros[0].shape[1]}x{quadros[0].shape[0]}", "paleta": cores(quadros), "saturacao_pct": round(float(hsv[:, 1].mean() / 2.55)), "brilho_pct": round(float(hsv[:, 2].mean() / 2.55)),
                    "traco_escuro": {"area_pct": round(100 * float(np.mean([t[0] for t in ts])), 1), **({"fino_px": round(float(np.percentile(g, 20)), 1), "mediano_px": round(float(np.median(g)), 1), "grosso_px": round(float(np.percentile(g, 85)), 1)} if len(g) else {"obs": "sem contorno escuro claro"})},
                    "area_lisa_pct": round(100 * float(np.mean([t[0] for t in tx]))), "grao": round(float(np.mean([t[1] for t in tx])), 2), **m})
        if len(quadros) > 1:
            h = 480; ims = [cv2.resize(q, (h * q.shape[1] // q.shape[0], h), interpolation=cv2.INTER_AREA) for q in quadros]; col = 6 if quadros[0].shape[0] > quadros[0].shape[1] else 3
            while len(ims) % col: ims.append(np.zeros_like(ims[0]))
            grava(out / f"folha_{n}.png", np.vstack([np.hstack(ims[i:i + col]) for i in range(0, len(ims), col)]))
    (out / "estilo_medidas.json").write_text(json.dumps(res, ensure_ascii=False, indent=1), encoding="utf-8"); L = ["# Medidas do estilo\n"]
    for r in res:
        t = r["traco_escuro"]; L += [f"## {r['arquivo']} ({r['tamanho']})", "- Paleta: " + ", ".join(f"{c['cor']} {c['parte'] * 100:.0f}%" for c in r["paleta"]), f"- Saturação {r['saturacao_pct']}%, brilho {r['brilho_pct']}%",
            "- Traço escuro (px em 1080): " + (f"fino {t['fino_px']}, mediano {t['mediano_px']}, grosso {t['grosso_px']}" if "fino_px" in t else t["obs"]), f"- Área lisa {r['area_lisa_pct']}% (alta = cor chapada), grão {r['grao']}"]
        if "planos" in r: L += [f"- {r['planos']} planos em {r['duracao_s']} s; plano mediano {r['plano_mediano_s']} s ({r['plano_menor_s']} a {r['plano_maior_s']}); cortes em {r['cortes_s']}", f"- Movimento mediano {r['movimento_mediano_pct_largura_s']}% da largura por segundo; fundo parado em {r['tempo_parado_pct']}% do tempo", "- Desenho novo a cada: " + ", ".join(f"{k} quadro(s) {v}%" for k, v in r["desenho_novo_a_cada_quadros"].items() if v) + " (muito '2' = animado em 12 desenhos por segundo num vídeo de 24)"]
        for c in r.get("climas", []): L.append(f"- Clima de {c['de_s']} a {c['ate_s']} s: " + ", ".join(f"{x['cor']} {x['parte'] * 100:.0f}%" for x in c["paleta"]))
        L.append("")
    (out / "estilo_medidas.md").write_text("\n".join(L), encoding="utf-8"); print("\n".join(L)); print(out)


if __name__ == "__main__": main()
