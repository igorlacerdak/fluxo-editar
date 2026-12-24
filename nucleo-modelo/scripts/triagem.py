#!/usr/bin/env python3
r"""Triagem de um rascunho animado no próprio computador, sem agente (estilo-e-personagem.md §6).

  .venv\Scripts\python.exe triagem.py <rascunho.mp4> <pasta> [--plano <plano.json>] [--max 40]

Olha todos os quadros e marca suspeitas: imagem congelada, trecho sem assunto, tranco de câmera, salto entre quadros, câmera parada (> 1 s) e clarão.
Escreve <pasta>\triagem.json, triagem.md e triagem_NN.jpg (uma linha por suspeita: 6 quadros, o do meio é o pior).
Suspeita não é defeito: raio, luz que falha e gesto rápido de propósito também aparecem. Não vê anatomia, expressão, corpo cortado nem história, e deixa passar defeito que ocupa pouca tela
(ex.: um cotovelo que inverte de um quadro para o outro): isso é dos críticos, com a folha quadro a quadro dos gestos.
"""
import argparse, json, subprocess, sys
from pathlib import Path
import cv2, numpy as np
p = argparse.ArgumentParser(); p.add_argument('video'); p.add_argument('pasta'); p.add_argument('--plano'); p.add_argument('--max', type=int, default=40); a = p.parse_args()
v, out = Path(a.video), Path(a.pasta); med = out / 'medidas'; med.mkdir(parents=True, exist_ok=True); sys.stdout.reconfigure(encoding='utf-8')
j = med / f'{v.stem}_movimento.json'
if not j.exists() or j.stat().st_mtime < v.stat().st_mtime:
    r = subprocess.run([sys.executable, str(Path(__file__).with_name('medir_movimento.py')), str(v), str(med)], capture_output=True, text=True, encoding='utf-8', errors='replace')
    if r.returncode: sys.exit('ERRO ao medir: ' + r.stderr[-400:])
d = json.loads(j.read_text(encoding='utf-8')); fps, Q = d['resumo']['fps'], d['quadros']; n = len(Q)
c = cv2.VideoCapture(str(v)); mini = []; det = []; dif = np.zeros(n); ant = None
for i in range(n):
    ok, q = c.read()
    if not ok: sys.exit(f'ERRO: li {i} de {n} quadros')
    h, w = q.shape[:2]; m = cv2.resize(q, (180, round(h * 180 / w)) if h > w else (300, round(h * 300 / w)), interpolation=cv2.INTER_AREA); mini.append(m)
    g = cv2.GaussianBlur(cv2.cvtColor(m, cv2.COLOR_BGR2GRAY), (3, 3), 0).astype(np.float32); b = g[:int(len(g) * .72)]     # fora a legenda
    det.append(float((np.hypot(cv2.Sobel(b, 5, 1, 0), cv2.Sobel(b, 5, 0, 1)) > 60).mean() * 100)); dif[i] = 0 if ant is None else float(np.abs(g - ant).mean()); ant = g
det = np.array(det); L = np.array([x['L'] for x in Q]); vel = np.array([abs(x['zoom']) * .5 + x['pan'] if 'zoom' in x else np.nan for x in Q]); ini = {0}
if a.plano: ini |= {round(x['ini'] * fps) for x in json.loads(Path(a.plano).read_text(encoding='utf-8'))['cenas']}
E = []
def ev(tipo, i, f, pior, peso, txt): E.append(dict(tipo=tipo, ini=int(i), fim=int(f), pior=int(pior), peso=round(float(peso), 2), txt=txt))
def trechos(m, minimo):
    i = None
    for k, x in enumerate([*m, False]):
        if x and i is None: i = k
        elif not x and i is not None:
            if k - i >= minimo: yield i, k - 1
            i = None
