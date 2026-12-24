#!/usr/bin/env python3
r"""Prepara o material dos críticos (estilo-e-personagem.md §6): quadros, folhas, emendas e blocos de um rascunho.

  python critica_preparar.py <rascunho.mp4> <pasta nova> --plano <plano.json> [--triagem <pasta>\triagem.json] [--momentos 12.1-13.4,5-7]
      vídeo de até 45 s: a equipe olha tudo
      --fortes cn01,cn02,cn09   vídeo longo: a equipe olha estas cenas (até ~90 s somados); o resto vira blocos de até 90 s com um crítico cada
      --so cn04,cn05            2ª rodada: só as cenas corrigidas e as emendas com as vizinhas

Escreve em <pasta>: q\q_%05d.jpg (todos os quadros; 540 px de largura no vertical, 960 no horizontal), geral.jpg (o vídeo todo em até 48 quadros), folhas,
emendas (12 quadros por segundo), momentos (todos os quadros do gesto) e material.json (o "args" do critica_equipe.js, sem a história).
Só FFmpeg e biblioteca padrão. Não sobrescreve pasta com conteúdo.
"""
import argparse, json, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
p = argparse.ArgumentParser(); p.add_argument('video'); p.add_argument('pasta'); p.add_argument('--plano', required=True); p.add_argument('--momentos', default=''); p.add_argument('--triagem'); p.add_argument('--fortes', default=''); p.add_argument('--so', default=''); a = p.parse_args()
sys.stdout.reconfigure(encoding='utf-8'); sys.stderr.reconfigure(encoding='utf-8'); v, out = Path(a.video).resolve(), Path(a.pasta).resolve()
if out.exists() and any(out.iterdir()): sys.exit(f'ERRO: {out} já tem arquivos; use uma pasta nova por rodada')
cenas = json.loads(Path(a.plano).read_text(encoding='utf-8'))['cenas']; ids = [x['id'] for x in cenas]; lista = lambda t: [x for x in t.split(',') if x]; so, fortes = lista(a.so), lista(a.fortes)
if (err := [x for x in so + fortes if x not in ids]): sys.exit(f'ERRO: cena que não existe no plano: {", ".join(err)}')
if so and fortes: sys.exit('ERRO: use --so (2ª rodada) ou --fortes (vídeo longo), não os dois')
r = subprocess.run(['ffprobe', '-v', 'error', '-select_streams', 'v:0', '-show_entries', 'stream=width,height,r_frame_rate:format=duration', '-of', 'json', str(v)], capture_output=True, text=True)
if r.returncode: sys.exit('ERRO: não consegui ler o vídeo: ' + r.stderr[-200:])
i = json.loads(r.stdout); s = i['streams'][0]; b, c = map(int, s['r_frame_rate'].split('/')); fps = b / c; dur = float(i['format']['duration'])
if dur > 45 and not so and not fortes: sys.exit(f'ERRO: vídeo de {dur:.0f} s. Diga as cenas fortes com --fortes (gancho, momentos principais e uma cena de cada cenário), para a equipe não olhar tudo.')
vert = s['height'] > s['width']; W, w, col = (540, 230, 8) if vert else (960, 400, 5); lin = 6 if vert else 9; por = col * lin; tam = lambda L: sum(x['fim'] - x['ini'] for x in L)
def grupos(L):                                                                      # cenas seguidas viram um trecho
    g = []
    for x in L:
        if g and abs(g[-1][1] - x['ini']) < .01: g[-1][1] = x['fim']
        else: g.append([x['ini'], x['fim']])
    return [(t0, min(dur, t1)) for t0, t1 in g]
sel = so or fortes; F = [x for x in cenas if not sel or x['id'] in sel]; blocos = [dict(nome='corrigidas' if so else 'fortes' if fortes else 'tudo', modo='equipe', L=F)]
if fortes:
    if tam(F) > 100: print(f'AVISO: cenas fortes somam {tam(F):.0f} s; o ideal é até 90 s', file=sys.stderr)
    at = []
    for x in [x for x in cenas if x['id'] not in fortes] + [None]:
        if at and (x is None or tam(at) + x['fim'] - x['ini'] > 90): blocos.append(dict(nome=f'bloco{len(blocos)}', modo='um', L=at)); at = []
        if x: at.append(x)
