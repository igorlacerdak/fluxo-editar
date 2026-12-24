// Cenário 3D do farol no traço "contorno coral". Entrega ao C++: o fundo, o que passa na frente da menina e a posição dela em cada quadro.
import * as THREE from 'three';
const W = 1080, H = 1920, SS = 2, FPS = 24, DUR = 21, PI = Math.PI, FOV = 40;
const lim = (x, a = 0, b = 1) => Math.min(b, Math.max(a, x)), mix = (a, b, u) => a + (b - a) * u;
const suave = x => { x = lim(x); return x * x * x * (10 + x * (-15 + 6 * x)); };
const gesto = (t, i, d, p) => { const x = (t - i) / d, s = suave(x); return x < .8 ? s : s + p * Math.exp(-2.2 * (x - .8)) * Math.sin(PI * (x - .8) / .7); };
let sem = 7; const rnd = (a = 0, b = 1) => { sem = (sem * 16807) % 2147483647; return a + (b - a) * sem / 2147483647; };
const V = (x, y, z) => new THREE.Vector3(x, y, z), cor = h => { const c = new THREE.Color(); c.setHex(h, THREE.LinearSRGBColorSpace); return c; };
THREE.ColorManagement.enabled = false;

const R = new THREE.WebGLRenderer({ antialias: false, preserveDrawingBuffer: true }); R.outputColorSpace = THREE.LinearSRGBColorSpace; R.autoClear = false; R.setSize(W, H, false);
document.body.appendChild(R.domElement); R.domElement.style.height = '96vh';
const cena = new THREE.Scene(), cam = new THREE.PerspectiveCamera(FOV, W / H, .15, 900);

