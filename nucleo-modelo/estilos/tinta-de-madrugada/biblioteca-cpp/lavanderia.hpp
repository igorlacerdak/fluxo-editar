// Cenário da lavanderia e o enquadramento com o acabamento do estilo.
#pragma once
#include "maquina.hpp"
#include "senhor.hpp"
static void fundo(Tela& T) {
  T.tudo(pintura(degrade({0, 0}, {1920, 900}, hex(0x697089), hex(0x7f92a8)), .08f, 3, 60));
  Cor li = hex(0x3b3f5c); Tinteiro o{1.3f, .35f, .55f}; int s = 200; auto L = [&](V2 a, V2 b, float g = 3) { nanquim(T, reta(a, b), g, li, s++, o); };
  auto bloco = [&](Forma f, Cor c, float forca = .12f) { T.pinta(f, pintura(c, forca, s, 85)); nanquim(T, f, 3, li, s++, o); };
  T.pinta(poligono({{-20, -20}, {1940, -20}, {1940, 60}, {1180, 175}, {-20, 40}}), pintura(hex(0x545e78), .08f, 5, 5)); L({-20, 40}, {1180, 175}); L({1180, 175}, {1940, 60}); L({1180, 175}, {1180, 1100});
  // parede do fundo: secadoras em duas fileiras, em perspectiva para a direita
  for (int fila = 0; fila < 2; fila++) for (int i = 0; i < 5; i++) {
    float x0 = -60 + i * 250, x1 = x0 + 236; auto Y = [&](float x, float u) { float a = 175 + x * .085f, b = 1010 - x * .10f; return a + (b - a) * u; }; float u0 = .06f + fila * .44f, u1 = u0 + .42f;
    if (x0 > 1150) continue; Forma f = poligono({{x0, Y(x0, u0)}, {x1, Y(x1, u0)}, {x1, Y(x1, u1)}, {x0, Y(x0, u1)}}); bloco(f, mistura(hex(0x8a90a8), hex(0x7b8aa0), sorteio(i, fila)));
    V2 c{(x0 + x1) / 2, Y((x0 + x1) / 2, u0 + .24f)}; bloco(elipse(c, 82, 88), hex(0x9aa3b6)); bloco(elipse(c, 62, 68), hex(0x3f4566), .2f); T.traco(fio(c + V2{-36, 8}, c + V2{-30, -30}, c + V2{-8, -44}, c + V2{14, -46}), 7, hex(0x8f9bb4, .6f));
    L({x0 + 24, Y(x0, u0) + 26}, {x0 + 96, Y(x0, u0) + 30}); bloco(circulo({x1 - 34, Y(x1, u0) + 28}, 9), hex(0xa7848a)); }
  // parede direita: janela com a noite, cartaz e banco
  bloco(poligono({{1330, 205}, {1840, 120}, {1840, 610}, {1330, 600}}), hex(0x6a7590)); T.pinta(poligono({{1350, 224}, {1822, 144}, {1822, 592}, {1350, 582}}), pintura(degrade({0, 150}, {0, 600}, hex(0x232a4c), hex(0x46557c)), .15f, 7));
  for (int i = 0; i < 9; i++) { float x = 1350 + i * 53, a = 380 + sorteio(i, 41, -60, 90); T.pinta(poligono({{x, a}, {x + 53, a - 6}, {x + 53, 590}, {x, 584}}), hex(0x2b3357)); for (int k = 0; k < 5; k++) if (sorteio(i, k + 50) > .55f) T.pinta(caixa(x + 10 + (k % 2) * 20, a + 22 + k * 26, 10, 14), hex(0xd9c183, .8f)); }
  L({1590, 184}, {1590, 588}, 5); T.pinta(poligono({{1350, 224}, {1480, 202}, {1400, 584}, {1350, 582}}), hex(0xb8c6d6, .13f));
  bloco(poligono({{1215, 330}, {1300, 318}, {1300, 470}, {1215, 474}}), hex(0xa9a08c)); for (int i = 0; i < 4; i++) L({1230, 360.f + i * 26}, {1284 - 12.f * (i % 2), 355.f + i * 26}, 3);
  T.pinta(poligono({{-20, 1010}, {1180, 892}, {1940, 1000}, {1940, 1100}, {-20, 1100}}), pintura(hex(0x5b6072), .12f, 9, 8)); L({-20, 1010}, {1180, 892}); L({1180, 892}, {1940, 1000});
  // luz fria que cai do teto
  T.pinta(poligono({{760, -20}, {980, -20}, {1420, 1100}, {330, 1100}}), degrade({0, 0}, {0, 1100}, hex(0xc9dbe0, .22f), hex(0xc9dbe0, .05f)));
}

// Enquadra: 'alvo' no centro da tela, ampliado z vezes.
inline Matriz enquadra(V2 alvo, float z) { return move(960, 540) * amplia(z) * move(-alvo.x, -alvo.y); }
// Desenha a cena inteira. O fundo é parado, então é pintado uma vez só por cena.
inline void plano(Quadro& q, V2 alvo, float z, float td, const Senhor& h, const Peixe& x, bool ligada = false, V2 treme = {}, float brilhaVidro = .16f) {
  Tela& T = q.tela; Matriz c = enquadra(alvo, z);
  static const Tela F = [&] { Tela k(T.w, T.h); k.m = T.m; k.ampliaBase = T.ampliaBase; k.aplica(c); fundo(k); k.desfoca(2.2f * std::pow(z, 1.6f)); return k; }(); T.px = F.px;
  int s = (q.n / 6) % 3; float g = 3 / std::pow(z, .7f); Tinteiro o{1.f, .3f, .5f}; T.guarda(); T.aplica(c);
  T.guarda(); T.aplica(move(treme.x, treme.y)); maquina(T, {T, 400 + s * 97, g, o}, td, x, ligada); T.volta();
  T.guarda(); T.aplica(move(1310, 330)); senhor(T, {T, 900 + s * 131, g, o}, td, h); T.volta();
  T.pinta(circulo({528, 742}, 420), radial({528, 742}, 420, hex(0x7fd0d0, brilhaVidro), hex(0x7fd0d0, 0)), Modo::soma); T.volta();
  T.tudo(Cor{.86f, .90f, .97f, .22f}, Modo::multiplica); T.brilho(.82f, 22, .35f); separaCor(T, 2.2f); T.vinheta(.14f); T.grao(.012f, q.n);
}
inline float doisEmDois(const Quadro& q) { return (q.n / 2) * 2 / 24.f; }
inline float pisca(float t, float quando, float dura = .1f) { return limita((std::fabs(t - quando) - dura * .5f) / .06f); }