tri = json.loads(Path(a.triagem).read_text(encoding='utf-8')) if a.triagem else None
if tri and tri['video'] != v.name: sys.exit(f"ERRO: a triagem é de {tri['video']}, não de {v.name}")
def ff(*x):
    r = subprocess.run(['ffmpeg', '-v', 'error', '-y', *map(str, x)], capture_output=True, text=True, encoding='utf-8', errors='replace')
    if r.returncode: sys.exit('ERRO no ffmpeg: ' + r.stderr[-300:])
def folha(nome, t0, t1, passo): t0 = max(0, t0); n = max(1, -(-int((t1 - t0) * fps / passo + .999) // col)); ff('-ss', t0, '-t', t1 - t0, '-i', v, '-vf', f"select='not(mod(n,{passo}))',scale={w}:-2,tile={col}x{min(lin, n)}", '-fps_mode', 'vfr', '-frames:v', 1, '-q:v', 3, out / nome)
(out / 'q').mkdir(parents=True); T = [('geral.jpg', 0, dur, max(1, -(-int(dur * fps) // por)))]; pas = lambda x: max(1, round(fps / x))
for B in blocos:
    B['folhas'] = []; ps = pas(4 if B['modo'] == 'equipe' else 2)
    for t0, t1 in grupos(B['L']):
        while t1 - t0 > .05:
            f = min(t1, t0 + por * ps / fps); B['folhas'].append((f"{B['nome']}_{len(B['folhas']) + 1:02d}.jpg", t0, f, ps)); t0 = f
    if B['modo'] == 'equipe':
        k = {x['id'] for x in B['L']}; B['folhas'] += [(f"emenda_{y['id']}.jpg", y['ini'] - .6, min(dur, y['ini'] + .6), pas(12)) for x, y in zip(cenas, cenas[1:]) if x['id'] in k or y['id'] in k]
for k, m in enumerate(lista(a.momentos)):                                           # gesto: todos os quadros, em folhas de até 'por' quadros
    t0, t1 = map(float, m.split('-')); z = 0
    while t1 - t0 > .02: z += 1; f = min(t1, t0 + por / fps); blocos[0]['folhas'].append((f'momento_{k + 1}_{z}.jpg', t0, f, 1)); t0 = f
for B in blocos: T += B['folhas']
with ThreadPoolExecutor(4) as ex: z = ex.submit(ff, '-i', v, '-vf', f'scale={W}:-2', '-q:v', 3, out / 'q' / 'q_%05d.jpg'); list(ex.map(lambda x: folha(*x), T)); z.result()
for B in blocos:
    G = grupos(B['L']); B['segundos'] = round(tam(B['L']), 1); B['cenas'] = [f"{x['id']}: {x['ini']}-{x['fim']} s" for x in B.pop('L')]; q = [(round(t0 * fps) + 1, round(t1 * fps)) for t0, t1 in G]; B['quadros'] = [f'{x}-{y}' for x, y in q]
    B['folhas'] = [f"{x[0]} ({x[1]:.2f}-{x[2]:.2f} s, 1 a cada {x[3]} quadros)" for x in B['folhas']]
    B['suspeitas'] = [f"quadros {e['quadros']} [{e['tipo']}] {e['txt']}" for e in tri['suspeitas'] if any(e['ini'] + 1 <= y + 2 and e['fim'] + 1 >= x - 2 for x, y in q)] if tri else []
m = dict(video=v.as_posix(), pasta=out.as_posix(), fps=round(fps, 3), quadros=len(list((out / 'q').glob('*.jpg'))), duracao=round(dur, 2), triagem=[(Path(a.triagem).resolve().parent / f).as_posix() for f in tri['folhas']] if tri else [], blocos=blocos)
(out / 'material.json').write_text(json.dumps(m, ensure_ascii=False, indent=1), encoding='utf-8'); print(json.dumps(m, ensure_ascii=False)); print('agentes nesta rodada:', sum(4 if B['modo'] == 'equipe' else 1 for B in blocos) + 1)