// ---- personagem e barco no mundo
const DECK = 8, ESC = .00094, NINA = V(0, DECK + 1100 * ESC, .98), MAR = -.9;
const CORTE = [0, 4.75, 7.625, 10.625], D0 = 9.32;   // D0: a atuação do trecho aprovado começa aqui
const pol = (az, r, y) => V(r * Math.sin(az * PI / 180), y, r * Math.cos(az * PI / 180));
const rota = t => { if (t < CORTE[3]) return pol(-36 + .5 * (t - 7.6), 20.9 - .25 * (t - 7.6), MAR - .02); const u = suave((t - 14.6) / 4.8), a = mix(-104, -84, u); return pol(a, mix(16.5, 8.7, u), MAR - .05); };
const ergue = t => gesto(t, 2.98, .42, .065), prepara = t => suave((t - 2.52) / .36) * (1 - suave((t - 2.96) / .2));
const mao = t => t < CORTE[3] ? [288 + 4 * Math.sin(t * 1.3), 566 + 5 * Math.sin(t * 1.7) - 30 * suave((t - 6.06) / .14) * (1 - suave((t - 6.3) / .4))] : maoD(t - D0);
const maoD = t => { const s = ergue(t), a = prepara(t), triste = 1 - suave((t - 2.0) / .5); return [286 + 84 * s + 74 * Math.sin(PI * lim(s)) - 22 * a + 5 * Math.sin(t * 1.3), 556 - 742 * s + 52 * a + 22 * triste + 7 * Math.sin(t * 1.9) * s]; };
// brasa quase apagada; pega no alto do gesto: estala, falha um instante e firma
const chama = t => t < CORTE[3] ? .07 : chamaD(t - D0), chamaD = t => { let v = .07 + .03 * Math.sin(t * 11) * Math.sin(t * 5.3); v = mix(v, .62, suave((t - 3.24) / .05)); v = mix(v, .26, suave((t - 3.31) / .05)); v = mix(v, 1.16, suave((t - 3.38) / .12)); return mix(v, 1, suave((t - 3.52) / .4)); };
const passo = (t, v, ...ps) => { for (const [i, d, dv, f = suave] of ps) v += dv * f((t - i) / d); return v; };
const acesa = t => t < 5.75 ? 1 : t < 5.87 ? .25 : t < 6.0 ? .9 : t < 6.09 ? .15 : t < 6.2 ? .6 : 0;
function camera(t) {
  let f = 40, rol = 0, az; const alvo = V(0, 0, 0), dir = a => V(Math.cos(a), 0, -Math.sin(a));
  if (t < CORTE[1]) { const u = t * .86; az = passo(u, 208 + 1.5 * u, [-1.0, 4.75, -238]) * PI / 180; const r = Math.exp(passo(u, Math.log(19), [.4, 3.2, Math.log(2.85 / 19)])), y = passo(u, .5, [-.6, 4.1, 8.55]), k = suave((u - .35) / 2.6), kc = suave((u - .9) / 2.7);
    cam.position.set(r * Math.sin(az), y, r * Math.cos(az) + NINA.z * kc); alvo.set(0, 5.6, 0).lerp(NINA.clone().add(V(0, -.09, 0)).addScaledVector(dir(az), .06), k); rol = passo(u, 5, [0, 3.4, -5]); }
  else if (t < CORTE[2]) { const u = (t - 4.75) / 2.875, s = suave((t - 6.02) / .5); az = (-12 - 7 * u) * PI / 180; const r = mix(2.12, 1.98, u) - .20 * s; cam.position.set(r * Math.sin(az), 9.02, NINA.z + r * Math.cos(az)); alvo.copy(NINA).add(V(0, -.06, 0)).addScaledVector(dir(az), .04); rol = 1.2 - 1.6 * u - 1.6 * s; }
  else if (t < CORTE[3]) { const u = (t - 7.625) / 3; f = 50; az = mix(128, 124, u) * PI / 180; const r = mix(1.74, 1.60, suave(u)); cam.position.set(r * Math.sin(az), 9.42 - .05 * u, NINA.z + r * Math.cos(az)); alvo.copy(NINA).add(V(0, -.02 - .02 * u, 0)).addScaledVector(dir(az), -.205); rol = 1.4 - 1.2 * u; }
  else { const T = t - D0, k = suave((t - 14.75) / 2.7), kr = suave((t - 14.2) / 3.7); az = passo(T, -17 - 1.6 * Math.min(T, 6) - .35 * Math.max(0, T - 6), [.1, 2.6, -13], [2.9, 2.6, -7], [4.9, 3.8, -25]) * PI / 180;
    const r = Math.exp(mix(passo(T, Math.log(3.75) - .012 * T, [.05, 2.0, Math.log(1.86 / 3.75)], [2.80, .95, Math.log(2.62 / 1.86)], [4.15, 1.7, Math.log(2.95 / 2.62)]), Math.log(27.5 - .22 * (t - 17)), kr)), perto = suave((T - .05) / 2) * (1 - suave((T - 2.8) / .95)), alto = suave((T - 2.85) / .8), di = dir(az);
    cam.position.set(r * Math.sin(az), mix(8.95 - .22 * alto + .10 * perto, 3.7, k), NINA.z * (1 - k) + r * Math.cos(az));
    alvo.copy(NINA).add(V(0, mix(mix(-.16, -.05, perto), -.01, alto), 0)).addScaledVector(di, mix(mix(.03, .05, perto), .03, alto) - .05 * suave((T - 4.2) / 1.2)).lerp(V(0, 3.5, 0).addScaledVector(di, -1.5), k); alvo.y += 1.2 * Math.sin(PI * k); rol = passo(T, 1.6, [0, 2.4, -2.6], [2.75, .7, 3.0], [4.0, 2, -1.2], [5.2, 1.5, -3], [6.6, 1.9, 2.6]); }
  if (cam.fov !== f) { cam.fov = f; cam.updateProjectionMatrix(); } cam.up.set(0, 1, 0); cam.lookAt(alvo); cam.rotateZ((rol + .4 * Math.sin(t * 1.3)) * PI / 180); cam.updateMatrixWorld(); return az;
}
const px = p => { const d = -p.clone().applyMatrix4(cam.matrixWorldInverse).z, q = p.clone().project(cam); return [(q.x + 1) / 2 * W, (1 - q.y) / 2 * H, H / (2 * Math.tan(cam.fov * PI / 360) * d), d]; };
const eixoX = () => V(1, 0, 0).applyQuaternion(cam.quaternion), eixoY = () => V(0, 1, 0).applyQuaternion(cam.quaternion);
const lampiao = t => { const m = mao(t); return NINA.clone().addScaledVector(eixoX(), m[0] * ESC).addScaledVector(eixoY(), -(m[1] + 180) * ESC); };

// ---- material: cor chapada, uma sombra seca, noite multiplicada e cor de volta perto do lampião (igual ao clima() do C++)
const G = { lua: { value: V(-.62, .42, -.45).normalize() }, lamp: { value: V(0, 9, 1) }, forca: { value: 1 }, t: { value: 0 } }; let proxId = 1;
const VERT = `out vec3 vN, vP; out vec2 vU; out float vD; void main(){ vU = uv; mat4 M = modelMatrix;
#ifdef USE_INSTANCING
 M = M * instanceMatrix;
#endif
 vN = normalize(mat3(M) * normal); vec4 p = M * vec4(position, 1.); vP = p.xyz; vec4 v = viewMatrix * p; vD = -v.z; gl_Position = projectionMatrix * v; }`;
