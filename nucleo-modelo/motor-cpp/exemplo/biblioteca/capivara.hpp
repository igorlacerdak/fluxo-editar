// Capivara (personagem original da prova). Origem no centro da cabeça; altura total ~900.
#pragma once
#include "motor.hpp"
struct Capivara {
  Cor pelo = hex(0xb9773f), sombra = hex(0x8f5530), focinho = hex(0x9a5f38), linha = hex(0x2c1a1d);
  Expressao rosto = NEUTRO; float olhos = 1; V2 olhar{0, 0}; float cabeca = 0, respira = 0, aceno = 0;
  void desenha(Tela& T) const {
    const float G = 13, g = 7; V2 luz{-26, -20};
    T.pinta(elipse({0, 640}, 330, 46), radial({0, 640}, 330, hex(0x1a1030, .5f), hex(0x1a1030, 0)));
    // corpo e patas
    T.guarda(); T.aplica(move(0, 620) * amplia(1 - respira * .012f, 1 + respira * .02f) * move(0, -620));
    for (int s : {-1, 1}) T.toon(caixa(s * 120 - 62, 540, 124, 96, 44), sombra, hex(0x74432a), luz, G, linha);
    T.toon(organica({{0, 120}, {190, 190}, {262, 400}, {215, 580}, {0, 618}, {-215, 580}, {-262, 400}, {-190, 190}}), pelo, sombra, luz, G, linha);
    T.pinta(organica({{0, 330}, {112, 390}, {128, 500}, {0, 580}, {-128, 500}, {-112, 390}}), hex(0xdba36a, .75f));
    braco(T, -1, 0, luz, G); T.volta();
    // cabeça
    T.guarda(); T.aplica(move(0, 170) * gira(cabeca) * move(0, -170));
    for (int s : {-1, 1}) { T.toon(elipse({s * 150.f, -196}, 34, 40), pelo, sombra, luz, G, linha); T.pinta(elipse({s * 150.f, -190}, 15, 21), hex(0xe59a86)); }
    T.toon(organica({{0, -212}, {140, -190}, {204, -60}, {216, 130}, {150, 232}, {0, 246}, {-150, 232}, {-216, 130}, {-204, -60}, {-140, -190}}), pelo, sombra, luz, G, linha);
    float dx = olhar.x * 14, dy = olhar.y * 8;
    T.toon(organica({{dx, -52 + dy}, {124 + dx, -36 + dy}, {172 + dx, 60 + dy}, {160 + dx, 178 + dy}, {dx, 216 + dy}, {-160 + dx, 178 + dy}, {-172 + dx, 60 + dy}, {-124 + dx, -36 + dy}}), focinho, hex(0x7d4a2c), luz, g, linha);
    for (int s : {-1, 1}) { T.guarda(); T.aplica(move(dx + s * 62, 6 + dy) * gira(s * 24.f)); T.pinta(elipse({0, 0}, 25, 15), linha); T.volta(); } T.traco({{dx, 44 + dy}, {dx, 92 + dy}}, 8, linha);
    boca(T, dx, 124 + dy, g); for (int s : {-1, 1}) olho(T, s, dx, dy, g);
    // tangerina na cabeça
    T.guarda(); T.aplica(move(0, -258) * gira(-cabeca * .6f)); T.toon(circulo({0, 0}, 62), hex(0xff9d2e), hex(0xe06f17), {-16, -14}, 10, linha); T.toon(organica({{4, -58}, {40, -92}, {84, -84}, {48, -54}}), hex(0x6bb04a), hex(0x3f8038), {-5, -5}, 7, linha); T.volta();
    T.volta(); braco(T, 1, aceno, luz, G);
  }
 private:
  void braco(Tela& T, int s, float ac, V2 luz, float G) const {   // aceno 0 = descansa, 1 = levantado
    V2 o{s * 196.f, 262}, c{s * mistura(292, 372, ac), mistura(380, 300, ac)}, m{s * mistura(222, 398, ac), mistura(476, 60, ac)};
    auto p = fio(o, o + (c - o) * .7f, c, m); T.traco(p, 96 + G * 2, 84 + G * 2, linha); T.traco(p, 96, 84, s < 0 ? pelo : mistura(pelo, sombra, .55f * (1 - ac)));
  }
  void olho(Tela& T, int s, float dx, float dy, float g) const {
    const Expressao& e = rosto; float A = std::max(.04f, e.olho * olhos); V2 o{s * 134 + dx * .6f, -98 + dy}; Forma f = elipse(o, 38, 41 * A);
    if (A < .16f) T.traco(fio(o + V2{-36, 0}, o + V2{-16, 14}, o + V2{16, 14}, o + V2{36, 0}), 11, linha);
    else { T.pinta(f, hex(0xfffaf0)); Mascara k = T.cobre(f); T.recorte = &k; V2 p = o + V2{olhar.x * 14, olhar.y * 13}; T.pinta(circulo(p, 24 * e.pupila), linha); T.pinta(circulo(p + V2{-9, -10}, 9 * e.pupila), hex(0xffffff)); T.recorte = nullptr; T.contorno(f, g, linha); }
    float y = -166 - e.sobrancelhaY * (e.sobrancelhaY > 0 ? .35f : 1) - (s > 0 ? e.assimetria : 0) + dy; T.guarda(); T.aplica(move(s * 130 + dx * .6f, y) * gira(s * -e.sobrancelhaGiro)); T.traco(fio({-46, 6}, {-18, -10}, {18, -10}, {46, 6}), 20, 20, linha); T.volta();
  }
  void boca(Tela& T, float x, float y, float g) const {
    const Expressao& e = rosto; float L = 52 * e.bocaL, C = 26 * e.bocaCurva, A = 60 * e.bocaA;
    if (A < 7) { T.traco(fio({x - L, y - C * .5f}, {x - L * .4f, y + C}, {x + L * .4f, y + C}, {x + L, y - C * .5f}), 9, linha); return; }
    Forma f; f.em({x - L, y - C * .5f}).curva({x - L * .4f, y - C * .1f - A * .35f}, {x + L * .4f, y - C * .1f - A * .35f}, {x + L, y - C * .5f}).curva({x + L * .8f, y + C + A}, {x - L * .8f, y + C + A}, {x - L, y - C * .5f});
    T.pinta(f, hex(0x5a1522)); Mascara k = T.cobre(f); T.recorte = &k; T.pinta(elipse({x, y + C + A * .85f}, L * .62f, A * .5f), hex(0xf0697a)); if (e.bocaCurva > .3f) T.pinta(caixa(x - 27, y - 24, 54, 34, 7), hex(0xfff6e4)); T.recorte = nullptr; T.contorno(f, g + 1, linha);
  }
};
