// Nina de corpo inteiro com o acabamento de nina2.hpp: mesma cabeça do close, sombra seca que segue a luz, mãos articuladas, manga com punho, cabelo com raiz e ponta.
// Unidades: chão em y = 0, ~1650 de altura, olha para +x em 3/4. Para a esquerda, espelhar. Poses: Postura2 (parada) ou passo2() (andar/correr).
#pragma once
#include "nina2.hpp"
#include "corrida.hpp"
// lz: de onde vem a luz, a partir do quadril (sol = bem longe); k: força (0 = só lua/ambiente). maoP/maoL: 0 punho fechado, 1 aberta.
struct Postura2 { V2 H{0, -540}; Pe a{{-58, -64}, 0, true}, b{{70, -64}, 0, true}; float inc = 0, aP = -6, dP = 16, maoP = 0, giraP = 0, aL = 10, dL = 16, maoL = 0, giraL = 0, solta = 0, ba = 0, pu = 0, gi = 0; Nina2 n; bool lampiao = false, frente = false; float chama = 1, t = 0; V2 lz{4000, -1400}; float k = .6f; };
static V2 virado(V2 v, float g) { float r = g * PI / 180; return {v.x * std::cos(r) - v.y * std::sin(r), v.x * std::sin(r) + v.y * std::cos(r)}; }
static Cor vezes(Cor a, Cor b) { return {a.r * b.r, a.g * b.g, a.b * b.b, a.a}; }
// Tubo com contorno, lado escuro e lado claro (manga, calça, cano da bota). d = para onde está a luz.
static void tubo(Tela& T, const std::vector<V2>& p, float a, float b, Cor c, V2 d, float k) { const float o = 14 * GROSSO, f = 5 + 10 * k; d = d * k + V2{-.6f, -.45f} * (1 - k); T.traco(p, a + o, b + o, TINTA); T.traco(p, a, b, mistura(c, vezes(c, hex(0x9a6486)), .62f + .2f * k)); std::vector<V2> q; for (V2 v : p) q.push_back(v + d * f); T.traco(q, a - 2 * f, b - 2 * f, c); }
// Punho fechado: dorso (lado 1) com nós, palma (-1) com os dedos dobrados. Polegar do mesmo lado da maoD.
static void punhoF(Tela& T, float lado, const Luz& z) {
  const Cor SO = mistura(PELE, hex(0xb5484f), .34f), RI = hex(0xa8323e); T.guarda(); T.aplica(amplia(lado < 0 ? -1.f : 1.f, 1)); Forma p = organica({{-32, 12}, {-50, -22}, {-56, -66}, {-42, -104}, {0, -114}, {44, -104}, {56, -66}, {46, -20}, {32, 12}});
  auto pol = [&](V2 a, V2 b, V2 c) { auto k = fio(a, a + (b - a) * .6f, b, c); T.traco(k, 34 + 12 * GROSSO, 30 + 12 * GROSSO, TINTA); T.traco(k, 34, 30, PELE); };
  if (lado > 0) pol({-40, -30}, {-66, -62}, {-52, -98}); peca(T, p, PELE, 6.5f, 7301); luz(T, p, {0, -50}, 15, z); risca(T, p, 6.5f, 7301);
  if (lado > 0) { dentro(T, p, [&] { T.pinta(caixa(-70, -12, 140, 40), SO); }); for (int i = 0; i < 3; i++) linha(T, fio({-22.f + i * 23, -108}, {-21.f + i * 23, -98}, {-21.f + i * 23, -88}, {-23.f + i * 23, -78}), 4.2f, 7310 + i); }
  else { for (int i = 0; i < 3; i++) linha(T, fio({-22.f + i * 23, -108}, {-21.f + i * 23, -86}, {-21.f + i * 23, -66}, {-24.f + i * 23, -50}), 4.2f, 7310 + i); linha(T, fio({-48, -52}, {-20, -40}, {16, -42}, {46, -54}), 4.2f, 7315, RI); pol({-40, -24}, {-44, -58}, {4, -62}); }
  T.volta(); }
static void maoN(Tela& T, V2 h, float g, float aberta, bool longe, const Luz& z) { T.guarda(); T.aplica(move(h.x, h.y) * gira(g) * amplia(longe ? -.86f : .86f, .86f)); const float r = g * PI / 180, alto = suave((std::cos(r) - .35f) / .3f); float l = longe ? -1.f : 1 - 2 * alto * suave((aberta - .15f) / .5f);   // a palma só vira para nós com a mão erguida: o dedão fica sempre do lado da cabeça
  if (aberta < .16f) punhoF(T, l, z); else { Mao m; m.h = {0, 0}; m.g = 0; m.lado = l; m.dobra = 1 - suave(aberta); m.leque = .15f + .75f * aberta; m.pol = 26 + 22 * aberta; maoD(T, m, z); } T.volta(); }
