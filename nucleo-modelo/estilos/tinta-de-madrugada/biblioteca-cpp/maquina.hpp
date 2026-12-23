// Máquina de lavar com o peixe dentro. Vidro centrado em (528, 742).
#pragma once
#include "peixe.hpp"
static void maquina(Tela& T, Lapis p, float t, const Peixe& x = {}, bool ligada = false) {
  Cor cl = hex(0xc7c9cf);
  T.pinta(elipse({640, 1080}, 460, 60), radial({640, 1080}, 460, hex(0x23263c, .6f), hex(0x23263c, 0)));
  p.f(poligono({{786, 372}, {900, 330}, {900, 1100}, {786, 1100}}), pintura(degrade({786, 0}, {900, 0}, hex(0x8b90a4), hex(0x767d95)), .07f, 21)); p.f(poligono({{270, 372}, {420, 330}, {900, 330}, {786, 372}}), hex(0xdcdcdc));
  p.f(poligono({{270, 372}, {786, 372}, {786, 1100}, {270, 1100}}), pintura(degrade({270, 380}, {786, 1080}, cl, hex(0x9ea4b6)), .06f, 22));
  p.l(reta({272, 474}, {784, 472})); p.f(caixa(300, 398, 150, 50, 6), hex(0xb3b7c3)); p.l(fio({330, 424}, {360, 418}, {390, 428}, {420, 422}), .7f); p.f(circulo({520, 424}, 25), hex(0xe3e2df)); p.l(reta({520, 424}, {533, 406}), 1.3f); p.f(caixa(590, 402, 150, 42, 5), hex(0x2b3048));
  for (int i = 0; i < 3; i++) p.f(caixa(610 + i * 40.f, 412, 24, 22, 3), i == 1 ? (ligada ? hex(0x4a5373) : hex(0xd8b13c)) : i == 2 && ligada ? hex(0x7df08a) : hex(0x4a5373));
  V2 o{528, 742}; p.f(circulo(o, 206), pintura(hex(0xadb2c0), .06f, 23)); p.f(circulo(o, 172), hex(0x6f7690)); Forma v = circulo(o, 158); T.pinta(v, degrade({0, 590}, {0, 900}, hex(0x35516e), hex(0x2b4260))); Mascara k = T.cobre(v); T.recorte = &k;
  float a = 664; std::vector<V2> ag{{300, 1000}}; for (int i = 0; i <= 20; i++) ag.push_back({330 + i * 20.f, a + x.onda * std::sin(i * .7f + t * (3 + x.onda * .25f))}); ag.push_back({780, 1000}); T.pinta(poligono(ag), degrade({0, 660}, {0, 900}, hex(0x79c0c4), hex(0x3f86a0))); ag.erase(ag.begin()); ag.pop_back(); T.traco(ag, 6, hex(0xd5eeea, .85f));
  T.guarda(); T.aplica(move(528, 742) * gira(x.gira * .8f) * move(-528, -742)); T.pinta(organica({{430, 905}, {470, 850}, {540, 866}, {600, 842}, {650, 905}}), hex(0x8b5d74, .75f)); T.volta(); T.guarda(); T.aplica(move(528, 755) * gira(x.gira) * move(-528, -755)); peixe(T, p, {534, 760}, t, x); T.volta();
  for (int i = 0; i < 6; i++) { float u = std::fmod(sorteio(i, 5) + t * .3f, 1.f); V2 b{628 + sorteio(i, 6, -14, 22), 750 - u * 80}; T.contorno(circulo(b, 4 + 5 * sorteio(i, 7)), 2, hex(0xe6f6f3, .9f)); }
  T.pinta(poligono({{410, 590}, {470, 575}, {400, 800}, {360, 800}}), hex(0xffffff, .16f)); T.recorte = nullptr; p.l(v.c[0]); p.f(caixa(716, 712, 30, 74, 9), hex(0xd9dade));
  p.f(organica({{330, 344}, {352, 332}, {430, 338}, {436, 352}, {392, 366}, {400, 430}, {398, 474}, {366, 486}, {344, 470}, {348, 400}}), hex(0xd9d3c3)); p.l(reta({350, 440}, {398, 438}), .8f); p.l(reta({350, 452}, {398, 450}), .8f);   // meia esquecida
}
