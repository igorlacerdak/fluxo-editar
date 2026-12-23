# Estilo a partir de referência, personagem e história

Antes de criar: ver os estilos já aprovados em `_nucleo\estilos\` (índice no `LEIAME.md` de lá). Eles são neutros e servem a qualquer canal.

Para quando o vídeo pede um visual que nenhum motor, skill ou estilo pronto dá. Vale para qualquer motor; com desenho 2D o caminho normal é o C++ (`motores.md`). Ideia de partida: o vídeo do canal LABS sobre animação com C++ e FFmpeg (youtube.com/watch?v=bcSQOIU7Jrk); o código e as regras daqui são próprios.

**Limite:** a referência ensina a **gramática** (grossura de linha, luz, ritmo). Personagem, cenário, logotipo e história são sempre originais. Não recriar personagem de outra pessoa nem pedir "igual ao do fulano".

## 1. Medir o estilo
1. O usuário escolhe até **3 vídeos** do mesmo estilo. No primeiro teste, evitar estilo realista: desenho com contorno, papel, vetor e pixel saem melhor.
2. `estilo_medir.py <videos> --saida <pasta>` (`--ini`/`--fim` em segundos pulam abertura e créditos): paleta, também por **clima** (trechos com a mesma luz) com porcentagem, saturação, grossura do traço, cor chapada ou com textura, duração dos planos, quanto a imagem se move. Movimento de câmera em detalhe: `ref_medir.py`.
3. Olhar a folha e completar o que a máquina não vê: **de que lado vem a luz**, quantos tons tem a sombra, forma dos olhos e da cabeça, proporção do corpo, profundidade do cenário, enquadramentos, como as coisas entram e saem.
4. Escrever `estilo.md`. Tudo com número; "bonito" e "moderno" não ajudam a desenhar.

```
# Estilo <nome>
Paleta (até 8, com o papel de cada cor): ...
Traço: contorno externo __ px, interno __ px (em 1080), cor __, ponta/variação __
Luz: vem de __ ; tons por cor: __ ; sombra no chão: __
Textura: chapado | grão __ | papel | aguada
Formas: cabeça __, olhos __, proporção cabeça/corpo __
Cenário: camadas __, desfoque __, cor do fundo × personagem __
Câmera: plano mediano __ s, movimento __, enquadramentos __
Movimento: entrada __ quadros, passa do ponto __%, saída __
Texto na tela: fonte __, tamanho __, posição __
Nunca: ...
```
Guardar em `_nucleo\estilos\<nome>\` (`estilo.md`, quadro, ficha). O estilo é **neutro**: sem nome, cor de marca nem fonte de um canal. Só vai para `canais\<canal>\perfil\estilos\` se o usuário pedir um estilo exclusivo.

## 2. Um quadro só, até aprovar
Nada de animar antes disto. É aqui que o estilo se ganha ou se perde, e um quadro custa segundos.
1. Desenhar **um quadro**, com personagem e cenário originais. `render_cpp.py comparar` põe ao lado da referência.
2. Listar as diferenças, da mais visível para a menor, e corrigir **uma por vez**. Ordem que rende mais:
   1. **Contorno:** externo mais grosso, interno mais fino.
   2. **Paleta fechada:** ~8 cores; tudo que saiu dela volta.
   3. **Luz** sempre do mesmo lado, 2–3 tons por cor.
   4. **Sombra no chão**, senão o personagem flutua.
   5. **Silhueta:** pintado todo de preto, ainda se reconhece?
   6. **Contraste:** o personagem se separa do fundo por claridade, não só por cor.
3. Mostrar ao usuário. Só com o "aprovado" o personagem, cada objeto e o cenário viram arquivos separados em `_nucleo\estilos\<nome>\biblioteca-cpp\` e as medidas finais voltam para o `estilo.md`.

## 3. Ficha do personagem
Folha com frente e 3/4, e as **6 expressões**: neutro, feliz, bravo, assustado, triste, desconfiado. Aprovar a folha antes de animar.
- Olho, pupila, sobrancelha e boca são **peças separadas** (`rosto.hpp`). A **sobrancelha** é a que mais muda a emoção. Peças de expressões diferentes se combinam (sobrancelha brava + sorriso = vilão).
- Conferir o extremo de cada expressão: no susto a sobrancelha não pode sair da cabeça.
- **Pisca** a cada 3–4 s, em intervalo irregular; não piscar no meio do susto.
- **O olho vai primeiro**, a cabeça 0,1–0,2 s depois, o corpo por último.
- **Exagerar:** expressão que parece certa parada fica fraca em movimento.
- A troca de expressão chega com mola, passando 8–14% do ponto. Pulo: achata antes e ao cair.
- Parado também respira: tronco, cabelo, orelha ou objeto com movimento pequeno.

## 4. História curta (tipo `animado`)
Complementa a `ed-roteiro`; vale o que o canal já usa.
- Fato **real e absurdo**, conferido em duas fontes. Até ~90 palavras para 35–45 s.
- Estrutura: **primeira frase já é o absurdo** → lugar e ano → o problema cresce → **"só que…"** (virada) → final que ninguém espera.
- Antes de escrever: anotar a anatomia de 2–3 roteiros que funcionaram (quantas palavras até a virada, tamanho das frases). Estrutura, nunca o texto.
- Lista de cenas de **2–3 s**: o que aparece · expressão de cada personagem · câmera. Nos primeiros segundos, algo novo a cada ~1,2 s.
- Os tempos vêm da voz **final**: corte, expressão e legenda na palavra (`fala("...")`). Legenda de até 4 palavras.

## 5. Câmera que nunca para
Base em `oficio-motion.md` §3. No C++ é a `Trilha`: uma deriva lenta somada aos movimentos.
- O próximo movimento começa **0,3–1,3 s antes** de o anterior acabar.
- Chega **na palavra importante**, não depois.
- Zoom em escala logarítmica (`std::exp` da trilha), para a velocidade parecer constante.
- Entre dois movimentos a velocidade cai, mas não zera (10–85% do pico menor).
- Mola: 8–14% em expressão e ícone, 4–6% em texto, no máximo 3% na câmera.
- Camadas em profundidades diferentes (`camada(z)`): fundo quase parado, primeiro plano rápido.
- Câmera parada por mais de 1 s só de propósito. Se o canal usa zoom seco, vale o canal.

## 6. Revisão antes de mostrar
1. Rascunho em metade do tamanho; folha com 8 quadros por segundo dos momentos fortes.
2. Olhar **ampliado**: rosto, mãos, junções do contorno, texto, bordas do quadro, o primeiro quadro de cada cena (não pode abrir vazio).
3. Corrigir e chamar **outro agente** como diretor de animação exigente. Ele recebe só as folhas, o `estilo.md` e a lista de cenas, sem a opinião de quem desenhou, e devolve até 5 defeitos por ordem de gravidade, com cena e tempo. O que não dá para ver em folha (ritmo, tremor) ele diz que não viu.
4. **No máximo 2 rodadas.** Depois disso quem decide é o usuário, vendo em movimento.
