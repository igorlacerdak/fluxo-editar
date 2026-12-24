#define INI 0.0f
#define RASTRO_PASSO 2
#define RASTRO_MAX 64
#include "farol.hpp"
#include "cena21.hpp"
// 1. Farol aceso: a câmera sobe girando até ela. Contente, mão na grade, olhando o mar.
static At at(float t) { At p; float g = gesto(t, 3.45f, .5f, .05f); p.vira = -.10f + .16f * std::sin(t * .7f) + .45f * g; p.cab = 2 + 2.2f * std::sin(t * .9f) + 3 * g; p.sobe = .15f - .5f * g; p.corpo = 3 * std::sin(t * 1.7f); p.ombro = 0; p.tronco = 1.1f * std::sin(t * .8f); return p; }
void cena(Quadro& q) { Tela& T = q.tela; const float t = q.t; Cam c = em(t); Tela fr = fundo21(T, q.n); const V2 S{c.sx, c.sy}; { Tela h = camada(T); halo(h, S, 200 + 520 * c.e, hex(0xffb050), .42f * c.A); for (size_t i = 0; i < T.px.size(); i++) { T.px[i].r += h.px[i].r; T.px[i].g += h.px[i].g; T.px[i].b += h.px[i].b; } }
  Nina2 n; secunda(n, t, c); n.luz = {{-330, -620}, .8f}; n.md = naGrade(c); const float b[2] = {2.9f, 4.3f}; n.palp = .04f; n.palp += (1 - n.palp) * pisca3(t, b); n.olhar = {ch(t, -.3f, {{3.36f, .1f, .7f}}), ch(t, -.1f, {{3.36f, .1f, .55f}})}; n.boca = .85f; n.boch = .22f; n.sobE = 6 + 4 * su(t, 3.4f, .3f); n.sobD = 5; n.giroE = n.giroD = -2;
  pintaNina(T, t, c, n, fr, .07f, .85f * c.A, S, 1700, t > 1.9f); fim21(q, t, mistura(hex(0x7f93dc), hex(0xffc878), .5f)); }
CENA(cena)
