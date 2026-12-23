// tela.hpp — desenho 2D por software, sem dependência: formas com borda suave, contorno, toon,
// gradiente, "shader" por pixel, máscara, brilho e desfoque. Coordenadas em pixels do vídeo final.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <vector>

constexpr float PI = 3.14159265f;
inline float limita(float x, float a = 0, float b = 1) { return x < a ? a : x > b ? b : x; }
inline float mistura(float a, float b, float t) { return a + (b - a) * t; }

struct V2 { float x = 0, y = 0; };
inline V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.y + b.y}; }
inline V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.y - b.y}; }
inline V2 operator*(V2 a, float k) { return {a.x * k, a.y * k}; }
inline float comprimento(V2 a) { return std::sqrt(a.x * a.x + a.y * a.y); }

struct Cor { float r = 0, g = 0, b = 0, a = 1; };
inline Cor hex(uint32_t v, float a = 1) { return {((v >> 16) & 255) / 255.f, ((v >> 8) & 255) / 255.f, (v & 255) / 255.f, a}; }
inline Cor mistura(Cor a, Cor b, float t) { return {mistura(a.r, b.r, t), mistura(a.g, b.g, t), mistura(a.b, b.b, t), mistura(a.a, b.a, t)}; }
inline Cor alfa(Cor c, float a) { c.a *= a; return c; }

// Matriz afim: x' = a x + c y + e ; y' = b x + d y + f
struct Matriz {
  float a = 1, b = 0, c = 0, d = 1, e = 0, f = 0;
  V2 operator()(V2 p) const { return {a * p.x + c * p.y + e, b * p.x + d * p.y + f}; }
  Matriz operator*(const Matriz& o) const {
    return {a * o.a + c * o.b, b * o.a + d * o.b, a * o.c + c * o.d, b * o.c + d * o.d, a * o.e + c * o.f + e, b * o.e + d * o.f + f};
  }
  float escala() const { return std::sqrt(std::fabs(a * d - b * c)); }
};
inline Matriz move(float x, float y) { return {1, 0, 0, 1, x, y}; }
inline Matriz amplia(float sx, float sy) { return {sx, 0, 0, sy, 0, 0}; }
inline Matriz amplia(float s) { return amplia(s, s); }
inline Matriz gira(float graus) { float r = graus * PI / 180, c = std::cos(r), s = std::sin(r); return {c, s, -s, c, 0, 0}; }

