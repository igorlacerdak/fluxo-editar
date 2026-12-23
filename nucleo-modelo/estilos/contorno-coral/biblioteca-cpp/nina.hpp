// Nina, a menina do farol. Origem no centro do rosto; rosto com ~190 px de raio, corpo até y = 1100.
// olho 0..1.4; sob = sobrancelha sobe (px); giro + bravo, - triste; boca + sorri, - triste; abre 0..1; cabeca em graus.
// mao: onde está a mão direita (relativo ao rosto), se 'segura'. Quem segura desenha o objeto depois.
#pragma once
#include "contorno_coral.hpp"
struct Nina { float olho = 1, sob = 0, giro = 0, boca = .4f, abre = 0, cabeca = 0, respira = 0, cabelo = 0; V2 olhar{0, 0}; bool segura = false; V2 mao{330, 120}; float luzX = 1; };
static void cacho(Tela& T, const std::vector<std::array<float, 3>>& b, float dx, int s) {
  const Cor C = hex(0xd9562b); for (auto& c : b) T.pinta(circulo({c[0] + dx, c[1]}, c[2] + 5), TINTA); for (auto& c : b) T.pinta(circulo({c[0] + dx, c[1]}, c[2]), C);
  int i = 0; for (auto& c : b) { float a = sorteio(s, i++) * 6; std::vector<V2> p; for (int k = 0; k < 16; k++) { float r = c[2] * (.72f - k * .035f), g = a + k * .32f; p.push_back({c[0] + dx + std::cos(g) * r, c[1] + std::sin(g) * r}); } T.traco(p, 5, 2, hex(0x8c2a1c)); T.traco({V2{c[0] + dx, c[1]} + V2{-.45f, -.62f} * c[2], V2{c[0] + dx, c[1]} + V2{-.1f, -.78f} * c[2]}, 5, 3, hex(0xf49a55)); }
}
// Só o punho: chamar de novo depois do objeto, para a mão ficar por cima dele.
static void punho(Tela& T, V2 h) { peca(T, organica({h + V2{-48, 40}, h + V2{-54, -8}, h + V2{-30, -40}, h + V2{34, -40}, h + V2{54, -6}, h + V2{46, 40}}), PELE, 6, 42); for (int i = 0; i < 3; i++) linha(T, fio(h + V2{-22.f + i * 24, -36}, h + V2{-27.f + i * 24, -20}, h + V2{-27.f + i * 24, -6}, h + V2{-22.f + i * 24, 8}), 4.5f, 44 + i); pontinhos(T, h + V2{0, 10}, 34, 22, RUBOR, 40, 97); }
static void nina(Tela& T, const Nina& n) {
  float r = n.respira * 3;
  auto cab = [&] { T.guarda(); T.aplica(move(0, 200 + r) * gira(n.cabeca) * move(0, -200)); };
  cab(); cacho(T, {{-205, -40, 62}, {-250, 40, 66}, {-235, 135, 64}, {-175, 195, 56}, {205, -40, 62}, {250, 40, 66}, {235, 135, 64}, {175, 195, 56}}, n.cabelo, 5); T.volta();
  // capa de chuva
  Forma corpo; corpo.em({-88, 236 + r}).curva({-190, 262 + r}, {-292, 300 + r}, {-322, 440}).curva({-352, 640}, {-372, 860}, {-385, 1120}).linha({385, 1120}).curva({372, 860}, {352, 640}, {322, 440}).curva({292, 300 + r}, {190, 262 + r}, {88, 236 + r});
  peca(T, corpo, MOSTARDA, 7, 11);
  dentro(T, corpo, [&] { borda(T, corpo, hex(0xa86a24), {-26.f * -n.luzX, -8}); tracinhos(T, -350, 380, 700, 740, 60, 82, 34, hex(0x7a4a1c), 21); T.pinta(poligono({{-120, 230}, {120, 230}, {70, 330 + r}, {-96, 318 + r}}), TINTA); });
  linha(T, fio({-230, 520}, {-222, 640}, {-236, 800}, {-228, 1120}), 6, 12); if (!n.segura) linha(T, fio({230, 520}, {222, 640}, {236, 800}, {228, 1120}), 6, 13);
  linha(T, fio({4, 340}, {10, 500}, {2, 800}, {8, 1120}), 6, 14);
  for (int i = 0; i < 4; i++) { float y = 430.f + i * 150; peca(T, caixa(-34, y, 74, 24, 12), hex(0x6e3b24), 5, 30 + i); linha(T, {{-60, y + 12}, {-34, y + 12}}, 5, 40 + i); }
  // pescoço e gola
  Forma pesc; pesc.em({-62, 150}).linha({-66, 262 + r}).quad({0, 330 + r}, {66, 262 + r}).linha({62, 150}); T.pinta(pesc, PELE); dentro(T, pesc, [&] { T.pinta(elipse({0, 170 + r}, 120, 74), hex(0xb24d5e)); }); nanquim(T, pesc, 5, TINTA, 15, FIRME);
  peca(T, organica({{-70, 236 + r}, {-150, 262 + r}, {-172, 330 + r}, {-96, 372 + r}, {4, 338 + r}, {-52, 300 + r}}), hex(0xeab54a), 6, 16); peca(T, organica({{70, 236 + r}, {150, 262 + r}, {172, 330 + r}, {104, 372 + r}, {4, 338 + r}, {52, 300 + r}}), hex(0xeab54a), 6, 17);
  // rosto
  cab();
  for (int l = -1; l < 2; l += 2) { peca(T, elipse({l * 190.f, 34}, 34, 46), PELE, 6, 18 + l); pontinhos(T, {l * 192.f, 40}, 18, 26, RUBOR, 26, 60 + l); linha(T, fio({l * 204.f, 12}, {l * 186.f, 14}, {l * 184.f, 44}, {l * 198.f, 54}), 4, 20 + l); }
  Forma ro = organica({{0, -200}, {130, -175}, {180, -60}, {186, 60}, {150, 158}, {62, 204}, {-62, 204}, {-150, 158}, {-186, 60}, {-180, -60}, {-130, -175}});
  T.pinta(ro, PELE); dentro(T, ro, [&] { borda(T, ro, hex(0xd9666f), {16 * n.luzX, -12}); pontinhos(T, {-112, 78}, 58, 44, RUBOR, 190, 70); pontinhos(T, {112, 78}, 58, 44, RUBOR, 190, 80); pontinhos(T, {2, 52}, 26, 20, RUBOR, 60, 90); }); nanquim(T, ro, 7, TINTA, 22, FIRME);
  for (int l = -1; l < 2; l += 2) {
    V2 o{l * 76.f, 6}; float ry = 40 * n.olho;
    if (n.olho > .14f) { Forma e = elipse(o, 33, ry); T.pinta(e, hex(0xfdf6ec)); dentro(T, e, [&] { V2 p = o + V2{n.olhar.x * 15, n.olhar.y * 16}; T.pinta(circulo(p, 21), hex(0x2b6f79)); T.pinta(circulo(p, 16), TINTA); T.pinta(circulo(p + V2{-7, -9}, 6), hex(0xffffff)); }); nanquim(T, e, 4, TINTA, 24 + l, FIRME);
      linha(T, fio({o.x - 36, o.y - ry * .35f}, {o.x - 22, o.y - ry * 1.18f}, {o.x + 22, o.y - ry * 1.18f}, {o.x + 36, o.y - ry * .35f}), 8, 26 + l); linha(T, {{o.x + l * 34, o.y - ry * .5f}, {o.x + l * 50, o.y - ry * .85f}}, 5, 27); }
    else linha(T, fio({o.x - 36, o.y}, {o.x - 14, o.y + 16}, {o.x + 14, o.y + 16}, {o.x + 36, o.y}), 7, 28 + l);
  }
  linha(T, fio({-14, 52}, {-10, 66}, {12, 68}, {16, 52}), 5, 34);
  if (n.abre > .04f) { float a = 62 * n.abre, w = 46 + 12 * std::max(0.f, n.boca), k = 14 * n.boca; Forma b = organica({{-w, 112 - k}, {0, 108 + k * .4f}, {w, 112 - k}, {w * .72f, 112 + a * .75f}, {0, 114 + a}, {-w * .72f, 112 + a * .75f}}); T.pinta(b, hex(0x2b0f18)); dentro(T, b, [&] { T.pinta(elipse({0, 118 + a}, w * .62f, a * .42f), hex(0xe8574f)); if (n.boca > .2f) T.pinta(caixa(-w * .6f, 96, w * 1.2f, 22, 8), hex(0xfdf6ec)); }); nanquim(T, b, 6, TINTA, 35, FIRME); }
  else linha(T, fio({-40, 122 - 16 * n.boca}, {-16, 122 + 14 * n.boca}, {16, 122 + 14 * n.boca}, {40, 122 - 16 * n.boca}), 6, 36);
  linha(T, fio({-14, 172}, {-6, 178}, {8, 178}, {16, 171}), 4, 37);
  // franja e gorro
  cacho(T, {{-152, -126, 42}, {-88, -138, 44}, {-18, -144, 42}, {54, -140, 44}, {120, -130, 44}, {166, -104, 34}}, n.cabelo * .3f, 9);
  for (int l = -1; l < 2; l += 2) { V2 o{l * 76.f, 6};
    T.guarda(); T.aplica(move(o.x, -62 - n.sob) * gira(l * -n.giro)); linha(T, fio({-36.f, l > 0 ? -2.f : 8.f}, {-14, -12}, {14, -12}, {36.f, l > 0 ? 8.f : -2.f}), 13, 32 + l, hex(0x5e1a14)); T.volta();
  }
  peca(T, organica({{-200, -136}, {-190, -258}, {-104, -344}, {0, -362}, {104, -344}, {190, -258}, {200, -136}, {0, -160}}), hex(0x2f7f7a), 7, 38);
  Forma dobra = organica({{-208, -196}, {-100, -218}, {0, -224}, {100, -218}, {208, -196}, {216, -130}, {110, -142}, {0, -148}, {-110, -142}, {-216, -130}}); peca(T, dobra, hex(0x3d968d), 7, 39);
  for (int i = -7; i < 8; i++) { float x = i * 27.f, c = i * i * .42f; linha(T, {{x, -214 + c}, {x * 1.03f, -154 + c}}, 4, 50 + i, hex(0x174b4d)); if (i % 2 == 0) linha(T, fio({x * .95f, -232 + c}, {x * .9f, -280 + c}, {x * .62f, -322 + c * .6f}, {x * .4f, -342 + c * .3f}), 4, 70 + i, hex(0x174b4d)); }
  Forma pom = circulo({n.cabelo * .6f, -386}, 48); peca(T, pom, CREME, 6, 41); dentro(T, pom, [&] { for (int i = 0; i < 40; i++) { float a = sorteio(95, i) * 6.28f, d = sorteio(96, i, 10, 42); V2 o{n.cabelo * .6f + std::cos(a) * d, -386 + std::sin(a) * d}; T.traco({o, o + V2{std::cos(a), std::sin(a)} * 9.f}, 3, hex(0xb9a27c)); } });
  if (n.luzX != 0) borda(T, organica({{-190, -258}, {-104, -344}, {0, -362}, {104, -344}, {190, -258}, {150, -240}, {0, -260}, {-150, -240}}), alfa(FIO, .75f), {-7 * n.luzX, 5});
  T.volta();
  if (n.segura) { V2 h = n.mao, o{236, 420 + r}; float al = suave((o.y - h.y + 120) / 600);   // al: 0 mão embaixo, 1 erguida
    V2 c1 = V2{o.x + 120, o.y + 190} * (1 - al) + V2{o.x + 150, o.y + 110} * al, c2 = h + V2{60, 170} * (1 - al) + V2{22, 330} * al; std::vector<V2> p = fio(o, c1, c2, h + V2{0, 70});
    T.traco(p, 172, 122, TINTA); T.traco(p, 158, 108, MOSTARDA); T.pinta(elipse(o + V2{-30, 6}, 86, 92), MOSTARDA); for (int i = 3; i < 18; i += 3) { V2 a = p[i], d = p[i + 1] - p[i - 1]; float L = comprimento(d); V2 k{-d.y / L, d.x / L}; linha(T, {a + k * 48.f, a + k * 14.f}, 4, 80 + i, hex(0x7a4a1c)); }
    Forma pul = organica({h + V2{-62, 34}, h + V2{62, 34}, h + V2{68, 74}, h + V2{-68, 74}}); peca(T, pul, hex(0xeab54a), 6, 43);
    punho(T, h); }
}