const RUIDO = `float h2(vec2 p){ return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); } float ru(vec2 p){ vec2 i = floor(p), f = fract(p); f = f*f*(3.-2.*f); return mix(mix(h2(i), h2(i+vec2(1,0)), f.x), mix(h2(i+vec2(0,1)), h2(i+vec2(1,1)), f.x), f.y); }`;
const LUZ = `uniform vec3 lamp; uniform float forca; vec3 clima(vec3 c, vec3 P){ float d = distance(P, lamp); float f = .95 * forca * exp(-2. * d * d / 12.) + .30 * forca * exp(-d / 5.); return c * mix(vec3(.435, .482, .749), vec3(1., .905, .72), clamp(f, 0., 1.)); }`;
function mat(c, o = {}) {
  return new THREE.ShaderMaterial({ glslVersion: THREE.GLSL3, side: o.lados ? THREE.DoubleSide : THREE.FrontSide, defines: o.mapa ? { MAPA: 1 } : {},
    uniforms: { base: { value: cor(c) }, sombra: { value: o.sombra ?? .55 }, mapa: { value: o.mapa || null }, id: { value: o.id ?? proxId++ }, longe: { value: o.longe ?? 0 }, emite: { value: o.emite ?? 0 }, corte: { value: o.corte ?? -.05 }, ...G }, vertexShader: VERT,
    fragmentShader: `in vec3 vN, vP; in vec2 vU; in float vD; layout(location=0) out vec4 oC; layout(location=1) out vec4 oD; uniform vec3 base, lua; uniform sampler2D mapa; uniform float id, sombra, longe, emite, corte; ${LUZ}
    void main(){ vec3 c = base; 
    #ifdef MAPA
     c = texture(mapa, vU).rgb;
    #endif
     vec3 N = normalize(vN); if (!gl_FrontFacing) N = -N; float s = dot(N, lua) < corte ? 1. : 0.; vec3 L = normalize(lamp - vP); float pl = exp(-distance(lamp, vP) / 2.2) * forca; s *= 1. - .8 * smoothstep(.15, .35, pl * max(0., dot(N, L)));
     c = mix(c, c * vec3(.42, .36, .66), sombra * s); c = mix(clima(c, vP), base, emite); c = mix(c, vec3(.13, .19, .40), longe); oC = vec4(c, 1.); oD = vec4(id, vD, 0., 1.); }` });
}
function tela(w, h, f) { const c = document.createElement('canvas'); c.width = w; c.height = h; const g = c.getContext('2d'); f(g); const t = new THREE.CanvasTexture(c); t.colorSpace = THREE.NoColorSpace; t.wrapS = t.wrapT = THREE.RepeatWrapping; t.anisotropy = 16; t.generateMipmaps = true; return t; }
function tracos(g, w, h, n, ang, L, gr, c = '#17131c') { g.lineCap = 'round'; g.strokeStyle = c; for (let i = 0; i < n; i++) { const x = rnd(0, w), y = rnd(0, h), a = (ang + rnd(-14, 14)) * PI / 180, l = L * rnd(.5, 1.3); for (const dx of [0, w, -w]) { g.lineWidth = gr * rnd(.7, 1.1); g.beginPath(); g.moveTo(x + dx, y); g.quadraticCurveTo(x + dx + Math.cos(a) * l * .5 + 3, y + Math.sin(a) * l * .5, x + dx + Math.cos(a) * l, y + Math.sin(a) * l); g.stroke(); } } }
const poe = (geo, m, x = 0, y = 0, z = 0, pai = cena) => { const o = new THREE.Mesh(geo, m); o.position.set(x, y, z); pai.add(o); return o; };
const cil = (a, b, h, n = 96) => new THREE.CylinderGeometry(a, b, h, n, 1);

