#!/usr/bin/env python3
r"""Gráfico de movimento: velocidade da câmera quadro a quadro, nosso vídeo ao lado das referências (estilo-e-personagem.md §6).

  .venv\Scripts\python.exe grafico_movimento.py <nosso.mp4> --ref <r1.mp4> [<r2.mp4> <r3.mp4>] --saida <pasta> [--seg 22]

Escreve <pasta>\grafico_movimento.png e movimento.md (tabela) e imprime a tabela com os avisos.
Mede cada vídeo com medir_movimento.py (até 3 ao mesmo tempo) e guarda em <pasta>\medidas; vídeo já medido não é medido de novo.
Velocidade = metade do zoom (%/s) + deslocamento (% da largura/s). Em voo = acima de 40%. Tudo é medida, não nota: ritmo do perfil do canal vence a referência.
"""
import argparse, json, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import numpy as np, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt

p = argparse.ArgumentParser(); p.add_argument('nosso'); p.add_argument('--ref', nargs='*', default=[]); p.add_argument('--saida', required=True); p.add_argument('--seg', type=float, default=22); a = p.parse_args()
out = Path(a.saida); med = out / 'medidas'; med.mkdir(parents=True, exist_ok=True); vids = [Path(x) for x in [*a.ref, a.nosso]]
for v in vids:
    if not v.exists(): sys.exit(f'ERRO: não achei {v}')
if len({v.stem for v in vids}) < len(vids): sys.exit('ERRO: dois vídeos com o mesmo nome de arquivo')
def mede(v):
    j = med / f'{v.stem}_movimento.json'
    if not j.exists() or j.stat().st_mtime < v.stat().st_mtime:
        r = subprocess.run([sys.executable, str(Path(__file__).with_name('medir_movimento.py')), str(v), str(med)], capture_output=True, text=True, encoding='utf-8', errors='replace')
        if r.returncode: sys.exit(f'ERRO ao medir {v.name}: {r.stderr[-400:]}')
    return json.loads(j.read_text(encoding='utf-8'))
with ThreadPoolExecutor(3) as ex: D = list(ex.map(mede, vids))
plt.rcParams['font.family'] = ['Segoe UI', 'DejaVu Sans']; n = len(vids); L = []
fig, ax = plt.subplots(n, 1, figsize=(13, 1.5 + 1.95 * n), sharex=True, sharey=True, facecolor='#fcfcfb', squeeze=False)
for i, (v, d) in enumerate(zip(vids, D)):
    fps, q = d['resumo']['fps'], d['quadros']; x = np.array([abs(k['zoom']) * .5 + k['pan'] if 'zoom' in k else np.nan for k in q]); ok = ~np.isnan(x)
    if ok.sum() < 5: sys.exit(f'ERRO: movimento não medido em {v.name}')
    val = x[ok]; so = [k['sobra'] for k in q if 'sobra' in k]; parado = val < .5; r = m = 0
    for b in parado: r = r + 1 if b else 0; m = max(m, r)
    L.append(dict(nome=v.stem, tip=np.median(val), voo=100 * np.mean(val > 40), calmo=np.percentile(val, 10), rapido=np.percentile(val, 90), sobra=np.median(so), parada=m / fps))
    t = np.arange(len(x)) / fps; f = np.interp(t, t[ok], x[ok]); f = np.clip([np.median(f[max(0, j - 1):j + 2]) for j in range(len(f))], .5, 600); k = t <= a.seg; c = ax[i][0]; c.set_facecolor('#fcfcfb')
    c.fill_between(t[k], .5, f[k], color='#2a78d6', alpha=.16, lw=0); c.plot(t[k], f[k], color='#2a78d6', lw=1.8)
    for g in q:
        if g.get('corte') and g['q'] / fps <= a.seg: c.axvline(g['q'] / fps, color='#b9b8b2', lw=1, zorder=0)
    c.axhline(3, color='#898781', lw=1, ls=(0, (4, 3))); c.set_yscale('log'); c.set_ylim(.5, 700); c.set_yticks([1, 10, 100], ['1%', '10%', '100%']); c.minorticks_off(); c.set_xlim(0, a.seg)
    c.set_title(f"{'Nosso' if i == n - 1 else f'Referência {i + 1}'}: {v.stem}   ·   velocidade típica {L[-1]['tip']:.0f}% por segundo, {L[-1]['voo']:.0f}% do tempo em voo", loc='left', fontsize=12, color='#0b0b0b')
    for s in ('top', 'right', 'left'): c.spines[s].set_visible(False)
    c.spines['bottom'].set_color('#c3c2b7'); c.tick_params(colors='#52514e', length=0, labelsize=10); c.grid(axis='y', color='#e1e0d9', lw=.8); c.set_axisbelow(True)
h = fig.get_figheight(); ax[-1][0].set_xlabel(f'segundos do vídeo (primeiros {a.seg:.0f})', color='#52514e', fontsize=11)
fig.suptitle('Gráfico de movimento: velocidade da câmera, quadro a quadro', x=.06, y=1 - .22 / h, ha='left', va='top', fontsize=17, color='#0b0b0b')
fig.text(.06, 1 - .66 / h, 'Quanto a imagem anda por segundo, em % da largura (escala em saltos de 10×). Tracejado = 3%, quase parada. Linha cinza = corte ou clarão.', va='top', fontsize=11, color='#52514e')
fig.subplots_adjust(left=.06, right=.985, top=1 - 1.25 / h, bottom=.6 / h, hspace=.42); fig.savefig(out / 'grafico_movimento.png', dpi=110)
T = ['| Vídeo | Velocidade típica | Momentos calmos | Voos | Tempo em voo | Mexe além da câmera | Maior parada |', '|---|---|---|---|---|---|---|'] + [f"| {'**nosso** ' if i == n - 1 else ''}{x['nome']} | {x['tip']:.0f}% | {x['calmo']:.1f}% | {x['rapido']:.0f}% | {x['voo']:.0f}% | {x['sobra']:.0f}% | {x['parada']:.1f} s |" for i, x in enumerate(L)]
nos, R, av = L[-1], L[:-1], []
if R and nos['tip'] < .6 * min(x['tip'] for x in R): av.append('câmera mais lenta que todas as referências (certo se o perfil do canal pede calma)')
if R and nos['tip'] > 1.6 * max(x['tip'] for x in R): av.append('câmera mais rápida que todas as referências')
if nos['parada'] > 1: av.append(f"câmera parada por {nos['parada']:.1f} s seguidos: só se for de propósito")
if R and nos['sobra'] < .4 * min(x['sobra'] for x in R): av.append('personagem e cenário mexem pouco além da câmera')
s = '\n'.join(T) + '\n\n' + ('\n'.join('AVISO: ' + x for x in av) if av else 'Sem avisos.'); (out / 'movimento.md').write_text(s + '\n', encoding='utf-8'); sys.stdout.reconfigure(encoding='utf-8'); print(s); print(out / 'grafico_movimento.png')
