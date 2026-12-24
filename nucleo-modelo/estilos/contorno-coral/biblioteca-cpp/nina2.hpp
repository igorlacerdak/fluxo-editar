// Nina 2: o mesmo desenho aprovado (nina.hpp), com o que faltava para atuar:
// pálpebras de verdade, sobrancelhas independentes, bochecha, mão direita articulada (peito, grade, aceno), sombra que segue o lampião e cabelo com raiz e ponta.
#pragma once
#include "nina.hpp"
struct Luz { V2 l{350, 740}; float k = 0; V2 dir(V2 o) const { V2 d = l - o; return d * (1 / std::max(1.f, comprimento(d))); } };   // l: lampião no espaço da menina; k: 0 só lua, 1 aceso
struct Mao { V2 h{-95, 520}, E{-400, 690}; float g = 68, lado = 1, leque = .15f, dobra = .1f, pol = 40; };   // h = pulso; g = para onde apontam os dedos (0 = cima, 90 = direita); lado 1 = costas da mão, -1 = palma
struct Nina2 : Nina { Luz luz; Mao md; float t = 0, palp = 0, cai = 0, boch = 0, sobE = 0, sobD = 0, giroE = 0, giroD = 0, ombro = 0, cabY = 0, torto = 0, larg = 1, barra = 0, cilio = 1; V2 raiz{0, 0}, ponta{0, 0}, pom{0, 0}; };
static Forma gola(int l, float r) { return organica({{l * 70.f, 236 + r}, {l * 150.f, 262 + r}, {l * 172.f, 330 + r}, {l * (l > 0 ? 104.f : 96.f), 372 + r}, {4, 338 + r}, {l * 52.f, 300 + r}}); }
// Sombra seca do lado oposto à luz e filete claro do lado dela. A lua manda com o lampião apagado; os dois trocam conforme k.
static void luz(Tela& T, const Forma& f, V2 o, float tam, const Luz& z) {
  V2 d = z.dir(o); const Cor S = hex(0x9a6486); if (z.k < .98f) borda(T, f, alfa(S, .55f * (1 - z.k)), V2{-.72f, -.55f} * (tam * .8f), Modo::multiplica);
  if (z.k > .02f) { float k = std::min(1.f, z.k); borda(T, f, alfa(S, .72f * k), d * tam, Modo::multiplica); borda(T, f, alfa(hex(0xffe9ae), .5f * k), d * (-tam * .22f)); }
}
static void cacho2(Tela& T, std::vector<std::array<float, 3>> b, float dx, int s, V2 raiz, V2 ponta, float t, const Luz& z) {
  int j = 0; for (auto& c : b) { float u = limita((c[1] + 60) / 250), f = .25f + .95f * u; V2 v = (raiz * (1 - u) + ponta * u) * f; c[0] += dx + v.x + 2.2f * u * std::sin(t * 2.1f + j); c[1] += v.y + 1.8f * u * std::sin(t * 1.7f + j * 1.9f); j++; }
  const Cor C = hex(0xd9562b); for (auto& c : b) T.pinta(circulo({c[0], c[1]}, c[2] + 5), TINTA); for (auto& c : b) T.pinta(circulo({c[0], c[1]}, c[2]), C);
  { Forma un; for (auto& c : b) un.soma(circulo({c[0], c[1]}, c[2])); luz(T, un, {0, 40}, b[0][2] > 100 ? 26 : 12, z); }
  int i = 0; for (auto& c : b) { V2 o{c[0], c[1]}; float a = sorteio(s, i++) * 6; std::vector<V2> p; for (int q = 0; q < 16; q++) { float r = c[2] * (.72f - q * .035f), g = a + q * .32f; p.push_back(o + V2{std::cos(g) * r, std::sin(g) * r}); } T.traco(p, 5, 2, hex(0x8c2a1c));
    V2 d = z.dir(o) * z.k + V2{-.6f, -.8f} * (1 - z.k); float an = std::atan2(d.y, d.x); std::vector<V2> h; for (int q = 0; q < 7; q++) h.push_back(o + V2{std::cos(an + (q - 3) * .09f), std::sin(an + (q - 3) * .09f)} * (c[2] * .78f)); T.traco(h, 5, 3, hex(0xf49a55)); }
}
// Olho com pálpebra: fecha de cima (palp), a de baixo sobe no sorriso (boch). Aberto e sem pálpebra é igual ao antigo.
static void olho2(Tela& T, V2 o, float rx, float ry, float q, int l, const Nina2& n) {
  float fe = limita(n.palp); const Cor PA = mistura(PELE, hex(0xb5484f), .22f);
  if (fe > .93f) { linha(T, fio({o.x - 36 * q, o.y + 4}, {o.x - 14 * q, o.y + 20}, {o.x + 14 * q, o.y + 20}, {o.x + 36 * q, o.y + 4}), 8, 28 + l); if (n.cilio > 0) linha(T, {{o.x + l * 34 * q, o.y + 6}, {o.x + l * 50 * q, o.y + 10}}, 5, 27); return; }
  Forma e = elipse(o, rx, ry); T.pinta(e, hex(0xfdf6ec)); V2 p = o + V2{n.olhar.x * 15 * q, n.olhar.y * 16}, d = n.luz.dir(o);
  float ya = o.y - ry * 1.02f + ry * 2 * fe, in = n.cai * l * 9, yb = o.y + ry * (1.05f - .52f * n.boch), cu = 10 * (1 - 2 * fe);
  auto borda1 = [&](float dy) { return fio({o.x - rx * 1.12f, ya + dy - in + cu * .6f}, {o.x - rx * .5f, ya + dy - in * .4f - cu * .5f}, {o.x + rx * .5f, ya + dy + in * .4f - cu * .5f}, {o.x + rx * 1.12f, ya + dy + in + cu * .6f}); };
  dentro(T, e, [&] { T.pinta(circulo(p, 21), hex(0x2b6f79)); T.pinta(circulo(p, 16 - 3 * n.luz.k), TINTA); T.pinta(circulo(p + V2{-7, -9}, 6), hex(0xffffff)); if (n.luz.k > .05f) T.pinta(elipse(p + d * 11, 4.6f, 6), alfa(hex(0xffd36b), std::min(1.f, n.luz.k)));
    T.pinta(caixa(o.x - 50, o.y - ry - 6, 100, 15 + 2 * ry * fe * 1.0f), alfa(hex(0x8f6f9a), .28f));
    if (fe > .02f) { auto b = borda1(0); b.push_back({o.x + 60, o.y - 80}); b.push_back({o.x - 60, o.y - 80}); T.pinta(poligono(b), PA); }
    if (n.boch > .05f) { auto b = fio({o.x - rx * 1.2f, yb + 9}, {o.x - rx * .5f, yb - 6}, {o.x + rx * .5f, yb - 6}, {o.x + rx * 1.2f, yb + 9}); T.traco(b, 4.5f * GROSSO, 4.5f * GROSSO, TINTA); b.push_back({o.x + 60, o.y + 80}); b.push_back({o.x - 60, o.y + 80}); T.pinta(poligono(b), PELE); } });
  if (fe <= .34f) risca(T, e, 4, 24 + l); else { std::vector<V2> b; for (int i = 0; i <= 24; i++) { float a = PI * i / 24, y = o.y + ry * std::sin(a); if (y > ya) b.push_back({o.x + rx * std::cos(a), y}); } if (b.size() > 2) linha(T, b, 4, 24 + l); }
  if (fe > .06f) dentro(T, elipse(o, rx + 5, ry + 5), [&] { linha(T, borda1(0), 8, 26 + l); });
  float ca = mistura(8, 4.5f, suave(fe / .25f)); linha(T, fio({o.x - 36 * q, o.y - ry * .35f}, {o.x - 22 * q, o.y - ry * 1.18f}, {o.x + 22 * q, o.y - ry * 1.18f}, {o.x + 36 * q, o.y - ry * .35f}), ca, 26 + l, mistura(TINTA, hex(0xa8323e), suave((fe - .3f) / .15f)));
  float yl = mistura(o.y - ry * .5f, o.y + 2, fe); if (n.cilio > 0) linha(T, {{o.x + l * 33 * q, yl}, {o.x + l * 50 * q, yl - ry * mistura(.35f, .05f, fe)}}, 5, 27);
}
// Mão direita: um esqueleto só (palma, quatro dedos, polegar). Costas da mão com os dedos para cima = polegar à esquerda; virar a palma espelha.
static void maoD(Tela& T, const Mao& m, const Luz& z) {
  const Cor SO = mistura(PELE, hex(0xb5484f), .34f); float la = std::fabs(m.lado) < .22f ? (m.lado < 0 ? -.22f : .22f) : m.lado; T.guarda(); T.aplica(move(m.h.x, m.h.y) * gira(m.g) * amplia(la, 1)); const float E = 12 * GROSSO;
  Forma p = organica({{-30, 12}, {-44, -24}, {-49, -66}, {-40, -96}, {0, -103}, {42, -92}, {50, -58}, {42, -20}, {30, 12}});
  auto dedo = [&](V2 b, float an, float L, float g, float c) { V2 u{std::sin(an), -std::cos(an)}, w{std::sin(an + c * .5f), -std::cos(an + c * .5f)}; V2 a = b + u * (L * .5f), e = a + w * (L * .5f); std::vector<V2> k = fio(b, b + u * (L * .3f), a + u * (L * .1f), e); T.traco(k, g + E, g - 3 + E, TINTA); T.traco(k, g, g - 3, PELE); if (z.k > .1f) {} return e; };
  V2 pb{-36, -34}; float pa = -m.pol * PI / 180; if (m.lado > 0) dedo(pb, pa, 74, 31, .5f);
  peca(T, p, PELE, 6.5f, 7201); const float xs[4] = {-35, -12, 12, 34}, Ls[4] = {76, 90, 84, 64}, ys[4] = {-84, -92, -90, -80};
  for (int i = 3; i >= 0; i--) dedo({xs[i], ys[i]}, (i - 1.5f) * (.06f + .30f * m.leque), Ls[i] * (1 - .52f * m.dobra), 27, 0);
  T.pinta(organica({{-26, 8}, {-39, -24}, {-44, -66}, {-36, -90}, {0, -98}, {38, -87}, {45, -58}, {37, -20}, {26, 8}}), PELE);
  dentro(T, p, [&] { if (m.lado > 0) { T.pinta(caixa(-70, -14, 140, 40), SO); for (int i = 0; i < 4; i++) linha(T, fio({xs[i] - 6, ys[i] + 7}, {xs[i] - 2, ys[i] + 3}, {xs[i] + 3, ys[i] + 3}, {xs[i] + 7, ys[i] + 7}), 3.6f, 7210 + i, hex(0xa8323e)); } else { linha(T, fio({-34, -62}, {-12, -74}, {14, -66}, {36, -70}), 4, 7220, hex(0xa8323e)); linha(T, fio({-30, -56}, {-8, -50}, {2, -30}, {-2, -8}), 4, 7221, hex(0xa8323e)); } });
  T.traco({V2{0, 6}, V2{0, -12}}, 46, 58, PELE); if (m.lado > 0) T.pinta(caixa(-25, -14, 50, 24), SO);
  if (m.lado <= 0) { dedo(pb, pa, 74, 31, .5f); T.pinta(elipse({-26, -36}, 20, 24), PELE); }
  T.volta();
}
static void bracoD(Tela& T, const Nina2& n, bool soMao = false) {
  const Mao& m = n.md; float r = n.respira * 3 + n.ombro; V2 o{-236, 420 + r}, h = m.h, E = m.E, f = E - h; f = f * (1 / comprimento(f)); { float a = m.g * PI / 180; f = f * .4f + V2{-std::sin(a), std::cos(a)} * .75f; f = f * (1 / std::max(.05f, comprimento(f))); } V2 w = h + f * 40.f;
  if (!soMao) { auto pl = [&](float u) { u = limita(u); return u < .5f ? o + (E - o) * (u * 2) : E + (w + f * 30.f - E) * (u * 2 - 1); }; std::vector<V2> p; for (int i = 0; i < 25; i++) { V2 s{0, 0}; for (int k = -3; k < 4; k++) { float u = i / 24.f, q = std::min({u, 1 - u, .13f}); s = s + pl(u + k / 3.f * q); } p.push_back(s * (1 / 7.f)); }
    V2 d = n.luz.dir(E); T.traco(p, 172, 122, TINTA); T.traco(p, 158, 108, mistura(MOSTARDA, hex(0x8a4a3a), .30f + .16f * n.luz.k)); { std::vector<V2> b; for (V2 q : p) b.push_back(q + d * (4 + 13 * n.luz.k) + V2{-3, -4} * (1 - n.luz.k)); T.traco(b, 148 - 20 * n.luz.k, 98 - 16 * n.luz.k, MOSTARDA); }
    T.pinta(elipse(o + V2{34, 8}, 98, 100), MOSTARDA); for (int i = 9; i < 23; i += 4) { V2 a = p[i], v = p[i + 1] - p[i - 1]; float L = comprimento(v); V2 k{-v.y / L, v.x / L}; float s = i % 8 == 1 ? 1.f : -1.f; linha(T, {a + k * (46.f * s), a + k * (18.f * s)}, 4, 180 + i, hex(0x7a4a1c)); }
    Matriz mw = move(w.x, w.y) * gira(std::atan2(f.y, f.x) * 180 / PI - 90) * amplia(.94f, .86f); T.guarda(); T.aplica(mw); peca(T, organica({{-58, 14}, {-60, -14}, {-44, -30}, {0, -36}, {44, -30}, {60, -14}, {58, 14}}), hex(0x6b4416), 6, 244); T.volta();
    T.traco({w - f * 8.f, h}, 54 + 12 * GROSSO, 54 + 12 * GROSSO, TINTA); T.traco({w - f * 4.f, h}, 54, 54, mistura(PELE, hex(0xb5484f), .3f));
    T.guarda(); T.aplica(mw); Forma ba; ba.em({-60, -14}).curva({-40, 2}, {40, 2}, {60, -14}).curva({66, 0}, {66, 18}, {61, 30}).curva({36, 42}, {-36, 42}, {-61, 30}).curva({-66, 18}, {-66, 0}, {-60, -14}); peca(T, ba, hex(0xeab54a), 6, 243); T.volta(); }
  maoD(T, m, n.luz);
}
// Cabelo, gola e rosto são peças únicas: o close (nina2) e o corpo inteiro (nina_corpo2.hpp) usam as mesmas.
static void nina2Cabelo(Tela& T, const Nina2& n) { const Luz& lz = n.luz; const float vx = n.vira; cacho2(T, {{0, -20, 185}, {-125, 50, 112}, {125, 50, 112}, {-205, -40, 62}, {-250, 40, 66}, {-235, 135, 64}, {-175, 195, 56}, {205, -40, 62}, {250, 40, 66}, {235, 135, 64}, {175, 195, 56}}, -vx * 8, 5, n.raiz, n.ponta, n.t, lz); }
static void nina2Gola(Tela& T, const Nina2& n, float r) { const Luz& lz = n.luz;
  Forma pesc; pesc.em({-62, 150}).linha({-66, 262 + r}).quad({0, 330 + r}, {66, 262 + r}).linha({62, 150}); T.pinta(pesc, PELE); dentro(T, pesc, [&] { V2 d = lz.dir({0, 200}); T.pinta(elipse({-34 * d.x * lz.k, 170 + r - 14 * std::max(0.f, d.y) * lz.k}, 120, 74), hex(0xb24d5e)); }); risca(T, pesc, 5, 15);
  peca(T, organica({{-70, 236 + r}, {-150, 262 + r}, {-172, 330 + r}, {-96, 372 + r}, {4, 338 + r}, {-52, 300 + r}}), hex(0xeab54a), 6, 16); luz(T, gola(-1, r), {-110, 300}, 14, lz); peca(T, organica({{70, 236 + r}, {150, 262 + r}, {172, 330 + r}, {104, 372 + r}, {4, 338 + r}, {52, 300 + r}}), hex(0xeab54a), 6, 17); luz(T, gola(1, r), {110, 300}, 14, lz);
}
static void nina2Rosto(Tela& T, const Nina2& n) { const Luz& lz = n.luz;
  auto ang = [&](float x) { return std::asin(limita(x / 200, -.98f, .98f)); }; auto gx = [&](float x, float pr = 0) { return 200 * std::sin(limita(ang(x) + n.vira * .45f, -1.5f, 1.5f)) + n.vira * pr; }; auto cx = [&](float x) { return limita(std::cos(limita(ang(x) + n.vira * .45f, -1.5f, 1.5f)) / std::cos(ang(x)), .25f, 1.12f); }; float gy = -n.sobe * 26, vx = n.vira;
  for (int l = -1; l < 2; l += 2) { T.guarda(); T.aplica(move(l * vx < 0 ? vx * 8 : -vx * 46, -gy * .5f)); peca(T, elipse({l * 190.f, 34}, 34, 46), PELE, 6, 18 + l); pontinhos(T, {l * 192.f, 40}, 18, 26, RUBOR, 26, 60 + l); linha(T, fio({l * 204.f, 12}, {l * 186.f, 14}, {l * 184.f, 44}, {l * 198.f, 54}), 4, 20 + l); T.volta(); }
  Forma ro = organica({{0, -200}, {130, -175}, {180, -60}, {186, 60}, {150, 158}, {62, 204}, {-62, 204}, {-150, 158}, {-186, 60}, {-180, -60}, {-130, -175}});
  T.pinta(ro, PELE); dentro(T, ro, [&] { pontinhos(T, {gx(-112), 78 + gy - 12 * n.boch}, 58 * cx(-112), 44, RUBOR, 190, 70); pontinhos(T, {gx(112), 78 + gy - 12 * n.boch}, 58 * cx(112), 44, RUBOR, 190, 80); pontinhos(T, {gx(2, 14), 52 + gy}, 26, 20, RUBOR, 60, 90); }); luz(T, ro, {0, 0}, 34, lz); risca(T, ro, 7, 22);
  for (int l = -1; l < 2; l += 2) {
    V2 o{gx(l * 76.f), 6 + gy}; olho2(T, o, 33 * cx(l * 76.f), 40 * n.olho, cx(l * 76.f), l, n); 
  }
  T.guarda(); T.aplica(move(gx(0, 14), gy)); { V2 d = lz.dir({0, 60}); T.pinta(organica({{-d.x * 6, 40}, {-d.x * 26, 58}, {-d.x * 18, 70}, {0, 68}}), alfa(hex(0xb5484f), .5f * lz.k * std::fabs(d.x))); } linha(T, fio({-14, 52}, {-10, 66}, {12, 68}, {16, 52}), 5, 34); T.volta();
  T.guarda(); T.aplica(move(gx(0, 4), gy) * move(0, 120) * gira(n.torto) * amplia((1 - .16f * std::fabs(vx)) * n.larg, 1) * move(0, -120));
  if (n.abre > .04f) { float a = 62 * n.abre, w = 46 + 12 * std::max(0.f, n.boca) + 32 * std::min(0.f, n.boca), k = 14 * n.boca; Forma b = organica({{-w, 112 - k}, {0, 108 + k * .4f}, {w, 112 - k}, {w * .72f, 112 + a * .75f}, {0, 114 + a}, {-w * .72f, 112 + a * .75f}}); T.pinta(b, hex(0x2b0f18)); dentro(T, b, [&] { T.pinta(elipse({0, 118 + a}, w * .62f, a * (n.boca > -.1f ? .42f : .2f)), hex(0xe8574f)); if (n.boca > .2f) T.pinta(caixa(-w * .6f, 96, w * 1.2f, 22, 8), hex(0xfdf6ec)); }); risca(T, b, 6, 35); }
  else linha(T, fio({-40, 122 - 16 * n.boca}, {-16, 122 + 14 * n.boca}, {16, 122 + 14 * n.boca}, {40, 122 - 16 * n.boca}), 6, 36);
  linha(T, fio({-14, 172}, {-6, 178}, {8, 178}, {16, 171}), 4, 37);
  T.volta();
  // franja e gorro
  cacho2(T, {{-152, -126, 42}, {-88, -138, 44}, {-18, -144, 42}, {54, -140, 44}, {120, -130, 44}, {166, -104, 34}}, vx * 26, 9, n.raiz * .3f, n.raiz * .3f, n.t, lz);
  for (int l = -1; l < 2; l += 2) { V2 o{gx(l * 76.f), 6 + gy}; float q = cx(l * 76.f);
    T.guarda(); T.aplica(move(o.x, -62 - (l < 0 ? n.sobE : n.sobD) + gy) * gira(l * -(l < 0 ? n.giroE : n.giroD)) * amplia(q, 1)); linha(T, fio({-36.f, l > 0 ? -2.f : 8.f}, {-14, -12}, {14, -12}, {36.f, l > 0 ? 8.f : -2.f}), 13, 32 + l, hex(0x5e1a14)); T.volta();
  }
  Forma copa = organica({{-200, -136}, {-190, -258}, {-104, -344}, {0, -362}, {104, -344}, {190, -258}, {200, -136}, {0, -160}}); peca(T, copa, hex(0x2f7f7a), 7, 38); luz(T, copa, {0, -240}, 40, lz); risca(T, copa, 7, 38);
  Forma dobra = organica({{-208, -196}, {-100, -218}, {0, -224}, {100, -218}, {208, -196}, {216, -130}, {110, -142}, {0, -148}, {-110, -142}, {-216, -130}}); peca(T, dobra, hex(0x3d968d), 7, 39); luz(T, dobra, {0, -180}, 20, lz); risca(T, dobra, 7, 39);
  for (int i = -7; i < 8; i++) { float x = gx(i * 27.f), c = x * x / 1736.f; linha(T, {{x, -214 + c}, {x * 1.03f, -154 + c}}, 4, 50 + i, hex(0x174b4d)); if (i % 2 == 0) linha(T, fio({x * .95f, -232 + c}, {x * .9f, -280 + c}, {x * .62f, -322 + c * .6f}, {x * .4f, -342 + c * .3f}), 4, 70 + i, hex(0x174b4d)); }
  V2 po = V2{-vx * 14, -386} + n.pom; Forma pom = circulo(po, 48); peca(T, pom, CREME, 6, 41); dentro(T, pom, [&] { for (int i = 0; i < 40; i++) { float a = sorteio(95, i) * 6.28f, d = sorteio(96, i, 10, 42); V2 o = po + V2{std::cos(a) * d, std::sin(a) * d}; T.traco({o, o + V2{std::cos(a), std::sin(a)} * 9.f}, 3, hex(0xb9a27c)); } }); luz(T, pom, po, 24, lz); risca(T, pom, 6, 41);
}
static void nina2(Tela& T, const Nina2& n) {
  float r = n.respira * 3 + n.ombro; const Luz& lz = n.luz; T.guarda(); T.aplica(move(0, 1100) * gira(n.tronco) * move(0, -1100));
  auto cab = [&] { T.guarda(); T.aplica(move(0, 200 + r) * gira(n.cabeca) * move(0, -200 + n.cabY)); };
  cab(); nina2Cabelo(T, n); T.volta();
  // capa de chuva
  Forma corpo; corpo.em({-88, 236 + r}).curva({-190, 262 + r}, {-292, 300 + r}, {-322, 440}).curva({-352, 640}, {-372, 860}, {-385 + n.barra, 1120}).linha({385 + n.barra, 1120}).curva({372, 860}, {352, 640}, {322, 440}).curva({292, 300 + r}, {190, 262 + r}, {88, 236 + r});
  peca(T, corpo, MOSTARDA, 7, 11);
  dentro(T, corpo, [&] { tracinhos(T, -350, 380, 700, 740, 60, 82, 34, hex(0x7a4a1c), 21); T.pinta(poligono({{-120, 230}, {120, 230}, {70, 330 + r}, {-96, 318 + r}}), TINTA); }); luz(T, corpo, {0, 560}, 46, lz); risca(T, corpo, 7, 11);
  if (!n.segura) linha(T, fio({230, 520}, {222, 640}, {236, 800}, {228, 1120}), 6, 13);
  linha(T, fio({4, 340}, {10, 500}, {2, 800}, {8, 1120}), 6, 14);
  for (int i = 0; i < 4; i++) { float y = 430.f + i * 150; peca(T, caixa(-34, y, 74, 24, 12), hex(0x6e3b24), 5, 30 + i); linha(T, {{-60, y + 12}, {-34, y + 12}}, 5, 40 + i); }
  // pescoço e gola
  nina2Gola(T, n, r);
  // rosto
  cab();
  nina2Rosto(T, n);
  T.volta();
  if (n.segura) { V2 h = n.mao, o{236, 420 + r}; float al = suave((o.y - h.y + 120) / 600);   // al: 0 mão embaixo, 1 erguida
    float k = limita((560 - h.y) / 750), lon = mistura(72, 300, suave((k - .15f) / .7f)); V2 E = V2{404, 488 + r} * (1 - k) + V2{h.x - 12, 262 + r} * k;   // cotovelo: junto do corpo embaixo, para fora em cima; nunca troca de lado
    V2 f = E - h; f = f * (1 / comprimento(f)); V2 w = h + f * lon, q{-f.y, f.x}; auto pl = [&](float u) { u = limita(u); return u < .5f ? o + (E - o) * (u * 2) : E + (w + f * 46.f - E) * (u * 2 - 1); }; std::vector<V2> p; for (int i = 0; i < 25; i++) { V2 s{0, 0}; for (int k = -3; k < 4; k++) { float u = i / 24.f, m = std::min({u, 1 - u, .13f}); s = s + pl(u + k / 3.f * m); } p.push_back(s * (1 / 7.f)); }
    V2 dl = lz.dir({330, 420}); T.traco(p, 172, 122, TINTA); T.traco(p, 158, 108, mistura(MOSTARDA, hex(0x8a4a3a), .30f + .16f * lz.k)); { std::vector<V2> b; for (V2 q : p) b.push_back(q + dl * (4 + 15 * lz.k)); T.traco(b, 148 - 22 * lz.k, 98 - 18 * lz.k, MOSTARDA); } T.pinta(elipse(o + V2{-34, 8}, 98, 100), MOSTARDA); if (k < .42f) T.traco({o + V2{-40, 50}, E + V2{-95, 6}}, 150, 116, MOSTARDA); for (int i = 4; i < 23; i += al > .45f ? 3 : 7) { V2 a = p[i], d = p[i + 1] - p[i - 1]; float L = comprimento(d); V2 k{-d.y / L, d.x / L}; linha(T, {a + k * 46.f, a + k * 16.f}, 4, 80 + i, hex(0x7a4a1c)); }
    // punho da manga: barra reta, boca escura e o pulso saindo de dentro
    Matriz mw = move(w.x, w.y) * gira(std::atan2(f.y, f.x) * 180 / PI - 90) * amplia(mistura(.94f, 1, k), mistura(.86f, 1, k)); T.guarda(); T.aplica(mw); peca(T, organica({{-58, 14}, {-60, -14}, {-44, -30}, {0, -36}, {44, -30}, {60, -14}, {58, 14}}), hex(0x6b4416), 6, 44); T.volta();
    T.traco({w - f * 14.f, h + f * 24.f}, 54 + 12 * GROSSO, 54 + 12 * GROSSO, TINTA); T.traco({w - f * 10.f, h + f * 24.f}, 54, 54, mistura(PELE, hex(0xb5484f), .22f));
    T.guarda(); T.aplica(mw); Forma ba; ba.em({-60, -14}).curva({-40, 2}, {40, 2}, {60, -14}).curva({66, 0}, {66, 18}, {61, 30}).curva({36, 42}, {-36, 42}, {-61, 30}).curva({-66, 18}, {-66, 0}, {-60, -14}); peca(T, ba, hex(0xeab54a), 6, 43); T.volta();
    palma(T, h); punho(T, h); }
  bracoD(T, n);
  T.volta();
}