// ---- farol
const raio = y => mix(1.28, .8, lim(y / DECK));
const tTorre = tela(4096, 4096, g => { g.fillStyle = '#f6e7d2'; g.fillRect(0, 0, 4096, 4096); g.fillStyle = '#d9483f'; for (const [a, b] of [[.10, .27], [.44, .61], [.78, .94]]) { g.beginPath(); g.moveTo(0, a * 4096); for (let x = 0; x <= 4096; x += 64) g.lineTo(x, a * 4096 + 7 * Math.sin(x / 4096 * 2 * PI * 5)); for (let x = 4096; x >= 0; x -= 64) g.lineTo(x, b * 4096 + 7 * Math.sin(x / 4096 * 2 * PI * 4)); g.fill(); } tracos(g, 4096, 4096, 330, 90, 95, 10); });
poe(cil(raio(DECK), raio(0), DECK - .1), mat(0xffffff, { mapa: tTorre }), 0, DECK / 2 - .05);
const naTorre = (az, y, o, fora = 0) => { const r = raio(y) + fora; o.position.set(r * Math.sin(az), y, r * Math.cos(az)); o.rotation.set(-Math.atan(.48 / DECK), az, 0, 'YXZ'); cena.add(o); return o; };
function arco(w, h, prof) { const s = new THREE.Shape(); s.moveTo(-w / 2, 0); s.lineTo(w / 2, 0); s.lineTo(w / 2, h - w / 2); s.absarc(0, h - w / 2, w / 2, 0, PI); s.lineTo(-w / 2, 0); return new THREE.ExtrudeGeometry(s, { depth: prof, bevelEnabled: false, curveSegments: 20 }); }
for (const [az, y] of [[3.55, 3.2], [2.75, 5.0], [1.6, 6.1], [.25, 4.3], [5.6, 2.6], [5.35, 5.9]]) { const g = new THREE.Group(); poe(arco(.54, .86, .1), mat(0xf3e6c4), 0, -.09, -.03, g); poe(arco(.36, .66, .14), mat(0x2a2f58), 0, 0, -.03, g); poe(new THREE.BoxGeometry(.035, .62, .04), mat(0xf3e6c4), 0, .31, .11, g); naTorre(az, y, g, -.02); }
{ const g = new THREE.Group(); poe(arco(1.0, 1.75, .14), mat(0xf3e6c4), 0, 0, -.08, g); poe(arco(.76, 1.58, .2), mat(0x7a3a2a, { mapa: null }), 0, 0, -.08, g); for (const x of [-.13, .13]) poe(new THREE.BoxGeometry(.03, 1.3, .03), mat(0x4a2018), x, .66, .125, g); poe(new THREE.SphereGeometry(.05, 16, 12), mat(0xdba033), .26, .75, .16, g); naTorre(3.62, 0, g, .02); }
{ const g = new THREE.Group(); for (let i = 0; i < 3; i++) poe(new THREE.BoxGeometry(1.5 - i * .2, .13, .7 - i * .2), mat(0x9a7f86), 0, -.2 + i * .1, .25, g); naTorre(3.62, -.05, g, .1); }
// varanda, com friso baixo que esconde a barra do casaco
const FERRO = 0x4a3438, DR = 1.36;
poe(cil(1.0, .8, .34), mat(0xd9483f), 0, DECK - .33); poe(cil(DR, DR - .06, .17), mat(FERRO), 0, DECK - .085);
poe(new THREE.CylinderGeometry(DR - .02, DR - .02, .13, 96, 1, true), mat(0x6a4a4a, { lados: 1 }), 0, DECK + .065);
for (const y of [.27, .47]) { const o = poe(new THREE.TorusGeometry(DR - .05, y > .4 ? .024 : .013, 12, 120), mat(FERRO), 0, DECK + y); o.rotation.x = PI / 2; }
for (let i = 0; i < 26; i++) { const a = (i + .5) / 26 * 2 * PI; poe(cil(.015, .015, .47, 10), mat(FERRO), (DR - .05) * Math.sin(a), DECK + .235, (DR - .05) * Math.cos(a)); }
// sala da lâmpada
let vidro; const SALA = 1.72, SR = .62; poe(cil(SR + .06, SR + .06, .42), mat(0xf3e6c4), 0, DECK + .21); poe(cil(SR + .09, SR + .09, .06), mat(FERRO), 0, DECK + .43);
poe(cil(SR, SR, SALA - .4), vidro = mat(0x35477f, { sombra: .35 }), 0, DECK + .42 + (SALA - .4) / 2);
for (let i = 0; i < 10; i++) { const a = (i + .5) / 10 * 2 * PI; poe(new THREE.BoxGeometry(.05, SALA - .4, .05), mat(0x8a6e66), (SR + .01) * Math.sin(a), DECK + .42 + (SALA - .4) / 2, (SR + .01) * Math.cos(a)).rotation.y = a; }
{ const o = poe(new THREE.TorusGeometry(SR + .02, .025, 10, 96), mat(0x8a6e66), 0, DECK + 1.08); o.rotation.x = PI / 2; }
const tTelha = tela(2048, 512, g => { g.fillStyle = '#c23c38'; g.fillRect(0, 0, 2048, 512); g.strokeStyle = '#7d2230'; g.lineWidth = 9; for (let i = 0; i < 16; i++) { g.beginPath(); g.moveTo(i * 128 + 20, 0); g.lineTo(i * 128 + 20, 512); g.stroke(); } tracos(g, 2048, 512, 70, 90, 60, 7); });
poe(new THREE.ConeGeometry(1.0, 1.0, 96), mat(0xffffff, { mapa: tTelha }), 0, DECK + SALA + .52); poe(cil(1.02, .96, .09), mat(0x8f2a30), 0, DECK + SALA + .0);
poe(new THREE.SphereGeometry(.11, 24, 16), mat(0xdba033), 0, DECK + SALA + 1.07); poe(cil(.018, .018, .6, 10), mat(FERRO), 0, DECK + SALA + 1.4);

