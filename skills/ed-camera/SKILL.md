---
name: ed-camera
description: "Dá movimento de câmera a um vídeo do usuário, casado com a fala e com a entrada e a saída das animações: planos alternados, punch, zoom de ênfase e trava no rosto (rosto, corte), zoom e pan lentos e 2.5D sobre fotos (narrado). Os números vêm do perfil do canal. Use em /ed-camera, após a ed-animar."
---

# ed-camera

Desenhada **depois** das animações prontas. As curvas são as mesmas das animações (`_nucleo\oficio\oficio-motion.md` §2–§4 e `etapa-camera.md`). Quanto zoom e quanto movimento são do perfil do canal (`estilo-camera.md`); o `canal.md` pode ter regras por tipo (ex.: `corte` sem zoom rápido).

- **Lê:** corte, `camera.intencoes` do mapa, animações (entradas, saídas, direções), rastreio do rosto, `estilo-camera.md`.
- **Escreve:** bloco `camera` (`camNN`), keyframes no gerador/composição, ou clipes por foto (`narrado`), eventos para o som.
- **Próximo passo:** `/ed-render` (rascunho)

## Limite de nitidez
Saída na mesma resolução da fonte: até ~120% quase não se nota; acima, só curto e quando a fala pede; anotar no resumo. Foto: no máximo ~1,5 px de tela por px da imagem.

## 1. Base automática (script `camera_base.py`)
- **rosto / corte (pessoa):** alternância de planos a cada corte (aberto ↔ fechado, valores do perfil), escolhida pelo lugar onde a câmera de fato terminou; o corte sempre muda de plano (mudança < 5% gera aviso). Plano fechado com os olhos a ~35% da altura. Aproximação lenta só em planos longos, numa camada própria. No vertical do `corte`, o reenquadramento segue o rosto (One Euro), sem tremer.
- **narrado (fotos):** toda foto se move (zoom ou pan lento, 3–6%), direção alternando de uma foto para a outra; o movimento leva o olho ao que é dito.

## 2. Casar com as animações
- Antes de um item que entra num corte: acelera nos últimos 0,2–0,25 s (`power4.in`, +5–8%).
- Depois de um item que sai em movimento: chega andando na mesma direção e freia (`expo.out`, 0,4–0,6 s). Saída para cima → chega de baixo.
- Chegada num corte: entra um pouco acima e assenta em ~0,3 s.
- Lateral grande: rosto ao terço oposto enquanto o elemento está na tela; volta suave.
- Elemento preso ao rosto: a câmera pode travar no rosto.

## 3. Ênfases
Punch na palavra forte; zoom de ênfase quando a fala pede (e continua andando devagar); trava no rosto. Valores do perfil. Variar as formas; não repetir em sequência.

## 4. 2.5D (narrado, só nos itens marcados)
Camadas da `ed-recorte`, movidas com diferenças pequenas para o preenchimento quase não aparecer.

## 5. Cuidados (cada um pareceu bug)
Nada de salto de escala no meio de um plano visível · todo movimento parte de onde a câmera está · não inverter a direção no corte · uma coisa por camada (a aproximação lenta na dela) · **nunca mostrar a borda** (com estúdio, a margem é a do fundo) · legenda e lower third fora do palco · sob tela cheia, nada · zoom com **âncora no alvo** da sobreposição (círculo, rádio, teclado): o ponto fica parado e o círculo não escorrega, sem mostrar borda · conferir os quadros **com a sobreposição por cima** (prévia da composição), não só a folha do clipe: acha quadro preto no início, menu de interação, roda de armas, legenda do jogo.

## Como aplicar
- **rosto (HyperFrames):** o plano `camNN` em JSON vai para o `_nucleo\scripts\camera_base.py`, que calcula escala e posição do `#palco` por quadro; o gerador lê esse arquivo. Punch com **entrada de 2 quadros** (não salta). Zoom de ênfase enquadra os olhos a 35% da altura; a **trava no rosto começa no fim do zoom**.
- HyperFrames: keyframes no contêiner `palco` pelo gerador, ou um projeto por trecho com as fotos como camadas (subpixel suave).
- Remotion: `interpolate` com as curvas do perfil no componente do canal.
- FFmpeg (fotos): `zoompan` treme por arredondar pixels; ampliar ~4× antes ou calcular a transformação por quadro com subpixel.
- Conferir: primeiro, meio e último quadro de cada clipe; nenhuma borda; quadros certos.

## Plano e revisão
Plano numerado `camNN`: o quê, onde, duração, curva, de quanto a quanto. Mostrar só se o usuário quiser; senão aplicar e mostrar no rascunho. Cada movimento visível (chegada rápida, aceleração, punch) vira evento em `eventos_som.json`; aproximação lenta não. Revisão por id ("cam07 mais lento"). Se uma animação mudar, recalcular a câmera em volta. `concluido`.

## Regras
- Nunca mexer nas imagens originais: versões ficam em `_CLAUDE\camera\`.
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
