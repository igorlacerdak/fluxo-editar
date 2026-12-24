// Passada: andar, correr e frear, com pernas e botas. O corpo está em nina_corpo.hpp. Pés presos ao chão de verdade (cada pisada tem lugar fixo no mundo).
// Unidades da menina: chão em y = 0, para cima é negativo, ~1650 de altura. Olha para +x.
#pragma once
#include "pescador.hpp"
struct Passada {   // tabela do percurso: posição, fase e velocidade a cada 1/480 s
  static constexpr float T0 = -3, DT = 1 / 480.f; std::vector<float> X, P, Ve;
  static float passo(float v) { return v < 620 ? 380 + .39f * v : 622 + (v - 620) * .49f; }      // chão coberto em um ciclo (2 passos)
  static float corre(float v) { return suave((v - 700) / 900); }                                // 0 anda, 1 corre
  Passada(const std::function<float(float)>& vel, float fim, float x0, float fase0) {
    float x = 0, p = 0; for (float t = T0; t < fim; t += DT) { float v = vel(t); X.push_back(x); P.push_back(p); Ve.push_back(v); x += v * DT; p += v / passo(v) * DT; }
    size_t z = (size_t)(-T0 / DT); float dx = x0 - X[z], dp = fase0 - P[z]; for (auto& a : X) a += dx; for (auto& a : P) a += dp; }
  float le(const std::vector<float>& a, float t) const { float i = limita((t - T0) / DT, 0, a.size() - 1.01f); int k = (int)i; return mistura(a[k], a[k + 1], i - k); }
  float x(float t) const { return le(X, t); } float fase(float t) const { return le(P, t); } float v(float t) const { return le(Ve, t); }
  float quando(float f) const { size_t i = std::lower_bound(P.begin(), P.end(), f) - P.begin(); return T0 + DT * std::min(i, P.size() - 1); }
};
struct Pe { V2 a; float g; bool chao; };   // tornozelo (mundo), graus (+ = ponta para baixo)
using Chao = std::function<float(float)>;
static V2 tornozelo(float fx, float y, float g) { V2 o = g < 0 ? V2{-48, 0} : V2{78, 0}, d = V2{0, -64} - o; float r = g * PI / 180; return V2{fx, y} + o + V2{d.x * std::cos(r) - d.y * std::sin(r), d.x * std::sin(r) + d.y * std::cos(r)}; }
static float apoio(float s, float r) { float ini = mistura(-20, -6, r) * (1 - suave(s / .22f)), so = mistura(.56f, .42f, r); return ini + mistura(50, 62, r) * std::pow(limita((s - so) / (1 - so)), 1.6f); }
static Pe pe(const Passada& C, float t, float desl, const Chao& g) {
  float c = C.fase(t) + desl, k = std::floor(c), u = c - k; auto pisa = [&](float n, float& r, float& d, float& tc) { tc = C.quando(n - desl); float v = C.v(tc + .3f); r = Passada::corre(v); d = mistura(.62f, .34f, r); return C.x(tc) + Passada::passo(v) * d * mistura(.5f, .42f, r); };
  float r, d, tc, fx = pisa(k, r, d, tc); if (u <= d) { float a = apoio(u / d, r); if (a > 0) a *= limita(C.v(t) / 350); return {tornozelo(fx, g(fx), a), a, true}; }
  float r2, d2, t2, f2 = pisa(k + 1, r2, d2, t2), w = (u - d) / (1 - d), R = Passada::corre(C.v(t)), t1 = C.quando(k + d - desl), a0 = apoio(1, r), a1 = apoio(0, r2), T1 = t2 - t1, ch = g(C.x(t));
  V2 A = tornozelo(fx, g(fx), a0) - V2{C.x(t1), 0}, B = tornozelo(f2, g(f2), a1) - V2{C.x(t2), 0}; auto K = [&](V2 an, V2 co) { return an * (1 - R) + co * R + V2{0, ch}; };
  V2 p[5] = {A, K({-140, -160}, {-300, -300}), K({20, -112}, {-40, -365}), K({175, -92}, {235, -250}), B}; float q[5] = {0, .28f, .54f, .8f, 1}, an[5] = {a0, mistura(48, 98, R), mistura(12, 66, R), mistura(-18, 6, R), a1};
  V2 m[5]; float n[5]; m[0] = {-C.v(t1) * T1 * .8f, -200}; m[4] = {-C.v(t2) * T1 * .8f, 120}; n[0] = 60; n[4] = 0; for (int i = 1; i < 4; i++) { m[i] = (p[i + 1] - p[i - 1]) * (1 / (q[i + 1] - q[i - 1])); n[i] = (an[i + 1] - an[i - 1]) / (q[i + 1] - q[i - 1]); }
  int i = 0; while (i < 3 && w > q[i + 1]) i++; float h = q[i + 1] - q[i], s = (w - q[i]) / h, s2 = s * s, s3 = s2 * s, b0 = 2 * s3 - 3 * s2 + 1, b1 = (s3 - 2 * s2 + s) * h, b2 = -2 * s3 + 3 * s2, b3 = (s3 - s2) * h;
  V2 P = p[i] * b0 + m[i] * b1 + p[i + 1] * b2 + m[i + 1] * b3; return {P + V2{C.x(t), 0}, an[i] * b0 + n[i] * b1 + an[i + 1] * b2 + n[i + 1] * b3, false};
}
static V2 polar(float g) { float r = g * PI / 180; return {std::sin(r), std::cos(r)}; }   // 0 = para baixo, + = para a frente
static float altura(const Passada& C, float t) { float v = C.v(t), r = Passada::corre(v), c = C.fase(t); return mistura(540, 520, r) + limita(v / 400) * ((1 - r) * 17 * std::cos(4 * PI * (c - .31f)) + r * 54 * std::cos(4 * PI * (c - .42f))); }
static void membro(Tela& T, const std::vector<V2>& p, float a, float b, Cor c) { T.traco(p, a + 14 * GROSSO, b + 14 * GROSSO, TINTA); T.traco(p, a, b, c); }
static std::vector<V2> dobra(V2 o, V2 j, V2 e, float raio) {   // caminho com a junta arredondada
  std::vector<V2> p; V2 a = j + (o - j) * (raio / std::max(raio, comprimento(o - j))), b = j + (e - j) * (raio / std::max(raio, comprimento(e - j))); for (int i = 0; i < 8; i++) p.push_back(o + (a - o) * (i / 8.f)); for (int i = 0; i <= 10; i++) { float u = i / 10.f; p.push_back(a * ((1 - u) * (1 - u)) + j * (2 * u * (1 - u)) + b * (u * u)); } for (int i = 1; i <= 8; i++) p.push_back(b + (e - b) * (i / 8.f)); return p; }
