#include "farol.hpp"
// Fim de tarde. O farol acende.
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t, ac = limita((t - 1.5f) / .12f) * (t > 1.68f && t < 1.76f ? .35f : 1), z = 1 + .05f * suave(t / 3.4f); const float H = 1130;
  static const Tela f = [&] { Tela c(T.w, T.h); c.m = amplia(T.ampliaBase); c.ampliaBase = T.ampliaBase; ceu(c, 1, H); c.pinta(circulo({330, H - 20}, 118), hex(0xfff0c0)); c.desfoca(3); halo(c, {330, H - 20}, 620, hex(0xff9a4a), .42f); return c; }();
  cola(T, f, z, {700, 900}); T.aplica(move(700, 900) * amplia(z) * move(-700, -900)); mar(T, t, 1, H, 330);
  for (int i = 0; i < 3; i++) { float x = 250 + i * 130 + t * 22, y = 420 + i * 58 - t * 6, a = 14 * std::sin(t * 7 + i * 2); linha(T, fio({x - 40, y - a}, {x - 22, y - 18}, {x - 8, y - 8}, {x, y}), 6, 3); linha(T, fio({x, y}, {x + 8, y - 8}, {x + 22, y - 18}, {x + 40, y - a}), 6, 4); }
  T.guarda(); T.aplica(move(770, 1200)); pedra(T); T.aplica(move(0, -46)); farol(T, ac); facho(T, {0, -572}, (t - 1.5f) * 1.3f, .75f * ac); T.volta();
  for (int i = 0; i < 9; i++) { float x = 440.f + i * 84, y = 1296 + 7 * std::sin(t * 2.4f + i); T.traco(fio({x - 46, y}, {x - 16, y - 15}, {x + 16, y - 15}, {x + 46, y}), 8, 3, hex(0xffe9cf)); }
  acabamento(T); legenda(q, {"Toda noite,", "alguém acende o farol."}, .25f);
}
CENA(cena)
