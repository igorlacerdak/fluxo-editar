// Nina, a menina do farol. Origem no centro do rosto; rosto com ~190 px de raio, corpo até y = 1100.
// olho 0..1.4; sob = sobrancelha sobe (px); giro + bravo, - triste; boca + sorri, - triste; abre 0..1; cabeca em graus.
// vira -1..1 = gira a cabeça para os lados; sobe -1..1 = olha para cima; tronco = graus; cabelo/cabeloY = atraso do cabelo (px).
// mao: onde está a mão direita (relativo ao rosto), se 'segura'. Quem segura desenha o objeto depois.
#pragma once
#include "contorno_coral.hpp"
#include "firme.hpp"
struct Nina { float olho = 1, sob = 0, giro = 0, boca = .4f, abre = 0, cabeca = 0, respira = 0, cabelo = 0; V2 olhar{0, 0}; bool segura = false; V2 mao{330, 120}; float luzX = 1; float vira = 0, sobe = 0, tronco = 0, cabeloY = 0; };
static void cacho(Tela& T, std::vector<std::array<float, 3>> b, float dx, int s, float dy = 0) {
  for (auto& c : b) { float k = .35f + std::max(0.f, c[1] + 40) / 200; c[0] += dx * k - dx; c[1] += dy * k; }
  const Cor C = hex(0xd9562b); for (auto& c : b) T.pinta(circulo({c[0] + dx, c[1]}, c[2] + 5), TINTA); for (auto& c : b) T.pinta(circulo({c[0] + dx, c[1]}, c[2]), C);
  int i = 0; for (auto& c : b) { float a = sorteio(s, i++) * 6; std::vector<V2> p; for (int k = 0; k < 16; k++) { float r = c[2] * (.72f - k * .035f), g = a + k * .32f; p.push_back({c[0] + dx + std::cos(g) * r, c[1] + std::sin(g) * r}); } T.traco(p, 5, 2, hex(0x8c2a1c)); T.traco({V2{c[0] + dx, c[1]} + V2{-.45f, -.62f} * c[2], V2{c[0] + dx, c[1]} + V2{-.1f, -.78f} * c[2]}, 5, 3, hex(0xf49a55)); }
}
// Pega do lampião em três camadas: palma() atrás da alça, o lampião, e punho() por cima (dedos dobrados sobre a alça, polegar curto saindo da palma).
static void palma(Tela& T, V2 h) {
  const Cor SO = mistura(PELE, hex(0xb5484f), .38f); T.guarda(); T.aplica(move(h.x, h.y)); peca(T, circulo({-54, 16}, 11), PELE, 6, 7101);
  Forma p; p.em({-44, 6}).curva({-46, 40}, {-34, 58}, {-26, 78}).curva({-10, 84}, {18, 84}, {34, 78}).curva({42, 56}, {46, 34}, {46, 6}); peca(T, p, PELE, 6, 7102); dentro(T, p, [&] { T.pinta(caixa(-60, 0, 120, 50), SO); }); risca(T, p, 6, 7102); T.volta();
}
static void punho(Tela& T, V2 h) {
  const Cor SO = mistura(PELE, hex(0xb5484f), .30f); T.guarda(); T.aplica(move(h.x, h.y));
  Forma p; p.em({-50, 14}).curva({-58, -18}, {-34, -41}, {-4, -41}).curva({28, -41}, {56, -20}, {52, 10}); const float x[5] = {52, 27, 1, -25, -50}, b[4] = {30, 37, 38, 32}; for (int i = 0; i < 4; i++) p.curva({x[i] + (i ? 1.f : 0.f), b[i] + 6}, {x[i + 1] + 1, b[i] + 6}, {x[i + 1], i == 3 ? 14.f : 20.f});
  peca(T, p, PELE, 6.5f, 7110); dentro(T, p, [&] { T.pinta(caixa(-70, 22, 140, 30), SO); T.traco(fio({-34, -22}, {-20, -33}, {4, -34}, {22, -29}), 6, 3, mistura(PELE, hex(0xffffff), .28f)); }); risca(T, p, 6.5f, 7110);
  for (int i = 1; i < 4; i++) linha(T, fio({x[i], 24}, {x[i] - 2, 10}, {x[i] - 1, -4}, {x[i] + 3 - i * 1.f, -17}), 5, 7120 + i);
  T.guarda(); T.aplica(move(-33, 38) * gira(12)); peca(T, organica({{-18, -4}, {-8, -13}, {9, -11}, {18, 1}, {9, 12}, {-9, 12}}), PELE, 6, 7130); T.volta(); T.volta();
}
static void nina(Tela& T, const Nina& n) {
  float r = n.respira * 3; T.guarda(); T.aplica(move(0, 1100) * gira(n.tronco) * move(0, -1100));
  auto ang = [&](float x) { return std::asin(limita(x / 200, -.98f, .98f)); }; auto gx = [&](float x, float pr = 0) { return 200 * std::sin(limita(ang(x) + n.vira * .45f, -1.5f, 1.5f)) + n.vira * pr; }; auto cx = [&](float x) { return limita(std::cos(limita(ang(x) + n.vira * .45f, -1.5f, 1.5f)) / std::cos(ang(x)), .25f, 1.12f); }; float gy = -n.sobe * 26, vx = n.vira;
  auto cab = [&] { T.guarda(); T.aplica(move(0, 200 + r) * gira(n.cabeca) * move(0, -200)); };
  cab(); cacho(T, {{0, -20, 185}, {-125, 50, 112}, {125, 50, 112}, {-205, -40, 62}, {-250, 40, 66}, {-235, 135, 64}, {-175, 195, 56}, {205, -40, 62}, {250, 40, 66}, {235, 135, 64}, {175, 195, 56}}, n.cabelo - vx * 8, 5, n.cabeloY); T.volta();
  // capa de chuva
  Forma corpo; corpo.em({-88, 236 + r}).curva({-190, 262 + r}, {-292, 300 + r}, {-322, 440}).curva({-352, 640}, {-372, 860}, {-385, 1120}).linha({385, 1120}).curva({372, 860}, {352, 640}, {322, 440}).curva({292, 300 + r}, {190, 262 + r}, {88, 236 + r});
  peca(T, corpo, MOSTARDA, 7, 11);
  dentro(T, corpo, [&] { borda(T, corpo, hex(0xa86a24), {-26.f * -n.luzX, -8}); tracinhos(T, -350, 380, 700, 740, 60, 82, 34, hex(0x7a4a1c), 21); T.pinta(poligono({{-120, 230}, {120, 230}, {70, 330 + r}, {-96, 318 + r}}), TINTA); });
  linha(T, fio({-230, 520}, {-222, 640}, {-236, 800}, {-228, 1120}), 6, 12); if (!n.segura) linha(T, fio({230, 520}, {222, 640}, {236, 800}, {228, 1120}), 6, 13);
  linha(T, fio({4, 340}, {10, 500}, {2, 800}, {8, 1120}), 6, 14);
  for (int i = 0; i < 4; i++) { float y = 430.f + i * 150; peca(T, caixa(-34, y, 74, 24, 12), hex(0x6e3b24), 5, 30 + i); linha(T, {{-60, y + 12}, {-34, y + 12}}, 5, 40 + i); }
  // pescoço e gola
  Forma pesc; pesc.em({-62, 150}).linha({-66, 262 + r}).quad({0, 330 + r}, {66, 262 + r}).linha({62, 150}); T.pinta(pesc, PELE); dentro(T, pesc, [&] { T.pinta(elipse({0, 170 + r}, 120, 74), hex(0xb24d5e)); }); risca(T, pesc, 5, 15);
  peca(T, organica({{-70, 236 + r}, {-150, 262 + r}, {-172, 330 + r}, {-96, 372 + r}, {4, 338 + r}, {-52, 300 + r}}), hex(0xeab54a), 6, 16); peca(T, organica({{70, 236 + r}, {150, 262 + r}, {172, 330 + r}, {104, 372 + r}, {4, 338 + r}, {52, 300 + r}}), hex(0xeab54a), 6, 17);
  // rosto
  cab();
  for (int l = -1; l < 2; l += 2) { T.guarda(); T.aplica(move(l * vx < 0 ? vx * 8 : -vx * 46, -gy * .5f)); peca(T, elipse({l * 190.f, 34}, 34, 46), PELE, 6, 18 + l); pontinhos(T, {l * 192.f, 40}, 18, 26, RUBOR, 26, 60 + l); linha(T, fio({l * 204.f, 12}, {l * 186.f, 14}, {l * 184.f, 44}, {l * 198.f, 54}), 4, 20 + l); T.volta(); }
  Forma ro = organica({{0, -200}, {130, -175}, {180, -60}, {186, 60}, {150, 158}, {62, 204}, {-62, 204}, {-150, 158}, {-186, 60}, {-180, -60}, {-130, -175}});
  T.pinta(ro, PELE); dentro(T, ro, [&] { borda(T, ro, hex(0xd9666f), {16 * n.luzX, -12}); pontinhos(T, {gx(-112), 78 + gy}, 58 * cx(-112), 44, RUBOR, 190, 70); pontinhos(T, {gx(112), 78 + gy}, 58 * cx(112), 44, RUBOR, 190, 80); pontinhos(T, {gx(2, 14), 52 + gy}, 26, 20, RUBOR, 60, 90); }); risca(T, ro, 7, 22);
  for (int l = -1; l < 2; l += 2) {
    V2 o{gx(l * 76.f), 6 + gy}; float ry = 40 * n.olho, q = cx(l * 76.f);
    if (n.olho > .14f) { Forma e = elipse(o, 33 * q, ry); T.pinta(e, hex(0xfdf6ec)); dentro(T, e, [&] { V2 p = o + V2{n.olhar.x * 15, n.olhar.y * 16}; T.pinta(circulo(p, 21), hex(0x2b6f79)); T.pinta(circulo(p, 16), TINTA); T.pinta(circulo(p + V2{-7, -9}, 6), hex(0xffffff)); }); risca(T, e, 4, 24 + l);
      linha(T, fio({o.x - 36 * q, o.y - ry * .35f}, {o.x - 22 * q, o.y - ry * 1.18f}, {o.x + 22 * q, o.y - ry * 1.18f}, {o.x + 36 * q, o.y - ry * .35f}), 8, 26 + l); linha(T, {{o.x + l * 34 * q, o.y - ry * .5f}, {o.x + l * 50 * q, o.y - ry * .85f}}, 5, 27); }
    else linha(T, fio({o.x - 36 * q, o.y}, {o.x - 14 * q, o.y + 16}, {o.x + 14 * q, o.y + 16}, {o.x + 36 * q, o.y}), 7, 28 + l);
  }
  T.guarda(); T.aplica(move(gx(0, 14), gy)); linha(T, fio({-14, 52}, {-10, 66}, {12, 68}, {16, 52}), 5, 34); T.volta();
  T.guarda(); T.aplica(move(gx(0, 4), gy) * amplia(1 - .16f * std::fabs(vx), 1));
  if (n.abre > .04f) { float a = 62 * n.abre, w = 46 + 12 * std::max(0.f, n.boca) + 32 * std::min(0.f, n.boca), k = 14 * n.boca; Forma b = organica({{-w, 112 - k}, {0, 108 + k * .4f}, {w, 112 - k}, {w * .72f, 112 + a * .75f}, {0, 114 + a}, {-w * .72f, 112 + a * .75f}}); T.pinta(b, hex(0x2b0f18)); dentro(T, b, [&] { T.pinta(elipse({0, 118 + a}, w * .62f, a * (n.boca > -.1f ? .42f : .2f)), hex(0xe8574f)); if (n.boca > .2f) T.pinta(caixa(-w * .6f, 96, w * 1.2f, 22, 8), hex(0xfdf6ec)); }); risca(T, b, 6, 35); }
  else linha(T, fio({-40, 122 - 16 * n.boca}, {-16, 122 + 14 * n.boca}, {16, 122 + 14 * n.boca}, {40, 122 - 16 * n.boca}), 6, 36);
  linha(T, fio({-14, 172}, {-6, 178}, {8, 178}, {16, 171}), 4, 37);
  T.volta();
  // franja e gorro
  cacho(T, {{-152, -126, 42}, {-88, -138, 44}, {-18, -144, 42}, {54, -140, 44}, {120, -130, 44}, {166, -104, 34}}, n.cabelo * .3f + vx * 26, 9);
  for (int l = -1; l < 2; l += 2) { V2 o{gx(l * 76.f), 6 + gy}; float q = cx(l * 76.f);
    T.guarda(); T.aplica(move(o.x, -62 - n.sob + gy) * gira(l * -n.giro) * amplia(q, 1)); linha(T, fio({-36.f, l > 0 ? -2.f : 8.f}, {-14, -12}, {14, -12}, {36.f, l > 0 ? 8.f : -2.f}), 13, 32 + l, hex(0x5e1a14)); T.volta();
  }
  peca(T, organica({{-200, -136}, {-190, -258}, {-104, -344}, {0, -362}, {104, -344}, {190, -258}, {200, -136}, {0, -160}}), hex(0x2f7f7a), 7, 38);
  Forma dobra = organica({{-208, -196}, {-100, -218}, {0, -224}, {100, -218}, {208, -196}, {216, -130}, {110, -142}, {0, -148}, {-110, -142}, {-216, -130}}); peca(T, dobra, hex(0x3d968d), 7, 39);
  for (int i = -7; i < 8; i++) { float x = gx(i * 27.f), c = x * x / 1736.f; linha(T, {{x, -214 + c}, {x * 1.03f, -154 + c}}, 4, 50 + i, hex(0x174b4d)); if (i % 2 == 0) linha(T, fio({x * .95f, -232 + c}, {x * .9f, -280 + c}, {x * .62f, -322 + c * .6f}, {x * .4f, -342 + c * .3f}), 4, 70 + i, hex(0x174b4d)); }
  V2 po{n.cabelo * 1.1f - vx * 14, -386 + n.cabeloY * .5f}; Forma pom = circulo(po, 48); peca(T, pom, CREME, 6, 41); dentro(T, pom, [&] { for (int i = 0; i < 40; i++) { float a = sorteio(95, i) * 6.28f, d = sorteio(96, i, 10, 42); V2 o = po + V2{std::cos(a) * d, std::sin(a) * d}; T.traco({o, o + V2{std::cos(a), std::sin(a)} * 9.f}, 3, hex(0xb9a27c)); } });
  if (n.luzX != 0) borda(T, organica({{-190, -258}, {-104, -344}, {0, -362}, {104, -344}, {190, -258}, {150, -240}, {0, -260}, {-150, -240}}), alfa(FIO, .75f), {-7 * n.luzX, 5});
  T.volta();
  if (n.segura) { V2 h = n.mao, o{236, 420 + r}; float al = suave((o.y - h.y + 120) / 600);   // al: 0 mão embaixo, 1 erguida
    float k = limita((560 - h.y) / 750), lon = mistura(58, 300, suave((k - .15f) / .7f)); V2 E = V2{402, 600 + r} * (1 - k) + V2{h.x - 12, 262 + r} * k;   // cotovelo: junto do corpo embaixo, para fora em cima; nunca troca de lado
    V2 f = E - h; f = f * (1 / comprimento(f)); V2 w = h + f * lon, q{-f.y, f.x}; auto pl = [&](float u) { u = limita(u); return u < .5f ? o + (E - o) * (u * 2) : E + (w + f * 46.f - E) * (u * 2 - 1); }; std::vector<V2> p; for (int i = 0; i < 25; i++) { V2 s{0, 0}; for (int k = -3; k < 4; k++) { float u = i / 24.f, m = std::min({u, 1 - u, .13f}); s = s + pl(u + k / 3.f * m); } p.push_back(s * (1 / 7.f)); }
    T.traco(p, 172, 122, TINTA); T.traco(p, 158, 108, MOSTARDA); T.pinta(elipse(o + V2{-34, 8}, 98, 100), MOSTARDA); if (k < .42f) T.traco({o + V2{-40, 50}, E + V2{-95, 6}}, 150, 116, MOSTARDA); for (int i = 4; i < 23; i += al > .45f ? 3 : 7) { V2 a = p[i], d = p[i + 1] - p[i - 1]; float L = comprimento(d); V2 k{-d.y / L, d.x / L}; linha(T, {a + k * 46.f, a + k * 16.f}, 4, 80 + i, hex(0x7a4a1c)); }
    // punho da manga: barra reta, boca escura e o pulso saindo de dentro
    Matriz mw = move(w.x, w.y) * gira(std::atan2(f.y, f.x) * 180 / PI - 90) * amplia(mistura(.9f, 1, k), mistura(.72f, 1, k)); T.guarda(); T.aplica(mw); peca(T, organica({{-58, 14}, {-60, -14}, {-44, -30}, {0, -36}, {44, -30}, {60, -14}, {58, 14}}), hex(0x6b4416), 6, 44); T.volta();
    T.traco({w - f * 14.f, h + f * 24.f}, 54 + 12 * GROSSO, 54 + 12 * GROSSO, TINTA); T.traco({w - f * 10.f, h + f * 24.f}, 54, 54, mistura(PELE, hex(0xb5484f), .22f));
    T.guarda(); T.aplica(mw); Forma ba; ba.em({-60, -14}).curva({-40, 2}, {40, 2}, {60, -14}).curva({66, 0}, {66, 18}, {61, 30}).curva({36, 42}, {-36, 42}, {-61, 30}).curva({-66, 18}, {-66, 0}, {-60, -14}); peca(T, ba, hex(0xeab54a), 6, 43); T.volta();
    palma(T, h); punho(T, h); }
  T.volta();
}
