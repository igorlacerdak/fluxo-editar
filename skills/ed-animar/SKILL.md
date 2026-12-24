---
name: ed-animar
description: "Constrói as animações e interações aprovadas no mapa de um vídeo do usuário, no motor do canal (HyperFrames ou Remotion) ou no do item (C++, three.js): interações presas aos gestos (rosto), telas cheias, sobreposições, fotos anotadas, HUD sobre cortes, cenas de personagens (animado). Pode ir por trecho. Use em /ed-animar, após a ed-assets ou a ed-recorte."
---

# ed-animar

A etapa mais longa e a que mais depende do ofício. Não faz a câmera do vídeo (ed-camera) nem o som (ed-som), mas anota os eventos para eles.

- **Lê:** itens do mapa, a fala com tempo por palavra, rastreio, recorte, mídia, **perfil inteiro do canal** (`identidade.md`, `estilo-motion.md`, `catalogo.md`, `pecas\`), `_nucleo\oficio\oficio-motion.md` e `etapa-motion-render.md`; HyperFrames: `_nucleo\oficio\hyperframes.md` + skill `hyperframes`; Remotion: skill `remotion-best-practices` + o `editor\` do canal; item com outro motor no mapa: `_nucleo\oficio\motores.md`; personagem ou estilo novo: `estilo-e-personagem.md`.
- **Escreve:** os projetos de animação em `_CLAUDE\motion\` (ou composições no `editor\` do canal, com o nome do vídeo), `_CLAUDE\motion\eventos_som.json`, bloco `animacoes`.
- **Próximo passo:** `/ed-camera` (ou `/ed-render` no tipo `animado`)

## Motor (do `canal.md`, ou o do item no mapa)
- **HyperFrames:** versão fixa no estado; `check` → `snapshot` → olhar. Armadilhas em `hyperframes.md` (fromTo com partida explícita e `lazy: false`; `immediateRender: false` quando o "from" é visível; sem tweens sobrepostos na mesma propriedade; `transformOrigin` por `tl.set`; tween relativo recusado pelo `check`; CSS embutido; folga no texto com gradiente; `data-motion-blur-tier="filter"`; nada de `backdrop-filter` em card com texto; margem de ~1/255 ao comparar renders).
- **Remotion:** composições no projeto do canal, reaproveitando o que existe (componentes de movimento, molas, cascatas, grão e vinheta que o canal já tenha). Tudo em função de `useCurrentFrame()`, nada de tempo real nem aleatório sem semente. Render mudo; áudio pelo FFmpeg na `ed-render`.
- **C++** (desenho 2D com personagem, pincel, partículas, estilo próprio): projeto em `_CLAUDE\motion\cpp\`, uma cena por arquivo com o id do mapa; `render_cpp.py nova` → `prova` → `rascunho`. Ler `motores.md` §3 e o exemplo `_nucleo\motor-cpp\exemplo\` antes da primeira cena. Personagens saem de `perfil\biblioteca-cpp\` do canal.
- **C++ + cenário 3D** (`motor: cpp+3d` no mapa): personagem 2D em C++ sobre cenário e câmera em three.js. Só no estilo `contorno-coral`: ler "Menina que atua" e "Cenário 3D com personagem 2D" no `estilo.md` dele e partir de `exemplo-farol3d\`. O personagem nunca vira 3D. Conferir espaço em disco antes.
- **three.js:** pela skill do estilo (`motores.md` §2), ex.: `/roblox`. **Blender:** opcional, só com o "sim" do usuário.
- Não trocar o motor de um canal aqui. Item com motor diferente só quando o mapa aprovado diz.

## Estilo ou personagem novo: um quadro antes de animar
Se o visual ainda não existe no perfil do canal nem em `_nucleo\estilos\`, siga `estilo-e-personagem.md`: medir a referência (`estilo_medir.py`) → `estilo.md` com números → **um quadro só**, ao lado da referência, corrigido até o usuário dizer "aprovado" → ficha com as 6 expressões → biblioteca do canal. Só então animar. Personagem e cenário sempre originais.

## Ofício comum
- Velocidades e curvas do **perfil** (que vence o ofício quando divergir). Elementos entrando rápidos sobre câmera lenta; saídas mais rápidas que entradas; cascata de 2–4 quadros; uma protagonista por vez.
- Elemento que representa uma palavra entra **na palavra**; com texto, segura ~1–1,5 s.
- Texto ≥ 32 px em 1080p, dentro de 80% do quadro e da área segura do canal.
- Marque a **direção da saída** de cada item (a câmera chega na mesma direção).
- Asset faltando: marcador visível no mesmo tamanho e tempo.
- **Peças-base:** a primeira vez que um elemento ficar bom (card de código, etiqueta, blueprint, legenda), vira peça em `perfil\pecas\` (visual + funções de movimento), com o "sim" do usuário. Os próximos vídeos partem delas.

## Por tipo
- **rosto** (estrutura aprovada no vídeo de webcam 2):
  - 1920×1080 (ou 1080×1920) a 30 fps; duração da raiz `(N − 0,5) / 30`.
  - O rastreio entra como dados (JSON embutido, no tempo do corte) e cada elemento preso lê o quadro atual num `onUpdate`. Nada de `Date.now()` nem `Math.random()` sem semente.
  - Mão esquerda/direita é a do ponto de vista do usuário; no quadro aparece espelhada. Rótulos seguem o mapa.
  - Linguagem visual do canal (ex.: janela de editor com barra e número de linha na cor do perfil; terminal com cursor e texto digitado a ~23 caracteres/s): vem do perfil e das peças, não se inventa a cada vídeo.
  - Um **gerador em Python** (`gerar_hf.py`, escrito no primeiro vídeo `rosto` e guardado em `_nucleo\exemplos\` depois de aprovado; os próximos partem dele) escreve o `index.html` a partir do estado; nunca editar o HTML gerado à mão. Camadas: fundo → atrás → pessoa (alfa) → frente → legenda → telas cheias. Tudo preso ao corpo dentro de um contêiner `palco` (a câmera move ele); telas cheias e legenda fora. Elemento preso segue o ponto com 2–3 quadros de mola; rastreio perdido → segura e some suave. Órbita troca de camada no meio do corpo, sem salto. Nada cobre boca nem olhos.
  - Estrutura que funcionou (video3): `#mundo` (editor) > `#quadro` > `#palco` (câmera) + elementos fixos; presos ao corpo pelos dados de rastreio por quadro num `onUpdate`; digitação mono letra a letra, cursor por `tl.set`.
  - **Corte mudou depois da animação:** não reescrever os tempos. O gerador fica no **tempo de autoria** (o corte antigo) e as funções `T(t)`/`Tq(f)` levam ao tempo de saída só nos helpers de saída (`ft`, `st`, `clip`, `ev`, `preso`); rastreio, palavras e envelope ficam na autoria. A câmera é refeita no corte novo.
- **narrado:** uma animação por item `mo` (ou uma sequência encadeada, como o gancho), tela cheia, chegando já em movimento e saindo com saída própria. Fotos com anotação entram **dentro** da composição, com o movimento de câmera junto. Repertório: `code-animation-prompts` dá a gramática; cores e fontes são sempre as do perfil.
- **corte:** sobreposições sobre o rosto de terceiros (HUD de dev, etiquetas mono, círculo/seta/cone presos ao rastreio, barra de progresso, legenda 2–3 palavras com a palavra-chave em destaque), tela dividida com gameplay, cartela de capítulo, encerramento com o @ do canal.
- **animado:** cenas de personagens pelo rig do canal, boca pelo envelope da voz, squash & stretch, câmera dentro da cena (zoom seco conta como mudança), selos e medidores do perfil.
  - **Short em pé (C++):** copiar a biblioteca do longo, recentrar a câmera e fazer fundo próprio mais alto (céu, chão, armário). Recorte do 16:9 corta personagem e mostra borda.

## Ciclo
1. Construir (por item ou por trecho: "o gancho", "do mo08 ao mo15"). Cenas desenhadas: blocos de cerca de 10 por aprovação.
2. Conferir: `check`/lint, quadros-chave (entrada, ápice, saída) e **olhar**: lugar certo, legível, nada encoberto, borda do recorte limpa. Cena desenhada (`cn`, C++): folha de prova e revisão ampliada (`estilo-e-personagem.md` §6); se o pedido é só uma cena, um agente como diretor de animação.
3. Renderizar só o que é renderizado por item (telas cheias do `narrado`, em fila, segundo plano, versão no nome). No `rosto`, `corte` e `animado`, o render sai inteiro na `ed-render`; mostrar aqui só um trecho em 540p se o usuário pedir.
4. **Eventos para o som** em `eventos_som.json`: tempo, tipo em palavras livres (`card_cai_na_palma`, `carimbo`, `cursor_clica`), força, duração, descrição. Movimento de "vida" não é evento.
5. Registrar no estado: arquivo, versão, direção da saída, eventos.
6. **Cenas desenhadas todas prontas** (ou trecho de 15 s ou mais): `render_cpp.py rascunho` → **triagem** no computador e conserto do que ela achar → **gráfico de movimento** → **críticos**, no máximo 2 rodadas: equipe no vídeo curto; no longo, equipe só nas cenas fortes e 1 crítico por bloco; 2ª rodada só no que foi corrigido. Tudo em `estilo-e-personagem.md` §6. Avisar o usuário numa linha antes dos críticos, com o número de agentes. Só depois mostrar o rascunho. Vídeo sem cena desenhada pula este passo, a não ser que o usuário peça.

## Revisão
Quadro-chave de cada item novo numa folha por trecho; o usuário vê em movimento no rascunho. Por id ("mo04 mais lento", "in07 tira"). Feedback geral ("amador", "sem vida") pede **refazer** o item, não retocar: diga numa frase a nova direção. Revisão que muda a duração: mudar no mapa e na composição. Anote aprendizados; padrão que funcionou vira item do `catalogo.md` quando o usuário aprovar. Antes de concluir, conferir se a **camada de texto** do mapa (cartões, legenda) também está feita, não só as cenas. Tudo pronto: `concluido`.

## Regras
- Nunca sobrescrever um render. Nunca usar o desenho de outro canal: referências são gramática.
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
