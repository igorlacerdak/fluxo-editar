"""Mede uma referência quadro a quadro: câmera global e cortes.

Uso: python ref_medir.py <video> <saida.csv>
Para cada quadro (comparado ao anterior): escala, giro, deslocamento x/y (transformação afim
parcial estimada por pontos rastreados + RANSAC), fração de pontos que seguiram a câmera e a
diferença média de imagem (pega fades e cortes, que não geram fluxo óptico).
Rodar com o Python que tem OpenCV (o .venv do núcleo).
Armadilha: em quadros escuros ou borrados o rastreio falha (poucos pontos): conf baixa = ignorar.
"""
import csv
import sys

import cv2
import numpy as np


def main(src, out):
    cap = cv2.VideoCapture(src)
    fps = cap.get(cv2.CAP_PROP_FPS) or 30.0
    ok, prev = cap.read()
    if not ok:
        sys.exit("não abriu o vídeo")
    pg = cv2.cvtColor(prev, cv2.COLOR_BGR2GRAY)
    rows = []
    i = 0
    while True:
        ok, frame = cap.read()
        if not ok:
            break
        i += 1
        g = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        diff = float(np.mean(cv2.absdiff(g, pg)))
        s = rot = tx = ty = 0.0
        npts = 0
        conf = 0.0
        p0 = cv2.goodFeaturesToTrack(pg, maxCorners=400, qualityLevel=0.01, minDistance=8)
        if p0 is not None and len(p0) >= 12:
            p1, st, _ = cv2.calcOpticalFlowPyrLK(pg, g, p0, None, winSize=(21, 21), maxLevel=3)
            good0 = p0[st.ravel() == 1]
            good1 = p1[st.ravel() == 1]
            npts = len(good0)
            if npts >= 12:
                M, inl = cv2.estimateAffinePartial2D(good0, good1, method=cv2.RANSAC,
                                                     ransacReprojThreshold=2.0)
                if M is not None:
                    a, b = M[0, 0], M[1, 0]
                    s = float(np.hypot(a, b))
                    rot = float(np.degrees(np.arctan2(b, a)))
                    tx, ty = float(M[0, 2]), float(M[1, 2])
                    conf = float(inl.sum()) / npts
        rows.append([i, round(i / fps, 4), round(s, 5), round(rot, 4), round(tx, 3), round(ty, 3),
                     npts, round(conf, 3), round(diff, 2)])
        pg = g
    with open(out, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["frame", "t", "escala", "giro", "dx", "dy", "pontos", "conf", "dif"])
        w.writerows(rows)
    print(f"{len(rows)} quadros, {fps:.2f} fps -> {out}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
