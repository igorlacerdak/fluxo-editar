---
name: editar
description: "Ponto de entrada de um fluxo de edição de vídeo com o Claude, para vários canais e tipos (rosto/webcam, narrado, corte, animado): mostra onde o vídeo está e abre a skill ed-* certa. Também abre um vídeo novo, com o caminho do material (gravação, narração, vídeo pronto) ou do zero (caça o tema e escreve o roteiro), aplica os aprendizados (/editar aprendizados) e cria um estilo de animação novo a partir de referências (/editar estilo). Use em /editar, ao abrir ou retomar qualquer vídeo, depois de um /clear, ou quando o usuário perguntar em que pé está um vídeo."
---

# editar

A recepcionista do fluxo: não edita nada. Mostra onde o vídeo está e abre a etapa certa. É a única skill que o usuário precisa lembrar, em qualquer canal.

## Configuração (primeira vez)
`<ESTUDIO>` é a pasta do estúdio, gravada em `~/.claude/fluxo-editar.json` (`{"estudio": "<caminho>"}`).
- **O arquivo existe e a pasta também:** troque `<ESTUDIO>` por esse caminho em tudo o que ler, e siga.
- **Não existe:** explique em duas linhas que o fluxo guarda as regras, os scripts e os canais numa pasta do estúdio, e pergunte onde criá-la (sugestão: `~/Estudio`). Com o "sim":
  1. Copie `nucleo-modelo/` do plugin (duas pastas acima deste `SKILL.md`) para `<ESTUDIO>\_nucleo\`. **Nunca sobrescreva** um arquivo que já exista lá.
  2. Copie `canal-modelo/` do plugin para `<ESTUDIO>\canais\_modelo\`.
  3. Grave `~/.claude/fluxo-editar.json`.
  4. Preencha a seção "Máquina" do `ferramentas.md` (sistema, GPU e memória, caminho do Python 3.12, FFmpeg, Node, Git), conferindo na máquina; diga o que falta instalar e não instale nada sem o "sim".
  5. Ofereça criar o primeiro canal (`/editar canais`).
- **Atualização do plugin:** se `nucleo-modelo/` tiver arquivo que o `_nucleo\` não tem (ofício, script ou as pastas `motor-cpp\` e `estilos\`), ofereça copiar só esses. Arquivo que existe nos dois e mudou: mostre a diferença e pergunte; o do estúdio pode ter aprendizados do usuário.

Antes de tudo, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão).

## Etapas por tipo
| Tipo | Ordem |
|---|---|
| `rosto` | iniciar → roteiro → preparar → cortes → mapa → assets → recorte → animar → camera → render (rascunho) → som → render (final) → publicar |
| `narrado` | iniciar → roteiro → preparar → mapa → assets → animar → camera → render (rascunho) → som → render (final) → publicar |
| `corte` | iniciar → roteiro → preparar → cortes → mapa → assets → animar → camera → render (rascunho) → som → render (final) → publicar |
| `animado` | iniciar → roteiro → preparar → mapa → animar → render (rascunho) → som → render (final) → publicar |

Cada etapa é a skill `ed-<etapa>`. `roteiro`, `assets`, `recorte` e `publicar` podem ficar `nao_precisa`: pule-as. `roteiro` só roda quando o vídeo começa do zero (a `ed-iniciar` decide); `assets` e `recorte`, o mapa decide. Um canal pode ter etapas a mais ou a menos: vale o "Fluxo deste canal" do `canal.md`.

## /editar
1. **Achar o vídeo.** A pasta atual tem `_CLAUDE\projeto.json`?
   - Sim: siga para o status.
   - É a pasta de projetos de um canal (ver os `canal.md` em `<ESTUDIO>\canais\`): liste os vídeos em andamento e pergunte qual.
   - O usuário passou um **caminho** (gravação, narração, vídeo montado, vídeo de origem): é vídeo novo com material → `/ed-iniciar` com esse caminho. Se o caminho tem `_CLAUDE\projeto.json`, é o projeto: siga para o status.
   - O usuário quer **começar do zero** ("quero fazer um vídeo sobre…", "me traz temas"): → `/ed-iniciar` do zero, depois `/ed-roteiro`. Só ideias, sem abrir projeto: `/ed-roteiro` avulsa.
   - Não parece projeto: pergunte se é um vídeo novo, com material ou do zero (→ `/ed-iniciar`), ou se o Claude foi aberto no lugar errado.
   - Projeto que começou do zero e está esperando a gravação (`aguardando_usuario`): se o usuário passou o caminho, a `ed-iniciar` registra a fonte e o fluxo segue.
2. **Vídeo de outro fluxo** (estado criado por outras skills): diga isso e sugira terminar nelas. Migrar no meio do vídeo só se o usuário pedir.
3. **Status:** `estado.py <pasta> status` (scripts do núcleo). Mostre curto: canal, tipo, formato, etapas, pendências, alertas, aprendizados anotados.
   - Se o `estado.py` ainda não existir (primeiro vídeo do núcleo), diga isso e ofereça o `/ed-iniciar`, que o escreve.
4. **Próximo passo:** diga qual é e pergunte se segue. Com o "sim", abra a skill da etapa e siga as instruções dela.
   - Etapa aguardando revisão: continuar essa mesma etapa, nunca pular.
   - O `ed-render` roda duas vezes: **rascunho** (depois da câmera, sem efeitos nem música) e **final** (depois do som). Diga qual é.
   - Alerta de algo desatualizado (ex.: o corte mudou depois do mapa): mostre primeiro e espere a decisão.
   - O usuário pediu outra etapa ou um trecho ("sim, até 3:00"): abra essa etapa e passe o pedido.
5. **Uma etapa por vez.** Não encadear etapas sozinho e não dar `/clear` (isso é sempre do usuário).
6. **Modelo:** lembre, numa linha, o modelo sugerido para a etapa (regras comuns §9).

## /editar estilo
O usuário quer um visual novo ("anima nesse estilo", um link ou arquivo de referência), com ou sem vídeo aberto. Primeiro mostre os prontos em `_nucleo\estilos\LEIAME.md`. Para criar, pergunte só o que faltar (até 3 referências); não pergunte o canal: estilo é neutro e serve a todos. Depois siga `_nucleo\oficio\estilo-e-personagem.md` §1 a §3 (medir → `estilo.md` → um quadro até aprovar → ficha do personagem → `_nucleo\estilos\<nome>\`). Termina na biblioteca aprovada; animar é da `ed-animar`. Baixar a referência segue as regras comuns.

## /editar motores
Mostre a tabela "qual motor para cada cena" e os estilos prontos (`_nucleo\oficio\motores.md` §1 e §2), curta, e recomende um para o que o usuário descreveu.

## /editar aprendizados
Siga a seção 7 das regras comuns. Diga, para cada linha, se ela vai para o **canal** (perfil ou `canal.md`) ou para o **núcleo** (melhora todos os canais).

## /editar canais
Liste os canais (`<ESTUDIO>\canais\*\canal.md`): idioma, tipos, onde ficam os projetos, situação da migração. **Canal novo:** copie `<ESTUDIO>\canais\_modelo\` para `<ESTUDIO>\canais\<nome>\` e preencha o `canal.md` numa conversa curta (nicho, idioma, tipos, onde ficam os projetos, motor de animação, voz, regras de vídeo de terceiros), uma pergunta por vez, sem inventar o que o usuário não disse. O perfil (`perfil\`) começa com os valores do modelo e se ajusta com os aprendizados; com vídeos de referência, meça o estilo deles (`scripts\ref_medir.py`) e proponha os números.

## /editar ajuda
O fluxo do tipo do vídeo, uma linha por etapa, e o ciclo: a cada etapa, `/clear` e `/editar`.

## Regras
- Não editar vídeo nem rodar scripts de etapa (exceto o `estado.py status` e, no `/editar estilo`, o `estilo_medir.py` e as provas do `render_cpp.py`).
- Nunca mover, renomear ou apagar arquivos do projeto.
- Falar com o usuário em português, de forma curta.
