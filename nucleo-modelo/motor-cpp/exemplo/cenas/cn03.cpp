// Estilo 3: pixel a pixel (túnel por função) e 9.000 partículas que formam um texto.
#include "comum.hpp"
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t; float viagem = Trilha{0, 1.1f, {{0, 1.4f, 2.4f, suave}, {2.6f, .9f, 2.6f, power3_in}}}(t);
  T.tudo(Tinta([=](V2 p) {
    float x = (p.x - 540) / 540, y = (p.y - 960) / 540, r = std::sqrt(x * x + y * y) + .02f, a = std::atan2(y, x) + .25f * std::sin(t * .6f) + .5f / r * .3f, z = 1 / r + viagem;
    float fa = std::fabs(std::fmod(a / (2 * PI) * 16 + 32, 1.f) - .5f), fz = std::fabs(std::fmod(z * 2, 1.f) - .5f), g = .004f / r;
    float li = limita(1 - (.5f - fa) / (.035f + g)) + limita(1 - (.5f - fz) / (.06f + g)), n = nuvens(std::cos(a) * 2 + 5, std::sin(a) * 2 + z * 1.5f, 3), luz = limita(r * 1.05f - .1f);
    Cor c = mistura(hex(0x12d8ff), hex(0xff2d9b), limita(.5f + .5f * std::sin(z * 1.2f + a))); float v = luz * (li * .85f + n * .22f); return Cor{.02f + c.r * v, .01f + c.g * v, .06f + c.b * v, 1}; }));
  static const std::vector<V2> alvo = [] {                     // pontos sorteados dentro das letras
    std::vector<V2> r; Tela k(1080, 700); k.m = move(540, 350); Mascara m = k.cobre(titulo().texto("C++", 440)); for (int i = 0; (int)r.size() < 9000 && i < 400000; i++) { int x = m.x0 + (int)(sorteio(i, 1) * m.w), y = m.y0 + (int)(sorteio(i, 2) * m.h); if (m.em(x, y) > .5f) r.push_back({x - 540.f, y - 350.f}); } return r; }();
  float pulso = 1 + .03f * std::sin(t * 5);
  for (int i = 0; i < (int)alvo.size(); i++) {
    float a = sorteio(i, 3) * 2 * PI, R = sorteio(i, 4, 700, 1500), e = suave((t - .15f - sorteio(i, 5) * .5f) / 1.1f), f = power3_in((t - 2.75f - sorteio(i, 6) * .15f) / .6f);
    float g = a + (1 - e) * 3.2f; V2 de{std::cos(g) * R, std::sin(g) * R}, p = de * (1 - e) + alvo[i] * (e * pulso); p = p + V2{ruido(t * 1.5f, i * 1.7f) - .5f, ruido(t * 1.5f, i * 2.3f + 90) - .5f} * (9 + 60 * (1 - e)) + V2{alvo[i].x * f * 5 + std::cos(a) * f * 500, alvo[i].y * f * 5 + std::sin(a) * f * 500};
    float r = sorteio(i, 7, 1.6f, 4.2f) * (1 + f * 2); Cor c = mistura(hex(0x7df3ff), hex(0xff7ac8), limita(.5f + alvo[i].x / 900 + .2f * std::sin(t * 3))); T.pinta(circulo({540 + p.x, 940 + p.y}, r), alfa(c, .85f), Modo::soma); }
  T.brilho(.62f, 20, .75f); T.vinheta(.35f); T.grao(.03f, q.n); letreiro(T, "PIXEL A PIXEL", {540, 330}, 100, t - .3f, hex(0xffffff), hex(0x120624), 24);
}
CENA(cena)
