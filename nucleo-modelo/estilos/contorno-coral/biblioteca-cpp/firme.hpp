// Ferramentas de mão, dedos e pelos no traço firme do estilo.
#pragma once
#include "contorno_coral.hpp"
struct Pt { float x, y; int c = 0; };   // c = 1: canto vivo
static std::vector<V2> trilho(const std::vector<Pt>& p, bool fecha) {
  int n = (int)p.size(); std::vector<V2> r; auto P = [&](int i) { return p[(i + n * 4) % n]; };
  for (int i = 0; i < (fecha ? n : n - 1); i++) { Pt b = P(i), c = P(i + 1), a = (b.c || (!fecha && i == 0)) ? b : P(i - 1), d = (c.c || (!fecha && i == n - 2)) ? c : P(i + 2);
    for (int j = 0; j < 12; j++) { float u = j / 12.f, v = u * u, w = v * u; auto f = [&](float A, float B, float C, float D) { return .5f * (2 * B + (C - A) * u + (2 * A - 5 * B + 4 * C - D) * v + (3 * B - A - 3 * C + D) * w); }; r.push_back({f(a.x, b.x, c.x, d.x), f(a.y, b.y, c.y, d.y)}); } }
  if (!fecha) r.push_back({p.back().x, p.back().y}); return r;
}
static Forma F(const std::vector<Pt>& p) { return poligono(trilho(p, true)); }
static std::vector<Pt> espelha(std::vector<Pt> p) { std::vector<Pt> r = p; for (int i = (int)p.size() - 1; i >= 0; i--) if (p[i].x > .5f) r.push_back({-p[i].x, p[i].y, p[i].c}); return r; }   // meia direita, de cima para baixo
static const Tinteiro SOLTO{.5f, .02f, 0}; static const Cor TRACO = TINTA;
static void tra(Tela& T, const std::vector<V2>& p, float g, int s = 1, Cor c = TINTA) { nanquim(T, p, 1.25f * g * GROSSO, c.r == TINTA.r ? TRACO : c, s, SOLTO); }
static void ris(Tela& T, const Forma& f, float g, int s = 1) { nanquim(T, f, 1.25f * g * GROSSO, TRACO, s, SOLTO); }
static thread_local int S = 100;
static void L(Tela& T, const std::vector<Pt>& p, float g = 4.4f, Cor c = TINTA) { tra(T, trilho(p, false), g, S++, c); }
static const Cor LUZ = hex(0xffe08a);
static const Cor SOMBRA{.93f, .86f, .92f, 1};
static void rubor(Tela& T, V2 o, float rx, float ry, Cor c, int n, int s) { T.guarda(); T.aplica(move(o.x, o.y) * amplia(rx * 1.1f, ry * 1.1f)); T.pinta(circulo({0, 0}, 1), radial({0, 0}, 1, alfa(c, .5f), alfa(c, 0))); T.volta(); for (int i = 0; i < n * 2; i++) { float a = sorteio(s, i) * 2 * PI, r = std::pow(sorteio(s + 1, i), .75f) * 1.1f; T.pinta(circulo({o.x + std::cos(a) * r * rx, o.y + std::sin(a) * r * ry}, sorteio(s + 2, i, .6f, 1.35f)), alfa(hex(0xc8432c), .55f)); } }
static void peca2(Tela& T, const Forma& f, Cor c, float g = 5) { T.pinta(f, c); ris(T, f, g, S++); }
static void pelos(Tela& T, const Forma& f, float x, float y, float w, float h, int n, V2 raiz, float tam, Cor c, float g, int s) { dentro(T, f, [&] { for (int i = 0; i < n; i++) { V2 a{x + sorteio(s, i) * w, y + sorteio(s + 1, i) * h}, d = a - raiz; float l = std::max(1.f, comprimento(d)), an = std::atan2(d.y, d.x) + sorteio(s + 2, i, -.45f, .45f), t = tam * sorteio(s + 3, i, .6f, 1.3f); (void)l; V2 u{std::cos(an), std::sin(an)}, v{-u.y, u.x}; T.traco(fio(a, a + u * (t * .35f) + v * (t * .14f), a + u * (t * .7f) + v * (t * .16f), a + u * t), g * .5f, g, c); } }); }
static void dedos(Tela& T, const std::vector<std::vector<V2>>& ds, float g, Cor pele, bool unha = true) { for (auto& d : ds) { T.traco(d, g + 9 * GROSSO, g + 7 * GROSSO, TRACO); } for (auto& d : ds) { T.traco(d, g, g - 2, pele); V2 e = d.back(), v = e - d[d.size() - 4]; float a = std::atan2(v.y, v.x) * 180 / PI; if (!unha) continue; T.guarda(); T.aplica(move(e.x, e.y) * gira(a)); Forma u = F({{-6, -g * .3f}, {5, -g * .3f}, {g * .36f, 0}, {5, g * .3f}, {-6, g * .3f}, {-9, 0}}); T.pinta(u, mistura(pele, hex(0xffe0d0), .5f)); T.contorno(u, 2.6f * GROSSO, hex(0x6b2430)); T.volta(); } }
static void sardas(Tela& T, float x, float y, float w, float h, int n, float g, int s) { for (int i = 0; i < n; i++) T.pinta(circulo({x + sorteio(s, i, -w, w), y + sorteio(s + 1, i, -h, h)}, sorteio(s + 2, i, g * .6f, g)), hex(0x9c3430)); }
static void riscos(Tela& T, const Forma& f, float x, float y, float w, float h, int n, float g, Cor c, int s, float tam = 17) { dentro(T, f, [&] { tracinhos(T, x, y, w, h, n * 2 / 3, 100, tam * .8f, c, s, g * 1.1f); }); }
static void apaga(Tela& c, float k) { for (auto& p : c.px) { float l = .3f * p.r + .55f * p.g + .15f * p.b; p.r = mistura(p.r, l, k); p.g = mistura(p.g, l, k); p.b = mistura(p.b, l, k); } }
// Contorno em cachos: segue a forma base com gomos para fora.
static Forma cachos(const std::vector<Pt>& b, int n, float amp, int s) {
  auto t = trilho(b, true); int m = (int)t.size(); std::vector<float> c(m + 1, 0.f); float ar = 0; for (int i = 0; i < m; i++) { V2 p = t[i], q = t[(i + 1) % m]; c[i + 1] = c[i] + comprimento(q - p); ar += p.x * q.y - q.x * p.y; } float sg = ar > 0 ? 1.f : -1.f;
  std::vector<V2> r; int N = n * 10, j = 0; for (int i = 0; i < N; i++) { float d = c[m] * i / N; while (j < m - 1 && c[j + 1] < d) j++; V2 p = t[j], q = t[(j + 1) % m], k = q - p; float z = comprimento(k) + 1e-4f; p = p + k * limita((d - c[j]) / z); float f = std::fabs(std::sin(PI * (i % 10) / 10.f)); r.push_back(p + V2{k.y / z * sg, -k.x / z * sg} * (amp * (.6f + .8f * sorteio(s, i / 10)) * std::pow(f, .6f))); } return poligono(r);
}
// Voltinhas de cabelo dentro da forma. P leva o ponto parado para o ponto balançado.
static void voltinhas(Tela& T, const Forma& f, float x, float y, float w, float h, int n, float r0, float r1, Cor c, int s, const std::function<V2(V2)>& P) { dentro(T, f, [&] { for (int i = 0; i < n; i++) { V2 o = P({x + sorteio(s, i) * w, y + sorteio(s + 1, i) * h}); float r = sorteio(s + 2, i, r0, r1), a = sorteio(s + 3, i, 0, 6.28f); std::vector<V2> p; for (int j = 0; j < 14; j++) { float q = r * (1 - j * .028f); p.push_back(o + V2{std::cos(a + j * .33f) * q, std::sin(a + j * .33f) * q}); } T.traco(p, 4.6f * GROSSO, 2.4f * GROSSO, c); } }); }
// Deforma a camada pronta no espaço do personagem (não nada quando a câmera anda) e apaga um pouco a cor.
static void amolece(Tela& c, const Matriz& m, float s, float am, float cinza = .12f) {
  auto f = c.px; Matriz i = inversa(m); float e = std::hypot(m.a, m.b) * am; for (int y = 0; y < c.h; y++) for (int x = 0; x < c.w; x++) { V2 p = i({(float)x, (float)y}); float dx = e * 2 * (ruido(p.x * .0066f + s + 60, p.y * .0056f + s) - .5f), dy = e * 1.7f * (ruido(p.x * .006f + s + 140, p.y * .0054f + 9) - .5f);
    float u = limita(x - dx, 0, c.w - 1.01f), v = limita(y - dy, 0, c.h - 1.01f); int a = (int)u, b = (int)v; u -= a; v -= b; const Cor* q = &f[(size_t)b * c.w + a]; c.px[(size_t)y * c.w + x] = mistura(mistura(q[0], q[1], u), mistura(q[c.w], q[c.w + 1], u), v); } apaga(c, cinza); }
