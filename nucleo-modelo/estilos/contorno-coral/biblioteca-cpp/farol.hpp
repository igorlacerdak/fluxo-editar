// Mar, farol, barco e lampião do estilo "contorno coral".
#pragma once
#include "contorno_coral.hpp"
// Céu pintado. dia 0 = noite, 1 = coral. Horizonte em y = hor.
static void ceu(Tela& T, float dia, float hor) {
  T.pinta(caixa(-4000, -3000, 9000, 9000), pintura(degrade({0, 0}, {0, hor}, mistura(hex(0x121936), hex(0xee8f8a), dia), mistura(hex(0x2c3f78), hex(0xffc58e), dia)), .035f, 4, 8));
  for (int i = 0; i < 7; i++) { float y = 200.f + i * 95 + sorteio(3, i) * 60, x = sorteio(4, i) * 1080, w = sorteio(5, i, 170, 380); T.pinta(organica({{x - w, y}, {x - w * .4f, y - 26}, {x + w * .3f, y - 18}, {x + w, y + 4}, {x + w * .2f, y + 16}}), alfa(mistura(hex(0x26356a), hex(0xf7a99a), dia), .55f)); }
}
static void estrelas(Tela& T, float t, float f) { for (int i = 0; i < 70; i++) T.pinta(circulo({sorteio(11, i) * 1080, sorteio(12, i) * 900}, sorteio(13, i, 1.5f, 3.4f)), alfa(hex(0xfff1cf), f * (.55f + .45f * std::sin(t * 3 + i)))); }
// Mar com riscos de luz que piscam. solX = coluna de luz.
static void mar(Tela& T, float t, float dia, float hor, float solX, float forca = 1) {
  T.pinta(caixa(-1500, hor, 4200, 3400 - hor), pintura(degrade({0, hor}, {0, 1920}, mistura(hex(0x26397a), hex(0x5a6fae), dia), mistura(hex(0x0e1530), hex(0x24387f), dia)), .10f, 8, 0));
  for (int i = 0; i < 330; i++) { float z = std::pow(sorteio(21, i), 1.7f), y = hor + 8 + z * (1900 - hor), L = 12 + z * 74, x = std::fmod(sorteio(22, i) * 1200 + t * (6 + 26 * z), 1200.f) - 60, q = .5f + .5f * std::sin(t * sorteio(24, i, 1.6f, 3.6f) + i), c = std::exp(-std::pow((x - solX) / (120 + z * 190), 2.f)) * forca;
    T.traco(fio({x - L / 2, y}, {x - L / 5, y - 3 - z * 6}, {x + L / 5, y - 3 - z * 6}, {x + L / 2, y}), 1.4f + z * 3.2f, .8f, alfa(mistura(mistura(hex(0x4c63a8), hex(0x8fa2d6), dia), hex(0xffdf9c), c), (.18f + .7f * c) * q)); }
}
// Base da torre em (0, 0), topo da luz em (0, -572). acesa 0..1.
static void farol(Tela& T, float acesa) {
  Forma torre = poligono({{-78, 0}, {-48, -520}, {48, -520}, {78, 0}}); T.pinta(torre, hex(0xf6e7d2));
  dentro(T, torre, [&] { for (int i = 0; i < 3; i++) T.pinta(caixa(-90, -455.f + i * 175, 180, 84), hex(0xd9483f)); borda(T, torre, alfa(hex(0x4a3f86), .55f), {-40, 0}); tracinhos(T, -76, -510, 152, 500, 46, 90, 20, alfa(TINTA, .8f), 31, 2.6f); }); risca(T, torre, 5, 51);
  for (int i = 0; i < 2; i++) peca(T, caixa(-12, -340.f + i * 175, 24, 40, 12), hex(0x2a2f58), 4, 52 + i);
  peca(T, caixa(-20, -62, 40, 62, 16), hex(0x7a3a2a), 4, 54);
  Forma vidro = caixa(-34, -606, 68, 70); T.pinta(vidro, mistura(hex(0x3a4a86), hex(0xffe9a6), acesa)); risca(T, vidro, 4, 55); linha(T, {{-11, -606}, {-11, -536}}, 3, 56); linha(T, {{11, -606}, {11, -536}}, 3, 57);
  peca(T, poligono({{-46, -606}, {0, -664}, {46, -606}}), hex(0xc23c38), 5, 58); T.traco({{0, -664}, {0, -694}}, 5, TINTA);
  peca(T, caixa(-66, -538, 132, 18), hex(0x4a3438), 4, 59); for (int i = -3; i < 4; i++) T.traco({{i * 20.f, -538}, {i * 20.f, -562}}, 3, TINTA); T.traco({{-64, -562}, {64, -562}}, 3.5f, TINTA);
}
static void pedra(Tela& T) { Forma p = organica({{-330, 60}, {-250, -10}, {-150, -30}, {-60, -66}, {70, -62}, {170, -20}, {290, 0}, {380, 80}, {200, 120}, {-180, 118}}); peca(T, p, hex(0x54406a), 6, 61); dentro(T, p, [&] { borda(T, p, alfa(hex(0xffb98c), .8f), {16, 16}); tracinhos(T, -330, -50, 700, 160, 70, 64, 34, TINTA, 62, 3.4f); }); }
// Facho de luz para os lados; g = giro do farol (rad).
static void facho(Tela& T, V2 o, float g, float forca) { for (int l = 0; l < 2; l++) { float c = std::cos(g + l * PI), L = 1300 * c, ab = 40 + 120 * std::fabs(c); T.pinta(poligono({o, {o.x + L, o.y - ab}, {o.x + L, o.y + ab}}), Tinta([=](V2 p) { float d = std::fabs(p.x - o.x) / (std::fabs(L) + 1), v = std::fabs(p.y - o.y) / (std::fabs(p.x - o.x) / (std::fabs(L) + 1) * ab + 1); return alfa(hex(0xffd98a), forca * .8f * std::pow(limita(1 - d), 1.4f) * limita(1 - v)); }), Modo::soma); } halo(T, o, 230, hex(0xffc766), .8f * forca); }
// Onda grande de temporal: crista branca, corpo e espuma.
static float faseOnda(float x, float t, float passo, float v, int s) { return x / passo + t * v + s; }
static float cristaOnda(float a) { return std::pow(.5f + .5f * std::sin(a), 1.8f); }
static void vagalhao(Tela& T, float t, float y, float amp, float passo, float v, Cor c, Cor cr, int s) {
  std::vector<V2> p; for (int i = 0; i <= 400; i++) { float x = -2700 + i * 15.f, a = faseOnda(x, t, passo, v, s); p.push_back({x, y - amp * (cristaOnda(a) + .13f * std::sin(a * 2.7f + t))}); } auto k = p; k.push_back({3400, 3000}); k.push_back({-2800, 3000});
  T.pinta(poligono(k), pintura(degrade({0, y - amp}, {0, y + 500}, c, mistura(c, hex(0x0a1026), .6f)), .12f, s, 10));
  auto e = p; for (int i = 400; i >= 0; i--) { float a = cristaOnda(faseOnda(p[i].x, t, passo, v, s)); e.push_back(p[i] + V2{0, 8 + 40 * a * (.6f + .4f * std::sin(i * 1.3f + t * 3))}); } T.pinta(poligono(e), mistura(cr, hex(0xe6eeff), .5f)); linha(T, p, 7, s);
  for (int i = 0; i < 90; i++) { float x = -700 + sorteio(s, i) * 2500 - std::fmod(t * v * passo, 2500.f), d = sorteio(s + 1, i, 40, 330); if (x < -700) x += 2500; float a = faseOnda(x, t, passo, v, s), Y = y - amp * cristaOnda(a) + d, in = std::cos(a) * .35f * (1 - d / 500); T.traco(fio({x, Y}, {x + 24, Y - 11 - in * 20}, {x + 56, Y - 9 - in * 46}, {x + 84, Y + 4 - in * 70}), 4.5f, 1.5f, alfa(cr, .55f)); }
  for (int i = 0; i < 40; i++) { float u = std::fmod(t * 1.5f + sorteio(s + 5, i), 1.f), x = 1100 * sorteio(s + 6, i), a = cristaOnda(faseOnda(x, t - u * .3f, passo, v, s)); if (a > .7f) T.pinta(circulo({x - u * 90, y - amp * a - 70 * u + 130 * u * u}, 5 * (1 - u) + 1), hex(0xe6eeff, .9f * (1 - u))); }
}
// Barquinho com pescador. Origem na linha d'água. medo 0..1, sorri 0..1, olhar -1..1, aceno 0..1 (braço erguido e balançando), encolhe 0..1 (susto), inclina = graus do corpo contra o balanço.
static void barco(Tela& T, float t, float medo, float sorri = 0, V2 olhar = {0, 0}, float aceno = 0, float encolhe = 0, float inclina = 0) {
  float v = std::sin(t * 2.3f), vela = 14 * std::sin(t * 1.9f) + 8 * medo * std::sin(t * 6);
  T.traco({{30, -60}, {30, -330}}, 10 * GROSSO + 2, TINTA); T.traco({{30, -326}, {-186, -70}}, 3 * GROSSO, TINTA);
  Forma ve = organica({{42, -318}, {146 + vela, -214}, {176 + vela, -100}, {42, -92}}); peca(T, ve, CREME, 5, 71); dentro(T, ve, [&] { borda(T, ve, hex(0xc9b48c), {-22, -4}); linha(T, fio({44, -240}, {80, -232}, {110 + vela, -224}, {150 + vela, -210}), 3, 60); linha(T, fio({44, -166}, {90, -156}, {130 + vela, -150}, {190 + vela, -146}), 3, 61); tracinhos(T, 52, -290, 110, 190, 20, 84, 22, hex(0x8c7a5a), 72, 3); });
  peca(T, organica({{26, -330}, {-4 + v * 5, -344}, {-34 + v * 9, -334}, {-8 + v * 4, -326}, {26, -314}}), hex(0xd9483f), 3, 62);
  T.guarda(); T.aplica(move(-70, -60 + 9 * encolhe) * gira(inclina - 3 * medo + 2.5f * std::sin(t * 2.6f)));
  const Cor MG = hex(0x3a5aa8); auto braco = [&](V2 o, V2 e, V2 h) { std::vector<V2> p; for (int i = 0; i < 17; i++) { float u = i / 16.f; p.push_back(o * ((1 - u) * (1 - u)) + e * (2 * u * (1 - u)) + h * (u * u)); } T.traco(p, 48, 38, TINTA); T.traco(p, 48 - 9 * GROSSO, 38 - 9 * GROSSO, MG); };
  auto mao = [&](V2 h, float g) { T.guarda(); T.aplica(move(h.x, h.y) * gira(g)); peca(T, elipse({13, 0}, 7, 12), PELE, 3.5f, 64); peca(T, organica({{-14, 14}, {-17, -6}, {-12, -21}, {0, -25}, {11, -20}, {15, -4}, {12, 14}}), PELE, 4, 63); for (int i = -1; i < 2; i += 2) linha(T, {{i * 4.5f, -20}, {i * 4.f, -8}}, 2.6f, 65); T.volta(); };
  float ba0 = aceno * std::sin(t * 10.2f) * 23, ba1 = aceno * std::sin(t * 10.2f - .9f) * 27; V2 cot = V2{-86, -4} * (1 - aceno) + V2{-104, -62} * aceno, am = V2{-95, -4} * (1 - aceno) + (cot + V2{std::sin(ba0 * PI / 180), -std::cos(ba0 * PI / 180)} * 104.f) * aceno; am.x -= 34 * aceno * (1 - aceno) * 4 * .5f;
  braco({40, -38}, {74, -22}, {96, -62}); mao({99, -70}, 12 + 6 * encolhe); braco({-38, -40}, cot, am); if (aceno > .25f) mao(am + V2{0, -10}, ba1);
  Forma co = organica({{-54, 24}, {-48, -56}, {0, -82}, {48, -56}, {56, 24}}); peca(T, co, hex(0x3a5aa8), 5, 73); dentro(T, co, [&] { borda(T, co, hex(0x25397c), {-14, -4}); tracinhos(T, -44, -60, 90, 80, 14, 84, 12, hex(0x1c2a5c), 64, 2.6f); }); for (int i = 0; i < 2; i++) T.pinta(circulo({3, -30.f + i * 22}, 4), MOSTARDA);
  T.guarda(); T.aplica(move(olhar.x * 5, olhar.y * 4 + 15 * encolhe) * gira(olhar.x * 5 - inclina * .4f)); peca(T, elipse({0, -112}, 40, 42), PELE, 5, 74); peca(T, elipse({-40, -108}, 8, 11), PELE, 3.5f, 66); pontinhos(T, {-20, -100}, 12, 9, RUBOR, 30, 75); pontinhos(T, {24, -100}, 12, 9, RUBOR, 30, 76);
  Forma ba = organica({{-42, -106}, {-18, -94}, {4, -98}, {26, -94}, {42, -106}, {36, -62}, {16, -48}, {2, -40}, {-16, -48}, {-36, -62}}); peca(T, ba, hex(0xf2ece2), 4, 77); tracinhos(T, -30, -78, 60, 26, 14, 86, 10, hex(0x9b91a8), 65, 2.4f);
  float ab = limita(1 + .35f * medo - .55f * sorri, .12f, 1.4f) * limita((std::fabs(std::fmod(t + 1.1f, 2.6f) - 1.3f) - .04f) / .05f) * (1 - .6f * encolhe); for (int l = -1; l < 2; l += 2) { V2 o{4 + l * 15.f, -121}; if (sorri > .75f) linha(T, fio(o + V2{-7, 2}, o + V2{-3, -6}, o + V2{3, -6}, o + V2{7, 2}), 4, 67); else { T.pinta(elipse(o, 8, 9 * ab), hex(0xfdf6ec)); T.pinta(elipse(o + V2{olhar.x * 3.5f, olhar.y * 3.5f}, 4.6f, std::min(4.6f, 8 * ab)), TINTA); T.contorno(elipse(o, 8, 9 * ab), 2.4f * GROSSO, TINTA); } linha(T, {o + V2{-8.f, -15 - 3 * medo + l * 4 * medo}, o + V2{8.f, -15 - 3 * medo - l * 4 * medo}}, 5, 68, hex(0xe8dfd2)); }
  peca(T, elipse({5 + olhar.x * 2, -106}, 9, 7), hex(0xf07a68), 3, 69); float bo = 3 + 9 * medo + 5 * sorri; if (medo > .35f && sorri < .3f) { peca(T, organica({{-5 - 2 * medo, -76 + 5 * medo}, {4, -88}, {13 + 2 * medo, -76 + 5 * medo}, {4, -74 + 8 * medo + 1.5f * std::sin(t * 15)}}), hex(0x2b0f18), 3, 64); } else T.pinta(organica({{-8 - 5 * sorri, -88 - 3 * sorri}, {4, -87}, {16 + 5 * sorri, -88 - 3 * sorri}, {11, -86 + bo * .8f}, {4, -85 + bo}, {-3, -86 + bo * .8f}}), hex(0x2b0f18));
  peca(T, organica({{-64, -134}, {-36, -146}, {-30, -178}, {0, -188}, {30, -178}, {36, -146}, {64, -134}, {0, -138}}), hex(0xeab54a), 5, 78); linha(T, fio({-34, -150}, {-14, -145}, {14, -145}, {34, -150}), 5, 70, hex(0x8a5a22)); T.volta(); T.volta();
  Forma c = organica({{-190, -76}, {0, -52}, {196, -84}, {150, 24}, {0, 46}, {-140, 24}}); peca(T, c, hex(0xc8473c), 6, 79); dentro(T, c, [&] { borda(T, c, hex(0x8a2b34), {-10, -34}); T.pinta(organica({{-210, -86}, {0, -58}, {210, -94}, {206, -62}, {0, -28}, {-206, -50}}), CREME); tracinhos(T, -170, -30, 330, 60, 30, 4, 34, TINTA, 80, 3); }); risca(T, c, 6, 79);
  if (aceno <= .25f) { T.guarda(); T.aplica(move(-70, -60 + 9 * encolhe) * gira(inclina - 3 * medo + 2.5f * std::sin(t * 2.6f))); mao(am + V2{0, -4}, -8); T.volta(); }   // mão agarrada na borda
}
// Lampião pendurado pela alça em (0, 0). chama 0..1.
// Origem no centro da mão que segura. A alça passa por dentro dos dedos; o topo, o vidro e a base têm sempre a mesma medida.
static void lampiao(Tela& T, float t, float chama) {
  float v = .92f + .08f * std::sin(t * 17) * std::sin(t * 7.3f); const Cor M = hex(0xd59a26), E = hex(0xa8701a);
  std::vector<V2> al = fio({-72, 86}, {-80, 34}, {-66, -4}, {-24, -8}), ar = fio({24, -8}, {66, -4}, {80, 34}, {72, 86}); al.insert(al.end(), ar.begin(), ar.end());
  T.traco(al, 13 + 12 * GROSSO, 13 + 12 * GROSSO, TINTA); T.traco(al, 13, 13, M); { std::vector<V2> b; for (V2 q : al) b.push_back(q + V2{q.x < 0 ? -2.5f : 2.5f, -2}); T.traco(b, 4, 4, hex(0xf2c65c)); }
  Forma g; g.em({-65, 102}).curva({-74, 140}, {-72, 206}, {-60, 250}).curva({-30, 254}, {30, 254}, {60, 250}).curva({72, 206}, {74, 140}, {65, 102}).curva({30, 98}, {-30, 98}, {-65, 102});
  T.pinta(g, radial({0, 190}, 110, mistura(hex(0x3a4a78), hex(0xfff0b0), chama), mistura(hex(0x2a3560), hex(0xf0a030), chama)));
  if (chama > .02f) { float h = 70 * v * chama; Forma c; c.em({0, 224}).curva({-32, 216}, {-24, 224 - h * .7f}, {3 * std::sin(t * 9), 220 - h}).curva({24, 224 - h * .7f}, {32, 216}, {0, 224}); T.pinta(c, hex(0xfffbe6)); }
  risca(T, g, 6.5f, 94); linha(T, fio({-44, 130}, {-54, 160}, {-54, 196}, {-48, 222}), 5, 95, hex(0xfffbe6));
  for (int l = -1; l < 2; l += 2) peca(T, circulo({l * 72.f, 88}, 11), M, 5.5f, 96 + l);
  Forma to; to.em({-68, 104}).curva({-58, 74}, {-32, 60}, {0, 60}).curva({32, 60}, {58, 74}, {68, 104}).curva({34, 98}, {-34, 98}, {-68, 104}); peca(T, to, M, 6.5f, 92); dentro(T, to, [&] { borda(T, to, E, {-6, -9}); }); risca(T, to, 6.5f, 92); T.pinta(elipse({-30, 78}, 9, 3.5f), hex(0xffe9b0, .9f));
  Forma ba = caixa(-75, 246, 150, 44, 12); peca(T, ba, M, 6.5f, 98); dentro(T, ba, [&] { T.pinta(caixa(-80, 278, 160, 16), E); }); risca(T, ba, 6.5f, 98);
}
