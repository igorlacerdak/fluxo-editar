---
name: ed-render
description: "Monta e confere um vídeo do usuário em qualquer canal: o rascunho visual (sem efeitos nem música, com etiqueta de revisão) depois da ed-camera, ou o final em 1080p com a mixagem, −14 LUFS, checagens, créditos e capítulos depois da ed-som. Também faz o vertical e os Shorts derivados. Use em /ed-render."
---

# ed-render

Roda duas vezes no fluxo:
- **rascunho** (depois da câmera; no `animado`, depois da animação): 960×540 (ou 540×960), 30 fps (ou a taxa do canal), **só a voz**, com etiqueta de revisão no canto (`02:14 · mo04`);
- **final** (depois do som): 1920×1080 (ou 1080×1920), taxa do canal, com a mixagem da `ed-som`.

- **Lê:** estado (mapa, animações, câmera, sfx, música), a voz/narração final, `fontes.json`, `canal.md`.
- **Escreve:** `Renders\<projeto>_rascunho_vNN.mp4` ou `_final_vNN.mp4` (e `_vertical_`), `_CLAUDE\creditos_descricao.txt`, `_CLAUDE\capitulos.txt`, bloco `render`.
- **Próximo passo:** rascunho aprovado → `/ed-som`; final aprovado → fim do vídeo.

Diga numa linha qual modo vai rodar e por quê.

## Passo a passo
1. **Agrupar pedidos:** aplique todos os ajustes pendentes nas etapas donas **antes** de renderizar. Cada render custa minutos.
2. **Montar, pelo motor do canal:**
   - HyperFrames (`rosto`): `check` sem erros, render em segundo plano (referência: 44,6 s em 1080p ≈ 7 min).
   - Remotion (quando o `canal.md` escolhe Remotion): render mudo pelo projeto do canal.
     - **Pouca memória livre (~3 GB)** falha com "No frame found at position": um render por vez, cache de vídeo fixo e no máximo 3 abas.
     - **Longo:** montar a base 1080p no FFmpeg com as peças já renderizadas e deixar no Remotion só legenda, crédito e barra: bem mais rápido, e a base serve para o final e os Shorts.
     - **Legenda:** descer a legenda nas cenas com texto embaixo; número por extenso vira algarismo contando a pontuação ("2021,").
   - C++ (itens com `motor: cpp`): `render_cpp.py rascunho` ou `final` no projeto `_CLAUDE\motion\cpp\`, em segundo plano; ajuste numa cena = `--so <id>`. Vídeo todo em C++ já sai junto; misturado, cada cena entra como clipe do item, ou por cima com `"alfa": true` (referência: ~6 s de render por segundo em 1080×1920, 30 fps, com 16 núcleos).
   - Texto do HyperFrames sobre cenas em C++: MOV com transparência, no tamanho cheio; o mesmo arquivo serve para o rascunho e o final.
   - Montagem por itens (`narrado` montado com FFmpeg): pelo mapa, um item depois do outro, re-encodando (nunca concat sem re-encode), **sem buracos** (item faltando vira cartela "FALTANDO" e aviso), corte seco entre itens.
   - Tempo em quadros inteiros, convertidos num lugar só (`tempo.py`).
3. **Áudio:** rascunho = voz (crossfades de 2 quadros nas junções); respiro com som do jogo (clipe `_som`) entra com esse som (~−20 LUFS): respiro mudo pareceu erro ao usuário. Final = mixagem da `ed-som`, juntada por FFmpeg (`-c:v copy` quando o vídeo já está pronto), AAC 48 kHz 192 kbps.
4. **Final:** H.264 CRF ~18, `yuv420p`; **−14 LUFS integrado, pico ≤ −1 dBTP**; fades de 1 quadro no começo e no fim; marca d'água ou encerramento do canal quando o perfil pede (na primeira vez, mostrar um quadro e confirmar).
5. **Conferir** (`conferir_render.py`): resolução, taxa, quadros = duração × taxa, áudio presente, decodificação completa, `blackdetect`/`freezedetect`, nenhuma cartela "FALTANDO", loudness medido, duração mínima do canal. **Folha** com 1 quadro por segundo: olhar borda do recorte, elementos no lugar, nada cobrindo a boca, legenda legível e dentro da área segura, último quadro.
6. **Vertical e derivados:** `vertical` → mesmo ciclo em 1080×1920; `os_dois` → render separado com a diagramação V do mapa; Shorts derivados de um longo → um projeto por Short a partir dos itens escolhidos. No Short derivado, o áudio do último trecho termina na última palavra e o cartão final entra em silêncio de fala. Base 16:9 no vertical: só k = 0,5625 mostra a largura inteira; acima disso corta as laterais. Conferir prints e HUD em stills antes do rascunho.
7. **Descrição:** `creditos_descricao.txt` (trilhas CC BY, acervos, canal de origem no `corte`, aviso de IA) e `capitulos.txt` (longos; o primeiro em 0:00).

## Resumo e revisão
Caminho, duração, o que mudou desde a versão anterior, o que a checagem achou. Marque `aguardando_aprovacao`. O usuário cita o tempo ou o id; converter tempo → item pelo estado; encaminhar à etapa dona; versão nova (`_v02`), nunca sobrescrever. Anote aprendizados.
- **Rascunho aprovado:** `render_rascunho: concluido`; próximo é `/ed-som`.
- **Final aprovado:** `render_final: concluido`; diga quantos aprendizados ficaram anotados e sugira `/editar aprendizados` antes do próximo vídeo. Lembre de medir a métrica 24–48 h depois de publicar e anotar a lição.

## Regras
- Nunca sobrescrever um render entregue. Nunca mexer nos originais.
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
