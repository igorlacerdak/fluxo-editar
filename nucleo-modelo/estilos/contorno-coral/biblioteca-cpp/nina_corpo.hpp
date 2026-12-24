// Nina de corpo inteiro. A cabeça, o cabelo e a gola são os MESMOS do close (nina.hpp); aqui só entra o corpo. Poses: Postura (parada) ou passo() (andar/correr).
// Unidades: chão em y = 0, ~1650 de altura, olha para +x em 3/4. Para a esquerda, espelhar.
#pragma once
#include "nina.hpp"
#include "corrida.hpp"
static void ninaCabelo(Tela& T, const Nina& n) { float vx = n.vira; cacho(T, {{0, -20, 185}, {-125, 50, 112}, {125, 50, 112}, {-205, -40, 62}, {-250, 40, 66}, {-235, 135, 64}, {-175, 195, 56}, {205, -40, 62}, {250, 40, 66}, {235, 135, 64}, {175, 195, 56}}, n.cabelo - vx * 8, 5, n.cabeloY);  }
static void ninaGola(Tela& T, float r) {
  Forma pesc; pesc.em({-62, 150}).linha({-66, 262 + r}).quad({0, 330 + r}, {66, 262 + r}).linha({62, 150}); T.pinta(pesc, PELE); dentro(T, pesc, [&] { T.pinta(elipse({0, 170 + r}, 120, 74), hex(0xb24d5e)); }); risca(T, pesc, 5, 15);
  peca(T, organica({{-70, 236 + r}, {-150, 262 + r}, {-172, 330 + r}, {-96, 372 + r}, {4, 338 + r}, {-52, 300 + r}}), hex(0xeab54a), 6, 16); peca(T, organica({{70, 236 + r}, {150, 262 + r}, {172, 330 + r}, {104, 372 + r}, {4, 338 + r}, {52, 300 + r}}), hex(0xeab54a), 6, 17);
}
static void ninaRosto(Tela& T, const Nina& n) {
  auto ang = [&](float x) { return std::asin(limita(x / 200, -.98f, .98f)); }; auto gx = [&](float x, float pr = 0) { return 200 * std::sin(limita(ang(x) + n.vira * .45f, -1.5f, 1.5f)) + n.vira * pr; }; auto cx = [&](float x) { return limita(std::cos(limita(ang(x) + n.vira * .45f, -1.5f, 1.5f)) / std::cos(ang(x)), .25f, 1.12f); }; float gy = -n.sobe * 26, vx = n.vira;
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
  V2 po{limita(n.cabelo * .8f, -44, 44) - vx * 14, -380 + limita(n.cabeloY * .22f, -9, 14) + 9 * suave(std::fabs(n.cabelo) / 60)}; Forma pom = circulo(po, 48); peca(T, pom, CREME, 6, 41); dentro(T, pom, [&] { for (int i = 0; i < 40; i++) { float a = sorteio(95, i) * 6.28f, d = sorteio(96, i, 10, 42); V2 o = po + V2{std::cos(a) * d, std::sin(a) * d}; T.traco({o, o + V2{std::cos(a), std::sin(a)} * 9.f}, 3, hex(0xb9a27c)); } });
  if (n.luzX != 0) borda(T, organica({{-190, -258}, {-104, -344}, {0, -362}, {104, -344}, {190, -258}, {150, -240}, {0, -260}, {-150, -240}}), alfa(FIO, .75f), {-7 * n.luzX, 5});
  
}

