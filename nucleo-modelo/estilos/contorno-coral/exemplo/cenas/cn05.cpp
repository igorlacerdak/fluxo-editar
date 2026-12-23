#include "farol.hpp"
// O pontinho de luz no alto guia o barco; o dia nasce.
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t, dia = suave((t - .9f) / 2.1f), z = 1.05f - .05f * suave(t / 3.6f); const float H = 1130; T.aplica(move(700, 900) * amplia(z) * move(-700, -900));
  static const auto pinta = [H](const Tela& T, float d) { Tela c(T.w, T.h); c.m = amplia(T.ampliaBase); c.ampliaBase = T.ampliaBase; ceu(c, d, H); c.desfoca(3); return c; }; static const Tela no = pinta(T, 0), di = pinta(T, 1);
  T.junta(no); estrelas(T, t, 1 - dia); T.junta(di, dia); float sy = H + 130 - 170 * dia; T.pinta(circulo({330, sy}, 118), hex(0xfff0c0, dia)); halo(T, {330, H - 20}, 640, hex(0xff9a4a), .42f * dia); mar(T, t, dia, H, mistura(700, 330, dia), 1);
  Cor amb = mistura(hex(0x6a76b8), hex(0xffffff), dia);
  Tela c = camada(T); c.aplica(move(770, 1200)); pedra(c); c.aplica(move(0, -46)); farol(c, 0); clima(c, amb); T.junta(c);
  Tela b = camada(T); float bx = 40 + 250 * power2_out(t / 3.4f); b.aplica(move(bx, 1400 + 7 * std::sin(t * 2.6f)) * gira(3 * std::sin(t * 2.1f)) * amplia(1.05f)); barco(b, t, 0); clima(b, amb); T.junta(b);
  for (int i = 0; i < 5; i++) { float x = bx - 170 + i * 82.f, y = 1436 + 6 * std::sin(t * 3 + i); T.traco(fio({x - 46, y}, {x - 16, y - 15}, {x + 16, y - 15}, {x + 46, y}), 8, 3, hex(0xffe9cf, .9f)); }
  T.guarda(); T.aplica(move(770, 1154)); V2 l{52, -598}; float p = 1 + .08f * std::sin(t * 6); halo(T, l, 420 * p, hex(0xffa840), .95f - .5f * dia); halo(T, l, 90 * p, hex(0xffe9b0), 1); T.pinta(elipse({30, -574}, 9, 16), MOSTARDA); T.pinta(circulo({30, -596}, 9), PELE); T.pinta(elipse({30, -604}, 10, 7), hex(0x2f7f7a)); T.pinta(circulo(l, 8), hex(0xfffbe6)); T.volta();
  acabamento(T); legenda(q, {"E o barco voltou", "para casa."}, .3f);
}
CENA(cena)