// ---- ilha e pedras: mesma pedra roxa, com tracinhos
const tPedra = tela(2048, 1024, g => { g.fillStyle = '#54406a'; g.fillRect(0, 0, 2048, 1024); for (let i = 0; i < 40; i++) { g.fillStyle = i % 2 ? 'rgba(110,84,134,.35)' : 'rgba(58,42,84,.35)'; g.beginPath(); g.ellipse(rnd(0, 2048), rnd(0, 1024), rnd(40, 150), rnd(16, 46), 0, 0, 7); g.fill(); } tracos(g, 2048, 1024, 210, 64, 58, 7); });
const ond = (a, s) => .5 * Math.sin(a * 3 + s) + .3 * Math.sin(a * 5 + s * 2.3) + .2 * Math.sin(a * 9 + s * 4.1);
function rocha(x, z, r, h, topo, s, m) { const pts = [], N = 96, K = 22, p = [], uv = [], ix = []; for (let j = 0; j <= K; j++) for (let i = 0; i <= N; i++) { const u = j / K, a = i / N * 2 * PI, pr = mix(1, topo, Math.pow(u, .75)), rr = r * pr * (1 + .13 * ond(a, s) * (1 - u * .6)) , y = h * Math.pow(Math.sin(u * PI / 2), .8) * (1 + .10 * ond(a * 2, s + 1) * (1 - u)); p.push(rr * Math.sin(a), y, rr * Math.cos(a)); uv.push(i / N * Math.max(1, Math.round(r / 2.2)), u * h / 2.2); }
  for (let j = 0; j < K; j++) for (let i = 0; i < N; i++) { const a = j * (N + 1) + i, b = a + N + 1; ix.push(a, a + 1, b, b, a + 1, b + 1); } const c = p.length / 3; p.push(0, h, 0); uv.push(.5, 1); for (let i = 0; i < N; i++) ix.push(K * (N + 1) + i, K * (N + 1) + i + 1, c);
  const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute(p, 3)); g.setAttribute('uv', new THREE.Float32BufferAttribute(uv, 2)); g.setIndex(ix); g.computeVertexNormals(); poe(g, m, x, MAR - .15, z); espuma(x, z, r, s); }
const espumas = []; function espuma(x, z, r, s) { espumas.push([x, z, r, s]); }
rocha(0, 0, 4.4, 1.08, .52, 1.2, mat(0xffffff, { mapa: tPedra, corte: .05 })); rocha(2.9, 1.9, 1.5, .8, .4, 3.3, mat(0xffffff, { mapa: tPedra, corte: .05 })); rocha(-3.6, -1.4, 1.3, 1.0, .35, 5.1, mat(0xffffff, { mapa: tPedra, corte: .05 }));
for (const [x, z, r, h] of [[-9.6, -9.6, 1.2, 1.7], [-5.2, -11.5, .8, .9], [8.6, -7.8, 1.5, 2.1], [11.5, -2.5, .9, 1.1], [7.2, 6.4, 1.0, 1.2], [-14, -7, 1.6, 2.2], [3.5, 14, .8, .8], [-2.0, -15.0, .7, .7], [-26, -13, 1.6, 1.8]]) rocha(x, z, r, h, .3, x + z, mat(0xffffff, { mapa: tPedra, corte: .05 }));
for (let i = 0; i < 13; i++) { const a = i / 13 * 2 * PI + rnd(-.12, .12), d = rnd(95, 150); rocha(d * Math.sin(a), d * Math.cos(a), rnd(9, 19), rnd(3, 9), .3, i, mat(0x3a3a70, { longe: .55, sombra: .3, id: 0 })); }

// ---- céu, lua, estrelas, mar: sem contorno (id 0)
const liso = (frag, o = {}) => new THREE.ShaderMaterial({ glslVersion: THREE.GLSL3, transparent: !!o.trans, depthWrite: !o.trans, side: o.side ?? THREE.DoubleSide, blending: o.soma ? THREE.AdditiveBlending : THREE.NormalBlending, uniforms: { ...G, olho: { value: cam.position }, ...(o.u || {}) }, vertexShader: o.vert || VERT, fragmentShader: `in vec3 vN, vP; in vec2 vU; in float vD; layout(location=0) out vec4 oC; layout(location=1) out vec4 oD; uniform vec3 olho; uniform float t; ${RUIDO} ${LUZ} ${frag}` });
const ceu = poe(new THREE.SphereGeometry(600, 64, 40), liso(`void main(){ vec3 d = normalize(vP - olho); float e = asin(clamp(d.y, -1., 1.)), a = atan(d.x, d.z); vec3 c = mix(vec3(.173,.247,.47), vec3(.07,.098,.212), smoothstep(-.02, .62, e)); vec2 q = vec2(a * 5., e * 22.); float n = ru(q) * .6 + ru(q * 2.1) * .3 + ru(q * 5.) * .1; c += (n - .5) * .05;
  float m = ru(vec2(a * 3.3 + 4., e * 15.)) * .62 + ru(vec2(a * 8. + 9., e * 34.)) * .38; c = mix(c, vec3(.18, .25, .47), .75 * smoothstep(.56, .70, m) * smoothstep(.0, .08, e) * (1. - smoothstep(.5, .8, e))); oC = vec4(c, 1.); oD = vec4(0., 800., 0., 1.); }`));
