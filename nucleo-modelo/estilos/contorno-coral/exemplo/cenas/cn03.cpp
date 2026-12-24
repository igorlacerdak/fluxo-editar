#include "farol.hpp"
// A câmera chega voando no temporal, o barco sobe a onda, raio, mergulho no rosto dele, e volta voando.
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t; static const Voadora cam{{540, 16, {{2.15f, .60f, -1750, sai}}}, {985, 4, {{1.18f, .55f, 40, voo}}}, {.06f, .025f, {{1.18f, .55f, .66f, voo}}}, {3, -.8f, {{0, .7f, -4, chega}, {1.18f, .5f, 3, voo}, {2.15f, .60f, 5, sai}}}, 3, {}};
  static const Voadora c2 = [] { Voadora c = cam; c.x.inicio -= 1250; c.x.p.insert(c.x.p.begin(), Passo{-.04f, .8f, 1250, chega}); return c; }();
  float ra = t > .98f ? std::exp(-(t - .98f) * 5) * (t > 1.07f && t < 1.15f ? .25f : 1) : 0;
  static const Mundo f = mundo(T, -1500, -500, 4200, 2600, .4f, [&](Tela& c) { ceu(c, 0, 1100); for (int i = 0; i < 34; i++) c.pinta(elipse({-1400 + sorteio(41, i) * 4000, -60.f + sorteio(42, i) * 620}, sorteio(43, i, 220, 480), sorteio(44, i, 60, 130)), i % 3 ? hex(0x1a2348, .8f) : hex(0x33467f, .7f)); c.desfoca(18); });
  olha(T, f, c2(t, 1.8f)); if (ra > .01f) T.tudo(hex(0x9fb2f6, .6f * ra)); T.m = T.m * c2(t);
  if (ra > .3f) { std::vector<V2> z{{820, 260}}; for (int i = 1; i < 9; i++) z.push_back({820 - i * 17.f + sorteio(61, i, -46, 46), 260 + i * 88.f}); T.traco(z, 13, 3, hex(0xf6f8ff, ra)); T.traco({z[3], z[3] + V2{70, 90}, z[3] + V2{96, 190}}, 7, 2, hex(0xf6f8ff, ra)); }
  { Tela l = camada(T); l.aplica(move(905, 1010) * amplia(.44f)); pedra(l); l.aplica(move(0, -46)); farol(l, 0); clima(l, mistura(hex(0x35437c), hex(0xaab8ee), ra)); l.desfoca(2); T.junta(l); }
  vagalhao(T, t, 1080, 120, 150, 1.1f, hex(0x243a78), hex(0x5f78bd), 3);
  float a = faseOnda(520, t, 175, 1.9f, 9), y = 1235 - 150 * cristaOnda(a - .35f); Tela b = camada(T); b.aplica(move(520 + 14 * std::sin(t * 2), y + 92) * gira(-15 * std::cos(a - .1f)) * amplia(1.55f)); GROSSO = .85f; float en = suave((t - .97f) / .12f) * (1 - suave((t - 1.22f) / .4f)); barco(b, t, 1, 0, {mistura(-.7f, .85f, suave((t - 1.68f) / .12f)), mistura(.1f, -.75f, suave((t - 1.68f) / .12f))}, 0, en, 9 * std::cos(a - .37f) + 4 * en); clima(b, mistura(hex(0x7682c4), hex(0xe8eeff), ra)); contraluz(b, {-8, 7}, hex(0x9db4ff), .5f + .5f * ra); T.junta(b); GROSSO = 1;
  vagalhao(T, t, 1370, 150, 175, 1.9f, hex(0x1f3270), hex(0x6f88cc), 9);
  { Tela g(T.w, T.h); g.ampliaBase = T.ampliaBase; g.m = amplia(T.ampliaBase) * c2(t, .72f); vagalhao(g, t, 1560, 190, 260, 2.9f, hex(0x14224c), hex(0x4a62a8), 14); g.desfoca(7); T.junta(g); }
  rastro(T, c2, t);
  { auto m = T.m; T.m = amplia(T.ampliaBase); for (int i = 0; i < 190; i++) { float pr = sorteio(54, i), v = 1700 + 1500 * pr, Y = std::fmod(sorteio(52, i) * 2300 + t * v, 2300.f) - 160, X = sorteio(53, i) * 1500 - Y * .2f; T.traco({{X, Y}, {X - 12 - 10 * pr, Y + 60 + 70 * pr}}, 2 + 3 * pr, 1.2f, hex(0xb9c6ee, .24f + .22f * pr)); } T.m = m; }
  acabamento(T); legendas(q, {{.4f, 1.2f, "E tinha um barco"}, {1.25f, 2.3f, "no mar."}});
}
CENA(cena)
