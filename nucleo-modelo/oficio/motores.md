# Escolha do motor de animação e uso do motor C++

O motor do canal (`canal.md`) continua sendo o padrão. Este guia serve para decidir quando **um item do mapa** ganha com outro motor, e como usar o de C++. Outro motor num item só entra com o "sim" do usuário no mapa; trocar o motor do **canal** exige testar o mesmo trecho nos dois.

## 1. Qual motor para cada cena
| A cena pede | Motor | Por quê |
|---|---|---|
| Texto, cards, interface, logo, código, gráfico, legenda | **HyperFrames** ou **Remotion** (o do canal) | layout, fonte e SVG prontos; mudar um texto é imediato |
| Elemento preso ao gesto ou ao rosto | o do canal (`rosto`: HyperFrames) | já lê o rastreio |
| Personagem 2D desenhado, com expressão e atuação | **C++** | contorno, luz e rosto sob controle total |
| Traço de pincel, nanquim, aquarela, giz, gravura, papel | **C++** | a textura nasce no pixel |
| Milhares de partículas, fumaça, fogo, água, túnel, campo de força | **C++** | cada pixel é calculado; no navegador engasga |
| Estilo próprio copiado da gramática de uma referência | **C++** | não fica com "cara de template" |
| 3D de blocos, bonecos simples, mapa 3D, objeto explodido | **three.js** pelas skills prontas (§2) | luz, sombra e câmera 3D de graça |
| Personagem 2D desenhado num lugar em que a câmera dá a volta, sobe ou se afasta muito | **C++ + cenário three.js** (estilo `contorno-coral`, `exemplo-farol3d\`) | a câmera ganha volume e o personagem continua desenho; mais lento e ~10 GB temporários a cada 21 s |
| Cenário 3D elaborado, material realista, simulação | **Blender** (opcional) | só com o "sim" e quando o vídeo pedir: é um programa à parte, mais lento |
| Foto de arquivo com câmera, corte, junção | **FFmpeg** | não precisa de motor |

Na dúvida entre dois: um **quadro de prova** do mesmo momento em cada um, lado a lado, e o usuário escolhe.
Não usar C++ para o que é só texto e card: dá mais trabalho e não fica melhor.

## 2. Estilos prontos (skills opcionais)
Não vêm neste plugin. As de estilo em three.js são do repositório `artemnovitckii/claude-animation-skills`; conferir a licença e pedir o "sim" antes de instalar.

| Skill | Visual |
|---|---|
| `/roblox`, `/minecraft`, `/low-poly`, `/ps2`, `/sims` | mundos de jogo em 3D |
| `/zach-d-films`, `/zach-3d-films` | "e se…" em 3D cartoon |
| `/kurzgesagt`, `/vox`, `/stick-figure` | explicação: vetor espacial, colagem de papel, boneco palito |
| `/map-route`, `/breakdown`, `/graph` | mapa 3D com rota, objeto explodido, gráfico de linha |
| `/dan-koe`, `/minimalistic-graphics`, `/anthropic` | minimalistas |
| `code-animation-prompts` | repertório de gramáticas de estilo |

**Estilos do núcleo** (C++, neutros, para qualquer canal): `_nucleo\estilos\LEIAME.md` tem o índice, com imagem de cada um.

Conferir se a skill está instalada antes de propor. As cores e fontes finais são as do perfil do canal. Estilo que não está aqui: `estilo-e-personagem.md` + C++.

## 3. O motor C++
`_nucleo\motor-cpp\motor\` (biblioteca) e `scripts\render_cpp.py` (comanda). O C++ desenha cada quadro e manda direto para o FFmpeg; não grava imagem no disco. Exemplo completo, com três estilos e um personagem: `_nucleo\motor-cpp\exemplo\`. **Ler o exemplo antes da primeira cena.**

**Projeto** (em `_CLAUDE\motion\cpp\`): `plano.json` (tamanho, fps, cenas com início e fim em segundos do vídeo), `cenas\<id>.cpp` (uma cena por arquivo, com o id do mapa), `biblioteca\*.hpp` (personagens e objetos **aprovados**, copiados de `_nucleo\estilos\<nome>\biblioteca-cpp\`).

**Comandos** (`render_cpp.py`):
- `verificar` (acha o compilador; se faltar, diz o comando de instalação, que só roda com o "sim") · `nova <pasta>`
- `prova <pasta> cn01:0.5,1.2 cn02:0.8` → vários instantes numa folha só. É o jeito barato de revisar.
- `comparar <pasta> cn01:1.2 <referencia.png>` → referência à esquerda, nosso à direita.
- `rascunho <pasta>` → metade do tamanho. `final <pasta>` → tamanho cheio.
- `--so cn03` refaz só uma cena; cena sem mudança é reaproveitada sozinha. O `--so` não junta o vídeo: rodar o `rascunho` inteiro antes de medir ou chamar críticos. `--borrao 4` liga o desfoque de movimento (custa 4×).

**O que a biblioteca tem**
- `tela.hpp`: formas (`circulo`, `caixa`, `organica` = curva macia por pontos), `toon` (cor + sombra do lado oposto à luz + contorno), `traco` com grossura variável, `degrade`, `radial`, tinta por função (um "shader" por pixel), recorte por máscara, soma e multiplicação, `brilho`, `desfoca`, `vinheta`, `grao`.
- `movimento.hpp`: curvas com os nomes do GSAP, `mola` (passa do ponto e assenta), `Trilha` (movimentos somados que nunca param), `Camera` com camadas de profundidade, `piscar`, `ruido`, `sorteio` com semente.
- `pincel.hpp`: `nanquim` (linha de tinta irregular, que muda com a semente), `pintura` (manchas e pinceladas), `separaCor`.
- `rosto.hpp`: as 6 expressões em números e `atuacao` (troca com mola).
- `texto.hpp`: lê um `.ttf` com acentos; letra por letra para animar. Fonte variável sai no peso padrão: usar o arquivo do peso certo.
- `fala("palavra")`: a hora em que a palavra é dita na cena. Precisa de `"palavras"` no plano apontando para o `palavras.json` da voz **final**.

**Regras de código**
- Tudo é função do tempo `q.t`. Nada de relógio, `rand()` ou variável que acumula de um quadro para o outro: os quadros são desenhados em paralelo e fora de ordem.
- Valor global novo na biblioteca: `thread_local`, pelo mesmo motivo.
- `std::pow` de seno com expoente quebrado: `max(0, …)` na base, senão a cena quebra no fim do gesto.
- Coordenadas sempre no tamanho final (1080×1920 ou 1920×1080); o rascunho se ajusta sozinho.
- Cálculo pesado que não muda (pontos dentro de uma letra): `static const`, uma vez só.
- Um personagem ou objeto por arquivo `.hpp`.
- Texto longo, card e legenda: no HyperFrames/Remotion, por cima.

**Juntar com o resto do vídeo**
- Cena inteira: vira um clipe comum (`cnNN`/`moNN`) e entra na montagem da `ed-render`.
- Por cima de outro motor: `"alfa": true` no plano grava ProRes 4444 com fundo transparente, um arquivo por cena.
- O fps do plano é o do canal.

**Tempos medidos (16 núcleos, 1080×1920, 22/12):** vídeo de prova de 10,6 s: compilar ~9–18 s, rascunho ~10 s, final ~60 s. Conte ~5–6 s de render final por segundo de vídeo a 30 fps; o dobro a 60.

## 4. Gastar menos
- Vários instantes numa folha só (`prova`), nunca um print por vez.
- Refazer só a cena ruim (`--so`), ajustar uma coisa de cada vez.
- Um vídeo por conversa; `/clear` entre etapas.
