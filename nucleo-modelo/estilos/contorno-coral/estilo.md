# Estilo "contorno coral" (v1 aprovada em 23/12/2026; v2, câmera que voa e atuação solta, aprovada no mesmo dia; v3, menina com mais atuação, cenário 3D, corpo inteiro e pescador com o mesmo acabamento, aprovada em 24/12/2026)
Referências medidas: três Shorts do canal Zelva (4pz5ogZprEo, HSxJah-b38E, IigjG_pH2vM), 6.977 quadros. Só a gramática; personagens, cenário e história são originais.

- **Paleta:** pele #f58f8c, rubor #ee7440, creme #f3e6c4, mostarda #dba033, azul #2f4a9a, noite #18203c, fio de luz #ffe2a0, tinta #17131c. Um acento por personagem (gorro #2f7f7a, cabelo #d9562b).
- **Clima (o que mais conta a história):** dia = céu coral #ee8f8a → #ffc58e contra mar azul. Noite = a mesma arte multiplicada por #6a74b8; perto do fogo a cor volta ao normal (`clima()` + `halo()`). Trocar de clima entre cenas.
- **Traço:** preto, firme e contínuo, 6–7 px por fora e 4–5 por dentro em 1080. Não treme. Em zoom grande, afinar com `GROSSO`.
- **Textura:** cor chapada; pontinhos de aerógrafo laranja só em bochecha, nariz, orelha e mão; tracinhos curtos em tecido, madeira e pedra; preto cheio na sombra do pescoço.
- **Luz:** sombra fina de um lado e fio claro do lado da luz (`contraluz`), raios no ar (`raios`), poeira boiando (`poeira`). Sem degradê no personagem.
- **Sol da manhã:** halo e raios atrás das pessoas, para a pele continuar coral.
- **Fundo:** pintado com manchas, sem contorno preto e desfocado (3–6 px; 18 em tempestade). Farol, barco e pedra têm contorno.
- **Formas:** cabeça grande e quase quadrada, olho oval pequeno e afastado, nariz mínimo, cabelo em massa. Silhueta forte.
- **Legenda:** `legendas()`, até 4 palavras por vez, palavra por palavra, contorno preto com sombra, y = 1500 em 1920. Fonte e cor são as do perfil do canal. Nada importante atrás dela.
- **Nunca:** pele cor de pele comum, linha tremida, **personagem em 3D** (testado e recusado em 24/12: o desenho 2D tem mais impacto; 3D só no cenário e na câmera), fundo com contorno preto, corpo cortado aparecendo no quadro.

## Movimento
| | Referências | Usar |
|---|---|---|
| Velocidade típica da câmera (largura por segundo) | 11 a 25% | nunca parada; deriva de 4 a 6% de zoom por segundo |
| Tempo em voo | 31 a 37% | cerca de um terço |
| Duração do voo | 10 a 16 quadros | `voo` de 0,7 a 1,3 s contando a freada |
| Emenda | no meio do voo | `sai` até o corte, `chega` no começo da seguinte, mesma direção |

- **Dose:** é o ritmo cheio, para Short e gancho. **Se o perfil do canal pede calma, vale o perfil:** só a deriva (3 a 5% por plano), sem emenda em voo; profundidade, luz e atuação continuam valendo.
- **Passagem lateral:** 1250 a 1750 px, no máximo 2 ou 3 quadros sem assunto. Passagem por luz: mergulhar no ponto claro (`Foco`), clarão de 6 quadros, sair do ponto claro da cena seguinte.
- **Profundidade:** `cam(t, prof)`: fundo 1,25 a 1,8; assunto 1; primeiro plano borrado 0,55 a 0,72.
- **Borrão:** `rastro(T, cam, t)` antes da chuva, dos grãos e da legenda.
- **Atuação:** olho 2 a 4 quadros antes, depois cabeça, depois tronco. Virada de cabeça com `gesto` em ~0,4 s e piscada no meio. Cabelo e gorro = a pose de 0,09 s atrás.
- **Gesto grande:** ~0,25 s de preparo para o lado contrário, 0,5 s de subida em arco por fora do rosto, passa um pouco do ponto e assenta. Objeto pendurado balança no máximo 18 graus.
- **Cotovelo:** nunca troca de lado entre dois quadros. A mão sempre aparece ligada a algo.
- **Sem pose parada:** respiração, cabelo, água, poeira e chama sempre se mexem.
- **Conferir:** olhar as emendas quadro a quadro.

