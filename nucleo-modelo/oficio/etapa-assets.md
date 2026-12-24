
# Etapa 5: assets

Busca os arquivos reais que as animações precisam e que não dá para desenhar em código. Pula sozinha se nada faltar, e funciona avulsa ("busca o logo do Notion").

## O que é de quem
| Precisa de… | Quem resolve |
|---|---|
| Logo de marca ou ferramenta, ícone, print de página pública | esta etapa |
| Boneco, forma, cena montada, diagrama | o render, desenhando no código |
| Tela logada, gravação pessoal, foto da pessoa | a pessoa: só lembrar |
| Foto ou vídeo de banco | depende de ter uma fonte com licença; senão, a pessoa manda |

## Fontes que funcionam bem
- **Logo:** primeiro uma biblioteca local (os logos que já foram usados), depois fontes de logos oficiais em SVG e o Iconify (coleções como `logos` e `devicon`).
- **Ícone:** Iconify, com uma opção de cada coleção para dar variedade (Lucide, Phosphor, Tabler…). Vêm em SVG de uma cor, e o render recolore.
- **Print de site:** navegador sem interface (headless), na resolução do vídeo, com a página como ela abre. Site que trava o navegador sem interface (verificação de robô, banner de cookies): trocar por outra fonte da mesma notícia.

Pesquise as fontes atuais e as licenças antes de escrever o script de busca.

## Gameplay e trechos de vídeo
- Cada gpNN sai desta etapa com **clipe + ini** (ponto de entrada) gravados no estado, escolhidos fugindo de HUD do jogo (menus, legenda, roda de armas) e de fades.
- Item com sobreposição em ponto fixo (círculo, rótulo): **rastrear o alvo já aqui** (`rastrear.py`), conferindo o alvo ampliado (recorte 2×): o ponto mais brilhante do quadro engana (lanterna em vez do celular).
- **Prévia sem baixar:** o storyboard do YouTube (`yt-dlp -f sb0`, mhtml com quadros 320×180) monta a folha de contato; o ponto exato só depois de baixar, porque a prévia erra alguns segundos.
- **`start_time` ≠ 0:** alguns trechos baixados começam depois de 0. Anotar o `ini` já em pts e conferir o quadro pelo FFmpeg; contar do 1º quadro leva a um trecho errado.
- **Overlay de desempenho** (FPS, placa de vídeo, medidor na tela) quer dizer gameplay de PC: fica de fora quando a fala diz console.
- Clipe pedido que não foi achado: anotar a falta aqui, não deixar para a animação descobrir.
- Respiro de som ("o rádio chiando") se escolhe **ouvindo** (espectro) e vendo a fonte do som na tela, não pela imagem.
- Na folha, olhar os **cantos ampliados**: marca de placa de captura e logo discreto de canal passam batido no quadro pequeno.
- **Qualidade:** listar os formatos disponíveis (`yt-dlp -F`) antes de baixar e pegar o maior (1440p ou 4K quando houver).
- **Trecho com som "limpo"** só entra na lista depois de transcrito ou de checar as legendas: pode haver narrador por cima.
- **"Áudio refeito"** no `baixar_trechos.py`: conferir a batida com o gesto na tela; o atraso calculado pode errar quando o vídeo passa do fim.
- **Bilhete, placa, mural:** não chamar de ilegível pela prévia de baixa resolução; conferir em 1440p.
- **Seguir um objeto na gameplay:** o `rastrear.py` só segue rosto e mãos. Usar o OpenCV CSRT: caixa num quadro bom, rastrear para frente e para trás e conferir numa folha.

## Como mostrar
- **Uma folha de contato numerada por rodada** (uma imagem só, com as opções lado a lado sobre o fundo do vídeo), nunca as opções soltas.
- Antes de mostrar, descarte o que está claramente errado: marca errada (a empresa-mãe no lugar do produto), logo antigo, print com banner de cookies ou página não carregada.
- A recomendação é a opção 1 de cada asset. A pessoa confere ou troca, respondendo por número ("a1 1, a3 2, a4 eu mando").
- Grave com a extensão da opção (SVG no lugar do PNG esperado é melhor) e atualize o plano.
- Pergunte quais vão para a biblioteca fixa (logos que voltam em outros vídeos).

## Licenças
- **Logos** são marcas registradas: usar a marca oficial, sem redesenhar nem distorcer, para falar da ferramenta. Se não achar a oficial, fica faltando; nunca um "parecido".
- **Ícones** de coleções abertas (MIT, ISC, Apache, CC BY). CC BY pede crédito: anote num arquivo de créditos para a descrição do vídeo.
- **Print de site:** página pública, para comentar o produto. Nada de tela logada ou de conta de terceiros.
- Imagem achada na web sem licença clara não entra: vira "a pessoa manda".

## Resumo
O que entrou (arquivo, fonte, licença), o que ficou faltando e o que **a pessoa** precisa gravar ou mandar, com o nome de arquivo esperado. O render constrói com um marcador visível no lugar do que ainda faltar.


