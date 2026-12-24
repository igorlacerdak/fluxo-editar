---
name: ed-mapa
description: "Planeja o vídeo inteiro do usuário, em qualquer canal: o que aparece em cada fala (interação presa aos gestos, animação, foto de arquivo, imagem de IA, tela cheia), com storyboard do gancho, intenção da câmera e lista de mídia; decide se precisa de recorte. Não anima nada. Use em /ed-mapa, após a ed-cortes ou a ed-preparar."
---

# ed-mapa

A etapa que mais decide a qualidade do vídeo. Propõe no chat, ajusta com o usuário e grava o plano. Mudar aqui é barato; depois do render, um conceito fraco custa uma rodada inteira.

- **Lê:** `_nucleo\oficio\oficio-motion.md` e `etapa-motion-mapa.md`; a fala (no tempo da sequência ou da narração final); gestos; briefing; roteiro e linhas "Cena:" (sugestões); o **perfil inteiro do canal** (`identidade.md`, `estilo-motion.md`, `estilo-camera.md`, `estilo-cortes/ritmo.md`, `estilo-som.md`, `catalogo.md`); `canal.md`.
- **Escreve:** bloco `mapa` (itens com ids), `camera.intencoes`, `midia.pedidos`, `precisa_recorte`, `fundo`, e `_CLAUDE\mapa\mapa_v01.md` (legível).
- **Próximo passo:** `/ed-assets` (ou a próxima etapa do tipo, se nada faltar)

## 1. A fala no tempo certo
Um script (`seq_fala.py`) converte transcrição e gestos para o tempo da sequência (`rosto`, `corte`) ou usa a narração final (`narrado`, `animado`): uma frase por linha, com timecode, segmento, gestos e o **tempo exato de cada corte**. Tempo por palavra de um trecho: sob demanda.

## 2. Princípios (todos os canais)
- **A fala decide a imagem.** Para cada ideia, a forma visual que explica melhor *aquela* ideia. Nada de template.
- **O estilo é constante:** o perfil do canal. **O catálogo é repertório, não obrigação**: no gancho, um conceito próprio do assunto vale mais.
- **Uma protagonista por vez.** Densidade e ritmo de troca vêm do perfil.
- **Gancho no quadro 0**, com a frase concreta mais forte.

## 3. Itens
| Id | O que é | Tipos |
|---|---|---|
| `inNN` | interação presa ao corpo do usuário (card na palma, título entre as mãos, órbita atrás/frente) | `rosto` |
| `moNN` | animação: tela cheia, sobreposição ou lateral | todos |
| `imgNNN` | foto ou desenho de arquivo com câmera (pode levar anotação) | `narrado` |
| `iaNN` | imagem de IA, só onde não existe registro real (pedido para o usuário gerar) | `narrado`, `animado` se o canal permite |
| `gpNN` | trecho de gameplay, trailer ou B-roll | onde o `canal.md` permite ("Vídeo de terceiros") |
| `txNN` | texto na tela isolado (raro) | todos |
| `cnNN` | cena de personagens (plano da shot list) | `animado` |
Respiro com fala do jogo em outra língua já entra no mapa com legenda traduzida (o perfil do canal diz o layout).

**Motor por item:** o padrão é o do canal e não precisa ser escrito. Quando outro explica melhor (personagem desenhado, pincel, milhares de partículas → C++; mundo de jogo 3D → skill three.js; câmera que dá a volta ou se afasta muito em torno de personagem 2D → C++ com cenário 3D), anote `motor: cpp`, `motor: cpp+3d` ou `motor: /roblox` no item, com o porquê em meia linha; a tabela está em `_nucleo\oficio\motores.md` §1. O usuário aprova junto com o mapa. Visual novo para o canal: avise que haverá um quadro de prova antes de animar.

## 4. Trechos e storyboard
- Defina o **fim do gancho**, os blocos e o fechamento; confirme numa linha ("Gancho até 0:12. Confere?").
- **Gancho primeiro, quase frase a frase, com storyboard:** fala e gesto (gatilho com tempo) · conceito · camadas (atrás / pessoa / frente, ou fundo / meio / frente) · presa a (rosto, mão, solta) · batidas (viram som) · vida (movimento secundário) · saída (direção).
- Releia antes de mostrar: nasce desta fala? A energia combina? Estou repetindo a mesma fórmula? Cobre boca ou olhos?
- Corpo: uma linha de conceito basta.

