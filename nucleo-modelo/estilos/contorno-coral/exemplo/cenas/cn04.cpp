#include "farol.hpp"
#include "nina.hpp"
// Sala da lâmpada: janelas, mar escuro lá fora.
static void sala(Tela& T) {
  ceu(T, 0, 1150); T.pinta(circulo({250, 420}, 70), hex(0xe9e2c8)); for (int i = 0; i < 40; i++) T.pinta(circulo({sorteio(11, i) * 1080, sorteio(12, i) * 900}, 3), hex(0xfff1cf, .7f)); mar(T, 1, 0, 1150, 250, .6f);
  for (int i = 0; i < 4; i++) { float x = 30.f + i * 340; T.pinta(caixa(x - 26, 0, 52, 1920), hex(0x5a4a52)); T.pinta(caixa(x - 26, 0, 14, 1920), hex(0x7c6462)); } T.pinta(caixa(0, 1270, 1080, 650), pintura(hex(0x6e4a44), .12f, 5, 0)); T.pinta(caixa(0, 1250, 1080, 40), hex(0x8a6458)); T.pinta(caixa(0, 90, 1080, 46), hex(0x5a4a52)); T.desfoca(5);
}
static float pisca(float t, float q) { return limita((std::fabs(t - q) - .035f) / .06f); }
// Escuro. Ela acende o lampião e o ergue: agora a luz é ela.
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t, z = 1 + .05f * suave(t / 3), ch = t < .55f ? 0 : limita((t - .55f) / .08f) * (1 + .35f * std::exp(-(t - .55f) * 7)), so = mola((t - 1.05f) / .55f, .1f), an = suave((t - .85f) / .2f) * (1 - suave((t - 1.05f) / .15f));
  static const Tela f = [&] { Tela c(T.w, T.h); c.m = amplia(T.ampliaBase); c.ampliaBase = T.ampliaBase; sala(c); return c; }(); 
  V2 mao{300.f + 62 * so, 500 - 690 * so + 40 * an}; float e = 1.22f * z; V2 o{410, 900 + 14 * an - 10 * so}, lz = o + (mao + V2{0, 190}) * e; float vv = .95f + .05f * std::sin(t * 17) * std::sin(t * 7.3f);
  Tela b = f; clima(b, hex(0x767cb8), lz, 760, hex(0xffcf90), .8f * limita(ch) * vv); cola(T, b, z, {540, 900}); halo(T, lz, 700, hex(0xff9430), .55f * ch * vv);
  Nina n; n.segura = true; n.mao = mao; n.respira = std::sin(t * 2.4f); n.cabelo = -10 * an + 6 * so * std::sin(t * 3) ; n.olho = mistura(.62f, 1.08f, limita(ch)) * pisca(t, .57f) * pisca(t, 2.35f); n.boca = mistura(-.2f, 1, suave((t - 1.05f) / .25f)); n.abre = .6f * mola((t - 1.15f) / .35f, .14f); n.sob = 10 * so; n.giro = 9 * (1 - so) * limita(ch) + 3; n.cabeca = 5 * suave((t - .2f) / .3f) * (1 - so) - 4 * so; n.olhar = {.65f - .1f * so, .8f * (1 - so) - .55f * so};
  Tela c = camada(T); c.aplica(move(o.x, o.y) * amplia(e)); nina(c, n); Tela l = camada(c); l.aplica(move(mao.x, mao.y - 6) * gira(9 * std::exp(-2 * std::max(0.f, t - 1.1f)) * std::sin(t * 9) * (t > 1.05f) + 2 * std::sin(t * 3))); lampiao(l, t, limita(ch));
  clima(c, hex(0x6a74b8), lz, 900, hex(0xffe9c0), limita(ch) * vv); clima(l, mistura(hex(0x6a74b8), hex(0xffffff), limita(ch))); T.junta(c); T.junta(l); { Tela p = camada(T); p.aplica(move(o.x, o.y) * amplia(e)); punho(p, mao); clima(p, hex(0x6a74b8), lz, 900, hex(0xffe9c0), limita(ch) * vv); T.junta(p); } halo(T, lz, 330, hex(0xffb040), .55f * ch * vv);
  acabamento(T); legenda(q, {"Então ela", "virou a luz."}, .9f, .2f);
}
CENA(cena)
