#include "farol.hpp"

static void gaivota(Tela& T, float bate, int s) { for (int l = -1; l < 2; l += 2) { float a = bate * 90; Forma w = organica({{l * 12.f, -10}, {l * 70.f, -46 - a}, {l * 170.f, -30 - a * 1.5f}, {l * 236.f, 10 - a * 1.2f}, {l * 150.f, 4 - a * .8f}, {l * 60.f, 14 - a * .2f}}); peca(T, w, hex(0xf4e9dc), 7, s + l); T.pinta(organica({{l * 168.f, -30 - a * 1.5f}, {l * 236.f, 10 - a * 1.2f}, {l * 164.f, 2 - a * .95f}}), hex(0x3a3550)); } peca(T, organica({{-24, -20}, {0, -34}, {24, -20}, {20, 40}, {0, 78}, {-20, 40}}), hex(0xfdf6ec), 7, s + 3); peca(T, poligono({{-9, -30}, {0, -58}, {9, -30}}), hex(0xe9a13a), 5, s + 4); }
// Voa com a gaivota, pousa no farol, a luz acende, mergulha na janela.
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t; const float H = 1130; const V2 LUZ{770, 582};
  static const Voadora cam{{250, 14, {{-.22f, 1.6f, 270, voo}}}, {560, 5, {{-.22f, 1.6f, 345, voo}}}, {.72f, .055f, {{-.22f, 1.6f, -.62f, voo}, {1.5f, .6f, .10f, voo}}}, {-5, .15f, {{-.22f, 1.7f, 5, voo}}}, 1, {{3.0f, .75f, LUZ, 2.5f, sai}}};
  float ac = limita((t - 1.62f) / .08f) * (t > 1.78f && t < 1.87f ? .3f : 1), fl = t > 1.62f ? std::exp(-(t - 1.62f) * 5) : 0, Z = cam.zoom(t); GROSSO = std::pow(Z, -.55f);
  static const Mundo f = mundo(T, -700, -500, 2500, 2700, .7f, [&](Tela& c) { ceu(c, 1, H); c.pinta(circulo({330, H - 20}, 118), hex(0xfff0c0)); c.desfoca(4); halo(c, {330, H - 20}, 700, hex(0xff9a4a), .45f); });
  Matriz M = cam(t); olha(T, f, cam(t, 1.6f)); T.m = T.m * M; raios(T, {330, H - 10}, -90, 21, 8, 1250, hex(0xffd08a), .17f, t); 
  for (int i = 0; i < 4; i++) { float x = 150 + i * 150 + t * 34, y = 400 + (i % 2) * 90 + i * 22 - t * 10, a = 15 * std::sin(t * 7.5f + i * 2); linha(T, fio({x - 40, y - a}, {x - 22, y - 18}, {x - 8, y - 8}, {x, y}), 5, 3); linha(T, fio({x, y}, {x + 8, y - 8}, {x + 22, y - 18}, {x + 40, y - a}), 5, 4); }
  mar(T, t, 1, H, 330, 1.25f);
  { Tela c = camada(T); c.aplica(move(770, 1200)); pedra(c); c.aplica(move(0, -46)); farol(c, ac); contraluz(c, {5, 3}, FIO, .8f); T.junta(c); } T.guarda(); T.aplica(move(770, 1154)); facho(T, {0, -572}, (t - 1.6f) * 1.5f, .85f * ac); halo(T, {0, -572}, 420, hex(0xffc766), .9f * fl); T.volta();
  for (int i = 0; i < 10; i++) { float x = 430.f + i * 80, y = 1294 + 9 * std::sin(t * 2.6f + i * .9f), w = 40 + 10 * std::sin(t * 2 + i); T.traco(fio({x - w, y}, {x - 16, y - 17}, {x + 16, y - 17}, {x + w, y}), 8 * GROSSO, 3, hex(0xffe9cf)); }
  if (t < 1.3f) { Tela g(T.w, T.h); g.ampliaBase = T.ampliaBase; float k = t / 1.2f; g.m = amplia(T.ampliaBase) * move(470 + 760 * k * k, 1060 - 260 * k - 560 * k * k * k) * gira(18 + 16 * k) * amplia(1.75f - .75f * k); GROSSO = 1; gaivota(g, std::sin(t * 13) * .8f, 5); contraluz(g, {8, -8}, FIO, .9f); g.desfoca(3 + 5 * k); T.junta(g); }
  { Tela g(T.w, T.h); g.ampliaBase = T.ampliaBase; g.m = amplia(T.ampliaBase) * cam(t, .62f); for (int i = 0; i < 26; i++) { float x = -260 + i * 34 + sorteio(7, i) * 30, h = sorteio(8, i, 170, 400), v = 26 * std::sin(t * 1.6f + i * .5f); g.traco(fio({x, 2010}, {x + 4, 2010 - h * .5f}, {x + v * .5f, 2010 - h * .8f}, {x + v + 14, 2010 - h}), 20, 4, i % 3 ? hex(0x2a2448) : hex(0x5a3a5c)); } g.desfoca(8); T.junta(g); }
  rastro(T, cam, t); if (fl > .02f) T.tudo(hex(0xffe2a6, .30f * fl)); float fim = limita((t - 3.5f) / .25f); if (fim > 0) T.tudo(hex(0xffe9b8, fim * fim)); acabamento(T); legendas(q, {{.3f, 1.35f, "Toda noite,"}, {1.4f, 3.6f, "alguém acende o farol."}});
}
CENA(cena)