const LUA = V(.82, .20, -.50).normalize(); const lua = poe(new THREE.PlaneGeometry(190, 190), liso(`void main(){ float r = length(vU - .5) * 2.; float d = 1. - smoothstep(.225, .245, r); vec3 c = mix(vec3(.55, .62, .92), vec3(.95, .92, .84) - .05 * step(.55, ru(vU * 38.)), d); oC = vec4(c, max(d, .55 * pow(max(0., 1. - r), 2.2))); oD = vec4(0.); }`, { trans: 1 }));
{ const n = 900, o = new THREE.InstancedMesh(new THREE.CircleGeometry(1, 10), liso(`flat in float vS; void main(){ oC = vec4(1., .945, .81, .5 + .45 * sin(t * 3. + vS * 40.)); oD = vec4(0.); }`, { trans: 1, vert: `flat out float vS; ` + VERT.replace('vU = uv;', 'vU = uv; vS = fract(float(gl_InstanceID) * .618);') }), n), m = new THREE.Object3D(); for (let i = 0; i < n; i++) { const a = rnd(0, 2 * PI), e = Math.asin(rnd(.03, .95)); m.position.set(560 * Math.cos(e) * Math.sin(a), 560 * Math.sin(e), 560 * Math.cos(e) * Math.cos(a)); m.lookAt(0, 0, 0); m.scale.setScalar(rnd(.32, .85)); m.updateMatrix(); o.setMatrixAt(i, m.matrix); } o.frustumCulled = false; cena.add(o); }
{ const o = poe(new THREE.CircleGeometry(560, 160), liso(`void main(){ vec3 d = vP - olho; float a = -d.y / length(d); vec3 c = mix(vec3(.15,.225,.48), vec3(.055,.082,.19), smoothstep(0., .55, a)); vec2 q = vP.xz * vec2(.22, .22); c += (ru(q) * .6 + ru(q * 3.) * .4 - .5) * .045 * smoothstep(.0, .1, a); float l = exp(-length(vP.xz) / 7.) * forca; c += vec3(.42, .25, .08) * l * .55; oC = vec4(c, 1.); oD = vec4(0., vD, 0., 1.); }`), 0, MAR); o.rotation.x = -PI / 2; }
// riscos de luz: arcos virados para a câmera, espalhados de verdade no mar (é isto que dá o movimento de profundidade)
const ARCO = `float arco(vec2 u, float g){ float x = (u.x - .5) * 2., y = .28 + .5 * (1. - x * x), e = g * (1. - .75 * x * x); return smoothstep(e, e * .55, abs(u.y - y)) * step(abs(x), .97); }`;
const VRISCO = `out vec3 vN, vP; out vec2 vU; out float vD; flat out vec4 vK; uniform float t; void main(){ vU = uv; vec4 c = instanceMatrix * vec4(0., 0., 0., 1.); vec4 v = viewMatrix * c; float d = -v.z, s = instanceMatrix[0][0] * (.55 + d * .017); v.xy += position.xy * vec2(s, s * .26); vP = c.xyz; vN = vec3(0.); vD = d; vec4 l = viewMatrix * vec4(0., 9., 0., 1.); vK = vec4(fract(float(gl_InstanceID) * .618034), exp(-pow((v.x / d - l.x / -l.z) / .075, 2.)), d, 1.); gl_Position = projectionMatrix * v; }`;
{ const n = 9000, o = new THREE.InstancedMesh(new THREE.PlaneGeometry(1, 1), liso(`flat in vec4 vK; ${ARCO} void main(){ float q = .5 + .5 * sin(t * (1.6 + 2. * vK.x) + vK.x * 90.); float w = vK.y * forca; vec3 c = mix(vec3(.33, .42, .70), vec3(1., .875, .60), w); oC = vec4(c, arco(vU, .15) * (.24 + .66 * w) * q * smoothstep(130., 60., vK.z) * smoothstep(1.2, 3., vK.z)); oD = vec4(0.); }`, { trans: 1, vert: VRISCO }), n), m = new THREE.Object3D(); for (let i = 0; i < n; i++) { const a = rnd(0, 2 * PI), r = 4.6 + 110 * Math.pow(rnd(), 1.25); m.position.set(r * Math.sin(a), MAR + .02, r * Math.cos(a)); m.scale.setScalar(rnd(.5, 1.25)); m.updateMatrix(); o.setMatrixAt(i, m.matrix); } o.frustumCulled = false; o.renderOrder = 2; cena.add(o); }
{ const L = []; for (const [x, z, r, s] of espumas) { if (r > 6) continue; const n = Math.round(r * 9); for (let i = 0; i < n; i++) { const a = i / n * 2 * PI, rr = r * (1 + .13 * ond(a, s)) + .06; L.push([x + rr * Math.sin(a), z + rr * Math.cos(a)]); } } const o = new THREE.InstancedMesh(new THREE.PlaneGeometry(1, 1), liso(`flat in vec4 vK; ${ARCO} void main(){ vec3 c = clima(vec3(1., .93, .84), vP); oC = vec4(c * 1.15, .92 * arco(vU, .2)); oD = vec4(0.); }`, { trans: 1, vert: VRISCO.replace('vec4 v = viewMatrix * c;', 'c.y += .035 * sin(t * 3. + float(gl_InstanceID) * 1.7); vec4 v = viewMatrix * c;') }), L.length), m = new THREE.Object3D(); L.forEach(([x, z], i) => { m.position.set(x, MAR + .06, z); m.scale.setScalar(.8); m.updateMatrix(); o.setMatrixAt(i, m.matrix); }); o.frustumCulled = false; o.renderOrder = 3; cena.add(o); }

