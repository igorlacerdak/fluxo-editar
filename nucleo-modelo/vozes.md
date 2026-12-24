# Padrão de vozes (todos os canais)

O jeito de gerar e tratar narração, igual em todos os canais. Lido pela `ed-preparar` (tipos `narrado` e `animado`) e por quem for gerar narração. As partes marcadas **(preencher)** são do usuário: a `ed-iniciar` pergunta na primeira vez e anota aqui.

## Decisão (preencher)
- **Motor padrão:** (ex.: OmniVoice no Voice Studio, com a voz do usuário e referência de emoção). Anote a **licença dos pesos do modelo** e se o uso é comercial; decidida uma vez, as skills não perguntam de novo a cada vídeo.
- **Exceções por canal:** um canal pode usar outro motor (anotado no `canal.md` dele).
- **Segunda opção:** (ex.: um clone no ElevenLabs: nome da voz, id e modelo).
- **Reprovados:** motores testados que não serviram, com a data e o porquê.

## Escolha por vídeo
O usuário escolhe a voz de cada vídeo na `ed-iniciar` (ou na `ed-preparar`), e a escolha fica em `fonte.origem_voz`:
- `omnivoice`: gerada localmente (abaixo). Precisa do Voice Studio aberto e conectado.
- `elevenlabs`: gasta créditos do plano: dizer o número de caracteres antes e esperar o "sim".
- `gravada`: o usuário narra. Sem questão de licença; só limpeza leve se medir ruído.
- `video_pronto`: a voz já está num vídeo montado; a `ed-preparar` separa com Demucs se houver jogo ou música por baixo.
O motor do canal manda quando o `canal.md` restringe (ex.: um canal comercial que exige licença comercial).

