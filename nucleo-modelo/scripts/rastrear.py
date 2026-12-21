#!/usr/bin/env python3
r"""Rastreio de rosto, mãos e gestos (ed-preparar, tipo rosto). MediaPipe Tasks (FaceLandmarker + HandLandmarker).

  .venv\Scripts\python.exe -B scripts\rastrear.py <video> <saida_pasta> [--passo 2] [--largura 960] [--espelhado]

Grava <saida_pasta>\rastreio.json (tempo da fonte, coordenadas 0–1 do quadro):
  amostras: [{t, q, rosto:{caixa[x0,y0,x1,y1], olhos[[x,y],[x,y]], nariz[x,y], boca[x,y], sorriso, boca_aberta},
              maos:{D|E:{p:[[x,y]x21], c, gesto, dedos, palma, vel}}}]
  gestos:   [{id, mao, tipo, s, e}]   tipos: aberta, fechada, apontar, pinça, palma para cima, conta 1-2-3…,
                                       mãos se afastam, mãos se juntam
  mao_no_rosto: [[s, e]]   sem_pessoa: [[s, e]]   sorrisos: [[s, e]]
Mão D/E = direita/esquerda DA PESSOA NA GRAVAÇÃO. Conferido em 17/12 com folha de quadros: na gravação do OBS (não espelhada)
o rótulo "Right" do MediaPipe 1.4 já é a mão direita dele (aparece à esquerda na imagem). Gravação espelhada:
passe --espelhado. A palma (camera/cima/baixo/costas/lado) também foi conferida na folha.
Suavização One Euro só na saída (o gesto é classificado no ponto cru, para não atrasar).
"""
import sys, json, math, argparse, pathlib
import numpy as np, cv2

RAIZ = pathlib.Path(__file__).resolve().parent.parent
MOD = RAIZ / "modelos"
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from tempo import segundos  # noqa: E402


class OneEuro:
    def __init__(s, fmin=1.5, beta=0.4, dcut=1.0): s.fmin, s.beta, s.dcut, s.x, s.dx = fmin, beta, dcut, None, None
    @staticmethod
    def a(fc, dt): r = 2 * math.pi * fc * dt; return r / (r + 1)
    def __call__(s, x, dt):
        x = np.asarray(x, float)
        if s.x is None: s.x, s.dx = x, np.zeros_like(x); return x
        dx = (x - s.x) / dt; s.dx = s.dx + s.a(s.dcut, dt) * (dx - s.dx)
        fc = s.fmin + s.beta * np.abs(s.dx); al = 2 * math.pi * fc * dt / (2 * math.pi * fc * dt + 1)
        s.x = s.x + al * (x - s.x); return s.x
    def reset(s): s.x = None


DEDOS = [(8, 6, 5), (12, 10, 9), (16, 14, 13), (20, 18, 17)]  # ponta, pip, mcp


def classificar(p, w, geo_dir, asp):
    """p: 21 pontos imagem (0-1); w: 21 pontos mundo (m); geo_dir: parece mão direita na imagem."""
    P = np.array([[x * asp, y] for x, y in p]); d = lambda i, j: float(np.linalg.norm(P[i] - P[j]))
    tam = d(0, 9) + 1e-6
    est = [d(0, t) > d(0, q) * 1.12 for t, q, _ in DEDOS]
    pol = d(4, 17) > d(3, 17) * 1.05 and d(4, 5) > 0.35 * tam
    n = sum(est) + int(pol)
    W = np.array(w); v1, v2 = W[5] - W[0], W[17] - W[0]; nrm = np.cross(v1, v2)
    nrm = (-nrm if geo_dir else nrm); nrm = nrm / (np.linalg.norm(nrm) + 1e-9)
    palma = "camera" if nrm[2] < -0.55 else "cima" if nrm[1] < -0.55 else "baixo" if nrm[1] > 0.55 else "costas" if nrm[2] > 0.55 else "lado"
    ind = d(0, 8) / tam                        # indicador: ~1,0 curvado na palma, >1,3 estendido
    if d(4, 8) < 0.28 * tam and ind > 1.25 and not all(est[1:]): g = "pinça"
    elif est[0] and ind > 1.55 and d(0, 8) > d(0, 6) * 1.25 and not any(est[1:]): g = "apontar"
    elif sum(est) == 4: g = "palma para cima" if palma == "cima" else "aberta"
    elif sum(est) == 0 and not pol: g = "fechada"
    else: g = None
    if g in ("pinça", "apontar") and p[0][1] > 0.9: g = None   # mão apoiada na borda de baixo: não é gesto
    return g, n, palma


def corridas(serie, ts, gap=0.15, minimo=0.25):
    """serie: lista de rótulo|None por amostra -> [(rótulo, s, e)]."""
    out = []; cur = None
    for v, t in zip(serie, ts):
        if cur and v == cur[0] and t - cur[2] <= gap + 1e-6: cur[2] = t
        elif v is None and cur and t - cur[2] <= gap: continue
        else:
            if cur and cur[2] - cur[1] >= minimo: out.append(tuple(cur))
            cur = [v, t, t] if v is not None else None
    if cur and cur[2] - cur[1] >= minimo: out.append(tuple(cur))
    return out


