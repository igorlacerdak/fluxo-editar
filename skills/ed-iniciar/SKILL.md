---
name: ed-iniciar
description: "Abre um vídeo novo do usuário em qualquer canal, de dois jeitos: com o material pronto (o usuário passa o caminho da gravação de webcam, da narração, do vídeo já montado ou do vídeo longo) ou do zero (só o tema; o roteiro vem depois). Pergunta canal e tipo (rosto, narrado, corte, animado), cria a pasta no padrão do canal, copia a fonte, escolhe o formato e a voz, puxa o roteiro quando houver e organiza o briefing. Use em /ed-iniciar ou quando o /editar mandar."
---

# ed-iniciar

Abre o projeto e organiza o briefing. Não analisa a mídia (isso é da `ed-preparar`) nem escreve roteiro (isso é da `ed-roteiro`).

- **Lê:** os `canal.md` (`<ESTUDIO>\canais\*\`), o caminho que o usuário passar (arquivo, pasta ou link), o roteiro ou a pauta quando houver (`<ESTUDIO>\canais\<canal>\pautas\`).
- **Escreve:** a pasta do projeto no padrão do canal, `_CLAUDE\projeto.json`, `_CLAUDE\briefing.md`, `_CLAUDE\aprendizados.md` e `_CLAUDE\fontes.json` (vazios).
- **Próximo passo:** `/ed-roteiro` (do zero) ou `/ed-preparar` (com material).

## Passo a passo
1. **Projeto já iniciado** (`_CLAUDE\projeto.json` existe): não sobrescreva nada. Mostre o status. Se ele começou do zero e o usuário agora passa o caminho da gravação ou da narração, só registre a fonte (passo 4: copiar e conferir) e siga; senão, pergunte se é só para atualizar o briefing.
2. **Como começa** (deduza do que o usuário disse; pergunte só se não der):
   - **Com material:** o usuário passa o caminho. Olhe com ffprobe (duração, vídeo e áudio, resolução), pelo nome e pelo lugar, e diga o que parece ser:
     | O que é | Tipo sugerido | Fonte |
     |---|---|---|
     | Gravação de webcam (o usuário falando para a câmera) | `rosto` | a gravação |
     | Áudio só (WAV/MP3) com a voz | `narrado` | a narração; voz `gravada` ou gerada (pergunte) |
     | Vídeo já montado com narração (ex.: gameplay com a voz dele) | `narrado` | o vídeo; voz `video_pronto` |
     | Vídeo longo de terceiros (podcast, live) ou link | `corte` | o vídeo de origem (link: baixar só com o "sim", regras comuns §2) |
     | Roteiro de animação com elenco | `animado` | o roteiro e a lista de planos |
   - **Do zero:** só o tema (ou nem isso). A pasta abre sem fonte; a etapa `roteiro` fica `pendente` e o próximo passo é a `ed-roteiro`. A fonte entra depois: a gravação que o usuário fizer (ele passa o caminho no `/editar`) ou a voz gerada na `ed-preparar`.
3. **Canal e tipo** (uma pergunta, já com a sugestão): pela pasta, pela fonte e pelo que o usuário disse. Ex.: "Gravação de webcam em `Videos\` → <canal>, tipo `rosto`. Confere?" Leia o `canal.md` escolhido inteiro. O tipo precisa existir no `canal.md` daquele canal.
4. **Nome e pasta:** o padrão do `canal.md` (ex.: `AAAA-MM-DD_tema`, `EPnn_Nome`, `A04-tema`). Sem acento e sem espaço. Crie a pasta com as subpastas do canal e **copie** (nunca mova) a fonte para lá. Confira o tamanho da cópia. Mais de um arquivo: pergunte a ordem.
5. **Formato** (uma pergunta): `horizontal`, `vertical` ou `os_dois`, com o padrão do canal como sugestão. Em `rosto` horizontal → vertical, lembre numa linha que o vertical tirado da webcam deitada perde nitidez e corta gestos abertos.
6. **Voz** (`narrado` e `animado`; uma pergunta, com o padrão do canal como sugestão): `gravada` (o usuário narra), `omnivoice` (padrão, `vozes.md`), `elevenlabs` (escolha dele, `vozes.md`) ou `video_pronto` (a voz já está no vídeo). Grave em `fonte.origem_voz`. Ainda não sabe: `a_definir`, e a `ed-preparar` pergunta.
7. **Roteiro:**
   - Já existe (na pasta do projeto, numa pauta do canal ou no lugar que o `canal.md` indica): extraia sem inventar: título, gancho e blocos com o tempo previsto, o texto falado, a emoção por bloco, as linhas de cena (sugestões para o mapa, nunca ordens), pausas marcadas e a lista de termos. Etapa `roteiro` = `concluido` (importado).
   - Do zero: `roteiro` = `pendente`.
   - Material pronto sem roteiro (gravação de improviso, vídeo já montado): `roteiro` = `nao_precisa`.
8. **Briefing:** numa mensagem curta, sem formulário: "Me conta, do jeito que vier, sobre o que é esse vídeo e qualquer direcionamento que você já tenha." Organize sem inventar, preservando as palavras dele: sobre o vídeo; direcionamentos gerais; por etapa; **lista de termos** (nomes próprios, ferramentas, marcas) para a transcrição. Omita seções vazias.
9. **Estado:** `estado.py <pasta> init <canal> <tipo> <formato> <perfil> <motor> <versão>` (scripts do núcleo; uso no `scripts\LEIAME.md`). Depois, com `--set`: a fonte (original e cópia; vazia no do zero), `fonte.origem_voz`, `fonte.como_comecou` (`material` ou `do_zero`) e o caminho do roteiro. Marque `iniciar` = `concluido` e o `roteiro` com o status do passo 7.
10. **Encerrar:** mostre o briefing salvo, diga o que falta para a próxima etapa (ex.: "o roteiro, na `/ed-roteiro`" ou "a narração em `Narracao\`") e sugira `/clear` e `/editar`.

## Regras
- Nunca mover, renomear ou apagar a fonte original. Só copiar.
- O roteiro aprovado é do usuário: não reescreva o texto falado. Dúvida de fato vira observação no briefing.
- Não acrescentar tom, público ou ideia que o usuário não disse.
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