// Forma: um ou mais contornos já em linhas curtas.
struct Forma {
  std::vector<std::vector<V2>> c;
  Forma& em(V2 p) { c.push_back({p}); return *this; }
  Forma& linha(V2 p) { c.back().push_back(p); return *this; }
  Forma& curva(V2 p1, V2 p2, V2 p3) {
    V2 p0 = c.back().back();
    for (int i = 1; i <= 20; i++) { float t = i / 20.f, q = 1 - t; c.back().push_back(p0 * (q * q * q) + p1 * (3 * q * q * t) + p2 * (3 * q * t * t) + p3 * (t * t * t)); }
    return *this;
  }
  Forma& quad(V2 p1, V2 p2) {
    V2 p0 = c.back().back();
    for (int i = 1; i <= 12; i++) { float t = i / 12.f, q = 1 - t; c.back().push_back(p0 * (q * q) + p1 * (2 * q * t) + p2 * (t * t)); }
    return *this;
  }
  Forma& soma(const Forma& o) { c.insert(c.end(), o.c.begin(), o.c.end()); return *this; }
  Forma com(const Matriz& m) const { Forma r = *this; for (auto& k : r.c) for (auto& p : k) p = m(p); return r; }
};
inline Forma elipse(V2 o, float rx, float ry) {
  Forma f; f.c.emplace_back(); for (int i = 0; i < 72; i++) { float a = i * 2 * PI / 72; f.c[0].push_back({o.x + rx * std::cos(a), o.y + ry * std::sin(a)}); } return f;
}
inline Forma circulo(V2 o, float r) { return elipse(o, r, r); }
inline Forma caixa(float x, float y, float w, float h, float r = 0) {
  Forma f; if (r <= 0) { f.c = {{{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}}}; return f; }
  r = std::min(r, std::min(w, h) / 2); f.c.emplace_back(); V2 o[4] = {{x + w - r, y + r}, {x + w - r, y + h - r}, {x + r, y + h - r}, {x + r, y + r}};
  for (int k = 0; k < 4; k++) for (int i = 0; i <= 12; i++) { float a = (k - 1 + i / 12.f) * PI / 2; f.c[0].push_back({o[k].x + r * std::cos(a), o[k].y + r * std::sin(a)}); }
  return f;
}
inline Forma poligono(std::vector<V2> p) { Forma f; f.c.push_back(std::move(p)); return f; }
// Curva macia e fechada que passa por todos os pontos: serve para corpo, nuvem, morro.
inline Forma organica(const std::vector<V2>& p) {
  Forma f; int n = (int)p.size(); f.em(p[0]);
  for (int i = 0; i < n; i++) { V2 a = p[(i + n - 1) % n], b = p[i], c = p[(i + 1) % n], d = p[(i + 2) % n]; f.curva(b + (c - b + b - a) * (1 / 6.f), c - (d - c + c - b) * (1 / 6.f), c); }
  return f;
}
inline std::vector<V2> fio(V2 a, V2 b, V2 c, V2 d) { Forma f; f.em(a).curva(b, c, d); return f.c[0]; }

// Tinta: cor lisa, ou uma função que recebe o pixel (em coordenadas locais) e devolve a cor.
struct Tinta {
  Cor cor; std::function<Cor(V2)> fn;
  Tinta(Cor c) : cor(c) {}
  Tinta(std::function<Cor(V2)> f) : fn(std::move(f)) {}
};
inline Tinta degrade(V2 a, V2 b, Cor ca, Cor cb) {
  V2 d = b - a; float q = d.x * d.x + d.y * d.y;
  return Tinta([=](V2 p) { return mistura(ca, cb, limita(((p.x - a.x) * d.x + (p.y - a.y) * d.y) / q)); });
}
inline Tinta radial(V2 o, float r, Cor dentro, Cor fora) { return Tinta([=](V2 p) { return mistura(dentro, fora, limita(comprimento(p - o) / r)); }); }

enum class Modo { normal, soma, multiplica };

// Cobertura 0..1 de uma forma, só no retângulo que ela ocupa.
struct Mascara {
  int x0 = 0, y0 = 0, w = 0, h = 0; std::vector<float> v;
  float em(int x, int y) const { x -= x0; y -= y0; return x < 0 || y < 0 || x >= w || y >= h ? 0 : v[(size_t)y * w + x]; }
};

struct Tela {
  int w, h; std::vector<Cor> px;             // cor premultiplicada pelo alfa
  Matriz m; std::vector<Matriz> pilha; const Mascara* recorte = nullptr;
  Tela(int w, int h) : w(w), h(h), px((size_t)w * h, Cor{0, 0, 0, 0}) {}

  void guarda() { pilha.push_back(m); }
  void volta() { m = pilha.back(); pilha.pop_back(); }
  void aplica(const Matriz& k) { m = m * k; }

  Mascara cobre(const Forma& f0) const { return rasteriza(f0.com(m), false); }