// Postura: tudo o que define um quadro do corpo. Serve para pose parada (ficha) e para o passo (anda/corre).
struct Postura { V2 H{0, -540}; Pe a{{-58, -64}, 0, true}, b{{70, -64}, 0, true}; float inc = 0; float aP = -6, dP = 16, maoP = 0, aL = 10, dL = 16, maoL = 0, giraL = 0; float solta = 0, ba = 0, pu = 0, gi = 0; Nina n; bool lampiao = false, frente = false; float chama = 1, t = 0; };
static void bracoN(Tela& T, V2 o, float a, float dg, float aberta, float balanca, bool longe, const std::function<void(V2, float)>& objeto = {}) {
  const Cor M = longe ? hex(0xc08a28) : MOSTARDA, P = longe ? hex(0xe58482) : PELE, G = longe ? hex(0xd19f3a) : hex(0xeab54a); V2 e = o + polar(a) * 205, d = polar(a + dg), m = e + d * 172; auto p = dobra(o, e, m, 150); V2 h = m + d * 56; float g = std::atan2(d.y, d.x) * 180 / PI + 90 + balanca;
  auto mao = [&] { if (objeto) { palma(T, h); objeto(h, g); punho(T, h); } else { float pal = 1 - 2 * suave((aberta - .1f) / .5f); if (std::fabs(pal) < .3f) pal = pal < 0 ? -.3f : .3f;   // mão aberta mostra a palma: o punho gira e o dedão fica do lado da cabeça
  T.guarda(); T.aplica(move(h.x, h.y) * gira(g) * amplia((longe ? 3.3f : -3.3f) * pal, 3.3f)); float g0 = GROSSO; GROSSO /= 2.9f; mao4(T, {0, 0}, 0, aberta, P, G); GROSSO = g0; T.volta(); } }; if (!objeto) mao();
  membro(T, p, 150, 108, M); V2 v{-d.y, d.x}; membro(T, {m + v * 42.f, m - v * 42.f}, 38, 38, G);
  V2 u = polar(a), k{u.y, -u.x}; for (int i = 0; i < 4; i++) { V2 q = o + u * (56.f + i * 38); float s = i % 2 ? 1.f : -1.f; linha(T, {q + k * (s * 40), q + k * (s * 14) + u * 14}, 4, 222 + i, hex(0x7a4a1c)); }
  if (std::fabs(dg) > 40) { V2 q = polar(a + dg / 2), n{q.y, -q.x}; if (dg < 0) n = n * -1; V2 e0 = e; e = e + n * 20.f; linha(T, fio(e + n * 62.f, e + n * 42.f + q * 6, e + n * 22.f - q * 6, e + n * 8.f - q * 22), 5, 220); e = e0; }
  if (objeto) mao();
}
static void ninaCorpo(Tela& T, const Postura& P) {
  V2 H = P.H, o = H + V2{0, -368}; Matriz Tr = move(H.x, H.y) * gira(P.inc) * move(-H.x, -H.y); const float vi = P.n.vira, lado = limita(vi / 1.2f, -1, 1); T.guarda();
  auto longe = [&] { T.guarda(); T.aplica(Tr); std::function<void(V2, float)> ob; if (P.lampiao) ob = [&](V2 h, float) { T.guarda(); T.aplica(move(h.x, h.y + 4) * gira(-P.inc + 4 * std::sin(P.t * 3)) * amplia(.86f)); lampiao(T, P.t, P.chama); T.volta(); }; bracoN(T, o + V2{128 - 14 * P.gi, 6}, P.aL, P.dL, P.maoL, P.giraL, true, ob); T.volta(); };
  if (!P.lampiao) longe();
  V2 jb = perna(T, H + V2{52 - 10 * P.gi, 0}, P.b, !P.frente), ja; if (P.frente) { T.guarda(); T.aplica(move(2 * H.x, 0) * amplia(-1, 1)); Pe m = P.a; m.a.x = 2 * H.x - m.a.x; ja = perna(T, H + V2{48, 0}, m, false); ja.x = 2 * H.x - ja.x; T.volta(); } else ja = perna(T, H + V2{-48 + 10 * P.gi, 0}, P.a, false);
  Matriz iT = inversa(Tr); V2 J0 = iT(ja) - H, J1 = iT(jb) - H; float fr = std::max(J0.x, J1.x), tr = std::min(J0.x, J1.x), alto = std::min(J0.y, J1.y);
  T.aplica(Tr * move(H.x, H.y)); auto cabe = [&] { T.guarda(); T.aplica(move(10, -440) * gira(-P.inc * .72f + P.n.cabeca) * move(14, -204)); };
  cabe(); ninaCabelo(T, P.n); T.volta();
  V2 bf{std::max(206.f, fr * .45f + 132), std::min(94.f, alto * .5f + 56) + P.pu * .3f}, bt{std::min(-212.f, tr * .4f - 142) - 36 * P.solta - 12 * P.ba, 84 - 36 * P.solta - 26 * P.ba + P.pu * .5f}, bm{(bf.x + bt.x) * .5f, std::max(bf.y, bt.y) + 24};
  Forma co; co.em({-70, -424}).curva({-150, -404}, {-190, -350}, {-192, -240}).curva({-194, -110}, {bt.x + 14, bt.y - 120}, bt).curva({bt.x + 80, bt.y + 26}, {bm.x - 80, bm.y}, bm).curva({bm.x + 80, bm.y}, {bf.x - 70, bf.y + 20}, bf).curva({bf.x - 4, bf.y - 110}, {192, -110}, {188, -240}).curva({184, -350}, {150, -404}, {88, -424});
  peca(T, co, MOSTARDA, 7, 11); float cx = 14 + 46 * lado; V2 z0{cx - 18, -318}, z1{cx + 6, -220}, z2{cx + 10, -90}, z3{mistura(bm.x, bf.x, .25f + .22f * lado), bm.y - 4};
  dentro(T, co, [&] { borda(T, co, hex(0xa86a24), {30, -6}); tracinhos(T, -200, -330, 400, 480, 54, 82, 34, hex(0x7a4a1c), 21); T.pinta(poligono({{-96, -430}, {126, -430}, {84, -322}, {-70, -334}}), TINTA); linha(T, fio(z0, z1, z2, z3), 6, 14); }); risca(T, co, 7, 11);
  for (int i = 0; i < 3; i++) { float u = .16f + i * .3f, q = 1 - u; V2 w = z0 * (q * q * q) + z1 * (3 * q * q * u) + z2 * (3 * q * u * u) + z3 * (u * u * u); peca(T, caixa(w.x - 34, w.y - 12, 72, 24, 12), hex(0x6e3b24), 5, 30 + i); linha(T, {{w.x - 58, w.y}, {w.x - 34, w.y}}, 5, 40 + i); }
  linha(T, fio({-150, -26}, {-118, -12}, {-86, -10}, {-56, -18}), 5, 16); linha(T, fio({cx + 60, -20}, {cx + 80, -12}, {cx + 100, -14}, {cx + 118, -24}), 5, 17);
  T.guarda(); T.aplica(move(16 + 8 * lado, -652) * amplia(.92f, 1)); ninaGola(T, 0); T.volta();
  cabe(); ninaRosto(T, P.n); T.volta(); T.volta();
  if (P.lampiao) longe();
  T.guarda(); T.aplica(Tr); bracoN(T, o + V2{-132 + 14 * P.gi, 6}, P.aP, P.dP, P.maoP, 0, false); T.volta();
}
// Passo do percurso -> postura. Quem chama ajusta rosto e aceno depois.
static Postura passo(const Passada& C, float t, const Chao& g) {
  Postura P; float v = C.v(t), r = Passada::corre(v), c = C.fase(t), mov = limita(v / 350), hy = altura(C, t), ace = (C.v(t + .08f) - C.v(t - .16f)) / .24f; auto suaviza = [&](float x) { float s = 0; for (int i = -3; i < 4; i++) s += g(x + i * 60); return s / 7; };
  P.t = t; P.H = {C.x(t), suaviza(C.x(t)) - hy + (1 - mov) * (8 + 5 * std::sin(t * 2.4f))}; P.a = pe(C, t, 0, g); P.b = pe(C, t, .5f, g); P.gi = std::cos(2 * PI * (c + .03f)) * mov;
  P.inc = 2.5f * mov + 11 * r + limita(ace * .0042f, -11, 6) + 1.5f * r * std::cos(4 * PI * (c - .2f)); float am = mistura(24, 46, r), dob = mistura(18, 90, r) * mistura(.7f, 1, mov); auto ang = [&](float s) { return std::pair{s * am - 4 * r + 2, dob + s * mistura(10, 16, r)}; };
  auto [a1, d1] = ang(P.gi); auto [a0, d0] = ang(-P.gi); P.aP = a0 - 6 * (1 - mov); P.dP = d0; P.aL = a1 + 8 * (1 - mov); P.dL = d1; P.solta = r; P.ba = r * std::sin(4 * PI * (c - .12f)); P.pu = altura(C, t - .07f) - hy;
  P.n.cabelo = -(30 * r + 8 * mov) + limita(-ace * .02f, -30, 40) + 3 * std::sin(t * 1.9f); P.n.cabeloY = 1.0f * P.pu; P.n.cabeca = 2.2f * r * std::sin(4 * PI * (c - .1f)); P.n.respira = 0; P.n.luzX = 1; return P;
}
