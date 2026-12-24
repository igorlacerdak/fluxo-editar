---
name: ed-som
description: "Faz o som de um vídeo do usuário em qualquer canal: efeitos em camadas alinhados ao que se vê (de um índice único de todas as bibliotecas), 2 ou 3 opções de trilha com ducking sob a voz, e a mixagem em −14 LUFS. A densidade e o caráter vêm do perfil do canal. Use em /ed-som, após o rascunho da ed-render aprovado."
---

# ed-som

O som entra por último, sobre o visual aprovado. Decide **onde** entra som, **qual** e **como se empilha**, e entrega a mixagem para o render final. Pode ir por trecho.

- **Lê:** `eventos_som.json` (animação e câmera), batidas e silêncios do mapa, a fala com tempo por palavra, `estilo-som.md` do canal, `_nucleo\oficio\etapa-sfx.md`, `_nucleo\sons\indice.json`.
- **Escreve:** `_CLAUDE\som\` (plano, sons usados copiados, `mix_vNN.wav`), blocos `sfx` e `musica`, `fontes.json`.
- **Próximo passo:** `/ed-render` (final)

Se `render_rascunho` não estiver `concluido`, pare e sugira terminá-lo.

## Bibliotecas (só leitura; nunca mudar)
- As bibliotecas do usuário, listadas em `<ESTUDIO>\_nucleo\sons\bibliotecas.json` (pasta, `catalogo.json` opcional, licença, se pede crédito).
- `<ESTUDIO>\_nucleo\sons\` (os novos).
- Sem nenhuma biblioteca: diga isso, ofereça montar uma com Mixkit/Freesound (lista + "sim") e anote no `bibliotecas.json`.
- **Índice único** (`indexar_sons.py`, na primeira vez): lê os `catalogo.json` de cada biblioteca e mede duração útil, **tempo até o pico**, forma, brilho; guarda o caminho de origem e a licença. Nada é copiado para indexar. **Ids estáveis:** o mesmo caminho mantém o id ao reindexar; som novo ganha o próximo número (com `--forcar` os ids recomeçam: evitar com vídeo em andamento). No plano, guardar o `caminho` ao lado do id, para conferir.
- **Faltou som:** Mixkit ou Freesound, licença conferida, **lista + "sim"** antes de baixar; entra em `_nucleo\sons\` e no índice. Download em lote pelo conector do Freesound pode estourar o tempo: no máximo 9 sons curtos por vez. Não forçar um som ruim: deixar sem e anotar em `sons\faltando.md`.

## Ofício (detalhe em `etapa-sfx.md`)
- **O som segue o que se vê.** Jump cut sem mudança de plano e troca simples de foto não têm som.
- **Um protagonista por momento**, no máximo 3 camadas (principal, grave só nos fortes, apoio), cada uma numa faixa de frequência.
- **Sincronia:** impacto no quadro do evento; **pico** do whoosh na chegada; pop, clique, carimbo começam no evento; 1 quadro adiantado se precisar.
- **Material e identidade:** o perfil diz (ex.: canal de tecnologia: clique/bip de interface, digitação, whoosh curto; documentário: papel, caneta, metal, carimbo; animação: denso, cartoon, sem buraco > 6 dB entre falas).
- **Escalada:** o maior impacto no ápice do gancho. **Respiro** de ~0,5 s antes do impacto principal; silêncio antes de revelação.
- Não repetir o mesmo arquivo em ~20 s. Whoosh com passa-baixa para não mascarar a voz.

## Música
- **2 ou 3 trilhas** do índice, com uma linha de por que cada uma serve e trechos de ~20 s sob a voz para o usuário ouvir. Evitar as muito batidas.
- Cortar em fronteira de compasso, com crossfade; terminar com o vídeo; ceder nos silêncios marcados.
- **Ducking** sob a voz (nível do perfil, ~20 dB abaixo da voz durante a fala; estável, LRA baixo), fade no fim. Crédito CC BY em `fontes.json`.

## Mixagem (`mixar.py`)
- Voz como referência. Níveis de partida no perfil (ex.: efeito principal ~10 dB abaixo, apoio ~16 dB).
- Fade de 1 quadro em cada som; nenhum efeito mais alto que a voz, salvo intenção.
- **−14 LUFS integrado, pico ≤ −1 dBTP.**
- O Claude não ouve: medir tudo e **dizer isso**; o ouvido é do usuário.

## Plano e revisão
Plano numerado `sfxNN` (evento, camada, arquivo, alinhamento); avisos antes de mostrar (som não achado, repetido, dois principais colados). Mostrar a lista curta e a escolha de trilha; o usuário ouve no final. Pedidos: "sfx12 mais baixo" (−3 dB), "sfx05 tira", "troca o sfx07", "sfx03 um quadro antes", "música mais baixa". Som elogiado vira favorito no `estilo-som.md` (pelos aprendizados). `concluido`.

## Regras
- Nunca mexer nos originais das bibliotecas: os sons usados são copiados para `_CLAUDE\som\`.
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
