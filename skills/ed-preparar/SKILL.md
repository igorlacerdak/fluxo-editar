---
name: ed-preparar
description: "Prepara a fonte de um vídeo do usuário para edição, em qualquer canal: inventário, transcrição com tempo por palavra (WhisperX), e conforme o tipo: notas faladas e rastreio de rosto e mãos (rosto), a narração do jeito que o usuário escolher (gravada por ele, gerada no OmniVoice ou no ElevenLabs, ou tirada de um vídeo já montado), conferida e com pausas encurtadas (narrado), achar falas e rosto no vídeo longo (corte), vozes do elenco e boca (animado). Use em /ed-preparar, após a ed-iniciar."
---

# ed-preparar

Transforma a fonte em algo que o Claude consegue ler: texto com tempo por palavra, pausas e, conforme o tipo, gestos, notas ou rostos. Não corta nem anima nada.

- **Lê:** `projeto.json` (canal, tipo, fonte, origem da voz, roteiro, lista de termos), `canal.md`, perfil (`estilo-cortes.md` ou `estilo-ritmo.md`), `vozes.md` (voz gerada).
- **Escreve:** `_CLAUDE\prep\` (WAV, `palavras.json`, `frases.txt`, silêncios e, conforme o tipo, `rastreio.json`), blocos `fonte`, `transcricao` e os do tipo.
- **Próximo passo:** `/ed-cortes` (`rosto`, `corte`) ou `/ed-mapa` (`narrado`, `animado`).

Se `iniciar` não estiver `concluido`, pare e sugira terminá-la.

## Primeira vez: ambiente
Se `<ESTUDIO>\_nucleo\.venv` não existir, explique e peça o "sim" para criar um ambiente Python 3.12 com **WhisperX**, **PyTorch com CUDA**, **MediaPipe** e **OpenCV** (pesquise as versões atuais compatíveis). Depois, **confirme que o PyTorch vê a GPU** (`torch.cuda.is_available()`); se cair para CPU sem avisar, fica muito lento. Modelos já baixados que dá para reaproveitar: `<ESTUDIO>\_nucleo\modelos\` (MediaPipe, SAM 2). Anote no `montagem.md` do núcleo.

## Comum a todos os tipos
- **Inventário** (ffprobe): duração, resolução, fps, codec, áudio, loudness. Alerta de **taxa variável (VFR)**: converter uma cópia de trabalho para taxa constante em `_CLAUDE\prep\` e usar ela em tudo.
- **Transcrição:**
  - WAV 16 kHz mono; WhisperX no **idioma do canal**, com alinhamento forçado e VAD. 6 GB de VRAM: `large-v3`, `float16`, batch 4; faltou memória → `int8`;
  - lista de termos (briefing, roteiro) como contexto;
  - **confira o que foi engolido:** trecho com energia e sem palavra é retranscrito **sem** o contexto inicial (o contexto às vezes inventa frases ou pula takes repetidos).
- **Silêncios:** sem fala acima de ~0,3 s. Só mapear.
- **Saída para o Claude ler:** `frases.txt`, uma frase por linha, com tempo, pausas e as marcas do tipo. O arquivo por palavra é só para scripts.

## rosto
- **Notas de edição** ("nota de edição" … "fim da nota"): tolerar variações; anotar início e fim (com as expressões), texto, interpretação e etapa. Sem fechamento: termina na próxima pausa ≥ 1 s, confiança baixa.
- **Rastreio (MediaPipe):** rosto (caixa + olhos, nariz, boca) e mãos (21 pontos, esquerda/direita **do ponto de vista do usuário**), a cada quadro ou a cada 2 interpolando, com confiança. Suavizar (One Euro) sem atrasar o gesto.
- **Gestos:** mão aberta, fechada, apontar, pinça, mãos se afastando/juntando, palma para cima, com início e fim. Marcar em `frases.txt` (`[mãos se abrem 12,4–13,1]`). Conferir quadros com a mão na frente do rosto.
- Improviso, sem roteiro: dúvida de grafia, perguntar.

## narrado
- **De onde vem a voz** (`fonte.origem_voz`; se estiver `a_definir` ou vazio, pergunte numa linha, com o padrão do canal como sugestão):
  | Origem | O que esta etapa faz |
  |---|---|
  | `gravada` (o usuário narrou) | usa o arquivo dele. Limpeza só se medir ruído ou chiado (denoise leve, de-esser), sem trocar respirações. Erro de fala: listar com tempo para ele regravar o pedaço; nunca "consertar" com voz gerada sem ele pedir |
  | `omnivoice` (padrão) | gera a partir do roteiro aprovado, pelo `vozes.md`: emoção por bloco, 3 seeds, Whisper, escolha de ouvido, limpeza, pronúncia |
  | `elevenlabs` | gera pelo `vozes.md`, seção ElevenLabs: antes, diz quantos caracteres vai gastar do plano e espera o "sim" |
  | `video_pronto` (a voz já está num vídeo montado) | extrai o áudio; voz misturada com jogo ou música → separa com Demucs (`vocals` vira a narração; o resto fica em `_CLAUDE\prep\fundo.wav` para a `ed-som`). O vídeo vira a base visual (`fonte.video_base`) e o mapa só acrescenta por cima |
- Sem narração ainda e voz gerada: monta junto com o usuário (plano de emoções → tomadas → conferência → montagem). Sem roteiro aprovado: pare e sugira `/ed-roteiro`. Voz `gravada` sem arquivo: diga o nome esperado em `Narracao\` e marque `aguardando_usuario`.
- Mais de um arquivo: perguntar a ordem.
- **Comparar com o roteiro** (difflib), quando houver: grafia corrigida pelo roteiro mantendo o tempo; **voz que pulou, trocou ou repetiu palavras**: listar com tempo, para regerar (ou regravar) o pedaço. Nunca trocar o que foi falado pelo texto.
- **Limpeza de voz** (sempre na voz gerada; `vozes.md`): denoise, de-esser, respirações, ruído fora das palavras, 0 cortes secos. Ordem: `voz_montar` → `transcrever` → `voz_limpar` (silencia o que fica fora das palavras do WhisperX); a narração final é a saída do `voz_limpar`.
- **Pausas** (perfil): acima de ~0,8 s encurtam para ~0,5 s, exceto as marcadas e a pausa dramática antes de uma revelação; corte no silêncio com crossfade de 2 quadros; áudio novo `_CLAUDE\narracao\narracao_final_v01.wav`, mapa de tempos original → final. **Daqui em diante, todo tempo é o da narração final.** No `video_pronto`, encurtar uma pausa corta o vídeo junto: só com o "sim" do usuário; senão os tempos ficam os do vídeo.
- Alerta de duração mínima do canal (ex.: ≥ 8:00 para vídeo com anúncio no meio).

## corte
- Vídeo longo de terceiros: transcrever inteiro (ou os trechos minerados), com falantes separados quando der.
- **Rosto por quadro** (BlazeFace/Pose) para o reenquadramento vertical; SAM 2 (`<ESTUDIO>\_nucleo\modelos\sam2\`) para seguir uma pessoa quando há várias.
- Medir a sincronia de áudio e vídeo do download.
- Palavrões marcados (o canal bipa).

## animado
- Vozes do elenco (narrador + personagens) pelo `vozes.md`, no motor de `fonte.origem_voz` (OmniVoice padrão; ElevenLabs com o "sim" do gasto; fala gravada pelo usuário entra como está), uma fala por arquivo. Conferir com Whisper; escolher de ouvido entre as seeds (o Claude não ouve: listar as candidatas).
- **Envelope da boca** por personagem (`envelope_voz.py`, escrito no primeiro vídeo `animado`).
- Tempo por palavra de cada fala na linha do tempo do episódio.

## Scripts (no núcleo, `<ESTUDIO>\_nucleo\scripts\`; escrever na primeira vez de cada um, partindo dos antigos dos canais)
| Script | Faz | Armadilhas |
|---|---|---|
| `transcrever.py` | WAV → WhisperX → palavras + frases, retranscrição do engolido | contexto que inventa frase; VRAM; idioma errado |
| `silencios.py` | pausas ≥ 0,3 s | respiração alta conta como fala |
| `notas.py` | notas faladas (rosto) | variações de transcrição |
| `rastrear.py` | MediaPipe rosto + mãos + gestos | espelho; atraso da suavização; quadro sem detecção |
| `comparar_roteiro.py`, `pausas.py` | narrado | "consertar" fala pelo roteiro; cortar fora do silêncio; não recalcular os tempos |

## Resumo e aprovação
Duração, frases, notas, trechos retranscritos, gestos (por tipo), diferenças voz × roteiro, pausas encurtadas, alertas. `rosto`/`corte`/`animado`: marque `concluido` salvo dúvida. `narrado`: `aguardando_aprovacao` e peça ao usuário para ouvir o começo e um trecho do meio. Anote aprendizados.

## Regras
- Nunca mexer no arquivo original de gravação ou narração.
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