// ---- fachos do farol girando
const facho = () => { const g = new THREE.CylinderGeometry(1, .02, 1, 64, 1, true); g.translate(0, .5, 0); g.rotateX(PI / 2); const m = liso(`uniform float fo; void main(){ vec3 N = normalize(vN), D = normalize(olho - vP); float b = pow(abs(dot(N, D)), 3.2), v = vU.y; oC = vec4(vec3(1., .80, .46), fo * b * pow(1. - v, .8) * smoothstep(0., .02, v)); oD = vec4(0.); }`, { trans: 1, soma: 1, u: { fo: { value: 0 } } }); const o = new THREE.Mesh(g, m); o.frustumCulled = false; o.renderOrder = 5; cena.add(o); return { liga: (de, para, raio, fo) => { o.visible = fo > .003; o.position.copy(de); o.lookAt(para); o.scale.set(raio, raio, de.distanceTo(para)); m.uniforms.fo.value = fo; } }; };
const fA = facho(), fB = facho();

// ---- tinta: contorno preto onde o objeto muda; engrossa perto da câmera. Depois soma os instantes (desfoque de movimento)
const alvo = (w, h, n, tipo) => new THREE.WebGLRenderTarget(w, h, { count: n, type: tipo, magFilter: THREE.LinearFilter, minFilter: THREE.LinearFilter, depthBuffer: n === 2 && w > W, generateMipmaps: false });
const rtG = alvo(W * SS, H * SS, 2, THREE.HalfFloatType), rtT = alvo(W * SS, H * SS, 3, THREE.HalfFloatType), rtA = alvo(W, H, 3, THREE.FloatType), rtF = alvo(W, H, 1, THREE.UnsignedByteType); rtG.textures[1].magFilter = rtG.textures[1].minFilter = THREE.NearestFilter;
const orto = new THREE.OrthographicCamera(-1, 1, 1, -1, 0, 1), quad = new THREE.Mesh(new THREE.PlaneGeometry(2, 2)), cq = new THREE.Scene(); cq.add(quad);
const tq = (frag, u, o = {}) => new THREE.ShaderMaterial({ glslVersion: THREE.GLSL3, depthTest: false, depthWrite: false, ...o, uniforms: u, vertexShader: `out vec2 u; void main(){ u = uv; gl_Position = vec4(position.xy, 0., 1.); }`, fragmentShader: `in vec2 u; ${frag}` });
const mTinta = tq(`layout(location=0) out vec4 a; layout(location=1) out vec4 b; layout(location=2) out vec4 e; uniform sampler2D C, D; uniform vec2 px; uniform float corte, cb; uniform vec2 dl;
 float lar(float d){ return clamp(6.6 * pow(2. / d, .36), 2.1, 7.6); }
 void main(){ vec4 c = texture(C, u); vec2 m = texture(D, u).xy; float ink = 0., dm = m.y; for (int i = 0; i < 48; i++) { float r = (float(i / 16) + 1.) / 3., an = float(i % 16) * .3927 + r; vec2 s = texture(D, u + vec2(cos(an), sin(an)) * r * 7.6 * px).xy; if (abs(s.x - m.x) > .5) { float d = min(s.y, m.y); if (r * 7.6 < lar(d)) { ink = 1.; dm = min(dm, d); } } }
 vec3 k = c.rgb; if (ink < .5 && m.x > .5) { float w = lar(m.y); vec2 s = texture(D, u + dl * (w + 4.5) * px).xy; if (abs(s.x - m.x) > .5 && s.y > m.y + .25) k = mix(k, vec3(.60, .68, .98), .55); } k = mix(k, vec3(.09, .075, .11), ink); a = vec4(k, 1.); float f = (m.x > .5 || ink > .5) && dm < corte ? 1. : 0.; b = vec4(k * f, f); e = vec4((m.x > .5 || ink > .5) && dm < cb ? 1. : 0.); }`, { C: { value: rtG.textures[0] }, D: { value: rtG.textures[1] }, px: { value: new THREE.Vector2(1 / W / SS, 1 / H / SS) }, corte: { value: 0 }, cb: { value: 0 }, dl: { value: new THREE.Vector2(-.8, .6) } });
