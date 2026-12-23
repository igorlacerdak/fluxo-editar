// Base do estilo "contorno coral": linha preta firme, cor chapada, pontinhos de aerógrafo, tracinhos no tecido,
// fio de luz na borda, fundo pintado e desfocado, clima da cena por multiplicação de cor.
#pragma once
#include "motor.hpp"
#include <array>
static const Cor TINTA = hex(0x17131c), PELE = hex(0xf58f8c), RUBOR = hex(0xee7440), CREME = hex(0xf3e6c4), MOSTARDA = hex(0xdba033), AZUL = hex(0x2f4a9a), NOITE = hex(0x18203c), FIO = hex(0xffe2a0);
inline const Tinteiro FIRME{.5f, .02f, 0};
inline void linha(Tela& T, const std::vector<V2>& p, float g, int s = 1, Cor c = TINTA) { nanquim(T, p, g, c, s, FIRME); }
inline void peca(Tela& T, const Forma& f, const Tinta& cor, float g = 6, int s = 1) { T.pinta(f, cor); nanquim(T, f, g, TINTA, s, FIRME); }
// Fio de luz (ou de sombra) por dentro da borda; 'd' aponta para o lado contrário da luz.
inline void borda(Tela& T, const Forma& f, Cor c, V2 d, Modo m = Modo::normal) { Mascara k = T.cobre(f), s = T.cobre(f.com(move(d.x, d.y))); for (int y = 0; y < k.h; y++) for (int x = 0; x < k.w; x++) k.v[(size_t)y * k.w + x] *= 1 - s.em(x + k.x0, y + k.y0); T.pinta(k, c, m); }
inline void dentro(Tela& T, const Forma& f, const std::function<void()>& g) { Mascara k = T.cobre(f); auto a = T.recorte; T.recorte = &k; g(); T.recorte = a; }
// Aerógrafo: mancha macia + pontinhos mais densos no meio.
inline void pontinhos(Tela& T, V2 o, float rx, float ry, Cor c, int n, int s) {
  T.guarda(); T.aplica(move(o.x, o.y) * amplia(rx, ry)); T.pinta(circulo({0, 0}, 1), radial({0, 0}, 1, alfa(c, .55f), alfa(c, 0))); T.volta();
  for (int i = 0; i < n; i++) { float a = sorteio(s, i) * 2 * PI, r = std::pow(sorteio(s + 1, i), .7f) * 1.15f; T.pinta(circulo({o.x + std::cos(a) * r * rx, o.y + std::sin(a) * r * ry}, sorteio(s + 2, i, 1.1f, 2.6f)), alfa(c, .85f)); }
}
// Tracinhos soltos de tecido, madeira ou pedra na caixa (x, y, w, h).
inline void tracinhos(Tela& T, float x, float y, float w, float h, int n, float graus, float tam, Cor c, int s, float g = 3.2f) {
  for (int i = 0; i < n; i++) { V2 a{x + sorteio(s, i) * w, y + sorteio(s + 1, i) * h}; float r = (graus + sorteio(s + 2, i, -14, 14)) * PI / 180, L = tam * sorteio(s + 3, i, .5f, 1.3f); T.traco({a, a + V2{std::cos(r), std::sin(r)} * L}, g, g * .4f, c); }
}
// Camada vazia com a mesma posição da tela.
inline Tela camada(const Tela& T) { Tela c(T.w, T.h); c.m = T.m; c.ampliaBase = T.ampliaBase; return c; }
// Clima: multiplica pela cor do ambiente e devolve a cor perto da luz. o e raio em px do vídeo.
inline void clima(Tela& c, Cor amb, V2 o = {}, float raio = 1, Cor luz = hex(0xffe0a8), float forca = 0) {
  for (int y = 0; y < c.h; y++) for (int x = 0; x < c.w; x++) { Cor& p = c.px[(size_t)y * c.w + x]; if (p.a <= 0) continue; float dx = (x / c.ampliaBase - o.x) / raio, dy = (y / c.ampliaBase - o.y) / raio, f = forca * std::exp(-2 * (dx * dx + dy * dy)); p.r *= mistura(amb.r, luz.r, f); p.g *= mistura(amb.g, luz.g, f); p.b *= mistura(amb.b, luz.b, f); }
}
inline void halo(Tela& T, V2 o, float r, Cor c, float f) { T.pinta(circulo(o, r), Tinta([=](V2 p) { float d = limita(1 - comprimento(p - o) / r); return alfa(c, f * d * d); }), Modo::soma); }
// Cola uma camada já pintada, com zoom em volta de 'o' e deslocamento. Pintar o fundo uma vez só (static) e colar.
inline void cola(Tela& T, const Tela& f, float zoom, V2 o, V2 d = {}) {
  float e = T.ampliaBase; o = o * e; d = d * e;
  for (int y = 0; y < T.h; y++) for (int x = 0; x < T.w; x++) { float u = limita((x - d.x - o.x) / zoom + o.x, 0, T.w - 1.01f), v = limita((y - d.y - o.y) / zoom + o.y, 0, T.h - 1.01f); int i = (int)u, j = (int)v; u -= i; v -= j; const Cor* p = &f.px[(size_t)j * T.w + i]; Cor c = mistura(mistura(p[0], p[1], u), mistura(p[T.w], p[T.w + 1], u), v); Cor& q = T.px[(size_t)y * T.w + x]; float k = 1 - c.a; q = {c.r + q.r * k, c.g + q.g * k, c.b + q.b * k, c.a + q.a * k}; }
}
// Legenda curta: mostarda com contorno preto, palavra por palavra. Trocar fonte e cor pelas do canal.
inline void legenda(Quadro& q, const std::vector<std::string>& linhas, float ini, float cada = .17f, float y = 1500, const char* fonte = "C:/Windows/Fonts/trebucbd.ttf") {
  static const Fonte F(fonte); Tela& T = q.tela; int n = 0;
  for (size_t l = 0; l < linhas.size(); l++) { std::string s, p; bool cheia = false; for (char c : linhas[l] + " ") { if (c != ' ') { p += c; continue; } if (q.t >= ini + cada * n++) { s += (s.empty() ? "" : " ") + p; } p.clear(); } (void)cheia;
    if (s.empty()) continue; Forma f = F.texto(s, 74); T.guarda(); T.aplica(move(540, y + l * 92)); T.contorno(f, 15, TINTA); T.pinta(f, hex(0xf2b92c)); T.volta(); }
}
inline void acabamento(Tela& T) { T.brilho(.86f, 26, .22f); T.vinheta(.12f); T.grao(.018f, 7); }
