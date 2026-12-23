// Peixe mal-humorado. olho 0 fechado, 1 normal; gira em graus (tambor); onda = agitação da água.
#pragma once
#include "tinta_madrugada.hpp"
struct Peixe { float olho = 1, gira = 0, onda = 7, olhar = 0; };

static void peixe(Tela& T, Lapis& p, V2 o, float t, const Peixe& x) {
  T.guarda(); T.aplica(move(o.x, o.y) * gira(-4 + 3 * std::sin(t * 2))); float c = 10 * std::sin(t * 5); Cor lar = hex(0xe0662f);
  p.f(organica({{-58, 0}, {-100, -44 + c}, {-122, -30 + c}, {-106, 2 + c * .5f}, {-120, 36 - c}, {-96, 42 - c}}), hex(0xc94f27)); p.f(organica({{-14, -38}, {10, -70}, {40, -56}, {40, -34}}), hex(0xc94f27));
  p.f(organica({{-66, 0}, {-22, -42}, {40, -44}, {82, -12}, {80, 18}, {34, 44}, {-24, 38}}), degrade({0, -40}, {0, 44}, lar, hex(0xeaa05a)));
  p.l(fio({30, -36}, {16, -12}, {16, 14}, {28, 34}), .8f); p.f(organica({{0, 12}, {-26, 30}, {-34, 20}, {-20, 6}}), hex(0xc94f27)); for (int i = 0; i < 4; i++) p.l(fio({-34 + i * 13.f, -14 + (i % 2) * 18.f}, {-28 + i * 13.f, -8 + (i % 2) * 18.f}, {-28 + i * 13.f, 0 + (i % 2) * 18.f}, {-34 + i * 13.f, 6 + (i % 2) * 18.f}), .6f);
  float A = x.olho; Forma e = organica({{44, -5 - 9 * A}, {72, -5 - 9 * A}, {74, -2}, {58, -3 + 8 * A}, {44, -2 + A}}); p.f(e, hex(0xf3efe6)); { Mascara k = T.cobre(e); const Mascara* antes = T.recorte; Mascara j = k; if (antes) for (int yy = 0; yy < j.h; yy++) for (int xx = 0; xx < j.w; xx++) j.v[(size_t)yy * j.w + xx] *= antes->em(xx + j.x0, yy + j.y0); T.recorte = &j; T.pinta(circulo({67 - 6 * x.olhar, -5}, 6), TINTA); T.recorte = antes; } p.l(reta({40, -5 - 12 * A}, {76, -5 - 10 * A}), 1.7f); p.l(fio({62, 22}, {70, 17}, {76, 17}, {82, 22}), .9f); T.volta();
}
