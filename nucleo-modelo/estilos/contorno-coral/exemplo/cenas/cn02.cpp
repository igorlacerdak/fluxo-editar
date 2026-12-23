#include "farol.hpp"
#include "nina.hpp"
// Sala da lâmpada: janelas, mar escuro lá fora.
static void sala(Tela& T) {
  ceu(T, 0, 1150); T.pinta(circulo({250, 420}, 70), hex(0xe9e2c8)); for (int i = 0; i < 40; i++) T.pinta(circulo({sorteio(11, i) * 1080, sorteio(12, i) * 900}, 3), hex(0xfff1cf, .7f)); mar(T, 1, 0, 1150, 250, .6f);
  for (int i = 0; i < 4; i++) { float x = 30.f + i * 340; T.pinta(caixa(x - 26, 0, 52, 1920), hex(0x5a4a52)); T.pinta(caixa(x - 26, 0, 14, 1920), hex(0x7c6462)); } T.pinta(caixa(0, 1270, 1080, 650), pintura(hex(0x6e4a44), .12f, 5, 0)); T.pinta(caixa(0, 1250, 1080, 40), hex(0x8a6458)); T.pinta(caixa(0, 90, 1080, 46), hex(0x5a4a52)); T.desfoca(5);
}
static float pisca(float t, float q) { return limita((std::fabs(t - q) - .035f) / .06f); }
// A luz falha, volta, falha... e apaga. Susto.
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t, z = 1 + .03f * suave(t / 3), luz = t < .75f ? 1 : t < .83f ? .15f : t < 1.05f ? .9f : t < 1.12f ? .1f : t < 1.25f ? .7f : .0f, su = mola((t - 1.27f) / .42f, .16f), pre = suave((t - .8f) / .15f);
  static const Tela f = [&] { Tela c(T.w, T.h); c.m = amplia(T.ampliaBase); c.ampliaBase = T.ampliaBase; sala(c); return c; }(); Tela b = f; clima(b, mistura(hex(0x8a90c8), hex(0xffd9a0), luz)); cola(T, b, z, {540, 900}); halo(T, {560, 40}, 1100, hex(0xffa040), .55f * luz);
  Nina n; n.respira = std::sin(t * 2.4f); n.cabelo = 2 * std::sin(t * 1.7f) + 10 * su * std::exp(-3 * std::max(0.f, t - 1.27f)); n.boca = mistura(.8f, -.5f, pre); n.olho = (1 + .32f * su) * pisca(t, .42f) * pisca(t, 2.45f); n.sob = 6 * pre + 24 * su; n.giro = -8 * pre - 8 * su; n.abre = .62f * su; n.cabeca = 3 * std::sin(t * .9f) - 4 * su;
  float vai = suave((t - 1.75f) / .14f) - 2 * suave((t - 2.15f) / .14f); n.olhar = {mistura(.0f, .75f * vai, t > 1.7f), -.75f * suave((t - .78f) / .1f) * (1 - suave((t - 1.72f) / .14f))};
  Tela c = camada(T); c.aplica(move(540, 800 + 10 * su) * amplia(1.42f * z)); nina(c, n); clima(c, hex(0x6a74b8), {560, 500}, 2600, hex(0xfff0d2), luz); T.junta(c);
  acabamento(T); legenda(q, {"Até a noite em que", "a luz apagou."}, .2f, .2f);
}
CENA(cena)
