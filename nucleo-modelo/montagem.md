# Montagem do núcleo de edição (todos os canais)

O caderno do estúdio: o que foi instalado, onde, e as decisões tomadas. O Claude anota aqui; o usuário aprova.
**Para editar qualquer vídeo: abrir o Claude Code e digitar `/editar`.**

## A ideia
Um núcleo só (ofício, regras, scripts, ambiente Python, índice de sons) e um perfil por canal (o gosto). Melhorou o ofício? Melhora todos os canais. Canal novo = uma pasta em `canais\` com `canal.md` e `perfil\` (modelo em `canais\_modelo\`).

## Onde fica
- Estúdio: `<ESTUDIO>\` (o caminho está em `~/.claude/fluxo-editar.json`).
- Núcleo: `<ESTUDIO>\_nucleo\` (`regras-comuns.md`, `oficio\`, `scripts\`, `sons\`, `modelos\`, `.venv\` quando criado).
- Canais: `<ESTUDIO>\canais\<canal>\`.
- Skills: o plugin `fluxo-editar` (`/editar` e `ed-*`). Atualizar o plugin não mexe no estúdio.
- Os projetos de cada canal ficam onde o `canal.md` disser.

## Tipos de vídeo
`rosto` (webcam com interações) · `narrado` (só voz, sobre imagens e animações) · `corte` (trechos de vídeo longo de terceiros) · `animado` (personagens em código com elenco de vozes).

## Canais
| Canal | Tipos | Motor | Perfil |
|---|---|---|---|
| (preencher) | | | |

## Decisões
Uma linha por decisão, com a data: motor de voz, motor de animação, método de recorte, ferramenta trocada.

## Ambiente Python
Anotar na primeira `ed-preparar`: versão do Python, PyTorch (com CUDA conferido: `torch.cuda.is_available()`; o pip costuma trazer a versão só de CPU, use o índice `download.pytorch.org/whl/cu12x`), WhisperX, MediaPipe, OpenCV contrib (só o contrib, sem o `opencv-python` junto), pyannote.
Modelos em `_nucleo\modelos\` como arquivos comuns (o Windows sem privilégio de symlink quebra o cache do Hugging Face): `faster-whisper-large-v3`, o wav2vec2 da língua do canal, `hand_landmarker.task`, `face_landmarker.task`; e, quando a etapa pedir, RVM (`modelos\rvm\`, GPL-3.0), SAM 2.1 small (`modelos\sam2\`), Real-ESRGAN.

## Próximo passo
Um vídeo curto pelo `/editar` (sugestão: uma gravação de webcam de 1–3 min, tipo `rosto`, ou uma narração curta). Ele cria o `.venv` e confere os scripts do núcleo.
