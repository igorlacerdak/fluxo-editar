# fluxo-editar

Um fluxo de edição de vídeo com o Claude Code, em português. Você digita `/editar`, e ele mostra em que etapa o vídeo está e abre a próxima. Cada etapa é uma skill e pede a sua aprovação antes de seguir.

Serve para quatro tipos de vídeo:

| Tipo | O que é |
|---|---|
| `rosto` | você falando para a webcam, com elementos que reagem aos gestos |
| `narrado` | só a voz (gravada ou gerada) sobre imagens, fotos de arquivo e animações |
| `corte` | trechos de um vídeo longo (podcast, live) virando Shorts ou um longo |
| `animado` | personagens e cenários em código, com narrador e elenco de vozes |

Etapas: iniciar → roteiro → preparar → cortes → mapa → assets → recorte → animar → câmera → render (rascunho) → som → render (final) → publicar. Cada tipo usa só as que precisa.

## Instalar (Claude Code)

```
/plugin marketplace add igorlacerdak/fluxo-editar
/plugin install fluxo-editar@fluxo-editar
```

Depois, numa pasta qualquer, digite `/editar`. Na primeira vez ele pergunta onde criar a **pasta do estúdio** (sugestão: `~/Estudio`), copia para lá o núcleo (regras, guias de ofício, scripts) e o modelo de canal, e grava o caminho em `~/.claude/fluxo-editar.json`. Em seguida, `/editar canais` cria o seu primeiro canal numa conversa curta.

Se o nome `/editar` colidir com outra skill, use `/fluxo-editar:editar`.

## Como fica no seu computador

```
<estúdio>/
├── _nucleo/          regras-comuns.md, ferramentas.md, vozes.md, oficio/, scripts/, sons/, modelos/, .venv/
└── canais/
    ├── _modelo/      o modelo de canal
    └── <seu-canal>/  canal.md, perfil/, pautas/
```

O plugin traz só os modelos. Tudo o que é seu (canais, perfis, aprendizados, índice de sons, modelos baixados) fica na pasta do estúdio, e atualizar o plugin não apaga nada disso. Cada vídeo guarda o próprio estado em `_CLAUDE/projeto.json`, dentro da pasta do projeto.

## O que precisa ter

