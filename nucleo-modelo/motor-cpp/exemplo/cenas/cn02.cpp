// Estilo 2: nanquim em papel. O traço se desenha com grossura de pincel; aguada feita por ruído.
#include "comum.hpp"
static void pincel(Tela& T, const std::vector<V2>& p, float k, float g, Cor c, int sem) {
  if (k <= 0) return; int n = (int)p.size(), m = std::max(2, (int)(n * limita(k)));
  for (int i = 0; i + 1 < m; i++) { float u = (float)i / n, r = g * (.35f + .65f * std::sin(PI * std::pow(u, .6f))) * (.75f + .5f * ruido(u * 14, sem * 5.f)); T.traco({p[i], p[i + 1]}, std::max(1.5f, r), c); }
}
static std::vector<V2> densa(const std::vector<V2>& a) { std::vector<V2> r; for (size_t i = 0; i + 1 < a.size(); i++) for (int k = 0; k < 6; k++) r.push_back(a[i] + (a[i + 1] - a[i]) * (k / 6.f)); r.push_back(a.back()); return r; }
static std::vector<V2> serra(float y, float alt, int sem) { std::vector<V2> p; for (int i = 0; i <= 180; i++) { float x = -80 + i * 7.f; p.push_back({x, y - alt * std::pow(nuvens(x * .0042f + sem * 9, sem, 5), 1.6f)}); } return p; }
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t + .3f; Cor tinta = hex(0x16161c);
  T.tudo(Tinta([](V2 p) { float n = nuvens(p.x * .012f, p.y * .012f, 5), f = ruido(p.x * .9f, p.y * .25f); return mistura(hex(0xf1e8d6), hex(0xdccdb0), limita(n * .8f + f * .12f - .1f)); }));
  Camera c; c.zoom = std::exp(Trilha{.1f, -.02f, {{.0f, 2.8f, -.1f, suave}}}(t)); c.olha = {540 + Trilha{-40, 10, {{0, 2.6f, 60, suave}}}(t), 960};
  T.guarda(); T.aplica(c.camada(3)); float s = suave(t / 1.1f);
  T.pinta(circulo({745, 640}, 150 * mola((t - .1f) / .8f, .06f)), Tinta([](V2 p) { return alfa(hex(0xc8321f), .78f + .22f * nuvens(p.x * .03f, p.y * .03f)); })); T.volta();
  for (int i = 0; i < 2; i++) {
    T.guarda(); T.aplica(c.camada(2.4f - i * .6f)); auto p = serra(1120 + i * 190, 520 - i * 90, i + 2); float k = suave((t - .1f - i * .22f) / 1.2f), op = (.26f + i * .2f) * k; float base = 1120 + i * 190;
    Forma f = poligono(p); f.linha({1300, 2300}).linha({-200, 2300}); Mascara m = T.cobre(f);
    T.pinta(m, Tinta([=](V2 v) { return mistura(alfa(hex(0xf1e8d6), k), hex(0xf1e8d6, k), 0); }));
    T.pinta(m, Tinta([=](V2 v) { float d = limita((v.y - base + 420) / 620), n = nuvens(v.x * .007f + i * 8, v.y * .009f, 5); return alfa(tinta, op * (1 - d) * limita(n * 2.1f - .25f)); }));
    pincel(T, p, k, 11 + i * 6, alfa(tinta, .6f + i * .2f), i); T.volta(); }
  // galho e pássaro
  T.guarda(); T.aplica(c.camada(.9f)); pincel(T, densa(fio({-60, 1580}, {240, 1510}, {420, 1640}, {830, 1460})), suave((t - .5f) / .9f), 44, tinta, 7); pincel(T, densa(fio({420, 1580}, {520, 1500}, {560, 1450}, {600, 1330})), suave((t - .95f) / .6f), 20, tinta, 9);
  for (int i = 0; i < 15; i++) { float u = sorteio(i, 1), e = mola((t - 1.15f - i * .035f) / .45f, .2f); V2 o = i < 6 ? V2{mistura(440, 610, u), mistura(1530, 1325, u)} : V2{mistura(160, 830, u), mistura(1555, 1465, u)}; if (e <= 0) continue; o = o + V2{sorteio(i, 2, -26, 26), sorteio(i, 3, -40, 14)};
    for (int k = 0; k < 5; k++) { float a = k * 2 * PI / 5 + i; T.pinta(circulo(o + V2{std::cos(a), std::sin(a)} * (13 * e), 12 * e), hex(0xc8321f, .62f)); } T.pinta(circulo(o, 5 * e), tinta); }
  for (int i = 0; i < 9; i++) { float u = t * .22f + sorteio(i, 11), k = std::fmod(u, 1.f); V2 o{sorteio(i, 12, 60, 900) + k * 260 + 40 * std::sin(u * 9), 1330 + k * 620}; T.guarda(); T.aplica(move(o.x, o.y) * gira(u * 300) * amplia(1, .55f + .35f * std::sin(u * 14))); T.pinta(elipse({0, 0}, 15, 10), hex(0xc8321f, .75f * limita((t - 1.2f) * 2) * std::sin(PI * k))); T.volta(); }
  float v = t * 9, bate = std::sin(v), px = vai(t, .9f, 2.6f, -160, 700, power2_out), py = 1010 - 90 * std::sin(limita((t - .9f) / 2.6f) * PI * .8f); if (t > .9f) { T.aplica(move(px, py) * gira(-8)); T.pinta(organica({{-120, 14}, {-40, -20}, {50, -28}, {96, -8}, {60, 20}, {-30, 26}}), tinta); T.pinta(poligono({{90, -14}, {132, -2}, {90, 6}}), hex(0xc8321f)); T.pinta(circulo({70, -12}, 5), hex(0xf1e8d6));
    for (int s2 : {0, 1}) T.pinta(organica({{-30 + s2 * 12.f, -8}, {-70, -60 * bate - 20}, {-110 - s2 * 20.f, -170 * bate}, {-20, -90 * bate}, {34, -10}}), alfa(tinta, s2 ? 1 : .6f)); }
  T.volta(); T.vinheta(.22f); letreiro(T, "NANQUIM", {540, 330}, 124, t - .2f, tinta, tinta, 0);
}
CENA(cena)
