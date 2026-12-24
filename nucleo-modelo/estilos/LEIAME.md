# Estilos prontos (neutros: servem a qualquer canal)

| Estilo | Visual | Combina com | Situação |
|---|---|---|---|
| `tinta-de-madrugada` | nanquim áspero, fundo pintado azul-acinzentado, 12 desenhos por segundo, humor seco | cena curta de personagem, noite, silêncio, piada de olhar | aprovado em 22/12/2026 |
| `contorno-coral` | linha preta firme, pele coral com pontinhos laranja, céu coral contra mar azul, noite azul com luz quente | história curta narrada com legenda, aventura, emoção, fato histórico | aprovado em 23/12/2026 (v2: câmera que voa); v3 em 24/12/2026: menina que atua melhor, de costas, cenário 3D com personagem 2D (`exemplo-farol3d\`), corpo inteiro no mesmo acabamento do close (`exemplo-corpo2\`) e pescador no barco (`exemplo-pescador2\`) |

Cada pasta tem `estilo.md` (os números), `quadro_estilo.png`, `ficha.png` (6 expressões), `biblioteca-cpp\` e `exemplo\` (cenas do teste aprovado).

**Usar num vídeo:** `render_cpp.py nova <projeto>` e copiar `biblioteca-cpp\*.hpp` para `<projeto>\biblioteca\`. Tamanho e fps são os do canal. Os personagens daqui são só exemplo: o estilo é o traço, a cor, a luz e o ritmo. Fonte, cor de destaque e legenda vêm do perfil do canal.

**Rodar o exemplo:** copiar `exemplo\` para fora daqui, com a `biblioteca-cpp\` dentro como `biblioteca\`, e `render_cpp.py prova`.