- **Claude Code**.
- **FFmpeg**, **Python 3.12**, **Node 20+** e **Git** no PATH.
- Uma **GPU NVIDIA** ajuda muito: transcrição, rastreio e recorte rodam na CPU, mas bem mais devagar.
- Pacotes Python: a primeira `ed-preparar` propõe criar `_nucleo/.venv` com WhisperX, PyTorch (CUDA), MediaPipe e OpenCV, e só instala com o seu "sim". Os modelos (Whisper, MediaPipe, RVM, SAM 2) também são baixados só quando a etapa precisar.
- **Motor de animação**, um dos dois, escolhido por canal:
  - HyperFrames (a skill `hyperframes` instalada);
  - [Remotion](https://www.remotion.dev/) (as skills `remotion-*` ajudam).
- Opcional, **motor C++** (já vem no plugin, sem dependências): precisa só de um compilador (`g++` ou `clang++`). No Windows: `winget install BrechtSanders.WinLibs.POSIX.UCRT`.
- Opcional: Voice Studio/OmniVoice ou ElevenLabs para voz gerada; Demucs para separar voz e música; `yt-dlp` para trechos de vídeo.

## Motores de animação

HyperFrames ou Remotion é o motor padrão de cada canal. Uma cena pode usar outro quando ele explica melhor:

- **C++ + FFmpeg:** personagem 2D com expressões, pincel e nanquim, partículas, estilos próprios. Biblioteca em `nucleo-modelo/motor-cpp/motor/` e exemplo com três estilos em `motor-cpp/exemplo/`. Testado só no Windows.
- **three.js:** por skills de estilo instaladas à parte.
- **Blender:** opcional, para 3D elaborado.

`/editar motores` recomenda um para a sua cena. `/editar estilo` mede até 3 referências (cores, traço, cortes, movimento), desenha um quadro só até você aprovar e guarda o estilo em `_nucleo/estilos/`, neutro, para usar em qualquer canal. As referências ensinam a gramática; personagem e cenário são sempre originais.

### Estilos prontos

| `tinta-de-madrugada` | `contorno-coral` |
|---|---|
| ![Senhor e peixe na lavanderia, tinta áspera e azul acinzentado](nucleo-modelo/estilos/tinta-de-madrugada/ficha.png) | ![Menina do farol, linha preta firme e pele coral](nucleo-modelo/estilos/contorno-coral/ficha.png) |
| tinta áspera, humor seco, 12 desenhos por segundo | linha preta firme, céu coral, noite azul com luz quente |

Cada um traz os números do estilo, a biblioteca C++ e as cenas de um vídeo de exemplo com som. Peça "faz no estilo contorno-coral". Personagens e histórias são originais; a referência medida está creditada no `estilo.md` de cada um.

**Novo na 1.3.0, no `contorno-coral`:** câmera que voa entre as cenas, menina de corpo inteiro que anda, corre, freia e acena com o mesmo desenho do close, pescador no barco, e cenário 3D em three.js com personagem 2D por cima.

![Menina andando, correndo e com o lampião](nucleo-modelo/estilos/contorno-coral/ficha_corpo2.png)

![Pescador no barco e o encontro com a menina](nucleo-modelo/estilos/contorno-coral/ficha_pescador2.png)

O exemplo com cenário 3D (`exemplo-farol3d/`) precisa também de Chrome, three e playwright (`npm install` na pasta `tres/` dele). Testado só no Windows.

### Revisão da animação (novo na 1.4.0)

Antes de mostrar um rascunho desenhado, o fluxo:

1. **Procura defeitos no computador**, sem gastar tokens: imagem congelada, trecho vazio, tranco de câmera, salto entre quadros (`triagem.py`).
2. **Mede o movimento** e compara com as suas referências num gráfico (`grafico_movimento.py`).
3. **Chama críticos** (`critica_equipe.js`): em vídeo curto, quatro agentes e um conferente que derruba o que não for real; em vídeo longo, a equipe só nas cenas fortes. No máximo duas rodadas. Isso gasta tokens: ele avisa quantos agentes vão rodar, e você pode pedir "sem críticos".

A 1.4.0 também traz conserto de narração (acha fala que a transcrição perdeu, troca uma frase sem mexer nas animações prontas) e transcrição que se ajusta à memória livre da placa.

**Já usa uma versão anterior?** O plugin não troca nada sozinho no seu `_nucleo`. O `/editar` oferece copiar os arquivos novos e mostra a diferença dos que mudaram. O estilo `contorno-coral` mudou na 1.3.0: copie `nucleo-modelo/estilos/contorno-coral/` para `_nucleo/estilos/`. Quem vem da 1.1.0 precisa também de `scripts/render_cpp.py` e `motor-cpp/`: a versão antiga podia fechar sozinha no Windows.

A ideia do motor C++ partiu [deste vídeo do canal LABS](https://www.youtube.com/watch?v=bcSQOIU7Jrk). O código e os guias daqui foram escritos do zero.

## Usar com outra IA

As skills são arquivos `SKILL.md` em Markdown, num formato aberto que outras ferramentas de agente também leem. Copie a pasta `skills/` para onde a ferramenta procura skills e a pasta do estúdio para onde quiser, e crie o `~/.claude/fluxo-editar.json` à mão:

```json
{ "estudio": "C:/Users/voce/Estudio" }
```

Os conectores e skills específicos do Claude Code (HyperFrames, ElevenLabs etc.) podem não existir nessas ferramentas.

## Regras que o fluxo segue

- Nunca move, renomeia ou apaga as suas gravações; o que ele gera fica em `_CLAUDE/` e os renders em `Renders/`, sempre com versão (`_v01`, `_v02`).
- Antes de instalar qualquer coisa, baixar mídia ou gastar créditos, pergunta.
- Toda mídia de terceiros entra em `_CLAUDE/fontes.json` com origem, licença e crédito.
- Durante as revisões, anota o que você pede num caderno de aprendizados; `/editar aprendizados` propõe levar isso para o perfil do canal ou para o núcleo.