static V2 perna(Tela& T, V2 h, Pe p, bool longe) {   // devolve o joelho
  const Cor CA = longe ? hex(0x1f2a52) : hex(0x33437c), BO = longe ? hex(0x8f2c33) : hex(0xd9483f); float A = 268, B = 252; V2 d = p.a - h; float L0 = comprimento(d), e = std::max(1.f, (L0 + 3) / (A + B)); A *= e; B *= e; float x = (A * A - B * B + L0 * L0) / (2 * L0), y = std::sqrt(std::max(0.f, A * A - x * x)); d = d * (1 / L0); V2 j = h + d * x + V2{d.y, -d.x} * y;
  membro(T, dobra(h, j, p.a, 70), 128, 84, CA); { V2 u = (p.a - j) * (1 / comprimento(p.a - j)), v{-u.y, u.x}; linha(T, fio(j + v * 34 + u * 8, j + v * 18 + u * 2, j + v * 4 + u * 4, j + v * -8 + u * 12), 4, 210); }
  V2 u = (p.a - j) * (1 / comprimento(p.a - j)); V2 c = p.a - u * 138; Forma sola; float o = 14 * GROSSO;
  auto pinta = [&](float g, Cor k) { T.traco({c, p.a}, 112 + g, 92 + g, k); T.guarda(); T.aplica(move(p.a.x, p.a.y) * gira(p.g)); Forma f = organica({{-50, -34}, {-58, 20}, {-52, 62}, {20, 64}, {104, 64}, {134, 44}, {118, 8}, {62, -12}, {40, -46}}); if (g > 0) T.contorno(f, g, k); T.pinta(f, k); T.volta(); };
  pinta(o, TINTA); pinta(0, BO); T.guarda(); T.aplica(move(p.a.x, p.a.y) * gira(p.g)); T.pinta(organica({{-54, 44}, {40, 48}, {128, 44}, {112, 64}, {20, 65}, {-50, 63}}), longe ? hex(0xb9a27c) : CREME); linha(T, {{-54, 42}, {40, 46}, {126, 42}}, 4, 211); if (!longe) linha(T, fio({44, 2}, {66, 4}, {88, 10}, {104, 20}), 5, 212, hex(0xff9a80)); T.volta();
  V2 v{-u.y, u.x}; membro(T, {c + v * 52.f, c - v * 52.f}, 26, 26, longe ? hex(0xb9a27c) : CREME); return j;
}
