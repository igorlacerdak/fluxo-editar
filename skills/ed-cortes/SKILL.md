---
name: ed-cortes
description: "Faz o primeiro corte de um vídeo do usuário: no tipo rosto, escolhe takes e tira pausas, erros e notas sem cortar gestos; no tipo corte, escolhe os melhores trechos do vídeo longo e monta a base. Entrega um rascunho rápido em 540p. Use em /ed-cortes, após a ed-preparar."
---

# ed-cortes

O corte limpo: o que fica e o que sai. Sem zoom, animação ou som extra. É a primeira revisão do usuário.

- **Lê:** `frases.txt`, notas, gestos/rostos, perfil `estilo-cortes.md`, `_nucleo\oficio\etapa-cortes.md`, `canal.md` (regras do tipo `corte`).
- **Escreve:** bloco `cortes` (segmentos no tempo da fonte), `marcadores`, rascunho `Renders\<projeto>_corte_v01.mp4` (960×540 ou 540×960, 30 fps).
- **Próximo passo:** `/ed-mapa`

Se `preparar` não estiver `concluido`, pare e sugira terminá-la.

## Comum
- **Leia e decida por frase.** O arquivo por palavra só por script, para um trecho.
- **Corta entre ideias e takes, nunca no meio da frase.**
- **Pausas:** o ar e a folga são do perfil (ex.: ~0,2 s de ar, ~0,1 s de folga).
- **Hesitações:** corta só a isolada por silêncio dos dois lados e longa; a colada fica e é marcada.
- **Na dúvida, não corta e marca.**

## rosto
- **Takes:** frases repetidas, recomeços, "pera", "de novo". Ordem de escolha: (1) a nota de edição; (2) o último take completo; (3) um anterior limpo, se o último tropeçou. Antes de descartar uma frase como incompleta, procure um take que a transcrição tenha perdido. Dois bons: escolha um e marque o outro.
- **Início do trecho = início da fala** + folga, nunca o gesto que vem antes: ~1 s de gesto antes de falar incomoda. O `bordas.py` só estende o início por gesto até ~0,3 s.
- **Gestos mandam no corte:** pausa com gesto marcado **não é cortada** (salvo a pausa longa que o perfil manda cortar); nunca cortar no meio de um gesto; frases em que o usuário descreve a edição ("vou abrir aqui") **ficam** — são o roteiro das interações.
- **Notas de edição:** o trecho inteiro sai; o pedido vai para a etapa certa.
- Ordem: a gravada. Reordenar só como sugestão forte.

## corte
- **Escolher trechos:** pelo `canal.md` (ex.: "cortes de trechos que já performaram", 38–45 s por Short). Para cada candidato: gancho no primeiro segundo (a frase concreta mais forte), uma ideia completa, final que fecha ou faz loop. Proponha 3–5 candidatos numerados (`c01`…) com o texto de abertura e a duração; o usuário escolhe.
- **Base de cada trecho** (`edit.json`: keep/fix/drop): corta pausas, bipa palavrão, junta ideias sem mudar o sentido do que a pessoa disse.
- **Crédito ao canal de origem** anotado em `fontes.json`.
- Teaser no início só se não entregar o desfecho.

## Bordas (script)
O Claude dá início e fim aproximados; o script ajusta pela **energia do áudio**, aplica a folga, respeita gestos e arredonda para quadro (`tempo.py`). Energia colada na borda sem palavra: mantém e marca.
**Palavra esticada pelo WhisperX:** fim original bem depois do fim aparado (ex.: "Cortar" 33,58 → 36,14) pode esconder a mesma palavra dita de novo no take seguinte (ele juntou as duas). Conferir a energia nesse buraco antes de colar o segmento de cima; senão a palavra sai duas vezes.

## Marcadores
`duvida_take`, `hesitacao`, `nota`, `sugestao`, `alerta`, `gesto`. No tempo da fonte. No rascunho, faixa pequena no canto (id + tipo), para o usuário citar.

## Scripts (núcleo)
| Script | Faz | Armadilhas |
|---|---|---|
| `bordas.py` | bordas por energia + folga + gestos | comer sílaba; cortar gesto |
| `rascunho_corte.py` | junta os segmentos em 540p 30 fps, crossfade de áudio de 2 quadros, marcadores desenhados | estalo nas junções; 60 → 30 fps com o tempo certo |
| `base_corte.py` | tipo `corte`: keep/fix/drop + bipe (escrever no primeiro vídeo `corte`) | bipe deslocado; corte no meio da palavra |

## Entrega e revisão
- Resumo: duração da fonte → do corte, marcadores por tipo, o que importa, o caminho. Marque `aguardando_aprovacao`.
- Revisão pelo **tempo do rascunho** ou pelo id; converter para o tempo da fonte; ajustar só o pedido; `_v02`.
- Anote aprendizados.
- **Aprovado:** o corte trava. Se mudar depois do mapa, avisar o que precisa ser revisto.

## Regras
- Nunca sobrescrever um rascunho. Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
