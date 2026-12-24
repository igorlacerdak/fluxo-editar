// Cena do farol, 21 s: o que os quatro planos têm em comum. Cada plano define INI (segundo em que começa) antes de incluir.
#pragma once
#include "nina2.hpp"
#include "pescador.hpp"
#include "camera3d.hpp"
#include "pasta3d.hpp"
struct Cam { float x, y, e, d, rel, bx, by, be, lx, ly, mx, my, k, gx, gy, A, sx, sy; Matriz nina() const { return move(x, y) * amplia(e); } };
static Cam em(float t) { static const float C[5] = {0, 4.75f, 7.625f, 10.625f, 21.1f}; int s = 0; while (s < 3 && INI >= C[s + 1] - .01f) s++; t = limita(t, C[s], C[s + 1] - 1 / 24.f); float n = limita(t * 24 + 1, 0, std::size(CAM3D) - 1.01f); int i = (int)n; n -= i; float v[18]; for (int k = 0; k < 18; k++) v[k] = mistura(CAM3D[i][k], CAM3D[i + 1][k], n); const float S = .00094f; return {v[0], v[1], v[2] * S, v[3], v[4], v[5], v[6], v[7] * .0086f, v[8], v[9], v[10], v[11], v[12], v[13], v[14], v[15], v[16], v[17]}; }
static float traco3d(float d) { return limita(6.6f * std::pow(2 / d, .36f), 2.1f, 7.6f); }   // mesma grossura do contorno do cenário
static std::vector<uint8_t> le(const char* nome, int n) { char c[400]; std::snprintf(c, 400, "%s/%s_%04d.rgba", PASTA3D, nome, n); FILE* f = std::fopen(c, "rb"); if (!f) throw std::runtime_error(std::string("falta ") + c); std::vector<uint8_t> b(1080 * 1920 * 4); size_t k = std::fread(b.data(), 1, b.size(), f); std::fclose(f); if (k != b.size()) throw std::runtime_error("quadro 3D incompleto"); return b; }
static Tela imagem(const Tela& T, const std::vector<uint8_t>& b) { Tela c = camada(T); int p = 1080 / T.w; for (int y = 0; y < T.h; y++) for (int x = 0; x < T.w; x++) { float s[4]{}; for (int j = 0; j < p; j++) for (int i = 0; i < p; i++) { const uint8_t* q = &b[((size_t)(y * p + j) * 1080 + x * p + i) * 4]; for (int k = 0; k < 4; k++) s[k] += q[k]; } float e = 1 / (255.f * p * p); c.px[(size_t)y * T.w + x] = {s[0] * e, s[1] * e, s[2] * e, s[3] * e}; } return c; }
static void atras(Tela& c, const Tela& f, float k = 1) { for (size_t i = 0; i < c.px.size(); i++) { float a = 1 - k * f.px[i].a; Cor& p = c.px[i]; p = {p.r * a, p.g * a, p.b * a, p.a * a}; } }
static float su(float t, float i, float d) { return suave((t - i) / d); }
template <int N> static float pisca3(float t, const float (&qs)[N]) { float f = 0; for (float q : qs) { float x = t - q; f = std::max(f, x < 0 ? limita(1 + x / .07f) : limita(1 - (x - .035f) / .13f)); } return f; }   // fecha rápido, abre devagar
using Chave = std::array<float, 3>;   // {início, duração, valor}
static float ch(float t, float v, std::initializer_list<Chave> ks) { for (auto& k : ks) v += (k[2] - v) * su(t, k[0], k[1]); return v; }
struct At { float vira, cab, sobe, corpo, ombro, tronco; };
static At at(float t);
// Mola que persegue o valor: é o que dá atraso, passada e assentamento a cabelo, pompom, barra e lampião.
template <class F> static float mola2(F f, float t, float hz, float z) { float a = std::max(INI, t - 1.8f), x = f(a), v = 0, w = hz * 6.2832f; const float d = 1 / 300.f; for (float s = a; s < t - 1e-5f; s += d) { float e = std::min(d, t - s); v += (w * w * (f(s + e) - x) - 2 * z * w * v) * e; x += v * e; } return x; }
static float lado(float t) { At p = at(t); return 2.4f * p.cab + 30 * p.vira + 5 * p.tronco; }
static float alto(float t) { At p = at(t); return p.corpo + p.ombro * .6f - 22 * p.sobe; }
static V2 solto(float t, float hz, float z, float gx, float gy) { return {gx * (mola2(lado, t, hz, z) - lado(t)), gy * (mola2(alto, t, hz * 1.1f, z) - alto(t))}; }
static void secunda(Nina2& n, float t, const Cam& c) { At p = at(t); n.t = t; n.vira = p.vira; n.cabeca = p.cab; n.sobe = p.sobe; n.tronco = p.tronco; n.ombro = p.ombro; n.respira = std::sin(t * 2.4f); n.segura = true; n.mao = {c.mx, c.my};
  n.raiz = solto(t, 3.4f, .45f, .55f, .5f) + V2{3 * std::sin(t * 1.7f), 0}; n.ponta = solto(t, 2.1f, .30f, 1.0f, .85f) + V2{7 * std::sin(t * 1.7f - .6f), 0}; n.pom = solto(t, 3.8f, .22f, .7f, .55f); n.barra = 1.6f * (mola2([](float s) { return at(s).tronco * 8; }, t, 1.7f, .3f) - p.tronco * 8); }
