# Ferramentas do núcleo (todos os canais)

Uma ferramenta por trabalho, a mesma em todos os canais. Trocar uma ferramenta é decisão do usuário, depois de um teste lado a lado; a troca é anotada aqui com a data. Versões e comandos mudam: confira na hora.

## Máquina
Preencha na primeira vez que o `/editar` rodar: sistema · GPU e memória de vídeo · Python 3.12 (caminho completo) · FFmpeg · Node · Git.
Ambiente do fluxo: `<ESTUDIO>\_nucleo\.venv\` (criado na primeira `ed-preparar`, com o "sim").

## Por trabalho
| Trabalho | Ferramenta | Onde / observação | Etapa |
|---|---|---|---|
| Estado do vídeo | `estado.py` | `_nucleo\scripts\` | todas |
| Tempo seg ↔ quadro | `tempo.py` | uma função só | todas |
| Inventário, cortes, mixagem, juntar áudio | **FFmpeg / ffprobe** | `ebur128`, `silencedetect`, `blackdetect`, `freezedetect` | todas |
| Transcrição com tempo por palavra | **WhisperX** (large-v3, float16, batch 4; `int8` se faltar memória) | faster-whisper como reserva | preparar |
| Caçar temas e conferir fatos | busca na web (com data) + `yt-dlp` só metadados (`--flat-playlist -J`) | vidIQ só com orçamento e o "sim" | roteiro |
| Narração | **Voice Studio + OmniVoice** (KT: VoxCPM2); **ElevenLabs** clone "usuário" quando o usuário escolher; ou a voz gravada dele | `vozes.md` ("Escolha por vídeo") | preparar |
| Limpeza de voz | FFmpeg (`afftdn`, de-esser) + `voz_montar.py` + `voz_limpar.py` | `vozes.md` | preparar |
| Separar voz e música | **Demucs** (`htdemucs --two-stems vocals`) | respiros com som do jogo | preparar, som |
| Rosto, mãos, gestos | **MediaPipe** (Tasks: face, hands, pose) + filtro One Euro | modelos em `<ESTUDIO>\_nucleo\modelos\` | preparar, camera |
| Seguir uma pessoa / corrigir máscara | **SAM 2.1 small** | `<ESTUDIO>\_nucleo\modelos\sam2\` | preparar, recorte |
| Recorte de pessoa em vídeo | **RVM** (pessoa) + **SAM 2.1 small** (cadeira), escolhido em 17/12 no 1º vídeo `rosto`; profundidade + placa ficou de reserva | `scripts\recortar_rvm_sam.py`; RVM em `modelos\rvm\` | recorte |
| Recorte de foto / 2.5D | **rembg** (`isnet-general-use`); BEN2 para capas | `recortar.py` do KT | recorte |
| Ampliar imagem | **Real-ESRGAN** | `<ESTUDIO>\_nucleo\modelos\` | midia |
| Medir referências | OpenCV (afim global + LK + RANSAC), PySceneDetect | `scripts\ref_medir.py` | perfil |
| Logos e ícones | **Iconify** (`logos`, `simple-icons`, `devicon`, Lucide, Phosphor, Tabler) | SVG, recolorido no perfil | assets |
| Prints de site | navegador sem interface, 1920×1080 | sem banner de cookies | assets |
| Fotos de arquivo | Library of Congress, Wikimedia Commons, NYPL, NARA, Smithsonian OA | licença item por item | assets |
| Download de vídeo (origem, gameplay, trailer) | **yt-dlp** (`--download-sections`, só os trechos) | onde o `canal.md` permite ("Vídeo de terceiros"), com crédito | iniciar, assets |
| Vídeo de uso livre (B-roll) | Pexels, Pixabay, Wikimedia Commons, Internet Archive, NASA | licença conferida item por item | assets |
| Biblioteca de trechos aprovados | `biblioteca\video\indice.json` | copiar, nunca mover; contar os usos | assets |
| Animação (HTML) | **HyperFrames** (CLI `node <pasta da skill hyperframes>\scripts\plugin-cli.mjs`) | o `canal.md` escolhe | animar, camera, render |
| Animação (React) | **Remotion** (`editor\` do canal) | o `canal.md` escolhe | animar, camera, render |
| Animação desenhada (C++) | **motor C++ do núcleo** (`motor-cpp\motor\`) + g++ (WinLibs) + FFmpeg | `scripts\render_cpp.py`; guia `oficio\motores.md` | animar, render |
| Animação 3D leve (three.js) | skills de estilo (`/roblox`, `/minecraft`, `/low-poly`…) | lista em `oficio\motores.md` §2 | animar |
| Medir um estilo (cores, traço, cortes) | OpenCV | `scripts\estilo_medir.py`; guia `oficio\estilo-e-personagem.md` | perfil, animar |
| Repertório de estilos | `code-animation-prompts` | gramática, nunca as cores | mapa, animar |
| Efeitos e trilhas | índice único `sons\indice.json` sobre as 3 bibliotecas | Mixkit / Freesound para o que faltar, com o "sim" | som |
| Loudness final | FFmpeg `loudnorm` em duas passadas | −14 LUFS, ≤ −1 dBTP | render |
| Folhas de conferência | `folha_contato.py` | 1 quadro por segundo | todas |

## Fora do fluxo
Serviços pagos (geradores de vídeo/imagem, bancos de mídia, vidIQ): só com orçamento e o "sim" do usuário. Ferramentas testadas e reprovadas: anotar aqui, com a data.