## 5. Por tipo
- **Formatos (todos os tipos com pessoa na tela):**
  - **presa ao corpo:** segue o rastreio (card na palma, mira no rosto, título entre as mãos);
  - **atrás da pessoa:** precisa do recorte;
  - **órbita/arco:** passa atrás e na frente; precisa do recorte;
  - **lateral grande:** card de código ou lista; a câmera leva o rosto ao terço oposto;
  - **tela cheia:** respiro com conceito, número, processo, terminal; a fala continua por baixo. Densidade do perfil (ex.: gancho com algo novo a cada ~2 s e ao menos uma tela cheia; corpo a cada ~3–4 s; tela cheia de respiro a cada ~8–10 s);
  - **legenda:** palavra a palavra, pequena; ênfase na cor do perfil (negativa em vermelho).
- **rosto:** a fala do usuário é o roteiro ("vou dar um zoom" → faz isso na palavra). **O gesto é o gatilho**: a interação nasce do gesto. Elemento solto só em tela cheia. Área proibida: boca e olhos. Camada "atrás" ou órbita → `precisa_recorte = sim`. Fundo `quarto` ou `estudio` (estúdio exige recorte + placa do quarto vazio). Legenda contínua ou só ênfase: decidir com o usuário no 1º vídeo e anotar no perfil.
- **narrado:** sem apresentador, **a tela nunca fica vazia nem parada**. Fato antes de imagem: a coisa exata, na época certa. Animação onde explica melhor que uma foto (processo, força, corte interno, comparação, número, mapa, linha do tempo); foto onde o real importa. 2.5D marcado só no gancho e em 3–5 itens. Itens começam e terminam em fronteira de frase ou palavra-chave; animação 2–12 s. **Vídeo já montado** (`fonte.origem_voz = video_pronto`): o vídeo é a base; o mapa só acrescenta por cima (HUD, setas presas ao rastreio, cartelas, telas cheias de respiro) e marca onde a base está fraca (parada, repetida, escura) para trocar por `gp` ou `mo`.
- **corte:** o rosto de terceiros fica no centro do enquadramento; elementos (HUD, setas, círculos, etiquetas) apontam para o que é dito; tela dividida com gameplay quando o assunto é o jogo. Sem imagem de IA sobre gameplay.
- **animado:** a lista de planos (`cnNN`) do roteiro é a base; cada plano com personagens, ação, **expressão de cada um** (neutro, feliz, bravo, assustado, triste, desconfiado) e a palavra em que ela muda, câmera dentro da cena, mudança a cada 1,5–2 s.

## 6. Duração e sincronia
Elemento que representa uma palavra entra **na palavra**; com texto, segura ~1–1,5 s depois. Borda junto com corte usa o **tempo exato do corte**. Interação presa a gesto começa no início do gesto.

## 7. Câmera (intenção em palavras)
Por item: **antes** ("acelera para dentro do rosto até o corte"), **durante** ("rosto no terço direito"), **depois** ("chega de baixo e freia"); batidas fora dos itens ("punch em 'impossível'"). Sob tela cheia, nada. A `ed-camera` decide os números.

## 8. Mídia
Liste a pasta de mídia/assets antes. Para cada item: o que precisa mostrar, tipo (logo, ícone, print, foto de arquivo, gameplay, gravação pessoal, IA) e termos de busca (no idioma da fonte). Para `ia`, o pedido pronto, dentro da identidade. Boneco, forma, diagrama, terminal: a animação desenha.

## 9. Vertical
`vertical`: planejar direto em 1080×1920, com a área segura do `canal.md`. Fonte horizontal (webcam deitada): o vertical é uma faixa de ~608 px; gesto aberto que sai dela → avisar e propor alternativa (o elemento vai ao centro, acima da cabeça). `os_dois`: duas colunas de posição (H e V) por item; o conceito é o mesmo.

## Revisão
Plano numerado, uma linha por item: `in04 · 0:12,4 "várias coisas" + mãos abertas · órbita de 5 ícones atrás→frente · cam: recua 5%`. Gancho com storyboard; aprovar por trecho. O usuário aprova, ajusta ou risca por id. Ao regravar, preserve o status do aprovado (`mapa_v02.md`). Anote aprendizados. **Aprovado:** `concluido`, sugira `/clear` e `/editar`.

## Regras
- Não animar, não buscar e não gerar nada aqui.
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
