---
name: ed-assets
description: "Busca os assets (a mídia real) que o mapa de um vídeo do usuário pede, com licença conferida: logos, ícones e prints (todos os canais), fotos e desenhos de arquivo (narrado), trechos de gameplay, trailers e vídeos reutilizáveis (com uma biblioteca de trechos aprovados); escreve os pedidos de imagem de IA e mostra folhas de contato numeradas. Pula sozinha se nada faltar; funciona avulsa (\"busca o logo do Notion\"). Use em /ed-assets, após a ed-mapa."
---

# ed-assets

Busca os arquivos reais que não dá para desenhar em código.

- **Lê:** `midia.pedidos` do mapa, a pasta de mídia/assets do projeto, bibliotecas fixas (`_nucleo\biblioteca\logos\`), `identidade.md`, `_nucleo\oficio\etapa-assets.md`.
- **Escreve:** os arquivos na pasta do projeto (`Assets\` ou `Midia\`, pelo `canal.md`), `_CLAUDE\midia\` (folhas de contato, `pedidos_ia.md`), bloco `midia`, `fontes.json`.
- **Próximo passo:** a próxima etapa do tipo (`/ed-recorte` ou `/ed-animar`)

Sem pedidos pendentes: marque `nao_precisa` e siga.

## O que é de quem
| Precisa de… | Quem resolve |
|---|---|
| Logo, ícone, print de página pública | esta etapa |
| Foto/desenho de arquivo histórico | esta etapa (`narrado`) |
| Trecho de gameplay, trailer, B-roll de vídeo | esta etapa, só onde o `canal.md` permite ("Vídeo de terceiros"); ver a seção Vídeo |
| Forma, boneco, diagrama, terminal, linha do tempo | a animação, no código |
| Tela logada, gravação pessoal, foto do usuário | o usuário: lembrar com o nome de arquivo esperado |
| Imagem de IA | pedido escrito aqui; o usuário gera |

## Fontes, nesta ordem
1. A pasta do projeto (o arquivo pode já estar lá com outro nome) e a biblioteca fixa.
2. **Logos:** fontes oficiais em SVG, Iconify (`logos`, `simple-icons`, `devicon`). Sem a oficial, fica faltando; nunca um "parecido".
3. **Ícones:** Iconify, uma opção de cada coleção (Lucide, Phosphor, Tabler). A animação recolore na cor do perfil.
4. **Prints:** navegador sem interface, na resolução do vídeo, sem banner de cookies.
5. **Arquivo histórico** (`narrado`): Library of Congress (HAER/HABS, API `fo=json`, maior resolução, campo de direitos), Wikimedia Commons (`extmetadata`), NYPL, NARA, Smithsonian Open Access. Resolução ≥ ~1,5× o recorte na tela.
Pesquise o funcionamento atual das fontes antes de escrever o script.

## Vídeo: gameplay, trailers e B-roll
Só nos canais e tipos em que o `canal.md` permite (seção "Vídeo de terceiros"), com as regras de lá.
1. **Onde procurar, nesta ordem:**
   1. a pasta do projeto e a **biblioteca de vídeo** (`<ESTUDIO>\_nucleo\biblioteca\video\indice.json`): procure pela descrição do que o trecho mostra;
   2. gravações do próprio usuário (pasta que o `canal.md` indica): sem crédito, sem risco;
   3. material oficial de divulgação (trailers, press kit, canal oficial do jogo): crédito ao estúdio;
   4. vídeo de uso livre: Pexels e Pixabay (licença do site), Wikimedia Commons (licença por arquivo), Internet Archive, NASA e acervos públicos (domínio público conferido), canais "No Copyright Gameplay" ou CC BY (a licença escrita na descrição do vídeo, não só no nome);
   5. outros canais de gameplay: só se o `canal.md` permite, com crédito na tela e na descrição, trechos curtos.
2. **O que serve:** mostra **exatamente** o que a fala diz (a coisa, o momento, a ação); sem facecam, sem marca d'água, sem legenda ou título gravado na tela (esse serve só de mapa para achar o original); a maior resolução (≥ 1080p; 1440p60 quando houver); olhar o **primeiro e o último quadro** do trecho (cartela de propaganda, "pre-order", logo do console: encurtar ou trocar); noite escura → anotar a correção de exposição. Fica de fora: vídeo com restrição de idade, que pede login ou passa por verificação de robô (sem cookies, sem contornar).
3. **Som:** trechos entram **sem o áudio original**, salvo o que o `canal.md` permite (ex.: respiro só com o som do jogo; música licenciada sempre muda, separada com Demucs).
4. **Mostrar:** folha de contato com 3 quadros por trecho (início, meio, fim) e, embaixo: id, número, fonte, link, licença, resolução, tempos. O usuário escolhe por número.
5. **Baixar:** lista (trecho, fonte, licença, tempos, tamanho estimado) e o "sim". Só os trechos (`yt-dlp --download-sections`), na melhor qualidade, sem áudio; nunca o vídeo inteiro sem necessidade. Script `baixar_trechos.py` (núcleo): grava os arquivos, os créditos e as linhas do `fontes.json`.
6. **Biblioteca:** depois do vídeo aprovado, pergunte quais trechos vão para a biblioteca. Cada um é **copiado** para `biblioteca\video\<jogo-ou-tema>\` com uma linha no `indice.json`: arquivo, o que mostra (uma frase), jogo/tema, tempos na origem, resolução, fonte, link, licença, crédito, vídeos em que já entrou. Reusar um trecho conta o uso; repetir o mesmo trecho no mesmo canal em menos de ~5 vídeos: avisar.
7. **Aprendizados do A05:**
   - Cada gpNN sai desta etapa com **clipe + ini** (ponto de entrada) gravados no estado, escolhidos fugindo de HUD do jogo (menus, legenda, roda de armas) e de fades.
   - Item com sobreposição em ponto fixo (círculo, rótulo): **rastrear o alvo já aqui** (`rastrear.py`), conferindo o alvo ampliado (recorte 2×): o ponto mais brilhante do quadro engana (lanterna em vez do celular, A05).
   - Clipe pedido que não foi achado: anotar a falta aqui, não deixar para a animação descobrir.
   - Respiro de som ("o rádio chiando") se escolhe **ouvindo** (espectro) e vendo a fonte do som na tela, não pela imagem.
   - Na folha, olhar os **cantos ampliados**: marca de placa de captura e logo discreto de canal passam batido no quadro pequeno.

## Como mostrar
- **Folha de contato numerada por rodada**, sobre o fundo da identidade do canal; sob cada opção: id, número, fonte, licença, resolução.
- Descarte antes o claramente errado (marca errada, logo antigo, época errada, resolução baixa, licença fora da regra).
- Recomendação = opção 1. O usuário responde por número ("a1 1, img007 2, a4 eu mando").
- **Baixar:** lista (nome, fonte, licença, tamanho) e o "sim" (regras comuns §2).
- Pergunte quais logos vão para a biblioteca fixa.

## Imagem de IA
`_CLAUDE\midia\pedidos_ia.md`: pedido pronto (no idioma que a ferramenta entende melhor), dentro da identidade, sem texto, sem logos, sem pessoa real identificável, com o nome de arquivo esperado. Item `aguardando_usuario` até o arquivo aparecer. Entra em `fontes.json` como gerada por IA; aviso de IA na descrição quando o canal pede.

## Licenças
Regras comuns §3. Cada arquivo: uma linha em `fontes.json`. Nunca redesenhar, distorcer ou "limpar" uma marca ou documento histórico.

## Resumo
O que entrou (arquivo, fonte, licença), o que falta, pedidos de IA, o que o usuário precisa mandar. Marque `concluido`. A animação constrói com marcador visível ("FALTA: logo X") no lugar do que faltar.

## Scripts (núcleo)
`buscar_assets.py` (logos, ícones, prints, LoC, Commons), `baixar_trechos.py` (vídeo; já no núcleo) e `folha_contato.py` (já no núcleo). Armadilhas: baixar miniatura em vez do original; ignorar o campo de direitos; imagem distorcida na folha.

## Regras
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