  // Pinta uma máscara pronta. 'local' leva o pixel de volta às coordenadas do desenho.
  void pinta(const Mascara& k, const Tinta& t, Modo modo = Modo::normal) {
    float det = m.a * m.d - m.b * m.c; if (std::fabs(det) < 1e-9f) return;
    for (int y = 0; y < k.h; y++) for (int x = 0; x < k.w; x++) {
      float q = k.v[(size_t)y * k.w + x]; if (q <= .002f) continue;
      int X = x + k.x0, Y = y + k.y0; if (recorte) { q *= recorte->em(X, Y); if (q <= .002f) continue; }
      Cor c = t.cor;
      if (t.fn) { float u = X + .5f - m.e, v = Y + .5f - m.f; c = t.fn({(m.d * u - m.c * v) / det, (-m.b * u + m.a * v) / det}); }
      poe(px[(size_t)Y * w + X], c, q, modo);
    }
  }
  static void poe(Cor& d, Cor c, float q, Modo modo) {
    float a = c.a * q;
    if (modo == Modo::soma) { d.r += c.r * a; d.g += c.g * a; d.b += c.b * a; d.a = std::min(1.f, d.a + a * std::max(c.r, std::max(c.g, c.b))); }
    else if (modo == Modo::multiplica) { d.r *= 1 - a + a * c.r; d.g *= 1 - a + a * c.g; d.b *= 1 - a + a * c.b; }
    else { d.r = c.r * a + d.r * (1 - a); d.g = c.g * a + d.g * (1 - a); d.b = c.b * a + d.b * (1 - a); d.a = a + d.a * (1 - a); }
  }
  void pinta(const Forma& f, const Tinta& t, Modo modo = Modo::normal) { pinta(cobre(f), t, modo); }

  // Linha com pontas redondas; a grossura pode ir de g0 a g1 (traço de pincel).
  void traco(const std::vector<V2>& p, float g0, float g1, const Tinta& t, Modo modo = Modo::normal) { pinta(cobreTraco(p, g0, g1, false), t, modo); }
  void traco(const std::vector<V2>& p, float g, const Tinta& t, Modo modo = Modo::normal) { traco(p, g, g, t, modo); }
  void contorno(const Forma& f, float g, const Tinta& t, Modo modo = Modo::normal) { for (auto& k : f.c) pinta(cobreTraco(k, g, g, true), t, modo); }

  // Toon: cor base + sombra do lado oposto à luz + contorno. 'desvio' = quanto a sombra entra na forma.
  void toon(const Forma& f, const Tinta& base, Cor sombra, V2 desvio, float contornoG = 0, Cor contornoC = hex(0x1b1b2f)) {
    Mascara k = cobre(f); pinta(k, base);
    if (desvio.x || desvio.y) {
      Mascara s = cobre(f.com(move(desvio.x, desvio.y))), r = k;
      for (int y = 0; y < r.h; y++) for (int x = 0; x < r.w; x++) r.v[(size_t)y * r.w + x] *= 1 - s.em(x + r.x0, y + r.y0);
      pinta(r, sombra);
    }
    if (contornoG > 0) contorno(f, contornoG, contornoC);
  }
  // Pinta o quadro inteiro; a função recebe o pixel em coordenadas do vídeo.
  void tudo(const Tinta& t, Modo modo = Modo::normal) { Matriz g = m; m = Matriz{ampliaBase, 0, 0, ampliaBase, 0, 0}; float k = 1 / ampliaBase; pinta(caixa(0, 0, w * k, h * k), t, modo); m = g; }
  float ampliaBase = 1;                       // rascunho em meia resolução = 0,5 (o motor preenche)