static void bracoC(Tela& T, V2 o, float a, float dg, float aberta, float balanca, bool longe, const Postura2& P, const std::function<void(V2, float)>& objeto = {}, bool cima = false) {
  V2 e = o + polar(a) * 200, d = polar(a + dg), m = e + d * 158, h = m + d * 34; auto cam = dobra(o, e, m, 140); const float g = std::atan2(d.y, d.x) * 180 / PI + 90 + balanca; const V2 L = virado(P.lz, -P.inc); auto dir = [&](V2 q) { V2 v = L - q; return v * (1 / std::max(1.f, comprimento(v))); };
  auto mao = [&] { if (objeto) { palma(T, h + d * 18); objeto(h + d * 18, g); punho(T, h + d * 18); } else { V2 v = virado(dir(h), -g); if (longe) v.x = -v.x; maoN(T, h, g, aberta, longe, Luz{h + v * 4000.f, P.k}); } };
  if (!cima) {
  tubo(T, cam, 152, 110, MOSTARDA, dir(e), P.k);
  if (!longe) { T.pinta(elipse(o + V2{44, 16}, 62, 70), MOSTARDA); }   // ombro se funde ao casaco
  const V2 u = polar(a), k{u.y, -u.x}; for (int i = 0; i < 3; i++) { V2 q = o + u * (84.f + i * 40); float s = i % 2 ? 1.f : -1.f; linha(T, {q + k * (s * 42), q + k * (s * 16) + u * 14}, 4, 222 + i, hex(0x7a4a1c)); }
  { float f = suave((std::fabs(dg) - 24) / 40); if (f > .05f) { V2 q = polar(a + dg / 2), n{q.y, -q.x}; if (dg < 0) n = n * -1; for (int i = 0; i < 3; i++) { V2 r = polar(a + dg * (.5f + (i - 1) * .42f)), b = cam[8 + 5 + (i - 1) * 4]; b = b + (n + r * ((i - 1) * .25f)) * 66.f; float l = f * (i == 1 ? 1.f : .66f); V2 c = q * ((i - 1) * 10.f); linha(T, fio(b, b - n * (18 * l) + q * 3 + c * .3f, b - n * (36 * l) - q * 3 + c * .7f, b - n * (54 * l) + c), 4.6f, 226 + i); } } }
  }
  const V2 f = d * -1; Matriz mw = move(m.x, m.y) * gira(std::atan2(f.y, f.x) * 180 / PI - 90) * amplia(1, .92f); T.guarda(); T.aplica(mw); peca(T, organica({{-58, 14}, {-60, -14}, {-44, -30}, {0, -36}, {44, -30}, {60, -14}, {58, 14}}), hex(0x6b4416), 6, 244); T.volta();
  T.traco({m, h + d * 6.f}, 48 + 12 * GROSSO, 48 + 12 * GROSSO, TINTA); T.traco({m, h + d * 10.f}, 48, 48, mistura(PELE, hex(0xb5484f), .3f)); if (!objeto) mao();
  T.guarda(); T.aplica(mw); Forma ba; ba.em({-60, -14}).curva({-40, 2}, {40, 2}, {60, -14}).curva({66, 0}, {66, 18}, {61, 30}).curva({36, 42}, {-36, 42}, {-61, 30}).curva({-66, 18}, {-66, 0}, {-60, -14}); peca(T, ba, hex(0xeab54a), 6, 243); { V2 v = virado(dir(m), -(std::atan2(f.y, f.x) * 180 / PI - 90)); luz(T, ba, {0, 0}, 12, Luz{v * 4000.f, P.k}); } risca(T, ba, 6, 243); T.volta(); if (objeto) mao();
}
static V2 pernaC(Tela& T, V2 h, Pe p, const Postura2& P) {   // devolve o joelho
  const Cor CA = hex(0x33437c), BO = hex(0xd9483f); float A = 268, B = 252; V2 d = p.a - h; float L0 = comprimento(d), e = std::max(1.f, (L0 + 3) / (A + B)); A *= e; B *= e; float x = (A * A - B * B + L0 * L0) / (2 * L0), y = std::sqrt(std::max(0.f, A * A - x * x)); d = d * (1 / L0); V2 j = h + d * x + V2{d.y, -d.x} * y; auto dir = [&](V2 q) { V2 v = P.H + P.lz - q; return v * (1 / std::max(1.f, comprimento(v))); };
  tubo(T, dobra(h, j, p.a, 84), 132, 86, CA, dir(j), P.k); V2 u = (p.a - j) * (1 / comprimento(p.a - j)), v{-u.y, u.x}, w = (j - h) * (1 / comprimento(j - h)); { float bd = suave((1 - (u.x * w.x + u.y * w.y)) / .5f); for (int i = 0; i < 2 + (bd > .3f); i++) { V2 b = j + u * (-6.f + i * 17) + v * 48.f; linha(T, fio(b, b - v * (10 + 8 * bd) - u * 4, b - v * (18 + 14 * bd) - u * 3, b - v * (24 + 24 * bd) + u * 5), 4, 210 + i, hex(0x1b2450)); } }
  V2 c = p.a - u * 138, cc = c + u * 46; const float o = 14 * GROSSO; Forma f = organica({{-50, -34}, {-58, 20}, {-52, 62}, {20, 64}, {104, 64}, {134, 44}, {118, 8}, {62, -12}, {40, -46}}); Matriz mp = move(p.a.x, p.a.y) * gira(p.g);
  T.traco({cc, p.a}, 112 + o, 92 + o, TINTA); T.guarda(); T.aplica(mp); T.contorno(f, o, TINTA); T.pinta(f, BO); luz(T, f, {30, 10}, 20, Luz{virado(dir(p.a), -p.g) * 4000.f, P.k}); T.volta();
  { V2 l = dir(c) * P.k + V2{-.6f, -.45f} * (1 - P.k); float q = 4 + 9 * P.k; T.traco({cc, p.a}, 112, 92, mistura(BO, vezes(BO, hex(0x9a6486)), .62f + .2f * P.k)); T.traco({cc + l * q, p.a + l * q}, 112 - 2 * q, 92 - 2 * q, BO); }
  T.guarda(); T.aplica(mp); T.pinta(organica({{-54, 44}, {40, 48}, {128, 44}, {112, 64}, {20, 65}, {-50, 63}}), CREME); linha(T, {{-54, 42}, {40, 46}, {126, 42}}, 4, 214); linha(T, fio({44, 2}, {66, 4}, {88, 10}, {104, 20}), 6, 215, hex(0xff9a80)); linha(T, fio({-6, -14}, {8, -4}, {22, -4}, {36, -12}), 4, 216, hex(0x8f2c33)); T.volta();
  tubo(T, {c + v * 52.f, c - v * 52.f}, 27, 27, CREME, dir(c), P.k * .4f); return j;
}
static void ninaCorpo2(Tela& T, const Postura2& P) {
  const V2 H = P.H, o = H + V2{0, -368}; Matriz Tr = move(H.x, H.y) * gira(P.inc) * move(-H.x, -H.y); const float vi = P.n.vira, lado = limita(vi / 1.2f, -1, 1); const Cor S = hex(0x9a6486), LONGE = mistura(hex(0xffffff), S, .42f); Matriz iT = inversa(Tr);
  Postura2 Q = P; Q.lz = P.lz; auto corpo = [&](V2 q) { return V2{q.x, q.y}; };
  auto bracoLonge = [&](Tela& C, bool cima = false) { C.guarda(); C.aplica(Tr * move(H.x, H.y)); std::function<void(V2, float)> ob; if (P.lampiao) ob = [&](V2 h, float) { C.guarda(); C.aplica(move(h.x, h.y + 4) * gira(-P.inc + 4 * std::sin(P.t * 3)) * amplia(.86f)); lampiao(C, P.t, P.chama); C.volta(); }; bracoC(C, V2{128 - 14 * P.gi, -362}, P.aL, P.dL, P.maoL, P.giraL, true, P, ob, cima); C.volta(); }; (void)o; (void)corpo;
  // lado de longe: mesma pintura, inteira na sombra
  Tela lo = camada(T); if (!P.lampiao) { bracoLonge(lo); clima(lo, mistura(hex(0xffffff), S, .22f + .2f * (1 - P.maoL))); T.junta(lo); }
  Tela pl = camada(T); V2 jb = pernaC(pl, H + V2{52 - 10 * P.gi, 0}, P.b, P), ja; if (!P.frente) clima(pl, LONGE); { Tela pp = camada(T); if (P.frente) { pp.guarda(); pp.aplica(move(2 * H.x, 0) * amplia(-1, 1)); Pe m = P.a; m.a.x = 2 * H.x - m.a.x; Postura2 E = P; E.lz.x = -E.lz.x; ja = pernaC(pp, H + V2{48, 0}, m, E); ja.x = 2 * H.x - ja.x; pp.volta(); } else ja = pernaC(pp, H + V2{-48 + 10 * P.gi, 0}, P.a, P); pl.junta(pp); }
  V2 J0 = iT(ja) - H, J1 = iT(jb) - H; float fr = std::max(J0.x, J1.x), tr = std::min(J0.x, J1.x), alto = std::min(J0.y, J1.y);
  T.guarda(); T.aplica(Tr * move(H.x, H.y)); const Matriz cb = move(10, -440) * gira(-P.inc * .72f + P.n.cabeca) * move(14, -204 + P.n.cabY); auto cabe = [&] { T.guarda(); T.aplica(cb); };
  const V2 L = virado(P.lz, -P.inc); const Luz z{L, P.k}; Nina2 n = P.n; { V2 d = L - V2{24, -644}; n.luz = Luz{virado(d, P.inc * .72f - P.n.cabeca), P.k}; } n.t = P.t; Nina2 g = n; g.luz = Luz{L + V2{-16, 652}, P.k};
  V2 bf{std::max(206.f, fr * .45f + 132), std::min(94.f, alto * .5f + 56) + P.pu * .3f}, bt{std::min(-212.f, tr * .4f - 142) - 36 * P.solta - 12 * P.ba, 84 - 36 * P.solta - 26 * P.ba + P.pu * .5f}, bm{(bf.x + bt.x) * .5f, std::max(bf.y, bt.y) + 24};
  Forma co; co.em({-70, -424}).curva({-150, -404}, {-190, -350}, {-192, -240}).curva({-194, -110}, {bt.x + 14, bt.y - 120}, bt).curva({bt.x + 80, bt.y + 26}, {bm.x - 80, bm.y}, bm).curva({bm.x + 80, bm.y}, {bf.x - 70, bf.y + 20}, bf).curva({bf.x - 4, bf.y - 110}, {192, -110}, {188, -240}).curva({184, -350}, {150, -404}, {88, -424});
  // sombra do casaco nas pernas
  { Mascara k = T.cobre(co.com(move(-10, 44))); for (int y = 0; y < k.h; y++) for (int x = 0; x < k.w; x++) { int X = x + k.x0, Y = y + k.y0; if (X < 0 || Y < 0 || X >= pl.w || Y >= pl.h) continue; Cor& p = pl.px[(size_t)Y * pl.w + X]; float f = .6f * k.v[(size_t)y * k.w + x]; p.r *= mistura(1, S.r, f); p.g *= mistura(1, S.g, f); p.b *= mistura(1, S.b, f); } } T.junta(pl);
  cabe(); nina2Cabelo(T, n); T.volta();
  peca(T, co, MOSTARDA, 7, 11); float cx = 14 + 46 * lado; V2 z0{cx - 18, -318}, z1{cx + 6, -220}, z2{cx + 10, -90}, z3{mistura(bm.x, bf.x, .25f + .22f * lado), bm.y - 4};
  dentro(T, co, [&] { tracinhos(T, -200, -330, 400, 480, 40, 82, 34, hex(0x7a4a1c), 21); T.pinta(poligono({{-96, -430}, {126, -430}, {84, -322}, {-70, -334}}), TINTA); }); luz(T, co, {0, -180}, 40, z);
  dentro(T, co, [&] { T.pinta(elipse(cb({0, 150}) + V2{-10, 0}, 214, 108), alfa(S, .5f), Modo::multiplica); linha(T, fio(z0, z1, z2, z3), 6, 14);   // sombra da cabeça no peito
    for (int i = 0; i < 2; i++) { float u = i ? .80f : .16f; V2 b{mistura(bt.x, bf.x, u), mistura(bt.y, bf.y, u) + 26}, c = b + V2{(i ? -10.f : 34.f) + 26 * P.solta - 10 * P.ba, -84 - 20 * P.solta}; linha(T, fio(b, b + V2{4, -40}, c + V2{-6, 40}, c), 5, 18 + i, hex(0x7a4a1c)); } }); risca(T, co, 7, 11);
  for (int i = 0; i < 3; i++) { float u = .16f + i * .3f, q = 1 - u; V2 w = z0 * (q * q * q) + z1 * (3 * q * q * u) + z2 * (3 * q * u * u) + z3 * (u * u * u); peca(T, caixa(w.x - 34, w.y - 12, 72, 24, 12), hex(0x6e3b24), 5, 30 + i); linha(T, {{w.x - 58, w.y}, {w.x - 34, w.y}}, 5, 40 + i); }
  // braço de perto em dois tempos: por baixo da gola no ombro, por cima de tudo no resto
  const V2 om{-132 + 14 * P.gi, -362}; auto bp = [&] { bracoC(T, om, P.aP, P.dP, P.maoP, P.giraP, false, P); }; if (P.lampiao) { T.volta(); bracoLonge(T); T.guarda(); T.aplica(Tr * move(H.x, H.y)); } bp();
  T.guarda(); T.aplica(move(16 + 8 * lado, -652) * amplia(.92f, 1)); nina2Gola(T, g, 0); T.volta();
  cabe(); nina2Rosto(T, n); T.volta();
  if (P.lampiao) { T.volta(); bracoLonge(T, true); T.guarda(); T.aplica(Tr * move(H.x, H.y)); }
  bracoC(T, om, P.aP, P.dP, P.maoP, P.giraP, false, P, {}, true);   // a gola fica por cima da manga; só o punho e a mão passam na frente
  T.volta();
}
// Resposta de mola a um alvo que se mexe: é o que faz cabelo, pompom e cabeça chegarem depois.
template <class F> static float segue(const F& f, float t, float hz, float z) { const float D = 1 / 240.f, w = 2 * PI * hz; float a = t - 1.6f, y = f(a), v = 0; for (; a < t; a += D) { v += (w * w * (f(a) - y) - 2 * z * w * v) * D; y += v * D; } return y; }
// Passo do percurso -> postura. Quem chama ajusta rosto e aceno depois.
static Postura2 passo2(const Passada& C, float t, const Chao& g) {
  Postura2 P; float v = C.v(t), r = Passada::corre(v), c = C.fase(t), mov = limita(v / 350), hy = altura(C, t), ace = (C.v(t + .08f) - C.v(t - .16f)) / .24f; auto suaviza = [&](float x) { float s = 0; for (int i = -3; i < 4; i++) s += g(x + i * 60); return s / 7; };
  P.t = t; P.H = {C.x(t), suaviza(C.x(t)) - hy + (1 - mov) * (8 + 5 * std::sin(t * 2.4f))}; P.a = pe(C, t, 0, g); P.b = pe(C, t, .5f, g); auto gi = [&](float s) { return std::cos(2 * PI * (C.fase(s) + .03f)) * mov; }; P.gi = gi(t);
  P.inc = 2.5f * mov + 11 * r + limita(ace * .0042f, -11, 6) + 1.5f * r * std::cos(4 * PI * (c - .2f)); float am = mistura(24, 46, r), dob = mistura(18, 80, r) * mistura(.7f, 1, mov), at = gi(t - .045f);   // antebraço chega um pouco depois do braço
  P.aL = P.gi * am - 4 * r + 2 + 8 * (1 - mov); P.aP = -P.gi * am - 4 * r + 2 - 6 * (1 - mov); P.dL = dob + at * mistura(10, 16, r); P.dP = dob - 6 * r - at * mistura(10, 16, r); float mu = (gi(t - .05f) - P.gi) * mistura(16, 9, r); P.giraL = mu; P.giraP = -mu;
  P.solta = r; P.ba = r * std::sin(4 * PI * (c - .12f)); P.pu = altura(C, t - .07f) - hy; Nina2& n = P.n; n.t = t;
  auto vento = [&](float s) { float q = C.v(s); return -(30 * Passada::corre(q) + 8 * limita(q / 350)) - limita((C.v(s + .08f) - C.v(s - .16f)) / .24f * .02f, -40, 30); }; auto sobe = [&](float s) { return altura(C, s); };
  n.raiz = {segue(vento, t, 3.4f, .45f) * .8f, limita((hy - segue(sobe, t, 3.4f, .5f)) * .35f, -16, 16)}; n.ponta = {segue(vento, t, 2.1f, .3f) * 1.25f + 4 * std::sin(t * 1.9f) - 7 * r * std::sin(t * 13), limita((hy - segue(sobe, t, 2.4f, .4f)) * .55f, -34, 34)}; n.pom = {segue(vento, t, 3.8f, .22f) * .5f, limita((hy - segue(sobe, t, 4.2f, .3f)) * .22f, -9, 14)};
  n.cabY = limita((hy - segue(sobe, t, 5.5f, .6f)) * .22f, -10, 12); n.cabeca = 2.2f * r * std::sin(4 * PI * (c - .1f)); return P;
}
