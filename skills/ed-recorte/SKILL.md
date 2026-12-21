---
name: ed-recorte
description: "Recorta a pessoa (e a cadeira) do vídeo para os elementos passarem atrás dela, monta o fundo de estúdio quando o mapa pede, e faz os recortes 2.5D de fotos-chave. No primeiro vídeo compara métodos e fica com o melhor. Use em /ed-recorte, após a ed-assets."
---

# ed-recorte

Gera a máscara (alfa) só onde o mapa precisa. A parte mais pesada e a que mais pode dar errado.

- **Lê:** corte aprovado, `precisa_recorte`, `fundo`, itens 2.5D do mapa, rastreio de mãos, `_nucleo\exemplos\video2\` (método testado).
- **Escreve:** `_CLAUDE\recorte\` (frente com alfa em WebM VP9 ou PNG, máscara, fundo), bloco `recorte`.
- **Próximo passo:** `/ed-animar`

`precisa_recorte = não` e nenhum 2.5D: marque `nao_precisa` e siga.

## Métodos disponíveis
**Escolha do tipo `rosto` (comparada com profundidade + placa e com RVM sozinho): RVM (pessoa) + SAM 2 (cadeira)**, pelo `scripts\recortar_rvm_sam.py`. Acabamento que funcionou: fechamento morfológico só em pixel escuro; veto pela placa do quarto vazio; descontaminação de cor na borda. Peça ao usuário para gravar **5–8 s de quarto vazio** no começo (melhora a placa). Os métodos abaixo ficam de reserva e para comparação.
1. **Profundidade + filtro guiado + placa do fundo vazio** (vídeo de webcam 2, testado). Ponto fraco: bordas das mãos em movimento rápido, manchas claras perto do antebraço.
2. **Matting de vídeo** (Robust Video Matting ou o melhor atual: pesquise): feito para pessoas, com memória entre quadros.
3. **SAM 2.1 small** (`<ESTUDIO>\_nucleo\modelos\sam2\`): corrige um trecho difícil com um clique; segue uma pessoa entre várias.
4. **rembg** (`isnet-general-use`; BEN2 nas capas): fotos paradas e 2.5D.

## Primeira vez (vídeo): comparação
Já feita para o tipo `rosto` (ver acima). Repetir só num tipo novo ou se o resultado piorar.
3 trechos de ~2 s do próprio vídeo (parado, mãos rápidas, braços abertos), os métodos 1 e 2, **folha de comparação** sobre fundo amarelo liso, lado a lado. Recomende; o usuário escolhe. Anote a escolha e o tempo por segundo de vídeo no `montagem.md` do núcleo e aqui. Modelo novo: explicar e pedir o "sim".

## Ofício
- Só os trechos do corte, na resolução da fonte, na taxa de saída.
- Bordas suaves; **conferir as mãos em todo gesto marcado**.
- Buracos em braços abertos: fechamento morfológico maior nesses trechos.
- **Estabilidade:** suavizar no tempo, sem atrasar. Máscara tremendo parece bug.
- Cadeira faz parte da pessoa se o encosto aparece atrás.
- **Estúdio:** fundo da identidade com luz de recorte (rim light) na cor do canal, sutil; sombra suave atrás.
- **2.5D (fotos):** recorte do primeiro plano + preenchimento do fundo (inpaint); se o recorte rasgar pessoas ou máquinas, desistir naquela foto e avisar.
- **Checagem:** 1 quadro por segundo sobre amarelo liso; procurar halos, manchas, buracos; corrigir antes de seguir.

## Resumo
Método, tempo de processamento, trechos difíceis e como ficaram (com a folha). Marque `concluido`. Correção pedida no rascunho: voltar só ao trecho citado.

## Regras
- Em segundo plano; uma tarefa de GPU por vez. Nunca mexer nas imagens originais.
- Antes de começar, leia `<ESTUDIO>\_nucleo\regras-comuns.md` (uma vez por sessão; `<ESTUDIO>` é o caminho em `~/.claude/fluxo-editar.json`; sem ele, pare e peça o `/editar`, que configura).
