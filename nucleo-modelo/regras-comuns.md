# Regras comuns das skills ed-*

Lidas uma vez por sessão por todas as skills de edição, de **todos os canais**. Mudou uma regra geral? Mude aqui, não em cada skill. O que é de um canal só fica no `canal.md` dele; o gosto fica no perfil dele.

## 0. Onde fica cada coisa
- **`<ESTUDIO>`** é a pasta do estúdio do usuário, gravada em `~/.claude/fluxo-editar.json` (`{"estudio": "<caminho>"}`) na primeira vez que o `/editar` roda. Toda skill troca `<ESTUDIO>` por esse caminho. Sem o arquivo: pare e peça para rodar `/editar`, que faz a configuração.
- **Núcleo** (`<ESTUDIO>\_nucleo\`), compartilhado por todos os canais:
  - `regras-comuns.md` (este arquivo) e `montagem.md` (o caderno da montagem);
  - `ferramentas.md`: a ferramenta de cada trabalho, igual em todos os canais;
  - `vozes.md`: o padrão de narração (OmniVoice com emoção, seeds, limpeza, pronúncia);
  - `oficio\`: os guias de ofício (motion, HyperFrames, cortes, câmera, som, entrega). Valem para qualquer vídeo;
  - `scripts\`: os scripts de produção, um para cada trabalho, reaproveitados por todos os canais. Uso anotado em `scripts\LEIAME.md`;
  - `.venv\`: o ambiente Python do fluxo (criado na primeira etapa que precisar). Usar sempre o caminho completo do Python;
  - `sons\`: o **índice único** dos sons (`indice.json`), apontando para as bibliotecas listadas em `bibliotecas.json`, mais os sons novos;
  - `modelos\`: os modelos baixados (Whisper, MediaPipe, RVM, SAM 2, Real-ESRGAN), cada um só quando a etapa precisar e com o "sim";
  - `biblioteca\`: logos e trechos de vídeo aprovados, com índice;
  - `exemplos\`: código de vídeos aprovados (ponto de partida, não script de produção).
- **Canais** (`<ESTUDIO>\canais\<canal>\`):
  - `canal.md`: a ficha do canal (idioma, tipos de vídeo, pasta dos projetos, motor de animação, voz, **roteiro e pesquisa** (nicho, onde caçar temas, padrão de fatos, formato), **vídeo de terceiros** (o que pode, por tipo), regras próprias, situação da migração);
  - `pautas\`: ideias e roteiros feitos pela `ed-roteiro` antes de virar projeto;
  - `perfil\` (ou o caminho que o `canal.md` indicar): o gosto do canal (`identidade.md`, `estilo-motion.md`, `estilo-camera.md`, `estilo-cortes.md`, `estilo-som.md`, `catalogo.md`, `referencias\`, `analises\`, `pecas\`).
- **Projetos:** ficam onde cada canal já guarda (ver `canal.md`). Cada vídeo tem `_CLAUDE\projeto.json` com **canal** e **tipo**.
- **Motor de animação: o do canal e do tipo** (`canal.md`). As opções para o canal são HyperFrames e Remotion. Não trocar o motor de um canal sem testar o mesmo trecho nos dois e o usuário escolher.
  - **HyperFrames:** antes de construir ou renderizar, ler a skill `hyperframes`. CLI: `node <pasta da skill hyperframes>\scripts\plugin-cli.mjs <comando>`, dentro do projeto.
  - **Remotion:** ler a skill `remotion-best-practices`. O projeto Remotion é o do canal (`editor\`); composições novas entram lá com o nome do vídeo.
  - **Motor por item:** o mapa aprovado pode dar a um item outro motor (C++ para desenho 2D, pincel e partículas; three.js pelas skills de estilo; Blender opcional). Quando usar cada um: `oficio\motores.md`. O padrão do canal não muda por isso.
  - Versão do motor fixa por vídeo, anotada no estado.

## 1. Tipos de vídeo
| Tipo | O que é | Etapas que só ele usa |
|---|---|---|
| `rosto` | o usuário falando para a câmera (webcam), com elementos que reagem aos gestos | cortes de takes, recorte da pessoa, rastreio de rosto e mãos |
| `narrado` | só a voz (do usuário ou gerada no Voice Studio) sobre imagens, animações, fotos de arquivo | conferir a narração, mídia de arquivo, câmera sobre imagens |
| `corte` | trechos de um vídeo longo (de terceiros, com crédito) viram vídeos curtos ou um longo | escolher os trechos, reenquadrar no rosto |
| `animado` | personagens e cenários desenhados em código, com narrador e elenco de vozes | vozes do elenco, boca sincronizada, câmera dentro da animação |

O tipo vem do projeto. Cada skill de etapa tem uma seção por tipo; o que não tem seção vale para todos.

**Dois começos, em qualquer tipo:** com material (o usuário passa o caminho da gravação, da narração, do vídeo já montado ou do vídeo de origem) ou do zero (a `ed-roteiro` caça o tema e escreve; depois o usuário grava ou a voz é gerada). A etapa `roteiro` fica `nao_precisa` quando o material já existe sem roteiro.

## 2. Conversa e segurança
- Falar com o usuário em português, curto e sem jargão sem explicar. O idioma **do vídeo** vem do `canal.md`.
- **Nunca mover, renomear ou apagar** gravações, narrações ou arquivos do projeto. Tudo o que o Claude gera fica em `_CLAUDE\`; os renders vão para `Renders\`. Gravação externa ao projeto é **copiada**.
- **Nunca sobrescrever** um arquivo entregue: `_v01`, `_v02`… Apagar, quando preciso, é mover para `_CLAUDE\_lixo\` e deixar o usuário apagar.
- Instalar programa, pacote ou modelo: explicar e esperar o "sim".
- Baixar arquivo (logo, foto, som, vídeo): mostrar a lista (nome, fonte, licença, tamanho) e esperar o "sim".
- Mudar uma skill, o núcleo ou um perfil: mostrar o que muda e esperar o "sim".

## 3. Licenças (todo vídeo, todo canal)
- Toda mídia de terceiros (foto, ícone, logo, som, trilha, trecho de vídeo) entra em `_CLAUDE\fontes.json`: arquivo, origem, licença, crédito.
- Aceito: domínio público, CC0, CC BY (com crédito), licenças de uso comercial claras (ex.: Mixkit), o que o fluxo sintetiza. CC BY-SA, "no known restrictions" e licenças não comerciais (NC): dizer ao usuário qual é e perguntar antes.
- **Voz:** o padrão de todos os canais está em `vozes.md` (o motor padrão e a licença dele ficam anotados lá; um canal pode ter outro no `canal.md`). Decidida a licença uma vez, não perguntar de novo a cada vídeo; a **escolha da voz** (gravada, OmniVoice, ElevenLabs, vídeo pronto) é uma pergunta por vídeo, na `ed-iniciar` (`vozes.md`, "Escolha por vídeo").
- **Trecho de vídeo de terceiros** (gameplay, trailer, podcast, B-roll): só nos tipos e do jeito que a seção "Vídeo de terceiros" do `canal.md` permite (cada canal decide), sempre com crédito; sem a seção, perguntar ao usuário. Vídeo de uso livre também entra no `fontes.json` com a licença do site.
- O render final gera `_CLAUDE\creditos_descricao.txt` para a descrição.

## 4. Estado do vídeo sem ler inteiro
O `_CLAUDE\projeto.json` cresce muito. Ler e mudar sempre pelo script `scripts\estado.py` do núcleo:
- `estado.py <pasta> status`: canal, tipo, etapas, pendências, alertas, aprendizados anotados;
- `estado.py <pasta> <bloco>` (`--json` para o bloco inteiro), `--item <id>`;
- `--set <caminho> <valor>`, `--etapa <etapa>=<status>`, `--pendencia <etapa> "<texto>"`, `--resolver <id>`.

O valor de um `--set` grande vai num JSON no **scratchpad** da sessão, nunca em `/tmp`: no Git Bash o `/tmp` de um programa não é o do outro, e a leitura pode vir vazia e apagar o bloco.

Status: `pendente`, `em_andamento`, `aguardando_aprovacao`, `aguardando_usuario`, `concluido`, `nao_precisa`.
Os tempos ficam no **tempo da fonte**: da gravação (`rosto`), da narração final (`narrado`) ou do vídeo longo (`corte`). Ids estáveis: `s001` (segmento), `inNN` (interação), `moNN` (animação), `imgNNN` (imagem), `iaNN` (imagem de IA), `camNN`, `sfxNN`.

## 5. Tempo e formato
- Toda conversão segundos ↔ quadro passa por uma função só (`scripts\tempo.py`), usada por todos os scripts, com a taxa **real** da fonte (60, 30, 29,97…).
- Saída padrão: 30 fps, 1080p. Formato por vídeo no estado: `horizontal` (1920×1080), `vertical` (1080×1920) ou `os_dois`. Rascunho em 960×540 (ou 540×960).
- Texto na tela ≥ 32 px em 1080p, dentro de 80% do quadro.
- Vídeo com `start_time` ≠ 0 (comum em trecho baixado): OpenCV conta do 1º quadro, FFmpeg/Remotion pelo pts (diferença de até ~5 s). Todo script que busca quadro por tempo lê o `start_time` (ffprobe) antes.
- `drawtext` do FFmpeg no Git Bash: texto com ":" ou "," e caminho `C:\` da fonte quebram o filtro; usar `textfile=` e a fonte copiada para a pasta.

## 6. Caderno de aprendizados (`_CLAUDE\aprendizados.md`)
Anotar **na hora**, durante a revisão de qualquer etapa, toda correção, elogio ou preferência que vale para outros vídeos:
- "zoom mais sutil", "esse som ficou ótimo": **anota**;
- "tira essa frase": **não anota** (é só deste vídeo);
- na dúvida, anota com "(talvez só deste vídeo)".

Formato: `- [ ] <etapa> · <o que foi pedido, com contexto> · <dd/mm>`. Aplicado: `- [x] … → <onde entrou>`; só daquele vídeo: `- [-] …`. Nunca apagar linhas. Anotar não é mudar.

## 7. Aplicar os aprendizados (`/editar aprendizados`)
1. Ler as linhas `- [ ]` do caderno.
2. Propor onde cada uma entra:
   - gosto **daquele canal** → perfil do canal;
   - regra só daquele canal (idioma, licença, fonte de mídia) → `canal.md`;
   - ofício que vale para **qualquer canal** → skill da etapa ou `oficio\`; aí ele melhora os três canais de uma vez;
   - o que vale para todas as etapas → este arquivo.
3. O usuário filtra. Gravar só o aprovado, mostrando antes o texto das mudanças maiores. Marcar cada linha.

## 8. Ponto salvo e fechar uma etapa
- Cortes e mapa olham o vídeo inteiro. Animação, câmera e som podem ir **por trecho** ("até 3:00", "o gancho"); um item pertence ao trecho em que começa.
- **Ponto salvo:** etapa ou trecho terminado, revisões aplicadas, entrega gerada. Só aí sugerir `/clear` e `/editar`.
- **Pendência:** pedido ainda não aplicado é anotado na hora pelo `estado.py`.
- **Fechar a etapa:** marcar `concluido`, dizer quantos aprendizados ficaram anotados, sugerir `/clear` e `/editar`.
- Uma etapa por vez. Algo aprovado mudou depois? Avisar o que precisa ser refeito antes de seguir.

## 9. Economia
- Ler a transcrição por frase, o estado pelo `estado.py`, um quadro só quando há dúvida real.
- Render, recorte, rastreio e transcrição em segundo plano.
- Modelo sugerido: `/editar`, `ed-iniciar`, `ed-assets` → o mais leve; `ed-preparar`, `ed-recorte`, `ed-render`, `ed-publicar` → intermediário; `ed-roteiro`, `ed-cortes`, `ed-mapa`, `ed-animar`, `ed-camera`, `ed-som` → o mais capaz. Trocar logo depois do `/clear`.
- GPU: a anotada em `ferramentas.md` ("Máquina"); com pouca memória (6–8 GB), Uma tarefa de GPU por vez; batch pequeno; liberar memória entre tarefas.
