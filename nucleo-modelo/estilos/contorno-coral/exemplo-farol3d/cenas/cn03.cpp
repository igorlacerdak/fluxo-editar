#define INI 7.625f
#define RASTRO_PASSO 2
#define RASTRO_MAX 64
#include "farol.hpp"
#include "cena21.hpp"
#include "nina_costas.hpp"
// 3. De costas, na varanda: o barco perdido no mar. Ela ergue o corpo para ver melhor e se encolhe.
static At at(float t) { At p; float v = gesto(t, 8.55f, .5f, .06f), m = gesto(t, 9.72f, .5f, .04f); p.vira = .55f * v - .25f * m; p.cab = -2 + 1.3f * std::sin(t * .9f) - 5 * v + 9 * m; p.sobe = 0; p.corpo = 4 * std::sin(t * 1.7f) - 20 * v + 30 * m; p.ombro = -10 * v + 20 * m; p.tronco = -1.2f - 2.0f * v + 1.6f * m; return p; }
void cena(Quadro& q) { Tela& T = q.tela; const float t = q.t + INI; const int N = q.n + 183; Cam c = em(t); Tela fr = fundo21(T, N), me = imagem(T, le("meio", N));
  { float be = c.be, bx = c.bx, by = c.by + 9 * be * std::sin(t * 2.4f), g0 = GROSSO; GROSSO = 3.0f / (6 * be); T.pinta(elipse({bx, by + 40 * be}, 260 * be, 40 * be), radial({bx, by + 40 * be}, 260 * be, hex(0x0c1230, .55f), hex(0x0c1230, 0))); Tela b = camada(T); b.aplica(move(bx, by) * gira(7 * std::sin(t * 1.9f)) * amplia(be)); barco4(b, t, .9f, 0, {-.4f + .8f * std::sin(t * 1.3f), -.5f}, 0, .5f, 0); clima(b, hex(0x8a96d8)); contraluz(b, {3, 3}, hex(0xb4c4ff), .5f); atras(b, me); T.junta(b); Tela o = camada(T); ondas(o, t, bx, by, be, hex(0xa9b8ee, .75f)); atras(o, me); T.junta(o); GROSSO = g0; }
  Nina2 n; secunda(n, t, c); n.ponta = n.ponta + V2{-16 - 10 * std::sin(t * 2.1f), 3 * std::sin(t * 2.9f)}; n.luz = {{0, 0}, 0}; n.boca = -.4f; n.olhar = {-.4f, 0}; At p = at(t); float g0 = GROSSO; GROSSO = limita(traco3d(c.d) / (6 * c.e), .5f, 3.4f);
  Tela m = camada(T); m.aplica(c.nina() * move(0, p.corpo)); ninaCostas(m, n, -c.rel + 20 * p.vira, t, 3 * std::sin(t * 2.2f) + 6 * (p.tronco - at(t - .15f).tronco), c.e); clima(m, AMB); contraluz(m, {7, 6}, hex(0x9fb2f4), .6f); atras(m, fr); T.junta(m); GROSSO = g0; fim21(q, t, hex(0x7f93dc)); }
CENA(cena)
