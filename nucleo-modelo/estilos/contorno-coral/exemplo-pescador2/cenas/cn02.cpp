#include "farol.hpp"
#include "pescador2.hpp"
// Ela sai andando, a câmera chega no rosto, ela vê o pescador, dispara a correr, close correndo, freia no píer e acena.
static const float K = .42f, CH = 1400;                                  // escala da menina e altura do chão (px do mundo)
static float FREIA = 7.2f;                                             // quando começa a frear (ajustado para parar com os dois pés no chão)
static const float LARGA = 3.45f;                                      // quando dispara
static float vel(float t) { return 560 * (1 - suave((t - 1.45f) / .75f)) + 1890 * suave((t - LARGA) / .75f) - 1890 * suave((t - FREIA) / 1.3f); }
static const Passada& percurso() {
  static const Passada C = [] { auto fr = [](float x) { return x - std::floor(x); }; float x0 = 0, f0 = 0; { Passada a(vel, 3.2f, 0, 0); x0 = 610 / K - a.x(3); f0 = 1.05f - fr(a.fase(3)); }
    float me = 9, mf = FREIA; for (float d = 0; d < .7f; d += .02f) { FREIA = 7.0f + d; Passada a(vel, 10, x0, f0); float e = std::fabs(fr(a.fase(9.5f) * 2 - .1f + .5f) - .5f); if (e < me) { me = e; mf = FREIA; } } FREIA = mf; return Passada(vel, 14, x0, f0); }(); return C; }
static const float XF = percurso().x(10) * K, PIER = XF - 580;
static float chaoPx(float x) { float f = suave((x - 900) / 500) * (1 - suave((x - PIER + 380) / 300)); return f * (16 * std::sin(x * .0042f) + 9 * std::sin(x * .0095f + 1)); }
struct Olho { float x, y, z; Matriz operator()(float p = 1) const { return move(540, 960) * amplia(std::pow(z, 1 / p)) * move(-540 - (x - 540) / p, -960 - (y - 960) / p); } };
// Câmera: aberta na porta -> close quando ela vê o barco -> corpo inteiro na largada -> close correndo -> aberta no encontro -> chega devagar.
static float perto(float t) { return voo((t - 1.35f) / 1.0f) * (1 - voo((t - 3.25f) / .95f)); }
static float perto2(float t) { return voo((t - 5.0f) / .95f) * (1 - voo((t - 6.75f) / 1.05f)); }
static Olho olho(float t) { const Passada& C = percurso(); float x = 0; for (int i = -4; i < 5; i++) x += C.x(t + i * .05f) / 9 * K; float se = suave((t - .7f) / 1.2f), fi = voo((t - 6.75f) / 1.5f), a = perto(t), b = perto2(t);
  float lz = mistura(std::log(.9f), std::log(1.42f), suave((t - .6f) / 1.6f)); lz = mistura(lz, std::log(.94f), fi) + .012f * std::max(0.f, t - 8) + .22f * (1 - chega(t / .7f)); lz = mistura(lz, std::log(3.9f + .16f * (t - 2.3f)), a); lz = mistura(lz, std::log(2.95f + .12f * (t - 6)), b); float z = std::exp(lz), k = std::max(a, b);
  float pe = mistura(mistura(540, 600, se), 470, fi), y = 1400 - pe / z, yr = 930 + 6 * a + 22 * b; float lead = mistura(mistura(100, 14, a), 28, b); return {mistura(330, x + mistura(lead, 340, fi), se), mistura(y, yr, k), z}; }
