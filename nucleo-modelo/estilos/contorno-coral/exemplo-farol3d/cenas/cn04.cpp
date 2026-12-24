#define INI 10.625f
#define RASTRO_PASSO 2
#define RASTRO_MAX 64
#include "farol.hpp"
#include "cena21.hpp"
// 4. Ela decide e vira a luz (a atuação do trecho aprovado); a câmera abre, o facho acha o barco e ele volta para casa.
static const float D0 = 9.32f, PI4[9] = {2.13f, 3.41f, 4.24f, 5.36f, 6.9f, 8.3f, 9.2f, 10.4f, 11.3f};
static At at(float t0) { const float t = t0 - D0;
  float ins = su(t, .28f, .42f) - su(t, .74f, .5f), a = su(t, 2.52f, .36f) * (1 - su(t, 2.95f, .16f)), l = gesto(t, 2.96f, .36f, .10f), ac = su(t, 4.55f, .3f);
  At p; p.vira = -.12f + .60f * gesto(t, 1.24f, .40f, .06f) - .76f * gesto(t, 2.13f, .36f, .06f) + .74f * gesto(t, 3.22f, .34f, .08f) - .80f * gesto(t, 4.10f, .44f, .06f);
  p.cab = 8 - 3 * ins + 5 * gesto(t, 1.26f, .42f, .06f) - 15 * gesto(t, 2.17f, .38f, .08f) + 5 * a - 6 * gesto(t, 3.0f, .4f, .1f) + 11 * gesto(t, 4.14f, .46f, .08f) + 1.6f * ac * std::sin((t - 4.6f) * 8.2f) + .7f * std::sin(t * 1.3f);
  p.sobe = -.85f + .25f * ins - .15f * su(t, 1.24f, .4f) + 1.05f * gesto(t, 2.15f, .38f, .06f) - .35f * a + .45f * gesto(t, 3.02f, .4f, .06f) - .25f * su(t, 4.1f, .5f);
  p.corpo = 12 - 12 * ins - 8 * su(t, 2.1f, .4f) + 34 * a - 20 * (gesto(t, 2.96f, .30f, .1f) - su(t, 3.28f, .5f)) + 3 * ac * std::sin((t - 4.6f) * 8.2f + 1);
  p.ombro = 13 - 20 * ins - 13 * su(t, 2.12f, .4f) + 9 * a - 13 * l + 6 * su(t, 3.5f, .6f);
  p.tronco = 1.8f - 1.4f * su(t, 2.1f, .5f) - 3.4f * a + 2.6f * l - 1.8f * su(t, 3.6f, .7f) - 1.4f * ac + .8f * ac * std::sin((t - 4.6f) * 8.2f - .5f); return p;
}
static Nina2 atua(float t0, const Cam& c) {
  const float t = t0 - D0; At p = at(t0); Nina2 n; secunda(n, t0, c); n.cabY = 9 * (1 - su(t, 2.12f, .4f));
  n.luz = {n.mao + V2{0, 190}, limita(c.k)}; 
  auto vai2 = [&](float v, std::initializer_list<std::array<float, 3>> ks) { for (auto& k : ks) v += (k[2] - v) * su(t, k[0], k[1]); return v; };
  n.olhar = {vai2(-.25f, {{1.12f, .10f, .85f}, {2.04f, .10f, -.45f}, {3.13f, .10f, .95f}, {3.98f, .10f, -.62f}}) + .05f * (ruido(t * 3, 5) - .5f), vai2(.70f, {{1.12f, .10f, .95f}, {2.04f, .10f, -.02f}, {2.55f, .15f, .12f}, {3.13f, .10f, -.10f}, {3.98f, .10f, -.12f}})};
  float bl = pisca3(t, PI4); n.palp = vai2(.40f, {{1.12f, .2f, .32f}, {2.10f, .25f, .10f}, {2.55f, .3f, .17f}, {3.14f, .12f, 0.f}, {3.62f, .3f, .05f}}); n.palp += (1 - n.palp) * bl; n.cai = vai2(1.f, {{2.10f, .3f, -.55f}, {3.14f, .14f, 0.f}});
  n.olho = vai2(1.f, {{3.14f, .12f, 1.17f}, {3.6f, .35f, 1.03f}}); n.boch = vai2(0, {{3.60f, .28f, .62f}}) ;
  auto gi = [&](float a) { return vai2(-13, {{1.18f + a, .25f, -8}, {2.10f + a, .24f, 11}, {2.55f, .3f, 14}, {3.14f + a, .13f, -4}, {3.66f + a, .3f, -2}}); }; auto so = [&](float a, float m) { return vai2(5, {{1.18f + a, .25f, 9 * m}, {2.10f + a, .24f, -7}, {2.55f, .3f, -10}, {3.14f + a, .13f, 24}, {3.66f + a, .35f, 13 * m}, {4.12f + a, .25f, 15 * m}}); };
  n.giroE = gi(0); n.giroD = gi(.06f); n.sobE = so(0, 1.1f); n.sobD = so(.06f, .8f);
  n.boca = vai2(-.62f, {{1.22f, .3f, -.40f}, {2.14f, .25f, -.12f}, {3.16f, .12f, .10f}, {3.56f, .24f, 1.05f}}); n.abre = .22f * (su(t, .66f, .16f) - su(t, .95f, .3f)) + vai2(0, {{3.16f, .12f, .55f}, {3.48f, .10f, .34f}, {3.58f, .24f, .80f}, {4.02f, .2f, .56f}, {4.6f, .2f, .78f}}) + .05f * su(t, 4, .4f) * std::sin(t * 7); n.larg = vai2(1, {{2.14f, .25f, .80f}, {3.16f, .12f, .66f}, {3.54f, .24f, 1.06f}}); n.torto = vai2(-3, {{2.14f, .3f, 3}, {3.56f, .3f, -2}});
  // mão direita: peito -> grade -> aceno, sempre em arco
  V2 gr = inversa(c.nina())({c.gx, c.gy}); float a = gesto(t, 1.98f, .46f, .05f), b = gesto(t, 4.30f, .48f, .07f), on = (t - 4.62f) * 8.2f, w = su(t, 4.62f, .25f), ar = std::sin(PI * limita((t - 1.98f) / .46f)), br = std::sin(PI * limita((t - 4.30f) / .48f));
  V2 h0{-98, 512 + p.ombro * 1.2f - 4 * n.respira}, h1 = gr + V2{0, -88}, h2{-404 + 24 * w * std::sin(on), 122 - 5 * w * std::cos(on * 2)}; V2 E0{-408, 706}, E1{-452, 566}, E2{-446, 474};
  Mao m; m.h = h0 * (1 - a) + h1 * a + V2{-70 * ar, -34 * ar}; m.h = m.h * (1 - b) + h2 * b + V2{-60 * br, 30 * br}; m.E = E0 * (1 - a) + E1 * a; m.E = m.E * (1 - b) + E2 * b + V2{-16 * br, 0}; 
  m.g = mistura(mistura(66, 182, a), 360 + 17 * w * std::sin(on - .75f), gesto(t, 4.36f, .50f, .08f)); m.lado = 1 - 2 * su(t, 4.46f, .24f); m.leque = vai2(.18f, {{2.0f, .2f, .7f}, {2.3f, .14f, .12f}, {4.4f, .3f, 1.f}}); m.dobra = vai2(.08f, {{2.28f, .16f, .85f}, {2.62f, .2f, 1.f}, {4.34f, .3f, 0.f}}); m.pol = vai2(34, {{2.0f, .2f, 60}, {2.3f, .14f, 24}, {4.4f, .3f, 52}}); n.md = m; return n;
}
void cena(Quadro& q) {
  Tela& T = q.tela; const float t = q.t + INI, T4 = t - D0; const int N = q.n + 255; Cam c = em(t); Tela fr = fundo21(T, N); const float vv = .95f + .05f * std::sin(t * 17) * std::sin(t * 7.3f), k = c.k, kk = std::min(1.f, k), e = c.e; const V2 L{c.lx, c.ly};
  { Tela h = camada(T); halo(h, L, (150 + 700 * e) * (.5f + .5f * kk), hex(0xff9a38), .60f * k * vv); somaLuz(T, h, fr, .75f); } raios(T, L, 90 + t * 9, 45, 8, 1500, hex(0xffc060), .15f * k * su(T4, 3.3f, .3f) * suave((e - .08f) / .4f), t);
  Nina2 n = atua(t, c); pintaNina(T, t, c, n, fr, k, k, L, 1180, true);
  { Tela h = camada(T); halo(h, L, 40 + 330 * e, hex(0xffb040), .55f * k * vv); float est = std::max(0.f, k - 1) * 4 + (su(T4, 3.22f, .05f) - su(T4, 3.34f, .12f)); if (est > .02f) halo(h, L, 620 * e, hex(0xffe0a0), .55f * est);
    if (e > .2f) for (int i = 0; i < 26; i++) { float u = std::fmod(t * .8f + sorteio(71, i), 1.f); V2 s = L + (V2{sorteio(72, i, -70, 70) + 40 * std::sin(u * 6 + i), 20 - 330 * u}) * e; h.pinta(circulo(s, (4.5f * (1 - u) + 1) * e), hex(0xffd070, (1 - u) * .9f * kk), Modo::soma); } somaLuz(T, h, fr, .8f); }
  const float abre = su(t, 14.9f, .8f), lz = su(t, 16.0f, .6f); if (abre > 0) { V2 al = c.be > 0 ? V2{c.bx, c.by - 60 * c.be} : V2{-900, 1700}; al.x = std::max(al.x, -900.f); V2 d = al - L; raios(T, L, std::atan2(d.y, d.x) * 180 / PI + 26 * (1 - su(t, 14.9f, 1.4f)), 30, 1, 2300, hex(0xffac3c), .50f * abre, 1.2f); }
  if (t > 14.7f && c.be > .1f && c.bx > -600 && c.bx < 1700) { Tela me = imagem(T, le("meio", N)); float viu = su(t, 17.0f, .2f), so = gesto(t, 17.1f, .35f, .08f), ac = gesto(t, 17.24f, .36f, .06f), be = c.be, bx = c.bx, by = c.by + 6 * be * std::sin(t * 2.6f), g0 = GROSSO; GROSSO = limita(3.6f / (6 * be), .5f, 2.2f); Tela b = camada(T); b.aplica(move(bx, by) * gira(3.5f * std::sin(t * 2.1f + .6f)) * amplia(be)); barco4(b, t, (1 - viu) * .5f, so, {.9f * viu, .2f - 1.0f * viu}, ac, 0, 3 * ac * std::sin(t * 5.1f)); clima(b, AMB, {bx, by - 170 * be}, 330 * be, hex(0xffdca4), .95f * lz); contraluz(b, {-5, 5}, mistura(hex(0x8fa4e8), hex(0xffd98c), lz), .45f + .45f * lz);
    Cam A = em(t - .011f), B = em(t + .011f); if (std::hypot(A.bx - B.bx, A.by - B.by) > 9) { b.m = amplia(T.ampliaBase); rastro(b, move(A.bx, A.by) * amplia(A.be), move(B.bx, B.by) * amplia(B.be)); } atras(b, me); T.junta(b); ondas(T, t, bx, by, be, hex(0xffe9cf, .9f)); GROSSO = g0; }
  fim21(q, t, mistura(hex(0x7f93dc), hex(0xffc878), kk * limita(e / .8f))); }
CENA(cena)
