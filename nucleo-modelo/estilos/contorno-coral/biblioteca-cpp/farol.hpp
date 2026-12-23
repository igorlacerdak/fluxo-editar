// Mar, farol, barco e lampião do estilo "contorno coral".
#pragma once
#include "contorno_coral.hpp"
// Céu pintado. dia 0 = noite, 1 = coral. Horizonte em y = hor.
static void ceu(Tela& T, float dia, float hor) {
  T.tudo(pintura(degrade({0, 0}, {0, hor}, mistura(hex(0x121936), hex(0xee8f8a), dia), mistura(hex(0x2c3f78), hex(0xffc58e), dia)), .035f, 4, 8));
  for (int i = 0; i < 7; i++) { float y = 200.f + i * 95 + sorteio(3, i) * 60, x = sorteio(4, i) * 1080, w = sorteio(5, i, 170, 380); T.pinta(organica({{x - w, y}, {x - w * .4f, y - 26}, {x + w * .3f, y - 18}, {x + w, y + 4}, {x + w * .2f, y + 16}}), alfa(mistura(hex(0x26356a), hex(0xf7a99a), dia), .55f)); }
}
static void estrelas(Tela& T, float t, float f) { for (int i = 0; i < 70; i++) T.pinta(circulo({sorteio(11, i) * 1080, sorteio(12, i) * 900}, sorteio(13, i, 1.5f, 3.4f)), alfa(hex(0xfff1cf), f * (.55f + .45f * std::sin(t * 3 + i)))); }
// Mar com riscos de luz que piscam. solX = coluna de luz.
static void mar(Tela& T, float t, float dia, float hor, float solX, float forca = 1) {
  T.pinta(caixa(-60, hor, 1200, 1980 - hor), pintura(degrade({0, hor}, {0, 1920}, mistura(hex(0x26397a), hex(0x5a6fae), dia), mistura(hex(0x0e1530), hex(0x24387f), dia)), .10f, 8, 0));
  for (int i = 0; i < 330; i++) { float z = std::pow(sorteio(21, i), 1.7f), y = hor + 8 + z * (1900 - hor), L = 12 + z * 74, x = std::fmod(sorteio(22, i) * 1200 + t * (6 + 26 * z), 1200.f) - 60, q = .5f + .5f * std::sin(t * sorteio(24, i, 1.6f, 3.6f) + i), c = std::exp(-std::pow((x - solX) / (120 + z * 190), 2.f)) * forca;
    T.traco(fio({x - L / 2, y}, {x - L / 5, y - 3 - z * 6}, {x + L / 5, y - 3 - z * 6}, {x + L / 2, y}), 1.4f + z * 3.2f, .8f, alfa(mistura(mistura(hex(0x4c63a8), hex(0x8fa2d6), dia), hex(0xffdf9c), c), (.18f + .7f * c) * q)); }
}
// Base da torre em (0, 0), topo da luz em (0, -572). acesa 0..1.
static void farol(Tela& T, float acesa) {
  Forma torre = poligono({{-78, 0}, {-48, -520}, {48, -520}, {78, 0}}); T.pinta(torre, hex(0xf6e7d2));
  dentro(T, torre, [&] { for (int i = 0; i < 3; i++) T.pinta(caixa(-90, -455.f + i * 175, 180, 84), hex(0xd9483f)); borda(T, torre, alfa(hex(0x4a3f86), .55f), {-40, 0}); tracinhos(T, -76, -510, 152, 500, 46, 90, 20, alfa(TINTA, .8f), 31, 2.6f); }); nanquim(T, torre, 5, TINTA, 51, FIRME);
  for (int i = 0; i < 2; i++) peca(T, caixa(-12, -340.f + i * 175, 24, 40, 12), hex(0x2a2f58), 4, 52 + i);
  peca(T, caixa(-20, -62, 40, 62, 16), hex(0x7a3a2a), 4, 54);
  Forma vidro = caixa(-34, -606, 68, 70); T.pinta(vidro, mistura(hex(0x3a4a86), hex(0xffe9a6), acesa)); nanquim(T, vidro, 4, TINTA, 55, FIRME); linha(T, {{-11, -606}, {-11, -536}}, 3, 56); linha(T, {{11, -606}, {11, -536}}, 3, 57);
  peca(T, poligono({{-46, -606}, {0, -664}, {46, -606}}), hex(0xc23c38), 5, 58); T.traco({{0, -664}, {0, -694}}, 5, TINTA);
  peca(T, caixa(-66, -538, 132, 18), hex(0x4a3438), 4, 59); for (int i = -3; i < 4; i++) T.traco({{i * 20.f, -538}, {i * 20.f, -562}}, 3, TINTA); T.traco({{-64, -562}, {64, -562}}, 3.5f, TINTA);
}
static void pedra(Tela& T) { Forma p = organica({{-330, 60}, {-250, -10}, {-150, -30}, {-60, -66}, {70, -62}, {170, -20}, {290, 0}, {380, 80}, {200, 120}, {-180, 118}}); peca(T, p, hex(0x54406a), 6, 61); dentro(T, p, [&] { borda(T, p, alfa(hex(0xffb98c), .8f), {16, 16}); tracinhos(T, -330, -50, 700, 160, 70, 64, 34, TINTA, 62, 3.4f); }); }
// Facho de luz para os lados; g = giro do farol (rad).
static void facho(Tela& T, V2 o, float g, float forca) { for (int l = 0; l < 2; l++) { float c = std::cos(g + l * PI), L = 1300 * c, ab = 40 + 120 * std::fabs(c); T.pinta(poligono({o, {o.x + L, o.y - ab}, {o.x + L, o.y + ab}}), Tinta([=](V2 p) { float d = std::fabs(p.x - o.x) / (std::fabs(L) + 1), v = std::fabs(p.y - o.y) / (std::fabs(p.x - o.x) / (std::fabs(L) + 1) * ab + 1); return alfa(hex(0xffd98a), forca * .8f * std::pow(limita(1 - d), 1.4f) * limita(1 - v)); }), Modo::soma); } halo(T, o, 230, hex(0xffc766), .8f * forca); }
// Barquinho com pescador. Origem na linha d'água.
static void barco(Tela& T, float t, float medo) {
  T.traco({{30, -60}, {30, -330}}, 10, TINTA); peca(T, organica({{42, -318}, {150, -210}, {176, -96}, {42, -92}}), CREME, 5, 71); tracinhos(T, 52, -270, 90, 160, 14, 84, 24, hex(0x8c7a5a), 72, 3);
  T.guarda(); T.aplica(move(-70, -60) * gira(-4 * medo + 2 * std::sin(t * 5)));
  peca(T, organica({{-52, 20}, {-46, -58}, {0, -82}, {46, -58}, {54, 20}}), hex(0x3a5aa8), 5, 73); peca(T, elipse({0, -112}, 40, 42), PELE, 5, 74); pontinhos(T, {-20, -100}, 12, 9, RUBOR, 26, 75); pontinhos(T, {22, -100}, 12, 9, RUBOR, 26, 76);
  peca(T, organica({{-40, -104}, {0, -92}, {40, -104}, {34, -62}, {0, -46}, {-34, -62}}), hex(0xf2ece2), 4, 77); for (int l = -1; l < 2; l += 2) T.pinta(elipse({4 + l * 15.f, -120}, 4.5f, 6), TINTA); T.pinta(elipse({4, -84}, 7, 3 + 7 * medo), hex(0x2b0f18));
  peca(T, organica({{-62, -134}, {-36, -146}, {-30, -178}, {0, -188}, {30, -178}, {36, -146}, {62, -134}, {0, -138}}), hex(0xeab54a), 5, 78); T.volta();
  Forma c = organica({{-190, -76}, {0, -52}, {196, -84}, {150, 24}, {0, 46}, {-140, 24}}); peca(T, c, hex(0xc8473c), 6, 79); dentro(T, c, [&] { T.pinta(organica({{-210, -86}, {0, -58}, {210, -94}, {206, -62}, {0, -28}, {-206, -50}}), CREME); tracinhos(T, -170, -30, 330, 60, 22, 4, 40, TINTA, 80, 3); }); nanquim(T, c, 6, TINTA, 79, FIRME);
}
// Lampião pendurado pela alça em (0, 0). chama 0..1.
static void lampiao(Tela& T, float t, float chama) {
  float v = .92f + .08f * std::sin(t * 17) * std::sin(t * 7.3f); const Cor M = hex(0x8a6424);
  linha(T, fio({-62, 96}, {-70, -26}, {70, -26}, {62, 96}), 9, 91); peca(T, organica({{-44, 92}, {-24, 50}, {24, 50}, {44, 92}}), M, 6, 92); peca(T, caixa(-66, 86, 132, 26, 8), M, 6, 93);
  Forma g = organica({{-52, 114}, {-70, 190}, {-52, 262}, {52, 262}, {70, 190}, {52, 114}}); T.pinta(g, radial({0, 196}, 110, mistura(hex(0x3a4a78), hex(0xfff0b0), chama), mistura(hex(0x2a3560), hex(0xf0a030), chama)));
  if (chama > .02f) { float h = 74 * v * chama; Forma f; f.em({0, 236}).curva({-34, 226}, {-24, 236 - h * .7f}, {3 * std::sin(t * 9), 232 - h}).curva({24, 236 - h * .7f}, {34, 226}, {0, 236}); T.pinta(f, hex(0xfffbe6)); }
  nanquim(T, g, 6, TINTA, 94, FIRME); linha(T, fio({-40, 140}, {-52, 180}, {-50, 214}, {-42, 238}), 5, 95, hex(0xfffbe6)); for (int l = -1; l < 2; l += 2) linha(T, {{l * 64.f, 108}, {l * 64.f, 268}}, 7, 96 + l); peca(T, caixa(-74, 260, 148, 40, 10), M, 6, 98);
}
