---
name: ed-roteiro
description: "Caça temas e escreve o roteiro de um vídeo do usuário a partir do nicho do canal escolhido (os canais cadastrados no estúdio): pesquisa o que está em alta, confere os fatos em várias fontes e entrega o roteiro no formato do tipo (texto narrado, pauta de webcam, trechos para cortar, roteiro com elenco e planos). Use em /ed-roteiro, quando o vídeo começa do zero (após a ed-iniciar), ou avulsa para pedir ideias (\"me traz temas sobre X\")."
---

# ed-roteiro

Pesquisa e escreve. Não grava, não gera voz, não edita. O texto só vira "do usuário" depois que ele aprova: daí em diante nenhuma etapa reescreve o que é falado.

- **Lê:** `canal.md` do canal (seções "Resumo", "Roteiro e pesquisa", "Vídeo de terceiros", "Voz"), o perfil do canal (`identidade.md` e `analises\`, se houver), o briefing do projeto, as métricas e lições anotadas nos aprendizados dos vídeos anteriores, `<ESTUDIO>\_nucleo\vozes.md` (mapa de emoções, no `narrado`).
- **Escreve:** `_CLAUDE\roteiro\ideias_v01.md`, `_CLAUDE\roteiro\pesquisa.md` (fatos e links), o roteiro na pasta que o `canal.md` indica (padrão: `<projeto>\roteiro.md`; versões `_v02`…), bloco `roteiro` do estado.
- **Avulsa** (sem projeto): pergunte o canal e salve em `<ESTUDIO>\canais\<canal>\pautas\AAAA-MM-DD_tema.md`. A `ed-iniciar` puxa dali depois.
- **Próximo passo:** `/ed-preparar` (`narrado` com voz gerada, `animado`) ou o usuário grava (`rosto`, `narrado` com voz dele) e passa o caminho na `/ed-iniciar`.

Se o `canal.md` diz que o roteiro é feito **fora do fluxo**, avise e só siga se o usuário pedir.

## 1. Caçar temas (pule se o usuário já trouxe o tema)
1. **O nicho** vem do `canal.md` (assunto, público, idioma, séries que funcionam). Nada de tema fora do nicho sem o usuário pedir.
2. **Onde procurar** (o que o `canal.md` listar, nesta ordem): notícias e lançamentos recentes do assunto (busca na web, com data); vídeos que estão performando em canais parecidos (metadados públicos pelo `yt-dlp --flat-playlist -J`, sem baixar vídeo; prova = views muito acima dos inscritos, ou várias provas do mesmo tema); a mineração antiga do canal; o que deu certo nos vídeos do próprio canal (lições anotadas). vidIQ e outros pagos: só com orçamento e o "sim" (`ferramentas.md`).
3. **Entregar 5–8 ideias numeradas**, cada uma com: título provisório, gancho em uma frase, **por que agora** (a prova, com link e data), o tipo de vídeo que serve (`narrado`, `rosto`, `corte`, `animado`), a mídia que existe para ilustrar (gameplay, trailer, fotos de arquivo, nada) e o risco (fato incerto, spoiler, direitos). Recomendação = ideia 1. O usuário escolhe pelo número.

## 2. Pesquisar o tema escolhido
- Cada fato com fonte e data de consulta em `pesquisa.md`. Fato que entra no texto precisa aparecer em **pelo menos duas fontes** (o `canal.md` pode pedir mais). Fontes que discordam: o roteiro não crava o número ("mais de dez") e diz isso na pesquisa.
- Nada inventado: número, citação, data ou nome sem fonte vira `[CONFERIR]` e fica fora do texto falado até resolver.
- Resumir com palavras próprias; citação curta e com crédito. Nunca copiar o roteiro de outro canal: referência gringa é **adaptada, nunca traduzida**.
- Anotar os termos difíceis (nomes, siglas, marcas) com a pronúncia, para a voz e a transcrição.

## 3. Escrever, conforme o tipo
- **narrado:** o texto falado inteiro, na estrutura do canal (`canal.md`), em blocos com:
  - tempo previsto (conte ~150 palavras/min em português, ~140 em inglês) e a duração-alvo do canal;
  - **emoção do bloco** (mapa de emoções do `vozes.md`), que a voz gerada usa;
  - linhas `Cena:` (o que mostrar: gameplay, trailer, foto, animação), só como sugestão para o mapa;
  - pausas marcadas e respiros de áudio original quando o canal usa (`[ÁUDIO ORIGINAL 3 s]`);
  - no fim: lista de termos com pronúncia, fontes para a descrição e, se o canal faz, os Shorts derivados (trecho e gancho de cada um).
- **rosto:** uma **pauta**, não um texto para ler: o gancho escrito palavra por palavra, os tópicos na ordem, as frases-chave, e onde um gesto pode puxar uma interação ("abre as mãos → o logo aparece"). Lembrar a "nota de edição" falada para pedidos durante a gravação.
- **corte:** a pauta de mineração: vídeos de origem candidatos (link, canal, duração, por que), os trechos prováveis com o tempo e a frase de abertura, e as regras de uso do `canal.md`.
- **animado:** narrador e falas do elenco por personagem, com emoção, e a lista de planos (`cn01`…) com ação e mudança a cada 1,5–2 s, no método do canal. História curta de fato real: estrutura em `_nucleo\oficio\estilo-e-personagem.md` §4 (o absurdo na primeira frase, "só que…", final inesperado), sem passar por cima do método do canal.

## 4. Revisão
Mostre o roteiro (ou o gancho e a estrutura primeiro, quando for longo) e peça a revisão. Ajuste só o que o usuário pedir; versões novas com `_v02`. Aprovado: marque a etapa `concluido` e grave no estado o caminho do roteiro, a duração prevista, a lista de termos e, no `narrado`, a tabela de emoções por bloco. Anote aprendizados (regras comuns §6).

## 5. Encerrar
Diga o que vem depois, conforme a voz e o tipo:
- voz gerada (OmniVoice ou ElevenLabs): `/ed-preparar` gera a narração a partir do roteiro;
- voz gravada pelo usuário ou `rosto`: o usuário grava e passa o caminho do arquivo no `/editar`;
- `corte`: o usuário escolhe o vídeo de origem e a `ed-iniciar` copia (ou baixa, com o "sim").
Sugira `/clear` e `/editar`.

## Regras
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
- Busca na web sem login, sem cookies e sem contornar bloqueio. Não baixar vídeo nesta etapa (só metadados e legendas públicas, quando útil).
- Não acrescentar opinião, tom ou promessa que o usuário não pediu; spoiler sempre avisado.
- Modelo sugerido: o mais capaz.
