#include "farol.hpp"
#include "pescador2.hpp"
// O pescador sozinho no barco: olha o mar, ouve os passos, procura, reconhece a menina e abre o sorriso.
static float ang(float t) { return 1.9f * std::sin(t * 1.9f + .5f) + .5f * std::sin(t * 3.3f); }
void cena(Quadro& q) {
  Tela& T = q.tela; const float t = q.t, HO = 1010; auto base = T.m; GROSSO = 1;
  const float vem = gesto(t, 1.62f, .42f, .05f), sus = gesto(t, 1.95f, .26f, .12f), ri = gesto(t, 2.75f, .45f, .05f), vai = gesto(t, 3.35f, .5f, .04f);
  const float z = std::exp(mistura(std::log(1.0f), std::log(1.12f), suave(t / 1.8f)) + .16f * voo((t - 1.9f) / 1.3f) + .02f * t); auto cam = [&](float p) { return move(540, 860) * amplia(std::pow(z, 1 / p)) * move(-540 + (-24 * vem) / p, -860); };
  static const Mundo ce = mundo(T, -300, -300, 1700, 2100, .7f, [&](Tela& c) { ceu(c, 1, HO); c.pinta(circulo({130, HO - 60}, 150), hex(0xfff0c0)); c.desfoca(5); halo(c, {130, HO - 60}, 900, hex(0xff9a4a), .45f); });
  static const Mundo mo = mundo(T, -300, 760, 1700, 460, .8f, [&](Tela& c) { Forma m = organica({{640, 1040}, {760, 930}, {900, 950}, {1080, 860}, {1300, 900}, {1500, 1040}, {1100, 1080}}); peca(c, m, hex(0x6d5480), 6, 7); dentro(c, m, [&] { borda(c, m, alfa(hex(0xffb98c), .7f), {14, 16}); tracinhos(c, 640, 870, 800, 180, 40, 66, 30, hex(0x3b2c52), 9, 4); }); });
  olha(T, ce, cam(9)); T.m = base * cam(9); raios(T, {130, HO - 50}, -60, 21, 9, 1700, hex(0xffd08a), .18f, t); T.m = base * cam(5); T.pinta(caixa(-900, HO, 3000, 1600), pintura(degrade({0, HO}, {0, 1920}, hex(0x5a6fae), hex(0x24387f)), .10f, 8, 0));
  for (int i = 0; i < 300; i++) { float k = std::pow(sorteio(21, i), 1.7f), y = HO + 10 + k * 760, L = 16 + k * 90, x = std::fmod(sorteio(22, i) * 1900 + t * (8 + 30 * k), 1900.f) - 400, b = .5f + .5f * std::sin(t * sorteio(24, i, 1.6f, 3.6f) + i), c = std::exp(-std::pow((x - 130) / (160 + k * 260), 2.f)); T.traco(fio({x - L / 2, y}, {x - L / 5, y - 3 - k * 6}, {x + L / 5, y - 3 - k * 6}, {x + L / 2, y}), 1.8f + k * 3.6f, .8f, alfa(mistura(hex(0x8fa2d6), hex(0xffdf9c), c), (.2f + .7f * c) * b)); }
  { Tela c = camada(T); c.m = base; olha(c, mo, cam(4)); T.junta(c); } T.m = base * cam(3); for (int i = 0; i < 4; i++) { float x = 760 + i * 120 - t * 40, y = 330 + (i % 2) * 80 + i * 20, a = 16 * std::sin(t * 7.5f + i * 2); linha(T, fio({x - 42, y - a}, {x - 24, y - 18}, {x - 8, y - 8}, {x, y}), 6, 3); linha(T, fio({x, y}, {x + 8, y - 8}, {x + 24, y - 18}, {x + 42, y - a}), 6, 4); }
  T.m = base; T.desfoca(3.5f + 2 * suave((t - 1.9f) / 1.2f));
  Pescador2 P = pescadorVivo(t, ang); auto pis = [&](float s) { return limita((std::fabs(t - s) - .03f) / .085f); };
  const float busca = suave((t - 1.45f) / .12f), fim = suave((t - 2.6f) / .5f);
  P.lz = {-5200, -1500}; P.k = .6f;
  P.vira = mistura(.42f, -.72f, vem) + .10f * vai; P.sobe = -.15f + .45f * vem - .15f * fim; P.cabeca += 3.5f * (1 - vem) - 5 * sus * (1 - ri) + 5 * ri - 3 * vai; P.inclina = 3 * (1 - vem) + 3.5f * sus * (1 - ri) - 5 * vai + .8f * std::sin(t * 13) * ri * (1 - vai);
  P.olhar = {mistura(mistura(.55f, -.95f, busca), -.45f, fim), mistura(.25f, -.05f, busca)}; P.palp = std::max(.16f * (1 - busca), 1 - pis(.7f) * pis(1.72f) * pis(2.62f));
  P.sobE = -4 * (1 - busca) + 22 * sus * (1 - .5f * ri); P.sobD = -4 * (1 - busca) + 17 * sus * (1 - .5f * ri) + 7 * busca * (1 - sus); P.giroE = P.giroD = 4 * (1 - busca) + 7 * sus * (1 - .3f * ri) + 2 * ri;
  P.feliz = 1.0f * ri; P.boca = -.0f + 1.0f * ri; P.abre = .42f * sus * (1 - ri) + ri * (.42f + .16f * std::sin(t * 13)); P.cabY = 12 * gesto(t, 1.82f, .14f, 0) * (1 - sus) - 14 * sus * (1 - ri) + 5 * ri * std::sin(t * 13) * (1 - .6f * vai);
  { auto m = [&](float s) { return -16 * gesto(s, 1.62f, .42f, .05f) - 22 * gesto(s, 1.95f, .26f, .12f) * (1 - gesto(s, 2.75f, .45f, .05f)); }; float d = m(t) - segue(m, t, 2.2f, .3f); P.barba = P.barba + V2{-1.5f * d, -1.1f * d}; P.chapeu += .35f * d - 4 * sus * (1 - ri); }
  Tela b = camada(T); b.m = base * cam(1); b.aplica(move(858, 1610 + 9 * std::sin(t * 2.3f)) * gira(ang(t)) * amplia(.89f)); GROSSO = .9f / std::pow(z, .5f); barco5(b, P); GROSSO = 1; contraluz(b, {3, 2}, FIO, .5f); T.junta(b);
  T.m = base * cam(1); for (int i = 0; i < 11; i++) { float x = -120 + i * 140.f, y = 1800 + 14 * std::sin(t * 2.8f + i), w = 110 + 16 * std::sin(t * 2.2f + i * 2); T.traco(fio({x - w, y}, {x - 36, y - 34}, {x + 36, y - 34}, {x + w, y}), 13, 4, hex(0xffe9cf, .9f)); }
  T.m = base; poeira(T, t, 26, 0, 0, 1080, 1920, hex(0xffd998), 31); for (int y = 0; y < T.h; y++) std::reverse(T.px.begin() + (size_t)y * T.w, T.px.begin() + (size_t)(y + 1) * T.w);
  float en = 1 - limita(t / .3f); if (en > 0) T.tudo(hex(0xffe9b8, en * en)); acabamento(T); legendas(q, {{.5f, 2.0f, "Ele esperava"}, {2.0f, 3.9f, "e ouviu os passos."}}, 1640);
}
CENA(cena)
