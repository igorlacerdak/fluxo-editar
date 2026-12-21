---
name: ed-publicar
description: Prepara a publicação de um vídeo do usuário em qualquer canal: 3 capas para o teste A/B (1280x720), as capas dos Shorts (1080x1920), com refino opcional da arte no Codex local (gpt-image), e a POSTAGEM.txt (títulos, descrição, capítulos, fontes, créditos, tags, comentário fixado, textos dos Shorts e ordem de postagem). Use em /ed-publicar, depois do render final, ou avulsa ("faz a capa", "escreve a postagem").
---

# ed-publicar

Última etapa: não mexe no vídeo. Entrega o que o usuário sobe no YouTube.

- **Lê:** estado (roteiro, título, mapa, shorts), `capitulos.txt`, `creditos_descricao*.txt`, `fontes.json`, pesquisa do roteiro, `canal.md` (estilo de capa, hashtags, idioma), as capas e POSTAGEM de vídeos anteriores do canal.
- **Escreve:** `capa\_quadros\` (quadros candidatos), `capa\ab\` (A, B, C + `comparacao.jpg`), `capa\ab_gpt\` (versão refinada no Codex, se usada), `capa\shorts\` (`capa_S1..` + `previa.jpg`), `POSTAGEM.txt` na raiz do projeto, bloco `publicar` no estado.
- **Próximo passo:** o usuário sobe como privado; 24–48 h depois, métricas nos aprendizados.

## 1. Ângulos (antes de abrir imagem)
- Liste 3 ângulos de clickbait **honesto**: cada um promete uma coisa que o vídeo mostra. Um por emoção: espanto (a imagem mais forte), mistério/pergunta (o objeto estranho), aviso/medo ("não faça isso").
- Texto: 2–4 palavras grandes + pílula de 2–3 palavras. Nunca repetir o título; a capa completa o título.
- Título: 3 opções, recomendada casada com a capa mais forte; para o A/B, um título que sirva às 3 capas.

## 2. Quadros
- Tire quadros em resolução cheia das **fontes originais** (não do render), nos momentos que o mapa aponta. Folha de contato numerada em `capa\_quadros\`.
- Prefira: um sujeito só, silhueta clara, luz forte, um objeto que dá para circular. Evite HUD, minimapa, legendas do jogo (recortar ou cobrir).
- Anote em `fontes.json` de onde saiu cada quadro (canal, vídeo, tempo).

## 3. Montagem local (`scripts\capas_<projeto>.py`, partindo do script do vídeo anterior)
- Gradação de uma cor só (azul, laranja…), contraste alto, bloom no que é luz, vinheta, faixa escura sob o texto.
- Texto Montserrat Black branco com contorno preto grosso + sombra dura; 2ª palavra ou pílula em amarelo (255,226,0). Sem borda amarela.
- Marcas: anel vermelho com brilho, seta, lupa (recorte ampliado no Real-ESRGAN). No máximo 2 marcas por capa.
- Shorts 1080x1920: imagem enchendo a altura (zoom que tira o HUD), @canal no topo direito, 2 linhas embaixo (branca + amarela maior), dentro da área segura.
- Saída: PNG cheio + JPG 1280x720 < 2 MB (Shorts 1080x1920). `comparacao.jpg` com 1280, 320 e 168 px: **conferir a 168 px**. Se o texto não se lê ali, aumentar.

## 4. Refino no Codex (opcional; o usuário pede ou aprova)
- `arte` gera a arte **sem texto** em 3:2 (1920x1280, 16:9 no meio). `<ESTUDIO>\_nucleo\scripts\codex_refinar.py <arte> <saida> "nota"` manda ao Codex CLI (gerador de imagem) pedindo a mesma composição, só mais nitidez, luz e acabamento, sem texto, sem objetos novos. Rodar em segundo plano (~1–3 min por imagem).
- `monta <pasta>` recorta de volta para 16:9 e cola o texto localmente (o gerador erra letra e acento).
- Comparar lado a lado com a local. Descartar se mudou rosto, pessoa, objeto-chave ou inventou coisa que não está no vídeo.
- Se a capa escolhida for a refinada: na descrição, "Capa com arte refinada por IA a partir de cenas do jogo." Regra do canal: nada de IA sobre gameplay **dentro do vídeo**; na capa só refino, nunca uma cena inventada.
- Mandar imagem ao Codex envia para a OpenAI: só com o pedido ou o "sim" do usuário.

## 5. POSTAGEM.txt (formato fixo do canal)
ARQUIVOS (o que subir, de onde, durações; rascunho nunca) → VÍDEO LONGO: TÍTULO (3 + recomendado), DESCRIÇÃO (gancho em 2 linhas, o que o vídeo cobre, aviso de spoiler se houver, a pergunta do CTA), CAPÍTULOS (de `capitulos.txt`, primeiro em 0:00), FONTES (as matérias da pesquisa, com link), CRÉDITOS (bloco de `creditos_descricao*.txt` inteiro), hashtags (3–5), TAGS, PÚBLICO / conteúdo alterado / promoção paga, FIXAR COMENTÁRIO (a enquete do CTA), TELA FINAL, SUBIR COMO PRIVADO → um bloco por SHORT: 3 títulos com #, descrição curta que aponta o longo, créditos daquele trecho, hashtags → SUGESTÃO DE POSTAGEM (ordem e intervalo) → MÉTRICA.
- Nada inventado: todo fato da descrição está no roteiro ou na pesquisa.
- Versão nova = `POSTAGEM_v2.txt`; nunca sobrescrever.

## Resumo e revisão
Mostre `comparacao.jpg` e `previa.jpg`, diga qual capa recomenda e por quê (uma linha), e o título recomendado. Marque `aguardando_aprovacao`. Ajustes → `_v2` das capas (`capa\ab_v2\`), nunca sobrescrever.

## Regras
- Nunca mover, renomear ou apagar arquivos do projeto. Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (`<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
- Clickbait honesto: a capa não mostra nem promete o que o vídeo não tem.