  // Junta outra camada (com opacidade).
  void junta(const Tela& o, float op = 1, Modo modo = Modo::normal) {
    for (size_t i = 0; i < px.size(); i++) { Cor s = o.px[i]; if (s.a <= 0 && modo != Modo::soma) continue;
      Cor& d = px[i]; float k = modo == Modo::soma ? 1 : 1 - s.a * op;
      d = {s.r * op + d.r * k, s.g * op + d.g * k, s.b * op + d.b * k, std::min(1.f, s.a * op + d.a * k)}; }
  }
  // Desfoque quase gaussiano (3 passadas de média). raio em pixels do vídeo final.
  void desfoca(float raio) {
    int r = (int)std::lround(raio * ampliaBase); if (r < 1) return; std::vector<Cor> t(px.size());
    for (int k = 0; k < 3; k++) { passa(px, t, w, h, r); passa(t, px, h, w, r); }
  }
  // Brilho: as partes claras (acima do limiar) vazam luz.
  void brilho(float limiar, float raio, float forca) {
    Tela g(w, h); g.ampliaBase = ampliaBase;
    for (size_t i = 0; i < px.size(); i++) { Cor c = px[i]; float l = std::max(c.r, std::max(c.g, c.b)), k = l > limiar ? (l - limiar) / l : 0; g.px[i] = {c.r * k, c.g * k, c.b * k, 0}; }
    g.desfoca(raio); junta(g, forca, Modo::soma);
  }
  void vinheta(float forca) {
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { float u = (x + .5f) / w * 2 - 1, v = (y + .5f) / h * 2 - 1, k = 1 - forca * limita((u * u + v * v - .5f) / 1.5f); Cor& c = px[(size_t)y * w + x]; c.r *= k; c.g *= k; c.b *= k; }
  }
  void grao(float forca, int semente) {       // determinístico: mesma semente, mesmo grão
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { uint32_t n = x * 374761393u + y * 668265263u + semente * 2246822519u; n = (n ^ (n >> 13)) * 1274126177u; float k = (((n ^ (n >> 16)) & 1023) / 1023.f - .5f) * forca; Cor& c = px[(size_t)y * w + x]; c.r += k * c.a; c.g += k * c.a; c.b += k * c.a; }
  }

