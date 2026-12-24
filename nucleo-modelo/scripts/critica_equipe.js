export const meta = {
  name: 'critica-equipe',
  description: '4 críticos olham as cenas fortes, 1 olha cada bloco simples e um conferente derruba o que não for real',
  phases: [{ title: 'Criticar' }, { title: 'Conferir' }],
}
// args = material.json do critica_preparar.py + { historia, aprovado, estilo, referencias: [caminhos], grafico, ritmo, rodada: 1 ou 2 }
const m = args
for (const k of ['video', 'pasta', 'quadros', 'fps', 'blocos', 'historia', 'rodada']) if (!m || !m[k]) throw new Error('falta em args: ' + k)
if (m.rodada > 2) throw new Error('máximo de 2 rodadas: agora quem decide é o usuário')
const ultima = m.rodada === 2
const comum = `Rascunho de vídeo animado, desenhado por código (${m.duracao} s, ${m.fps} quadros por segundo). Só LEITURA: não edite nada; arquivo temporário só na pasta temporária.
História e intenção: ${m.historia}
Contexto: ${m.pasta}/geral.jpg mostra o vídeo todo em poucos quadros. Vídeo: ${m.video}.
Quadros soltos: ${m.pasta}/q/q_00001.jpg a q_${String(m.quadros).padStart(5, '0')}.jpg (quadro = segundos * ${m.fps} + 1).
${m.grafico ? `Gráfico de movimento: ${m.grafico}.\n` : ''}${m.estilo ? `Regras do estilo: ${m.estilo}\n` : ''}${(m.referencias || []).length ? `Referência do nível desejado: ${m.referencias.join(', ')}\n` : ''}${m.ritmo ? `Ritmo pedido pelo canal (vence a referência): ${m.ritmo}\n` : ''}Já aprovado pelo dono, não peça para trocar: ${m.aprovado || 'personagens, paleta e estilo do desenho'}.`
const trecho = b => `SUA PARTE: cenas ${b.cenas.join('; ')} (quadros ${b.quadros.join(', ')}). Não critique o que está fora dela, só a emenda com as vizinhas.
Folhas em ${m.pasta}: ${b.folhas.join('; ')}.
${b.suspeitas.length ? `Um programa já mediu todos os quadros e marcou estas suspeitas (folhas: ${m.triagem.join(', ')}):\n- ${b.suspeitas.join('\n- ')}\nSuspeita não é defeito: raio, luz que falha e gesto rápido podem ser de propósito. Julgue as que cabem à sua especialidade.` : 'O programa de medida não marcou suspeita aqui.'}
O programa NÃO vê anatomia, partes soltas, corpo cortado no quadro, expressão, luz errada nem história: procure isso você mesmo, com zoom.`
const modo = max => `Comece pelas folhas. Depois abra só os quadros que precisar, com zoom; para ver movimento, junte 6 a 12 quadros seguidos numa folha com ffmpeg em vez de abrir um por um. Procure ficar em até 20 imagens, mas nunca afirme o que não viu de perto.
${ultima ? 'Esta é a ÚLTIMA rodada, só sobre o que foi corrigido: aponte o que um espectador notaria em velocidade normal e que se conserta com ajuste pontual, inclusive defeito novo criado pelo conserto.' : 'Foque no que atrapalha a animação ficar fluida, clara e bonita.'}
No máximo ${max} achados, do pior para o menor, cada um com quadros exatos, o que se vê e o conserto com números. Não elogie para agradar nem invente defeito para completar: lista curta ou vazia é resposta válida. O que não deu para ver, diga que não viu.`
const F = { type: 'object', required: ['nota', 'achados'], properties: { nota: { type: 'number', description: '0 a 10 perante a referência ou, sem ela, perante um canal profissional' }, achados: { type: 'array', items: { type: 'object', required: ['quadros', 'defeito', 'conserto', 'gravidade'], properties: { quadros: { type: 'string' }, defeito: { type: 'string' }, conserto: { type: 'string' }, gravidade: { enum: ['alta', 'media', 'baixa'] } } } } } }
const V = { type: 'object', required: ['vereditos'], properties: { vereditos: { type: 'array', items: { type: 'object', required: ['n', 'real', 'repetido', 'nota'], properties: { n: { type: 'number' }, real: { type: 'boolean' }, repetido: { type: 'boolean', description: 'true se outro achado de n menor já diz o mesmo' }, nota: { type: 'string', description: 'até 40 palavras: o que confirma ou derruba, e se o conserto faz sentido' } } } } } }
const L = [
  ['diretor', 'Você é um diretor de animação muito chato: tempo, peso, antecipação, sobreposição, clareza de cada plano, ritmo, o que parece amador.'],
  ['camera', 'Você é especialista em câmera e fluidez: trancos, saltos entre quadros, paradas, freadas, emendas entre cenas, borrão, trechos sem assunto, elementos que pulam ou somem.'],
  ['desenho-atuacao', 'Você é especialista em desenho, luz e atuação: anatomia, mãos e braços, partes soltas, corpo cortado no quadro, expressão que não se lê em meio segundo, luz incoerente.'],
  ['publico', 'Você vê no celular, sem som, pela primeira vez: o que não se entende, onde dá vontade de passar, continuidade da história, legenda ilegível ou em cima do que importa.'],
]
const UM = 'Você é um diretor de animação muito chato e olha sozinho este bloco: movimento e tempo, anatomia e partes soltas, expressão, luz, enquadramento, legenda e se a cena se entende.'
const T = m.blocos.flatMap(b => b.modo === 'equipe' ? L.map(([k, p]) => ({ quem: k, p, b, max: ultima ? 5 : 7 })) : [{ quem: b.nome, p: UM, b, max: 5 }])
log(`${T.length} críticos e 1 conferente`)
phase('Criticar')
const r = await parallel(T.map(t => () => agent([t.p, comum, trecho(t.b), modo(t.max)].join('\n\n'), { label: t.quem, phase: 'Criticar', schema: F })))
const faltou = T.filter((_, i) => !r[i]).map(t => t.quem), notas = T.map((t, i) => [t.quem, r[i] ? r[i].nota : null])
if (faltou.length) log('Sem resposta de: ' + faltou.join(', '))
const todos = r.flatMap((x, i) => x ? x.achados.map(a => ({ quem: T[i].quem, ...a })) : []).map((a, n) => ({ n, ...a }))
if (!todos.length) return { notas, faltou, achados: [], derrubados: [] }
phase('Conferir')
const v = await agent(`Confira nos quadros se cada achado é real e visível em velocidade normal. Tente derrubar cada um; na dúvida, diga o que falta ver. Dê um veredito para todos os ${todos.length}. Abra só os quadros citados e os vizinhos, juntando seguidos numa folha. Achados:\n${JSON.stringify(todos)}\n\n${comum}`, { label: 'conferente', phase: 'Conferir', schema: V })
const com = todos.map(a => ({ ...a, veredito: (v && v.vereditos.find(q => q.n === a.n)) || null }))
const ordem = { alta: 0, media: 1, baixa: 2 }
return { notas, faltou, achados: com.filter(a => !a.veredito || (a.veredito.real && !a.veredito.repetido)).sort((a, b) => ordem[a.gravidade] - ordem[b.gravidade]), derrubados: com.filter(a => a.veredito && !a.veredito.real).map(a => ({ n: a.n, defeito: a.defeito.slice(0, 120), porque: a.veredito.nota })) }
