#define INI 4.75f
#define RASTRO_PASSO 2
#define RASTRO_MAX 64
#include "farol.hpp"
#include "cena21.hpp"
// 2. A luz falha e apaga: olho primeiro, depois o susto, a mão no peito, ela procura a lâmpada e volta triste.
static At at(float t) { float s = gesto(t, 6.10f, .24f, .10f), v = su(t, 6.5f, .8f), a = gesto(t, 5.86f, .22f, .06f), l = gesto(t, 6.56f, .36f, .07f), f = gesto(t, 7.12f, .40f, .05f); At p;
  p.vira = .32f - .42f * su(t, 5.0f, .5f) + .30f * a - .12f * s + .92f * l - 1.12f * f; p.cab = 3 - 4 * a - 3 * s - 5 * l + 13 * f + 1.2f * std::sin(t * .9f); p.sobe = -.25f + .4f * su(t, 5.0f, .5f) + .35f * a + .2f * l - .95f * f;
  p.corpo = 3 * std::sin(t * 1.7f) - 34 * s * (1 - v) + 10 * f; p.ombro = -26 * s * (1 - .7f * v) + 14 * f; p.tronco = -.4f - 2.6f * s * (1 - .6f * v) + 1.8f * l * (1 - f); return p; }
void cena(Quadro& q) { Tela& T = q.tela; const float t = q.t + INI; Cam c = em(t); Tela fr = fundo21(T, q.n + 114); const V2 S{c.sx, c.sy}; { Tela h = camada(T); halo(h, S, 900, hex(0xffb050), .34f * c.A); for (size_t i = 0; i < T.px.size(); i++) { T.px[i].r += h.px[i].r; T.px[i].g += h.px[i].g; T.px[i].b += h.px[i].b; } }
  Nina2 n; secunda(n, t, c); n.cabY = 8 * su(t, 7.12f, .35f); n.luz = {{-330, -620}, .8f * c.A}; const float b[4] = {5.25f, 5.80f, 6.62f, 7.18f}; n.palp = ch(t, .04f, {{6.08f, .1f, 0}, {7.2f, .3f, .28f}}); n.palp += (1 - n.palp) * pisca3(t, b); n.cai = su(t, 7.15f, .25f);
  n.olhar = {ch(t, .4f, {{4.95f, .1f, -.3f}, {5.78f, .08f, .45f}, {6.06f, .08f, 0}, {6.46f, .08f, .98f}, {7.04f, .1f, -.35f}}) + (t > 6.1f && t < 6.45f ? .10f * std::sin(t * 70) : 0), ch(t, .3f, {{4.95f, .1f, -.1f}, {5.78f, .08f, -.8f}, {6.06f, .08f, 0}, {6.46f, .08f, -.45f}, {7.04f, .1f, .45f}})};
  n.olho = ch(t, 1, {{6.06f, .1f, 1.2f}, {6.9f, .4f, 1.02f}}); n.boca = ch(t, .85f, {{5.8f, .15f, .3f}, {6.08f, .1f, -.1f}, {7.15f, .25f, -.6f}}); n.abre = ch(t, 0, {{6.08f, .12f, .72f}, {6.5f, .3f, .34f}, {7.1f, .25f, 0}}); n.larg = ch(t, 1, {{6.08f, .1f, .68f}, {7.1f, .25f, .95f}}); n.boch = ch(t, .22f, {{5.8f, .2f, 0}});
  auto so = [&](float a) { return ch(t, 6, {{5.80f + a, .12f, 14}, {6.08f + a, .1f, 26}, {6.9f + a, .4f, 7}}); }; auto gi = [&](float a) { return ch(t, -2, {{6.08f + a, .12f, -7}, {7.1f + a, .25f, -14}}); }; n.sobE = so(0); n.sobD = so(.05f); n.giroE = gi(0); n.giroD = gi(.05f);
  Mao g = naGrade(c), m = g; float a = gesto(t, 6.12f, .30f, .09f), ar = std::sin(PI * limita((t - 6.12f) / .30f)); V2 pe{-98, 512 + n.ombro * 1.2f - 4 * n.respira}; m.h = g.h * (1 - a) + pe * a + V2{-54 * ar, -20 * ar}; m.E = g.E * (1 - a) + V2{-408, 706} * a; m.g = mistura(182, 66, a); m.dobra = mistura(1, .08f, a); m.leque = ch(t, .12f, {{6.12f, .16f, .8f}, {6.42f, .4f, .18f}}); m.pol = mistura(24, 38, a); n.md = m;
  pintaNina(T, t, c, n, fr, .07f, .85f * c.A, S, 1700, t < 6.3f); fim21(q, t, mistura(hex(0x7f93dc), hex(0xffc878), .5f * c.A)); }
CENA(cena)