s = lambda t: max(1, round(t * fps)); perto = lambda i, r=1: any(abs(i - k) <= r for k in ini)
for i, f in trechos(np.r_[False, dif[1:] < .06], 1): ev('congelado', i, f, i, 2 + (f - i) / fps, f'{f - i + 1} quadro(s) iguais ao anterior')
clarao = L > 88
for i, f in trechos(clarao, 1): ev('clarao', i, f, (i + f) // 2, .5 + (f - i) / fps, f'tela quase branca por {f - i + 1} quadro(s)')
vazio = (det < max(.35, .22 * np.median(det))) & ~clarao
for i, f in trechos(vazio, max(2, s(.1))): ev('sem_assunto', i, f, (i + f) // 2, 1 + 4 * (f - i + 1) / fps, f'{f - i + 1} quadros quase sem desenho')
for i, f in trechos(np.nan_to_num(vel, nan=9) < .5, s(1)): ev('camera_parada', i, f, (i + f) // 2, 1 + (f - i) / fps, f'câmera parada {(f - i) / fps:.1f} s')
for i in range(3, n - 3):                                                         # arranque ou freada seca: a velocidade muda de patamar em 1 quadro
    A, B = vel[i - 3:i], vel[i:i + 3]
    if np.isnan(A).any() or np.isnan(B).any() or perto(i, 3): continue
    x, y = sorted((float(A.max()), float(B.min()))) if B.min() > A.max() else sorted((float(B.max()), float(A.min())))
    if (B.min() > A.max() or A.min() > B.max()) and y - x > 22 and y > 3.5 * max(x, 1): ev('tranco', i - 1, i, i, 1 + np.log10(y / max(x, 1)) + (y - x) / 100, f'câmera vai de {A[-1]:.0f}% para {B[0]:.0f}% por segundo em 1 quadro')
for i in range(1, n):                                                              # mudança muito maior que a dos vizinhos
    if perto(i) or clarao[i] or clarao[i - 1]: continue
    viz = np.r_[dif[max(1, i - 7):max(1, i - 1)], dif[i + 2:i + 8]]
    if len(viz) < 4: continue
    b = max(np.median(viz), 1.2); luz = abs(L[i] - L[i - 1])
    if dif[i] > 2.4 * b and dif[i] > 5: ev('luz' if luz > .55 * dif[i] / 2.55 and luz > 4 else 'salto', i - 1, i, i, (.6 if luz > 4 else 1.3) + dif[i] / b / 4, f'imagem muda {dif[i] / b:.1f}× mais que nos quadros vizinhos')
E.sort(key=lambda e: (e['tipo'], e['ini'])); J = []
for e in E:                                                                        # junta vizinhos do mesmo tipo
    if J and J[-1]['tipo'] == e['tipo'] and e['ini'] - J[-1]['fim'] <= 3:
        o = J[-1]; o['fim'] = max(o['fim'], e['fim'])
        if e['peso'] > o['peso']: o.update(pior=e['pior'], peso=e['peso'], txt=e['txt'])
    else: J.append(e)
J.sort(key=lambda e: -e['peso']); fora = len(J) - a.max; J = sorted(J[:a.max], key=lambda e: e['ini'])
for k, e in enumerate(J): e.update(n=k + 1, quadros=f"{e['ini'] + 1}-{e['fim'] + 1}", tempo=f"{e['ini'] / fps:.2f}-{(e['fim'] + 1) / fps:.2f} s")
for velho in out.glob('triagem_*.jpg'): velho.unlink()
F = []
for b in range(0, len(J), 8):
    lin = []
    for e in J[b:b + 8]:
        mn, mx = e['ini'] - 1, e['fim'] + 1; ks = [mn, e['ini'], *np.linspace(e['ini'], e['fim'], 4).round().astype(int)[1:3], e['fim'], mx] if e['fim'] - e['ini'] > 4 else [e['pior'] + x for x in (-3, -2, -1, 0, 1, 2)]
        im = np.hstack([mini[min(max(int(x), 0), n - 1)] for x in ks]); fx = np.zeros((22, im.shape[1], 3), np.uint8); cv2.putText(fx, f"{e['n']}. {e['tipo']}  q {e['quadros']}  {e['tempo']}", (6, 16), 0, .5, (255, 255, 255), 1, cv2.LINE_AA); lin.append(np.vstack([fx, im]))
    f = f'triagem_{len(F) + 1:02d}.jpg'; cv2.imencode('.jpg', np.vstack(lin), [1, 82])[1].tofile(str(out / f)); F.append(f)
T = [f"{e['n']}. **{e['tipo']}** quadros {e['quadros']} ({e['tempo']}): {e['txt']}" for e in J]
(out / 'triagem.json').write_text(json.dumps(dict(video=v.name, fps=fps, suspeitas=J, folhas=F, cortadas=max(0, fora)), ensure_ascii=False, indent=1), encoding='utf-8')
s = f'# Triagem de {v.name}\n' + ('\n'.join(T) or 'Nenhuma suspeita.') + (f'\n\n{fora} suspeitas mais fracas ficaram de fora (--max).' if fora > 0 else ''); (out / 'triagem.md').write_text(s + '\n', encoding='utf-8'); print(s)