def faixas(flag, ts, gap=0.2, minimo=0.2):
    return [(s, e) for _, s, e in corridas([True if f else None for f in flag], ts, gap, minimo)]


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("video"); ap.add_argument("saida")
    ap.add_argument("--passo", type=int, default=2); ap.add_argument("--largura", type=int, default=960)
    ap.add_argument("--espelhado", action="store_true"); a = ap.parse_args()
    import mediapipe as mp
    from mediapipe.tasks import python as mpt
    from mediapipe.tasks.python import vision
    VM = vision.RunningMode.VIDEO
    face = vision.FaceLandmarker.create_from_options(vision.FaceLandmarkerOptions(
        base_options=mpt.BaseOptions(model_asset_path=str(MOD / "face_landmarker.task")), running_mode=VM,
        num_faces=1, output_face_blendshapes=True, min_face_detection_confidence=0.5))
    hands = vision.HandLandmarker.create_from_options(vision.HandLandmarkerOptions(
        base_options=mpt.BaseOptions(model_asset_path=str(MOD / "hand_landmarker.task")), running_mode=VM,
        num_hands=2, min_hand_detection_confidence=0.5, min_hand_presence_confidence=0.5, min_tracking_confidence=0.5))
    cap = cv2.VideoCapture(a.video); fps_f = cap.get(cv2.CAP_PROP_FPS); n = int(cap.get(cv2.CAP_PROP_FRAME_COUNT))
    W0, H0 = cap.get(cv2.CAP_PROP_FRAME_WIDTH), cap.get(cv2.CAP_PROP_FRAME_HEIGHT); asp = W0 / H0
    taxa = "60/1" if abs(fps_f - 60) < 0.01 else ("30/1" if abs(fps_f - 30) < 0.01 else fps_f)
    alt = int(round(a.largura / asp))
    filtros = {"rosto": OneEuro(1.0, 0.3), "D": OneEuro(), "E": OneEuro()}
    amostras = []; ult = {"rosto": None, "D": None, "E": None}; dt = a.passo / fps_f
    for q in range(n):
        if q % a.passo:
            cap.grab(); continue
        ok, f = cap.read()
        if not ok: break
        t = segundos(q, taxa); ms = int(round(t * 1000))
        img = mp.Image(image_format=mp.ImageFormat.SRGB, data=cv2.cvtColor(cv2.resize(f, (a.largura, alt)), cv2.COLOR_BGR2RGB))
        fr = face.detect_for_video(img, ms); hr = hands.detect_for_video(img, ms)
        am = {"t": round(t, 3), "q": q, "rosto": None, "maos": {}}
        if fr.face_landmarks:
            L = fr.face_landmarks[0]; xs = [p.x for p in L]; ys = [p.y for p in L]
            bs = {c.category_name: c.score for c in fr.face_blendshapes[0]} if fr.face_blendshapes else {}
            cru = [min(xs), min(ys), max(xs), max(ys), L[468].x, L[468].y, L[473].x, L[473].y, L[1].x, L[1].y,
                   (L[13].x + L[14].x) / 2, (L[13].y + L[14].y) / 2]
            if ult["rosto"] is None or t - ult["rosto"] > 0.2: filtros["rosto"].reset()
            v = [round(float(x), 4) for x in filtros["rosto"](cru, dt)]; ult["rosto"] = t
            am["rosto"] = {"caixa": v[0:4], "olhos": [v[4:6], v[6:8]], "nariz": v[8:10], "boca": v[10:12],
                           "sorriso": round((bs.get("mouthSmileLeft", 0) + bs.get("mouthSmileRight", 0)) / 2, 3),
                           "boca_aberta": round(bs.get("jawOpen", 0), 3)}
        for lm, wl, hd in zip(hr.hand_landmarks, hr.hand_world_landmarks, hr.handedness):
            rot = hd[0].category_name; c = hd[0].score
            geo_dir = (rot == "Left")                 # MediaPipe supõe espelhado: "Left" = parece direita na imagem
            # conferido em 17/12 (MediaPipe 1.4, gravação do OBS não espelhada): "Right" = mão direita do usuário
            lado = ("D" if rot == "Right" else "E") if not a.espelhado else ("E" if rot == "Right" else "D")
            if lado in am["maos"]: continue           # duas com o mesmo rótulo: fica a de maior confiança (vem antes)
            p = [(pt.x, pt.y) for pt in lm]; w = [(pt.x, pt.y, pt.z) for pt in wl]
            g, dedos, palma = classificar(p, w, geo_dir, asp)
            if ult[lado] is None or t - ult[lado] > 0.2: filtros[lado].reset()
            ps = filtros[lado](np.array(p).ravel(), dt).reshape(21, 2); ult[lado] = t
            am["maos"][lado] = {"p": [[round(float(x), 4), round(float(y), 4)] for x, y in ps], "c": round(c, 3),
                                "gesto": g, "dedos": dedos, "palma": palma, "cru_pulso": [round(p[0][0], 4), round(p[0][1], 4)]}
        amostras.append(am)
        if len(amostras) % 600 == 0: print(f"{t:.0f}s / {n / fps_f:.0f}s", flush=True)
    cap.release()

    ts = [a_["t"] for a_ in amostras]
    # velocidade das mãos (fração da largura por segundo, pulso + ponta do indicador)
    for lado in "DE":
        ant = None
        for am in amostras:
            m = am["maos"].get(lado)
            if not m: ant = None; continue
            pt = np.array([(m["p"][0][0] + m["p"][8][0]) / 2 * asp, (m["p"][0][1] + m["p"][8][1]) / 2])
            m["vel"] = 0.0 if ant is None or am["t"] - ant[0] > 0.2 else round(float(np.linalg.norm(pt - ant[1]) / (am["t"] - ant[0]) / asp), 3)
            ant = (am["t"], pt)

    gestos = []
    for lado in "DE":
        serie = [(am["maos"].get(lado) or {}).get("gesto") for am in amostras]
        for g, s, e in corridas(serie, ts):
            gestos.append({"mao": lado, "tipo": g, "s": round(s, 2), "e": round(e + dt, 2)})
        # contar nos dedos: corridas de nº de dedos crescendo 1→2→3(→4…) em até 5 s
        dd = corridas([(am["maos"].get(lado) or {}).get("dedos") or None for am in amostras], ts, 0.15, 0.2)
        i = 0
        while i < len(dd):
            j = i
            while j + 1 < len(dd) and dd[j + 1][0] == dd[j][0] + 1 and dd[j + 1][1] - dd[j][2] < 0.8: j += 1
            if j - i >= 2 and dd[j][2] - dd[i][1] < 6:
                gestos.append({"mao": lado, "tipo": "conta " + "-".join(str(dd[k][0]) for k in range(i, j + 1)),
                               "s": round(dd[i][1], 2), "e": round(dd[j][2] + dt, 2)}); i = j + 1
            else: i += 1
    # duas mãos se afastando / juntando
    dist = [abs(am["maos"]["D"]["p"][0][0] - am["maos"]["E"]["p"][0][0]) * asp if "D" in am["maos"] and "E" in am["maos"] else None for am in amostras]
    mov = []
    for i in range(len(dist)):
        j = i - int(0.3 / dt)
        if j < 0 or dist[i] is None or dist[j] is None: mov.append(None); continue
        v = (dist[i] - dist[j]) / (ts[i] - ts[j]) / asp
        mov.append("mãos se afastam" if v > 0.35 else "mãos se juntam" if v < -0.35 else None)
    for g, s, e in corridas(mov, ts, 0.1, 0.2):
        gestos.append({"mao": "DE", "tipo": g, "s": round(s - 0.3, 2), "e": round(e + dt, 2)})
    gestos.sort(key=lambda g: g["s"])
    for k, g in enumerate(gestos, 1): g["id"] = f"g{k:03d}"

    def sobre_rosto(am):
        r = am["rosto"]
        if not r: return False
        x0, y0, x1, y1 = r["caixa"]; area = (x1 - x0) * (y1 - y0)
        for m in am["maos"].values():
            xs = [p[0] for p in m["p"]]; ys = [p[1] for p in m["p"]]
            ix = max(0, min(x1, max(xs)) - max(x0, min(xs))); iy = max(0, min(y1, max(ys)) - max(y0, min(ys)))
            if ix * iy > 0.15 * area: return True
        return False

    R = {"video": a.video, "fps_fonte": fps_f, "passo": a.passo, "espelhado": a.espelhado, "largura_analise": a.largura,
         "amostras": amostras, "gestos": gestos,
         "mao_no_rosto": [[round(s, 2), round(e, 2)] for s, e in faixas([sobre_rosto(x) for x in amostras], ts)],
         "sem_pessoa": [[round(s, 2), round(e + dt, 2)] for s, e in faixas([x["rosto"] is None for x in amostras], ts, 0.1, 0.3)],
         "sorrisos": [[round(s, 2), round(e, 2)] for s, e in faixas([bool(x["rosto"]) and x["rosto"]["sorriso"] > 0.55 for x in amostras], ts, 0.2, 0.4)]}
    out = pathlib.Path(a.saida); out.mkdir(parents=True, exist_ok=True)
    (out / "rastreio.json").write_text(json.dumps(R, ensure_ascii=False, separators=(",", ":")), encoding="utf-8")
    cr = sum(1 for x in amostras if x["rosto"]); cm = sum(1 for x in amostras if x["maos"])
    print(f"ok: {len(amostras)} amostras, rosto em {cr}, mão em {cm}, {len(gestos)} gestos, "
          f"{len(R['mao_no_rosto'])} mão no rosto, sem pessoa {R['sem_pessoa'][:3]}")


if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"): sys.stdout.reconfigure(encoding="utf-8")
    main()
