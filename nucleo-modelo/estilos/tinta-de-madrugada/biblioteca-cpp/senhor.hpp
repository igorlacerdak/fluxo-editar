// Senhor da lavanderia. Origem no centro da cabeça. testa = sobrancelha sobe (px); giro + = bravo, - = triste (graus);
// boca + sorri, - triste; abre 0..1; bigode e cabeca em graus. Vista 3/4.
#pragma once
#include "tinta_madrugada.hpp"
struct Senhor { V2 olhar{-.62f, 0}; float olho = 1, testa = 0, cabeca = 0, bigode = 0, respira = 0, giro = 0, boca = 0, abre = 0; };

static void senhor(Tela& T, Lapis p, float t, const Senhor& x = {}) {
  T.guarda(); T.aplica(move(0, 780) * amplia(1 - .003f * x.respira, 1 + .007f * x.respira) * move(0, -780));
  Tinta pele = degrade({-60, -170}, {110, 190}, hex(0xe39a80), hex(0xc9776a)), casaco = pintura(degrade({-180, 260}, {190, 760}, hex(0xc4882f), hex(0x97602c)), .05f, 31);
  // braço de trás e tronco
  p.f(organica({{130, 285}, {214, 330}, {286, 470}, {270, 590}, {170, 640}, {120, 600}, {186, 530}, {150, 430}}), casaco); 
  p.f(organica({{-52, 150}, {48, 150}, {54, 262}, {0, 330}, {-58, 262}}), pele); 
  p.f(organica({{-10, 262}, {84, 246}, {164, 292}, {190, 420}, {186, 820}, {-172, 820}, {-170, 420}, {-146, 292}, {-84, 246}}), casaco);
  Forma gola = organica({{-62, 238}, {-10, 272}, {58, 236}, {44, 350}, {-14, 470}, {-60, 350}}); p.f(gola, hex(0xd9d8d2)); { Mascara k = T.cobre(gola); T.recorte = &k; for (int i = 0; i < 5; i++) T.traco(fio({-80, 300 + i * 34.f}, {-30, 316 + i * 34.f}, {30, 316 + i * 34.f}, {80, 296 + i * 34.f}), 7, hex(0x6c7f9c)); T.recorte = nullptr; } 
  p.f(organica({{-52, 168}, {44, 160}, {54, 244}, {-4, 292}, {-58, 246}}), pele); p.l(fio({-20, 196}, {-24, 220}, {-18, 240}, {-8, 262}), .7f);
  p.l(fio({-14, 470}, {-12, 560}, {-10, 660}, {-10, 820})); for (int i = 0; i < 3; i++) p.f(circulo({8, 510 + i * 70.f}, 9), hex(0x5e3a24));
  p.l(fio({-120, 420}, {-104, 440}, {-96, 470}, {-100, 500}), .8f); p.l(fio({120, 470}, {104, 500}, {106, 530}, {116, 560}), .8f);
  p.f(organica({{-128, 286}, {-206, 330}, {-268, 470}, {-262, 590}, {-196, 640}, {-140, 606}, {-176, 530}, {-140, 430}}), casaco); p.l(fio({-250, 500}, {-228, 512}, {-206, 512}, {-190, 502}), .8f); p.l(fio({272, 500}, {250, 514}, {222, 514}, {200, 504}), .8f);
  // cesto de roupa
  p.f(organica({{-150, 600}, {-120, 540}, {-40, 556}, {10, 516}, {90, 540}, {150, 600}, {0, 650}}), hex(0xb9c4cc)); p.f(organica({{-30, 604}, {0, 530}, {80, 520}, {140, 596}, {60, 640}}), hex(0x8b5d74)); p.l(fio({40, 540}, {30, 566}, {44, 584}, {36, 604}), .7f);
  p.f(poligono({{-196, 602}, {196, 594}, {160, 860}, {-160, 860}}), pintura(hex(0x5d7f95), .06f, 33)); p.f(caixa(-208, 588, 416, 34, 14), hex(0x7899ab)); for (int i = 0; i < 6; i++) p.l(reta({-150 + i * 58.f, 640}, {-138 + i * 54.f, 830}), .8f);
  for (int s : {-1, 1}) for (int i = 0; i < 4; i++) p.f(caixa(s * 176 - 38 + i * 19.f, 578 + (i % 3 ? 0 : 5), 20, 58, 10), pele);
  // cabeça, virada para a máquina
  T.guarda(); T.aplica(move(0, 170) * gira(-5 + x.cabeca) * move(0, -170));
  p.f(organica({{112, -8}, {146, -24}, {158, 14}, {138, 54}, {110, 46}}), pele); p.l(fio({124, 4}, {142, 0}, {142, 24}, {126, 32}), .8f);
  p.f(organica({{-6, -196}, {74, -182}, {122, -104}, {124, 20}, {104, 122}, {48, 190}, {-30, 196}, {-88, 146}, {-114, 50}, {-116, -80}, {-78, -172}}), pele);
  p.f(organica({{74, -96}, {126, -112}, {150, -60}, {136, 0}, {112, 10}, {100, -28}, {84, -44}}), PRETO); p.f(organica({{-116, -84}, {-98, -96}, {-96, -56}, {-108, -30}, {-122, -44}}), PRETO);
  p.l(fio({0, -198}, {8, -236}, {36, -250}, {60, -236}), .8f); p.l(fio({10, -198}, {10, -226}, {-14, -248}, {-38, -240}), .8f); p.l(fio({-60, -132}, {-30, -140}, {10, -140}, {40, -130}), .7f); p.l(fio({-46, -114}, {-24, -120}, {6, -120}, {26, -112}), .7f);
  float ab = std::max(.03f, x.olho); for (int s : {-1, 1}) { V2 o{s < 0 ? -72.f : 28.f, -26}; float w = s < 0 ? 34 : 42; 
    Forma e = organica({{o.x - w, o.y - 9 * ab}, {o.x, o.y - 12 * ab}, {o.x + w, o.y - 9 * ab}, {o.x + w * .8f, o.y + 13 * ab}, {o.x, o.y + 21 * ab}, {o.x - w * .8f, o.y + 13 * ab}}); T.pinta(e, hex(0xf1ede6)); Mascara k = T.cobre(e); T.recorte = &k; T.pinta(circulo({o.x + w * x.olhar.x, o.y + 1 + 9 * x.olhar.y}, 11), TINTA); T.recorte = nullptr; p.l(e.c[0], .8f); p.l(reta({o.x - w - 3, o.y + 2 - 12 * ab}, {o.x + w + 3, o.y + 2 - 13 * ab}), 1.5f); p.l(fio({o.x - w * .5f, o.y + 32}, {o.x, o.y + 40}, {o.x + w * .5f, o.y + 36}, {o.x + w, o.y + 24}), .7f);
    T.guarda(); T.aplica(move(o.x, o.y - 40 - (s > 0 ? 16 + x.testa : x.testa * .15f) - 10 * std::max(0.f, ab - 1) + 9 * std::max(0.f, 1 - std::max(.4f, ab))) * gira((s < 0 ? 5.f : -9.f) - s * x.giro)); p.f(organica({{-w - 8, 12}, {-w + 4, -14}, {0, -20}, {w, -12}, {w + 10, 14}, {0, 8}}), PRETO); T.volta(); }
  p.f(organica({{-58, -22}, {-34, -10}, {-18, 40}, {-26, 72}, {-62, 84}, {-100, 72}, {-108, 44}, {-86, 24}}), degrade({-60, -20}, {-60, 84}, hex(0xe0937a), hex(0xd4685c))); p.l(fio({-44, 60}, {-36, 54}, {-28, 56}, {-26, 66}), .8f);
  T.guarda(); T.aplica(move(-24, 100) * gira(x.bigode) * move(24, -100)); p.f(organica({{-64, 80}, {-20, 72}, {40, 88}, {78, 132}, {60, 138}, {10, 124}, {-46, 128}, {-92, 140}, {-126, 128}, {-108, 94}}), PRETO); T.volta(); if (x.abre > .03f) { float a = 34 * x.abre, c = std::max(0.f, x.boca); Forma b = organica({{-62 - 6 * c, 146 - 9 * c}, {-24, 143 + 3 * c}, {16 + 6 * c, 147 - 9 * c}, {8, 150 + a}, {-24, 154 + a * 1.15f}, {-54, 150 + a}}); p.f(b, hex(0x4a1a24)); Mascara k = T.cobre(b); T.recorte = &k; T.pinta(elipse({-24, 158 + a}, 24, a * .45f), hex(0xc8606a)); T.recorte = nullptr; }
  else p.l(fio({-60, 156 - 9 * x.boca}, {-40, 150 + 9 * x.boca}, {-10, 150 + 9 * x.boca}, {10, 158 - 9 * x.boca}), .9f); T.volta(); T.volta();
}