static void torre(Tela& T) {
  Forma p = poligono({{-420, CH + 30}, {-300, -900}, {780, -900}, {900, CH + 30}}); T.pinta(p, hex(0xf6e7d2)); dentro(T, p, [&] { T.pinta(caixa(-700, -160, 1900, 560), hex(0xd9483f)); linha(T, {{-700, 400}, {1300, 400}}, 6, 2); linha(T, {{-700, -160}, {1300, -160}}, 6, 2); borda(T, p, alfa(hex(0x4a3f86), .45f), {130, 0}); tracinhos(T, -420, -400, 1320, 1780, 120, 90, 46, alfa(TINTA, .8f), 31, 5); }); risca(T, p, 9, 51);
  peca(T, caixa(170, 60, 140, 210, 70), hex(0xf3e6c4), 7, 52); peca(T, caixa(190, 82, 100, 168, 50), hex(0x2a2f58), 6, 53); linha(T, {{240, 84}, {240, 250}}, 5, 54);
  Forma ar; ar.em({-8, CH}).linha({-8, 790}).curva({-8, 540}, {488, 540}, {488, 790}).linha({488, CH}); peca(T, ar, hex(0xb9a27c), 8, 55); for (int i = 0; i < 6; i++) for (int l = 0; l < 2; l++) linha(T, {{l ? 440.f : -8.f, 840.f + i * 96}, {l ? 488.f : 40.f, 836.f + i * 96}}, 5, 60 + i);
}
static Forma vao() { Forma v; v.em({40, CH}).linha({40, 800}).curva({40, 596}, {440, 596}, {440, 800}).linha({440, CH}); return v; }
static void terra(Tela& T) {
  std::vector<V2> q; for (float x = -1500; x <= PIER; x += 20) q.push_back({x, CH + chaoPx(x)}); auto w = q; w.push_back({PIER + 40, CH + 60}); w.push_back({PIER - 20, CH + 190}); w.push_back({PIER + 60, CH + 330}); w.push_back({PIER - 60, 2700}); w.push_back({-1500, 2700}); Forma f = poligono(w); T.pinta(f, hex(0x54406a));
  dentro(T, f, [&] { std::vector<V2> tr = q; for (int i = (int)q.size() - 1; i >= 0; i--) tr.push_back(q[i] + V2{0, 46 + 14 * std::sin(i * .31f)}); T.pinta(poligono(tr), hex(0xc98a78)); std::vector<V2> l; for (size_t i = 0; i < q.size(); i++) l.push_back(q[i] + V2{0, 46 + 14 * std::sin(i * .31f)}); linha(T, l, 4, 5); tracinhos(T, -1400, CH + 70, PIER + 1400, 900, 600, 66, 52, TINTA, 62, 5); tracinhos(T, -1400, CH + 12, PIER + 1400, 26, 100, 4, 34, hex(0x8a4e52), 66, 4); }); linha(T, q, 8, 61);
  for (int i = 0; i < 72; i++) { float x = 980 + sorteio(71, i) * (PIER - 1020), y = CH + chaoPx(x) + 6; for (int j = -2; j < 3; j++) T.traco(fio({x + j * 7, y}, {x + j * 9, y - 16}, {x + j * 13, y - 26}, {x + j * 18 + 5, y - sorteio(72, i, 26, 56)}), 6, 2, i % 3 ? hex(0x2e5a56) : hex(0x3f7a68)); }
  for (int i = 0; i < 6; i++) { float x = PIER + 60 + i * 130; peca(T, caixa(x - 20, CH + 30, 40, 330, 6), hex(0x6e3b24), 6, 80 + i); } peca(T, caixa(PIER - 90, CH, 870, 44, 6), hex(0xa8683c), 8, 90); for (int i = 0; i < 12; i++) linha(T, {{PIER - 20.f + i * 70, CH + 2}, {PIER - 24.f + i * 70, CH + 42}}, 5, 91 + i); tracinhos(T, PIER - 80, CH + 12, 840, 22, 40, 2, 34, hex(0x5e3420), 95, 4);
}
static void cerca(Tela& T) { for (int i = 0; i < 40; i++) { float x = 980 + i * 190.f, y = 1372 + 10 * std::sin(i * 1.3f); if (x > PIER - 440) break; peca(T, caixa(x - 14, y - 150, 28, 190, 5), hex(0xe9d3b4), 6, 20 + i); float y2 = 1372 + 10 * std::sin((i + 1) * 1.3f); if (x + 190 <= PIER - 440) for (int k = 0; k < 2; k++) { Forma f = poligono({{x + 8, y - 122 + k * 58}, {x + 182, y2 - 122 + k * 58}, {x + 182, y2 - 98 + k * 58}, {x + 8, y - 98 + k * 58}}); peca(T, f, hex(0xd8bd9c), 5, 50 + i + k); } } }
static void morros(Tela& T) { Forma m = organica({{-500, 1420}, {-200, 1240}, {200, 1290}, {620, 1200}, {1050, 1280}, {1500, 1230}, {1900, 1330}, {2140, 1420}, {1000, 1700}, {-300, 1700}}); peca(T, m, hex(0x6d5480), 6, 7); dentro(T, m, [&] { borda(T, m, alfa(hex(0xffb98c), .7f), {-14, 16}); tracinhos(T, -400, 1240, 2400, 300, 120, 66, 34, hex(0x3b2c52), 9, 4); }); }
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t + 6.6f; const Passada& C = percurso(); const Olho o = olho(t); const float HO = 1130; auto base = T.m; GROSSO = 1;
  static const Mundo ce = mundo(T, -500, -500, 2600, 2300, .7f, [&](Tela& c) { ceu(c, 1, HO); c.pinta(circulo({860, HO - 30}, 128), hex(0xfff0c0)); c.desfoca(4); halo(c, {860, HO - 30}, 760, hex(0xff9a4a), .45f); });
  static const Mundo ga = mundo(T, -900, -900, XF + 1300, 3300, 1, [&](Tela& c) { torre(c); terra(c); }), cr = mundo(T, 850, 1150, PIER - 1150, 330, 1, cerca), mo = mundo(T, -600, 1150, 2800, 600, .8f, morros);
  olha(T, ce, o(9)); T.m = base * o(9); raios(T, {860, HO - 20}, -90, 21, 8, 1350, hex(0xffd08a), .17f, t); T.pinta(caixa(-1500, HO, 4200, 2400), pintura(degrade({0, HO}, {0, 1920}, hex(0x5a6fae), hex(0x24387f)), .10f, 8, 0));
  T.m = base * o(5); for (int i = 0; i < 420; i++) { float z = std::pow(sorteio(21, i), 1.7f), y = HO + 10 + z * 760, L = 12 + z * 74, x = std::fmod(sorteio(22, i) * 2700 + t * (6 + 26 * z), 2700.f) - 700, k = .5f + .5f * std::sin(t * sorteio(24, i, 1.6f, 3.6f) + i), c = std::exp(-std::pow((x - 1100 - t * 40) / (160 + z * 260), 2.f)); T.traco(fio({x - L / 2, y}, {x - L / 5, y - 3 - z * 6}, {x + L / 5, y - 3 - z * 6}, {x + L / 2, y}), 1.6f + z * 3.4f, .8f, alfa(mistura(hex(0x8fa2d6), hex(0xffdf9c), c), (.2f + .7f * c) * k)); }
  T.m = base * o(3); for (int i = 0; i < 6; i++) { float x = 420 + i * 230 + t * 46, y = 560 + (i % 2) * 90 + i * 14 - t * 6, a = 16 * std::sin(t * 7.5f + i * 2); linha(T, fio({x - 42, y - a}, {x - 24, y - 18}, {x - 8, y - 8}, {x, y}), 6, 3); linha(T, fio({x, y}, {x + 8, y - 8}, {x + 24, y - 18}, {x + 42, y - a}), 6, 4); }
  T.m = base; const float ob = .30f; const Olho oa = olho(t - ob / 48), od = olho(t + ob / 48); auto poe = [&](const Mundo& m, float p) { Tela c(T.w, T.h); c.ampliaBase = T.ampliaBase; olha(c, m, o(p)); rastro(c, oa(p), od(p)); T.junta(c); };
  // Mundos vazios nas bordas: a cor da última coluna não vaza porque a margem é transparente
  poe(mo, 2.4f); poe(cr, 1.18f);
  // barco e pescador
  { float ac = gesto(t, FREIA + 2.05f, .4f, .06f), bx = XF + 735, by = 1545 + 7 * std::sin(t * 2.3f); float g0 = GROSSO; Tela b = camada(T); b.m = base * o(1); auto ang = [](float s) { return 2 * std::sin(s * 1.9f + .5f); }; b.aplica(move(bx, by) * gira(ang(t)) * amplia(K)); GROSSO = 1.25f * std::pow(limita(1.1f / o.z, .2f, 1.2f), .42f); if (t > 5.5f) {
      Pescador2 P = pescadorVivo(t, ang); auto pis = [&](float s) { return limita((std::fabs(t - s) - .03f) / .085f); }; const float ri = suave((t - FREIA - 1.3f) / .4f), oi = gesto(t, FREIA + 1.75f, .3f, .1f) * (1 - gesto(t, FREIA + 2.3f, .4f, 0));
      P.lz = {-5200, -1500}; P.k = .6f; P.vira = -.62f; P.sobe = .25f; P.olhar = {-.9f, -.35f}; P.palp = 1 - pis(FREIA + .9f); P.feliz = mistura(.45f, 1, ri); P.boca = mistura(.6f, 1, ri); P.abre = .18f + .36f * ri + .10f * ri * std::sin(t * 9); P.sobE = 6 + 10 * oi + 4 * ac; P.sobD = 5 + 8 * oi + 4 * ac; P.giroE = P.giroD = 5; P.cabeca += 3 * ri + 3 * ac * std::sin(t * 3.4f); P.cabY = -8 * oi + 4 * ri * std::sin(t * 9);
      P.aceno = ac; P.onda = 21 * std::sin(t * 10.2f) * limita(ac); P.pulso = 15 * std::sin(t * 10.2f - .9f); P.inclina = -2 * ri + 3 * ac + 1.4f * ac * std::sin(t * 5.1f); barco5(b, P); contraluz(b, {2, 2}, FIO, .5f); T.junta(b); } GROSSO = g0;
    T.m = base * o(1); if (t > 5.5f) for (int i = 0; i < 9; i++) { float x = bx - 370 + i * 96.f, y = by + 68 + 8 * std::sin(t * 2.8f + i), w = 78 + 12 * std::sin(t * 2.2f + i * 2); T.traco(fio({x - w, y}, {x - 26, y - 26}, {x + 26, y - 26}, {x + w, y}), 9, 3, hex(0xffe9cf, .9f)); } T.m = base; }
  poe(ga, 1);
  T.m = base * o(1);
  float ang = t < .28f ? 0 : 122 * gesto(t, .28f, .42f, .07f) - 0, lu = suave((t - .28f) / .4f); Forma v = vao(); T.pinta(v, degrade({0, 640}, {0, CH}, hex(0x6b3420), hex(0x2a1a2c))); dentro(T, v, [&] { halo(T, {300, 820}, 420, hex(0xffb24a), .85f); for (int i = 0; i < 4; i++) peca(T, caixa(250 + i * 50.f, CH - 60 - i * 70.f, 260, 80 + i * 70.f), mistura(hex(0x7a4a34), hex(0x4a2c34), i / 4.f), 6, 70 + i); }); risca(T, v, 8, 56);
  // sombra, poeira das pisadas
  float X = C.x(t) * K, hp = altura(C, t); { float s = limita(1.25f - (hp - 470) / 260, .5f, 1); if (X > 60) { Forma so = elipse({X + 14, CH + chaoPx(X) + 9}, 150 * s, 15 * s); T.pinta(so, alfa(hex(0x2a1838), .42f * s)); } }
  for (int l = 0; l < 2; l++) for (int k = -2; k < 30; k++) { float tc = C.quando(k - l * .5f), d = t - tc; if (tc < LARGA || tc > FREIA + 1 || d < 0 || d > .5f) continue; float vv = C.v(tc + .3f), r = Passada::corre(vv), x = (C.x(tc) + Passada::passo(vv) * mistura(.62f, .34f, r) * mistura(.5f, .42f, r)) * K, u = d / .5f; for (int i = 0; i < 6; i++) { float s = sorteio(300 + k * 2 + l, i), e = 1 - std::pow(1 - u, 3.f); V2 p{x - 10 - e * (30 + 95 * s), CH + chaoPx(x) - 6 - e * (12 + 58 * sorteio(400 + k * 2 + l, i))}; T.pinta(circulo(p, (9 + 14 * s) * (.6f + .8f * e) * (1 - u * u)), hex(0xffdcb8, .5f * r * (1 - u))); } }
  // fundo perde o foco quando a câmera está no rosto (como no close do começo)
  T.m = base; { float f = 5.5f * std::max(perto(t), perto2(t)); if (f > .4f) T.desfoca(f); } T.m = base * o(1);
  // menina: o rosto é o do close; aqui ele atua
  { Postura2 P = passo2(C, t, [](float x) { return chaoPx(x * K) / K; }); Nina2& n = P.n; float r = Passada::corre(C.v(t)), ve = gesto(t, 2.42f, .28f, .14f), al = gesto(t, 2.86f, .34f, .08f), so = suave((t - LARGA) / .3f), arm = suave((t - 3.2f) / .16f) * (1 - suave((t - LARGA - .02f) / .16f)), ac = gesto(t, FREIA + 1.35f, .45f, .05f), ofe = suave((t - 5.55f) / .25f) * (1 - suave((t - 6.15f) / .25f)), fim = suave((t - FREIA - .5f) / .5f);
    auto pis = [&](float q) { return limita((std::fabs(t - q) - .03f) / .085f); }; float su = ve * (1 - al);
    n.vira = mistura(.72f, .55f, suave((t - 1.5f) / .5f) * (1 - ve)) + .18f * ve * (1 - so) - .34f * ofe + .06f * fim; n.sobe = .25f * ve * (1 - so) + .10f * r; n.cabeca += -5 * su + 4 * al * (1 - so) + 3 * ofe + 3 * ac * std::sin(t * 3.1f);
    n.olhar = {mistura(.35f, .85f, ve) - 1.1f * ofe, mistura(-.1f, -.2f, ve) * (1 - ofe) + .3f * fim}; n.olho = .96f + .28f * su + .04f * al - .06f * ofe; n.palp = 1 - pis(.95f) * pis(1.95f) * pis(2.84f) * pis(4.4f) * pis(5.5f) * pis(6.5f) * pis(FREIA + 1.2f) * pis(FREIA + 3.1f); n.palp += (1 - n.palp) * .16f * ofe;
    n.sobE = 3 + 19 * su + 9 * al * (1 - .4f * r) + 5 * ofe; n.sobD = n.sobE - 4 * al + 3 * su; n.giroE = n.giroD = -5 - 7 * su; n.boch = .18f + .30f * al * (1 - su) + .22f * ac; n.larg = 1 - .25f * su; n.boca = mistura(mistura(.55f, -.1f, su), 1, al); n.abre = std::max({.62f * su, al * (.55f + .13f * std::sin(t * 7.5f) * r), .7f * ac}); n.respira = 0;
    { auto sus = [&](float s) { return gesto(s, 2.42f, .28f, .14f); }; float d = ve - segue(sus, t, 2.6f, .3f), e = ve - segue(sus, t, 4, .4f); n.ponta = n.ponta + V2{34 * d, 46 * d}; n.raiz = n.raiz + V2{12 * e, 16 * e}; n.pom.y += 18 * e; }
    P.k = .62f * suave((t - .9f) / 1.1f); P.lz = {5200, -900};
    // susto bom: mãos sobem; depois arma o corpo para largar
    P.aP = mistura(P.aP, 24, su); P.dP = mistura(P.dP, 104, su); P.aL = mistura(P.aL, 46, su); P.dL = mistura(P.dL, 96, su); P.maoP = .75f * su; P.maoL = .75f * su; P.inc += -4 * su - 9 * arm; P.H.y += 34 * arm; P.aP = mistura(P.aP, -42, arm); P.dP = mistura(P.dP, 74, arm); P.aL = mistura(P.aL, 40, arm); P.dL = mistura(P.dL, 80, arm);
    float os = std::sin(t * 11) * 17 * ac; P.aL = mistura(P.aL, 122, ac); P.dL = mistura(P.dL, 34, ac) + os; P.maoL = std::max(P.maoL, ac); P.giraL = os * .5f; P.H.y += 7 * ac * std::sin(t * 11 + 1);
    Tela c = camada(T); c.aplica(move(0, CH) * amplia(K)); float g0 = GROSSO; GROSSO = 1.25f * std::pow(limita(1.1f / o.z, .2f, 1.2f), .42f); ninaCorpo2(c, P); GROSSO = g0; contraluz(c, {-3, 3}, FIO, .6f * suave((t - 1) / 1));
    if (X < 700) { Tela s = camada(T); corta(c, s.cobre(caixa(40, -3000, 9000, 9000))); if (X < 330) clima(c, mistura(hex(0xd8a494), hex(0xffffff), suave((X - 120) / 200))); } T.junta(c); }
  // folha da porta: gira na dobradiça da esquerda
  { float a = ang * PI / 180, x = 40 + 400 * std::cos(a), p = 46 * std::sin(a); auto Y = [&](float u, float y) { return y + (y - 1000) * .12f * u * std::sin(a); }; (void)p; std::vector<V2> d; for (V2 k : vao().c[0]) { float u = (k.x - 40) / 400; d.push_back({mistura(40, x, u), k.y > CH - 1 ? std::min(Y(u, CH), CH + 34) : Y(u, k.y)}); } Forma f = poligono(d); peca(T, f, ang > 90 ? hex(0x8f4a30) : hex(0x7a3a2a), 8, 57);
    dentro(T, f, [&] { for (int i = 1; i < 5; i++) { float u = i / 5.f, X1 = mistura(40, x, u); linha(T, {{X1, 500}, {X1, 1500}}, 5, 58 + i); } for (int k = 0; k < 2; k++) { float y = 860 + k * 380; T.pinta(poligono({{40, y}, {x, Y(1, y)}, {x, Y(1, y + 34)}, {40, y + 34}}), hex(0x3a2a30)); } }); risca(T, f, 8, 57); if (ang < 80) { V2 m{mistura(40, x, .86f), Y(.86f, 1090)}; peca(T, circulo(m, 15), MOSTARDA, 6, 59); } }
  // capim borrado perto da lente
  { Tela g(T.w, T.h); g.ampliaBase = T.ampliaBase; g.m = amplia(T.ampliaBase) * o(.62f); const float yb = 960 + (o.y - 960) / .62f + 1010 / std::pow(o.z, 1 / .62f); const float so = 1 - limita(1.6f * std::max(perto(t), perto2(t))); for (int i = 0; i < 170 * (so > 0); i++) { float x = -500 + i * 46 + sorteio(7, i) * 40, h = sorteio(8, i, 120, 330), w = 24 * std::sin(t * 1.6f + i * .5f); if (x > XF + 500) break; g.traco(fio({x, yb}, {x + 4, yb - h * .5f}, {x + w * .5f, yb - h * .8f}, {x + w - 14, yb - h}), 24, 5, i % 3 ? hex(0x2a2448, so) : hex(0x5a3a5c, so)); } g.desfoca(8); rastro(g, oa(.62f), od(.62f)); T.junta(g); }
  T.m = base; poeira(T, t, 26, 0, 0, 1080, 1920, hex(0xffd998), 31); (void)lu;
  // espelha: na história o mar aberto e o sol ficam à esquerda do farol, então ela corre para a esquerda
  for (int y = 0; y < T.h; y++) std::reverse(T.px.begin() + (size_t)y * T.w, T.px.begin() + (size_t)(y + 1) * T.w);
  acabamento(T); legendas(q, {{.3f, 1.9f, "E ela veio."}}, 1640);
}
CENA(cena)