static const Cor AMB = hex(0x7480c4), QUENTE = hex(0xffecc8);
static void somaLuz(Tela& T, Tela& h, const Tela& f, float k) { atras(h, f, k); for (size_t i = 0; i < T.px.size(); i++) { T.px[i].r += h.px[i].r; T.px[i].g += h.px[i].g; T.px[i].b += h.px[i].b; } }
// kl: chama do lampião; ks: força da luz que bate nela; L: de onde vem (px); raio em unidades dela.
static void pintaNina(Tela& T, float t, const Cam& c0, const Nina2& n, const Tela& frente, float kl, float ks, V2 L, float raio, bool maoSolta) {
  const float e = c0.e, vv = .95f + .05f * std::sin(t * 17) * std::sin(t * 7.3f), kk = std::min(1.f, ks), cl = std::min(1.f, kl); At p = at(t); if (c0.d < .3f || c0.x < -900 * e - 200 || c0.x > 1280 + 900 * e) return;
  Matriz cor = c0.nina() * move(0, p.corpo) * move(0, 1100) * amplia(1 + p.corpo * .0005f, 1 - p.corpo * .0009f) * move(0, -1100); const Matriz raiz = T.m; float g0 = GROSSO; GROSSO = limita(traco3d(c0.d) / (6 * e), .5f, 3.4f); Matriz tr = move(0, 1100) * gira(n.tronco) * move(0, -1100); V2 h = n.mao;
  auto veste = [&](Tela& m, float r) { clima(m, AMB, L, r * e, QUENTE, .97f * kk * vv); }; Tela m = camada(T); m.aplica(cor); nina2(m, n); veste(m, raio);
  { V2 d = n.luz.dir({0, 100}); if (ks < .95f) contraluz(m, V2{7, 6} * std::max(.35f, e), hex(0x9fb2f4), .55f * (1 - kk)); if (ks > .1f) contraluz(m, d * (-10 * std::max(.35f, e)), hex(0xffd98c), .85f * kk); }
  float bal = 24 * std::tanh((mola2([](float s) { return em(s).mx; }, t, 1.55f, .16f) - h.x) / 46) + 2 * std::sin(t * 2.2f); Tela l = camada(T); l.m = raiz * cor * tr * move(h.x, h.y + 6) * gira(-n.tronco + bal); lampiao(l, t, cl); if (kl < .9f) clima(l, mistura(hex(0x8f98cc), hex(0xffffff), std::max(cl, .8f * kk))); m.junta(l);
  Tela pu = camada(T); pu.m = raiz * cor * tr; punho(pu, h); veste(pu, raio * .85f); m.junta(pu); atras(m, frente);
  if (maoSolta) { Tela r = camada(T); r.m = raiz * cor * tr; bracoD(r, n, true); veste(r, raio * 1.5f); m.junta(r); } GROSSO = g0;
  Matriz A = em(t - .011f).nina(), B = em(t + .011f).nina(); if (comprimento(B({0, 200}) - A({0, 200})) > 9 || std::fabs(B.a / A.a - 1) > .03f) { m.m = raiz; rastro(m, A, B); } T.junta(m); }
static void ondas(Tela& T, float t, float x, float y, float e, Cor c) { for (int i = 0; i < 6; i++) { float X = x + (-190 + i * 76.f) * e, Y = y + 34 * e + 5 * e * std::sin(t * 3 + i), w = (40 + 9 * std::sin(t * 2.3f + i * 2)) * e; T.traco(fio({X - w, Y}, {X - 16 * e, Y - 15 * e}, {X + 16 * e, Y - 15 * e}, {X + w, Y}), 7 * e, 2.4f * e, c); } }
static Tela fundo21(Tela& T, int n) { Tela f = imagem(T, le("fundo", n)); for (auto& p : f.px) p.a = 1; T.junta(f); return imagem(T, le("frente", n)); }
static void fim21(Quadro& q, float t, Cor po) { Tela& T = q.tela; q.t = t; poeira(T, t, 40, 0, 0, 1080, 1920, po, 31); acabamento(T); legendas(q, {{1.0f, 2.05f, "Toda noite,"}, {2.1f, 3.2f, "alguém acende"}, {3.25f, 4.55f, "o farol."}, {5.7f, 6.35f, "Até que"}, {6.4f, 7.5f, "ele apagou."}, {8.0f, 9.1f, "E tinha um barco"}, {9.15f, 10.4f, "no mar."}, {11.47f, 12.34f, "Então ela"}, {12.56f, 14.07f, "virou a luz."}, {16.3f, 17.3f, "E o barco"}, {17.35f, 20.3f, "voltou pra casa."}}, t > 16 ? 1790 : 1500);
  float k = std::min(limita(t / .35f), limita((21 - t) / .5f)); if (k < 1) for (auto& p : T.px) { p.r = mistura(.04f, p.r, k); p.g = mistura(.047f, p.g, k); p.b = mistura(.11f, p.b, k); } }
static V2 grade(const Cam& c) { return inversa(c.nina())({c.gx, c.gy}); }
static Mao naGrade(const Cam& c) { Mao m; m.h = grade(c) + V2{0, -88}; m.E = {-452, 566}; m.g = 182; m.leque = .12f; m.dobra = 1; m.pol = 24; return m; }