## Referências de emoção (originais; nunca mudar) (preencher)
- Pasta: `<ESTUDIO>\_nucleo\vozes\referencias\` com `wav\` e `legendas\` (o texto exato de cada arquivo, em JSON `{"texto": "..."}`).
- Nome dos arquivos: `<prefixo>_<emoção>.wav` e `<prefixo>_<emoção>.json`; o prefixo vai no plano do `voz_gerar.py` (`ref_prefixo`).
- Emoções sugeridas: `serio`, `narrador_neutro`, `animado`, `feliz`, `triste`, `calmo`, `suspense`, `bravo`, `surpreso`, `rindo`. Cada uma com 8–15 s de fala limpa, gravada no mesmo microfone.
- Só use voz de quem autorizou: a própria, ou vozes com licença para isso.

## Como gerar
0. **Antes de gerar:** `nvidia-smi`. Um `transcrever.py` esquecido aberto na GPU deixa a geração dezenas de vezes mais lenta e pode derrubar o Voice Studio por falta de memória.
1. **Plano:** cada trecho do roteiro ganha uma emoção (tabela no estado do vídeo).
2. **Geração:** `ref_audio` = `wav\<prefixo>_<emoção>.wav`, `ref_text` = a legenda dele, **steps 64**. **3 tomadas por trecho (seeds 42, 7, 123)**; trecho com erro ganha até 3 seeds extras.
3. **Conferir com o Whisper:** fica a tomada com menos erros. As escolhidas passam de novo pelo **large-v3** antes de montar: o modelo médio deixa passar palavra errada ou faltando. O Whisper, médio ou grande, pode esconder frase repetida, palavra a mais e sílaba solta no fim. A escolha final é de ouvido (o Claude lista as candidatas; o usuário ouve).
4. **Listas e checklists:** cada item é uma tomada própria (mesma emoção, 5 seeds); nada de `[pause]` automático (deixa ruído); montar com pausa igual de 0,4–0,5 s; conferir a lista montada com o Whisper.
5. **Emendar** frases de tomadas diferentes só no silêncio, com crossfade de 30 ms. Backup da versão anterior.

## Mapa de emoções
- Abrir em **sério** (não em suspense). Suspense só em revelação sombria, pouco, e nunca na frase que explica (essa vai em neutro).
- **Neutro** em: explicação comum, citação, parte triste, mecânica ("se você faz X…"), CTA para vídeo antigo, notícia.
- **Animado** só na virada do gancho. Na revelação do meio e no CTA final, **feliz** costuma ser o meio-termo. Animado em explicação soa "emoção demais".
- Nada de riso em contexto triste. Não pular de emoção dentro do mesmo parágrafo; frase depois de tensão = neutro.
- O que o usuário elogiou não se refaz: refazer só os trechos apontados.

## ElevenLabs (quando o usuário escolher)
- Voz e modelo: os anotados em "Decisão" (confira na hora se há modelo mais novo e pergunte antes de trocar). Gerar pelo conector do ElevenLabs quando estiver conectado; senão, o usuário gera no site com o texto que o Claude preparar.
- **Custo:** antes de gerar, somar os caracteres (tags contam) e dizer ao usuário; só gerar com o "sim".
- Gerar **por bloco do roteiro** (gancho, cada capítulo, fecho), até 5.000 caracteres por chamada, uma chamada por vez. Isso deixa regerar só o pedaço errado.
- **Emoção:** tag em inglês entre colchetes no começo do trecho, seguindo o mapa de emoções. Gancho: `[conversational, confident]` (`[excited]` tende a soar infantil; `[serious]`, triste); alvo ~3,8–4 palavras/s. Se o gancho sair lento: `atempo=1.1` + `acompressor` (threshold −22 dB, ratio 3, makeup 4).
- Conferir com o Whisper e ficar com a tomada que ele transcreve mais limpa; erro → regerar só a frase e emendar no silêncio (crossfade 30 ms). Limpeza igual à da voz local.
- Nunca usar tags do ElevenLabs em outros motores.

## Voz gravada pelo usuário
- WAV de preferência (48 kHz). Medir o ruído de fundo: só denoise leve e de-esser se precisar; respirações ficam.
- Erro de fala ou trecho repetido: listar com tempo; o usuário regrava o pedaço ou escolhe o take. Não trocar por voz gerada sem ele pedir.

## Pronúncia (cresce com os vídeos)
- Siglas e nomes estrangeiros: testar antes do vídeo **dentro de um texto corrido** (a frase solta engana) e anotar aqui a grafia que funcionou em cada motor.
- Número em nome próprio: por extenso ("Parte Dois").
- Palavra que varia de seed para seed: gerar uma boa de referência e escolher as tomadas por MFCC + DTW contra ela (`voz_gerar.py`, `gta_ref` no plano serve para qualquer palavra). Se nem isso separar a boa da ruim, mandar as candidatas lado a lado para o usuário escolher de ouvido.
- Letra solta antes de "é" some: escrever por extenso ("éle", "jota").

## Limpeza (sempre)
Denoise leve (`afftdn nr=10`), de-esser, respirações trocadas por piso de −90 dB com fade de 15 ms, **tudo fora das palavras do WhisperX silenciado** (`voz_limpar.py`, depois da transcrição; protege números e trechos com voz), **0 cortes secos**. Ordem: `voz_gerar` → `voz_montar` → `transcrever` → `voz_realinhar` → `voz_limpar` (a narração final é a saída do último).

**Antes do `voz_limpar`:** trecho com voz e sem palavra na transcrição seria silenciado. O `voz_realinhar.py` acha esses trechos e realinha com o texto do plano. Com trechos vizinhos, ele pode perder a 1ª palavra do seguinte: comparar com o roteiro de novo (`comparar_roteiro.py`).

## Refazer frases depois da animação aprovada
Os tempos não mudam: cada frase nova entra no **início da antiga**; a sobra vira pausa e o aperto fica em até 7%. Cada animação tocada recebe um **mapa de tempo** (pares tempo novo / tempo antigo), e a composição remapeia o tempo para os elementos caírem na fala nova; os eventos de som passam pelo mesmo mapa. Ordem: `voz_encaixar.py` → `transcrever.py` → `mapas_tempo.py` → `voz_limpar.py`.

## Legenda
Grafias que o Whisper erra, com a correção. A lista cresce aqui.