## Corpo inteiro (aprovado em 23/12/2026)
**Cena nova usa `nina_corpo2.hpp` (seção abaixo).** As regras daqui continuam valendo; `nina_corpo.hpp` fica para as cenas já feitas.
- **Peças:** `nina.hpp` (close), `nina_corpo.hpp` (corpo inteiro com a mesma cabeça do close), `corrida.hpp` (andar, correr, frear), `pescador.hpp` (mãos com dedos e pescador), `farol.hpp` (lampião). Poses e emoções em `ficha_corpo.png`; o código de cada uma em `exemplo-corpo\`.
- **Um desenho só:** a cabeça do corpo inteiro é a do close, em 3/4 e com os dois olhos. Nunca desenhar outra versão de perfil: parece outra personagem.
- **Uso:** `Postura` para pose parada, `passo()` para andar e correr, `ninaCorpo()` desenha. Olha para a direita; para a esquerda, espelhar.
- **Câmera na corrida:** corpo inteiro na largada, close no rosto correndo, aberta na chegada.
- **Dedão:** com a palma para a frente, ou os dedos dobrados virados para nós, fica do lado da cabeça.
- **Segurar pela alça:** `palma()`, depois o objeto, depois `punho()`: a alça passa por dentro dos dedos. Com o braço erguido, o antebraço sobe por trás do objeto.
- **Rastro da câmera** só em entrada e saída rápidas: em movimento lento, duplica o contorno do olho.

## Menina que atua (aprovada em 24/12/2026)
- **`nina2.hpp`** (de frente, da cintura para cima): é a escolha para close e plano médio com atuação. Mesmo desenho de `nina.hpp`, com pálpebra, sobrancelhas independentes, bochecha, mão direita articulada (peito, grade, aceno), cabelo com raiz e ponta e sombra que segue a luz (`Luz`: de onde vem e a força; `k = 0` é só lua).
- **`nina_costas.hpp`** (3/4 de costas, olhando para a esquerda, segurando o lampião): para mostrar o que ela vê. Usa a cabeça de `nina_giro.hpp`. A mão é vista pelo dorso, sem dedão à mostra. O braço do lampião quase não se mexe.
- **`nina_giro.hpp`:** o giro dela em qualquer ângulo; feito para virada e plano aberto.
- **Peso:** olho, cabeça e tronco em tempos separados; o susto encolhe e assenta; corpo, cabelo e lampião chegam atrasados (`mola2`, `solto`, no `cena21.hpp` do exemplo).
- **Mesma linha em todo plano:** `GROSSO` calculado pela distância (`traco3d`), para o traço não engrossar nem sumir quando a câmera muda.

## Corpo inteiro com o acabamento novo (aprovado em 24/12/2026)
Exemplo: `exemplo-corpo2\`: sai andando, close, susto, corrida, freada e aceno. Quadros em `ficha_corpo2.png`.
- **`nina_corpo2.hpp`:** `Postura2` para pose parada, `passo2()` para andar e correr, `ninaCorpo2()` desenha. Cabelo, gola e rosto são as mesmas funções do close (`nina2Cabelo`, `nina2Gola`, `nina2Rosto`): mudou o rosto em `nina2.hpp`, muda nos dois.
- **Rosto:** campos de `Nina2` (`palp` pisca, `sobE`/`sobD` sobrancelhas, `boch` bochecha). `passo2()` já traz o atraso do cabelo, do pompom, da cabeça e do antebraço; no susto, somar o tranco em `raiz`, `ponta` e `pom`.
- **Luz:** `lz` é de onde ela vem, a partir do quadril; `k` é a força (0,6 no sol). Vale para o corpo inteiro. Com a cena espelhada, a luz espelha junto.
- **Mãos:** `maoP` (perto) e `maoL` (longe): 0 punho fechado, 1 aberta. A palma só vira para nós com a mão erguida.
- **Lampião:** `lampiao = true` segura na mão de longe. Testado em pé, de frente e andando; correndo, fazer prova antes.

## Pescador com o acabamento novo (aprovado em 24/12/2026)
Exemplo: `exemplo-pescador2\`: espera no barco, ouve os passos, reconhece, ri; depois o encontro com os dois acenando. Quadros em `ficha_pescador2.png`.
- **`pescador2.hpp`:** `barco5()` desenha barco e pescador juntos; `pescadorVivo(t, ang)` já traz respiração, vela, e barba e chapéu atrasados pelo balanço do barco (`ang` = giro do barco em graus). Cena nova usa este; `barco4()` fica para as cenas já feitas.
- **Tamanho:** mesma escala da menina: ampliar os dois pelo mesmo número e usar o mesmo `GROSSO`. Ele olha para a esquerda; para a direita, espelhar.
- **Rosto:** `feliz` vai de 0 a 1 (acima de 0,85 os olhos viram arco), `boca` é o sorriso, `abre` a boca, `sobE`/`sobD` sobem as sobrancelhas. `giroE`/`giroD` positivos levantam a ponta de dentro (surpresa, ternura); negativos deixam ele bravo.
- **Mãos:** `aceno` 0 = mão na borda, 1 = no alto; `onda` e `pulso` balançam, com o pulso atrasado. A outra mão fica sempre no mastro.
- **Dois em cena:** com o sol entre eles, `lz.x` negativo nele e positivo nela.
- **Sem cílio:** o olho é o da menina com `cilio = 0`. Usar o mesmo em outro personagem adulto.

## Cenário 3D com personagem 2D (aprovado em 24/12/2026)
Exemplo completo em `exemplo-farol3d\` (quadros em `ficha_3d.png`). O three.js faz o cenário e a câmera, no traço do estilo; o C++ desenha a menina, o barco, a luz e a legenda por cima.
- **Precisa de:** Node, Chrome, three e playwright. Na primeira vez, `npm install` em `exemplo-farol3d\tres\` (só com o "sim" do usuário).
- **Quando usar:** a câmera precisa dar a volta, subir ou se afastar muito num lugar com volume (torre, varanda, rua). Câmera reta, pan ou zoom: C++ 2D, que é mais rápido.
- **Como começar:** copiar `exemplo-farol3d\` para o projeto e `biblioteca-cpp\*.hpp` para a `biblioteca\` dele. Cenário, câmera e trajetos: `tres\cena.js`. Atuação: `cenas\`. Peças comuns: `biblioteca\cena21.hpp`.
- **Ordem:** `python -X utf8 tres/roda.py 0,48,120` (poucos quadros) → `render_cpp.py prova` → acertar → `roda.py` inteiro → `render_cpp.py final`. Mudou só o desenho: não precisa refazer o 3D.
- **Mudou duração ou cortes:** acertar juntos `DUR` e `CORTE` em `cena.js`, `C[]` em `em()`, `INI` e o deslocamento de quadro (`q.n + …`) de cada cena e o `plano.json`. Tamanho fixo no exemplo: 1080×1920 a 24 fps.
- **Camadas:** `fundo` (atrás dela), `frente` (o que passa na frente dela: grade, telhado), `meio` (o que tapa o barco). Mão na grade é desenhada por último, e só quando a grade já está de frente para a câmera.
- **Personagem que entra pela lateral:** deixar a `frente` escondê-la. Ligar o desenho num segundo fixo faz ela surgir de repente.
- **Luz forte apontada para a câmera:** reduzir, senão apaga o desenho.
- **Peso:** 21 s dão cerca de 10 GB de quadros crus em `_3d\`. Depois de aprovado, pode apagar.

## Ainda não existe
Pescador em pé, andando ou fora do barco. Perfil total e multidão. Desenhar quando a cena pedir.

## Versões
Cena feita com a versão de antes compila com a biblioteca nova. `nina.hpp`, `nina_corpo.hpp` e `barco4()` ficam para essas cenas; cena nova usa `nina2.hpp`, `nina_corpo2.hpp` e `pescador2.hpp`.
