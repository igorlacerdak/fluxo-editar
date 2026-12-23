#include "farol.hpp"
// Um barco perdido entre ondas altas.
static void onda(Tela& T, float t, float y, float amp, float passo, float v, Cor c, Cor cr, int s) {
  std::vector<V2> p; for (int i = 0; i <= 120; i++) { float x = -90 + i * 10.5f, a = x / passo + t * v + s; p.push_back({x, y - amp * (std::pow(.5f + .5f * std::sin(a), 1.8f) + .15f * std::sin(a * 2.7f))}); } auto k = p; k.push_back({1200, 2000}); k.push_back({-90, 2000});
  T.pinta(poligono(k), pintura(degrade({0, y - amp}, {0, y + 500}, c, mistura(c, hex(0x0a1026), .6f)), .12f, s, 10)); linha(T, p, 8, s); { auto e = p; for (int i = 120; i >= 0; i--) { float a = std::pow(.5f + .5f * std::sin(p[i].x / passo + t * v + s), 1.8f); e.push_back(p[i] + V2{0, 9 + 34 * a * (.6f + .4f * std::sin(i * .9f))}); } T.pinta(poligono(e), mistura(cr, hex(0xdfe8ff), .45f)); linha(T, p, 8, s); } for (int i = 0; i < 34; i++) { int j = 4 + (int)(sorteio(s, i) * 110); float d = sorteio(s + 1, i, 34, 300); V2 a = p[j] + V2{0, d}; T.traco(fio(a, a + V2{22, -10}, a + V2{52, -6}, a + V2{74, 6}), 4, 2, alfa(cr, .5f)); }
}
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t, z = 1.02f + .05f * suave(t / 2.6f);
  static const Tela f = [&] { Tela c(T.w, T.h); c.m = amplia(T.ampliaBase); c.ampliaBase = T.ampliaBase; ceu(c, 0, 1100); for (int i = 0; i < 9; i++) c.pinta(elipse({sorteio(41, i) * 1080, 120.f + sorteio(42, i) * 420}, sorteio(43, i, 200, 420), sorteio(44, i, 60, 120)), hex(0x1a2348, .8f)); c.desfoca(16); return c; }();
  float ra = t > 1.35f ? std::exp(-(t - 1.35f) * 6) * (t > 1.45f && t < 1.53f ? .3f : 1) : 0; cola(T, f, z, {540, 1000}); if (ra > .01f) T.tudo(hex(0x93a6ec, .55f * ra)); T.aplica(move(540, 1000) * amplia(z) * move(-540, -1000));
  onda(T, t, 1080, 120, 150, 1.1f, hex(0x243a78), hex(0x5f78bd), 3); 
  float a = 520 / 175.f + t * 1.7f + 9, y = 1235 - 150 * std::pow(.5f + .5f * std::sin(a), 1.8f); Tela b = camada(T); b.aplica(move(520, y + 92) * gira(-13 * std::cos(a)) * amplia(1.55f)); barco(b, t, 1); clima(b, mistura(hex(0x7682c4), hex(0xdfe6ff), ra)); T.junta(b);
  onda(T, t, 1370, 150, 175, 1.7f, hex(0x1f3270), hex(0x6f88cc), 9); onda(T, t, 1600, 130, 210, 2.2f, hex(0x182856), hex(0x5a72b8), 14);
  for (int i = 0; i < 110; i++) { float v = sorteio(51, i, 1500, 2100), Y = std::fmod(sorteio(52, i) * 2200 + t * v, 2200.f) - 140, X = sorteio(53, i) * 1300 - Y * .16f; T.traco({{X, Y}, {X - 11, Y + 68}}, 3, 1.5f, hex(0xb9c6ee, .38f)); }
  acabamento(T); legenda(q, {"E tinha um barco", "no mar."}, .15f);
}
CENA(cena)