 private:
  static void passa(const std::vector<Cor>& a, std::vector<Cor>& b, int W, int H, int r) { // média na linha e transpõe
    float n = 1.f / (2 * r + 1);
    for (int y = 0; y < H; y++) { const Cor* l = &a[(size_t)y * W]; Cor s{0, 0, 0, 0};
      auto L = [&](int i) { return l[i < 0 ? 0 : i >= W ? W - 1 : i]; };
      for (int i = -r; i <= r; i++) { Cor c = L(i); s.r += c.r; s.g += c.g; s.b += c.b; s.a += c.a; }
      for (int x = 0; x < W; x++) { b[(size_t)x * H + y] = {s.r * n, s.g * n, s.b * n, s.a * n}; Cor p = L(x + r + 1), q = L(x - r); s.r += p.r - q.r; s.g += p.g - q.g; s.b += p.b - q.b; s.a += p.a - q.a; } }
  }
  static bool retangulo(const Forma& f, float folga, int w, int h, Mascara& k) {
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    for (auto& c : f.c) for (auto& p : c) { x0 = std::min(x0, p.x); x1 = std::max(x1, p.x); y0 = std::min(y0, p.y); y1 = std::max(y1, p.y); }
    if (x1 < x0) return false;
    float a = std::max(0.f, std::floor(x0 - folga)), b = std::max(0.f, std::floor(y0 - folga)), c = std::min((float)w, std::ceil(x1 + folga)), d = std::min((float)h, std::ceil(y1 + folga));
    if (c <= a || d <= b) return false;
    k.x0 = (int)a; k.y0 = (int)b; k.w = (int)(c - a); k.h = (int)(d - b); k.v.assign((size_t)k.w * k.h, 0.f); return true;
  }
  // Área exata coberta em cada pixel (soma com sinal). Buraco = contorno no sentido contrário.
  Mascara rasteriza(const Forma& f, bool) const {
    Mascara k; if (!retangulo(f, 1, w, h, k)) return k;
    int W = k.w; std::vector<float> acc((size_t)(W + 2) * k.h, 0.f);
    for (auto& c : f.c) for (size_t i = 0, n = c.size(); i < n; i++) {
      V2 p = c[i], q = c[(i + 1) % n]; p.x -= k.x0; q.x -= k.x0; p.y -= k.y0; q.y -= k.y0;
      if (p.y == q.y) continue; float dir = 1; if (p.y > q.y) { std::swap(p, q); dir = -1; }
      float dxdy = (q.x - p.x) / (q.y - p.y), x = p.x; if (p.y < 0) x -= p.y * dxdy;
      int ya = std::max(0, (int)p.y), yb = std::min(k.h, (int)std::ceil(q.y));
      for (int y = ya; y < yb; y++) {
        float* l = &acc[(size_t)y * (W + 2)]; float dy = std::min(y + 1.f, q.y) - std::max((float)y, p.y), xn = x + dxdy * dy, d = dy * dir;
        float a = limita(std::min(x, xn), 0, (float)W), b = limita(std::max(x, xn), 0, (float)W); x = xn;
        int ia = (int)a, ib = (int)std::ceil(b);
        if (ib <= ia + 1) { float xm = .5f * (a + b) - ia; l[ia] += d - d * xm; l[ia + 1] += d * xm; }
        else { float s = 1 / (b - a), fa = a - ia, a0 = .5f * s * (1 - fa) * (1 - fa), fb = b - ib + 1, am = .5f * s * fb * fb; l[ia] += d * a0;
          if (ib == ia + 2) l[ia + 1] += d * (1 - a0 - am);
          else { float a1 = s * (1.5f - fa); l[ia + 1] += d * (a1 - a0); for (int i = ia + 2; i < ib - 1; i++) l[i] += d * s; float a2 = a1 + (ib - ia - 3) * s; l[ib - 1] += d * (1 - a2 - am); }
          l[ib] += d * am; }
      }
    }
    for (int y = 0; y < k.h; y++) { float s = 0; for (int x = 0; x < W; x++) { s += acc[(size_t)y * (W + 2) + x]; k.v[(size_t)y * W + x] = std::min(1.f, std::fabs(s)); } }
    return k;
  }
  // Traço por distância: junções sempre limpas, sem dente no cruzamento.
  Mascara cobreTraco(const std::vector<V2>& p0, float g0, float g1, bool fecha) const {
    Mascara k; Forma f; f.c.push_back(p0); f = f.com(m); auto p = f.c[0]; float e = m.escala(); g0 *= e / 2; g1 *= e / 2;
    if (fecha && p.size() > 2) p.push_back(p[0]);
    if (p.size() == 1) p.push_back(p[0]);
    if (!retangulo(f, std::max(g0, g1) + 1.5f, w, h, k)) return k;
    float total = 0, feito = 0; for (size_t i = 0; i + 1 < p.size(); i++) total += comprimento(p[i + 1] - p[i]);
    for (size_t i = 0; i + 1 < p.size(); i++) {
      V2 a = p[i], d = p[i + 1] - a; float L = comprimento(d), ra = mistura(g0, g1, total > 0 ? feito / total : 0), rb = mistura(g0, g1, total > 0 ? (feito + L) / total : 0); feito += L;
      float r = std::max(ra, rb) + 1, q = L > 0 ? 1 / (L * L) : 0;
      int xa = std::max(k.x0, (int)(std::min(a.x, a.x + d.x) - r)), xb = std::min(k.x0 + k.w - 1, (int)(std::max(a.x, a.x + d.x) + r)), ya = std::max(k.y0, (int)(std::min(a.y, a.y + d.y) - r)), yb = std::min(k.y0 + k.h - 1, (int)(std::max(a.y, a.y + d.y) + r));
      for (int y = ya; y <= yb; y++) for (int x = xa; x <= xb; x++) {
        float ux = x + .5f - a.x, uy = y + .5f - a.y, t = limita((ux * d.x + uy * d.y) * q), vx = ux - d.x * t, vy = uy - d.y * t, R = mistura(ra, rb, t);
        float D = R + .5f - std::sqrt(vx * vx + vy * vy); if (D <= 0) continue;
        float c = std::min(1.f, D) * std::min(1.f, 2 * R); float& o = k.v[(size_t)(y - k.y0) * k.w + (x - k.x0)]; if (c > o) o = c; }
    }
    return k;
  }
};
