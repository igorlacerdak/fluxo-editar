// Estilo 1: toon com contorno, luz de um lado só e profundidade por camadas.
#include "capivara.hpp"
#include "comum.hpp"
static Forma morro(float y, float alt, int sem) { std::vector<V2> p{{-400, 2200}, {-400, y}}; for (int i = 0; i <= 12; i++) p.push_back({-300 + i * 150.f, y - alt * sorteio(sem, i)}); p.push_back({1600, 2200}); return organica(p); }
static void nuvem(Tela& T, V2 o, float s) { Forma f = organica({{-170, 30}, {-150, -30}, {-80, -44}, {-30, -96}, {50, -86}, {86, -40}, {156, -34}, {174, 26}, {0, 46}}).com(move(o.x, o.y) * amplia(s)); T.toon(f, hex(0xffe9cf), hex(0xf3a98c), {-10 * s, -22 * s}); }
void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t; Camera c; c.olha = {540 + Trilha{-90, 16, {{.1f, 2.2f, 90, suave}, {1.7f, 2.2f, 30, suave}}}(t), 1010 + Trilha{0, -6, {{1.1f, 1.7f, -60, suave}}}(t)};
  c.zoom = std::exp(Trilha{0, .012f, {{1.1f, 1.5f, .26f, suave}, {2.3f, 1.6f, -.1f, suave}}}(t)); c.centro = {540, 960};
  T.tudo(degrade({0, 100}, {0, 1300}, hex(0x54408c), hex(0xffa66b)));
  auto cam = [&](float z) { T.guarda(); T.aplica(c.camada(z)); };
  cam(9); T.pinta(circulo({770, 760}, 460), radial({770, 760}, 460, hex(0xffe08a, .8f), hex(0xffc070, 0)), Modo::soma); T.pinta(circulo({770, 760}, 128), hex(0xfff0b8)); T.volta();
  cam(6); nuvem(T, {210 + t * 14, 560}, 1.1f); nuvem(T, {900 + t * 10, 440}, .75f); T.volta();
  cam(4); T.pinta(morro(1040, 260, 3), degrade({0, 800}, {0, 1300}, hex(0x8a5a9e), hex(0xd98290))); T.volta();
  cam(2.6f); T.pinta(morro(1180, 190, 8), degrade({0, 1000}, {0, 1400}, hex(0x5f4580), hex(0x96608c))); T.volta();
  cam(2); T.pinta(caixa(-600, 1230, 2400, 420), degrade({0, 1230}, {0, 1560}, hex(0xffb27a), hex(0x4f4a96)));
  for (int i = 0; i < 26; i++) { float y = 1246 + i * i * .52f, x = 770 + std::sin(t * 1.7f + i * 1.9f) * (16 + i * 2) , w = (150 - i * 3) * (.6f + .4f * std::sin(t * 2.3f + i * 2.7f)); T.traco({{x - w, y}, {x + w, y}}, 3 + i * .3f, hex(0xfff0b8, .55f)); } T.volta();
  cam(1.15f); T.toon(morro(1545, 60, 21), hex(0x5b9a56), hex(0x3b7350), {0, 26}, 0); T.volta();
  cam(1);
  for (int i = 0; i < 60; i++) { float x = -200 + i * 26 + sorteio(i, 1, -9, 9), y = 1622 + sorteio(i, 2, -26, 40), v = (ruido(t * .9f + i * .14f, 4) - .5f) * 60; T.traco(fio({x, y}, {x, y - 30}, {x + v * .5f, y - 60}, {x + v, y - sorteio(i, 3, 70, 130)}), 13, 2, i % 3 ? hex(0x2f6447) : hex(0x4a8a4e)); }
  for (int i = 0; i < 26; i++) { float u = std::fmod(sorteio(i, 7) + t * sorteio(i, 8, .05f, .12f), 1.f), x = 1080 * std::fmod(sorteio(i, 9) + ruido(t * .4f, i * 3.f) * .2f, 1.f); T.pinta(circulo({x, 1750 - u * 1300}, 16), radial({x, 1750 - u * 1300}, 16, hex(0xfff2a8, .9f * std::sin(PI * u)), hex(0xffd060, 0)), Modo::soma); }
  T.guarda(); float pulo = 70 * std::sin(PI * limita((t - 1.32f) / .36f)), am = std::exp(-std::max(0.f, t - 1.68f) * 7) * (t > 1.68f ? .09f : 0) * std::cos((t - 1.68f) * 22);
  T.aplica(move(540, 1020 - pulo) * move(0, 630) * amplia(1 + am, 1 - am) * move(0, -630));
  Capivara k; k.respira = std::sin(t * 2.6f); k.olhos = t > 1.2f && t < 2 ? 1 : piscar(t, 3, 2.1f);
  k.rosto = atuacao(t, {{0, NEUTRO}, {1.32f, ASSUSTADO}, {2.25f, FELIZ}}, .42f, .16f);
  k.olhar = {vaiMola(t, 1.02f, .3f, -.7f, .95f, .1f) - vai(t, 2.15f, .4f, 0, .95f, suave), vai(t, 1.02f, .3f, .1f, -.5f) + vai(t, 2.15f, .4f, 0, .5f, suave)};   // o olho vai primeiro
  k.cabeca = vaiMola(t, 1.16f, .5f, -4, 7, .1f) - vai(t, 2.3f, .6f, 0, 9, suave) + std::sin(t * 1.8f) * 1.2f; k.aceno = mola((t - 2.35f) / .6f, .12f) * (1 + .1f * std::sin((t - 2.4f) * 15)); k.desenha(T); T.volta(); T.volta();
  cam(.62f); for (int i = 0; i < 9; i++) { float s = i % 2 ? 1 : -1, x = 540 + s * sorteio(i, 5, 560, 760), v = (ruido(t * .7f + i, 9) - .5f) * 90; T.traco(fio({x, 2150}, {x, 1900}, {x - s * 60 + v * .5f, 1700}, {x - s * 150 + v, sorteio(i, 6, 1420, 1600)}), 64, 4, hex(0x1f3a3d)); } T.volta();
  T.vinheta(.3f); T.grao(.025f, q.n); letreiro(T, "DESENHO TOON", {540, 330}, 104, t - .25f, hex(0xfff6e4), hex(0x2c1a1d), 26);
}
CENA(cena)