const mSoma = tq(`layout(location=0) out vec4 a; layout(location=1) out vec4 b; layout(location=2) out vec4 e; uniform sampler2D C, D, E; uniform float n; void main(){ a = texture(C, u) / n; b = texture(D, u) / n; e = texture(E, u) / n; }`, { E: { value: rtT.textures[2] }, C: { value: rtT.textures[0] }, D: { value: rtT.textures[1] }, n: { value: 1 } }, { transparent: true, blending: THREE.CustomBlending, blendSrc: THREE.OneFactor, blendDst: THREE.OneFactor, blendEquation: THREE.AddEquation, blendSrcAlpha: THREE.OneFactor, blendDstAlpha: THREE.OneFactor });
const mFim = tq(`out vec4 a; uniform sampler2D C; void main(){ a = texture(C, vec2(u.x, 1. - u.y)); }`, { C: { value: null } });
const passa = (m, rt) => { quad.material = m; R.setRenderTarget(rt); R.render(cq, orto); };
const estado = t => { const az = camera(t), A = acesa(t), sala = V(0, DECK + 1.1, 0), l3 = lampiao(t); G.t.value = t; if (t < 6.21) { G.lamp.value.set(0, DECK + 1.25, .35); G.forca.value = .85 * A; } else { G.lamp.value.copy(l3); G.forca.value = chama(t); }
  vidro.uniforms.base.value.copy(cor(0x35477f).lerp(cor(0xffdf86), A)); vidro.uniforms.emite.value = .95 * A; const g = t * 1.15 + 1.2, d = V(Math.sin(g), .02, Math.cos(g)), lo = 1.5 * A * suave((Math.hypot(cam.position.x, cam.position.z) - 5) / 5); const pc = cam.position.clone().sub(sala).normalize(), fr = x => 1 - .85 * suave((x - .45) / .45); fA.liga(sala, sala.clone().addScaledVector(d, 26), 3.0, lo * fr(pc.dot(d))); fB.liga(sala, sala.clone().addScaledVector(d, -26), 3.0, lo * fr(-pc.dot(d)));
  const p = px(NINA), b = px(rota(t)), l = px(l3), m = mao(t), sa = px(sala); let rel = ((az * 180 / PI + 540) % 360) - 180; return { p, b, l, m, rel, A, sa }; };
const segm = n => { const t = n / FPS, c0 = [...CORTE].reverse().find(c => t >= c - 1e-6), c1 = [...CORTE, DUR + 1].find(c => c > c0 + 1e-6); return m => Math.max(c0, Math.min(m / FPS, c1 - 1e-4)); };
const buf = new Uint8Array(W * H * 4);
window.quadro = async (n, sub = 0, manda = true) => { const sg = segm(n);
  if (!sub) { let L = 0; const v = [V(0, 9.4, 0), V(0, 7, 0), V(1.36, 8, 0), V(-1.36, 8, 0), V(0, 1, 0), NINA, ...[0, 1, 2, 3, 4, 5, 6, 7].map(i => V(1.34 * Math.sin(i * PI / 4), 8.3, 1.34 * Math.cos(i * PI / 4)))]; camera(sg(n - .28)); const a = v.map(px), qa = cam.quaternion.clone(); camera(sg(n + .28)); L = qa.angleTo(cam.quaternion) * 2637 * .8; v.map(px).forEach((q, i) => { if (a[i][3] > .3 && q[0] > -300 && q[0] < W + 300 && q[1] > -300 && q[1] < H + 300) L = Math.max(L, Math.hypot(q[0] - a[i][0], q[1] - a[i][1])); }); sub = Math.round(lim(L / 4, 2, 28)); }
  R.setRenderTarget(rtA); R.setClearColor(0, 0); R.clear();
  for (let s = 0; s < sub; s++) { const t = sg(n + (sub > 1 ? .55 * ((s + .5) / sub - .5) : 0)), e = estado(t); ceu.position.set(cam.position.x, 0, cam.position.z); lua.position.copy(cam.position).addScaledVector(LUA, 540); lua.quaternion.copy(cam.quaternion);
    R.setRenderTarget(rtG); R.setClearColor(0, 0); R.clear(); R.render(cena, cam); mTinta.uniforms.corte.value = e.p[3] - .02; mTinta.uniforms.cb.value = e.b[3] - .3; passa(mTinta, rtT); mSoma.uniforms.n.value = sub; passa(mSoma, rtA); }
  for (const [i, nome] of [[0, 'fundo'], [1, 'frente'], [2, 'meio']]) { if (i === 2 && !(n / FPS > 14.5 || (n / FPS > 7.6 && n / FPS < 10.62))) continue; mFim.uniforms.C.value = rtA.textures[i]; passa(mFim, rtF); if (manda) { R.readRenderTargetPixels(rtF, 0, 0, W, H, buf); await fetch(`/grava?arq=${nome}_${String(n).padStart(4, '0')}.rgba`, { method: 'POST', body: buf }); } }
  mFim.uniforms.C.value = rtA.textures[0]; R.setRenderTarget(null); R.render(cq, orto); return n;
};
const GR = -20 * PI / 180;
window.tabela = () => { const L = []; for (let n = -1; n <= Math.round(FPS * DUR) + 1; n++) { const e = estado(n / FPS); L.push([...e.p.slice(0, 4), e.rel, ...e.b.slice(0, 3), ...e.l.slice(0, 2), ...e.m, chama(n / FPS), ...px(V(1.31 * Math.sin(GR), DECK + .485, 1.31 * Math.cos(GR))).slice(0, 2), e.A, ...e.sa.slice(0, 2)]); } return L; };
window.placa = () => { const g = R.getContext(), x = g.getExtension('WEBGL_debug_renderer_info'); return g.getParameter(x ? x.UNMASKED_RENDERER_WEBGL : g.RENDERER); };
window.pronto = true;
