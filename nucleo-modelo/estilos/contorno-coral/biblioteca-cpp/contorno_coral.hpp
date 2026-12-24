// Base do estilo "contorno coral": linha preta firme, cor chapada, pontinhos de aerógrafo, tracinhos no tecido,
// fio de luz na borda, fundo pintado e desfocado, clima da cena por multiplicação de cor.
#pragma once
#include "motor.hpp"
#include <array>
#ifndef RASTRO_MAX   // cópias do borrão de câmera; para câmera 3D rápida, definir 2 e 64 antes de incluir
#define RASTRO_PASSO 4
#define RASTRO_MAX 28
#endif
static const Cor TINTA = hex(0x17131c), PELE = hex(0xf58f8c), RUBOR = hex(0xee7440), CREME = hex(0xf3e6c4), MOSTARDA = hex(0xdba033), AZUL = hex(0x2f4a9a), NOITE = hex(0x18203c), FIO = hex(0xffe2a0);
inline const Tinteiro FIRME{.5f, .02f, 0};
// Grossura geral da linha. Em zoom grande, baixar (GROSSO = zoom^-0,6) para o traço não virar barra.
inline thread_local float GROSSO = 1;
inline void linha(Tela& T, const std::vector<V2>& p, float g, int s = 1, Cor c = TINTA) { nanquim(T, p, g * GROSSO, c, s, FIRME); }
inline void risca(Tela& T, const Forma& f, float g, int s = 1) { nanquim(T, f, g * GROSSO, TINTA, s, FIRME); }
inline void peca(Tela& T, const Forma& f, const Tinta& cor, float g = 6, int s = 1) { T.pinta(f, cor); risca(T, f, g, s); }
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
  for (int i = 0; i < n; i++) { V2 a{x + sorteio(s, i) * w, y + sorteio(s + 1, i) * h}; float r = (graus + sorteio(s + 2, i, -14, 14)) * PI / 180, L = tam * sorteio(s + 3, i, .5f, 1.3f); T.traco({a, a + V2{std::cos(r), std::sin(r)} * L}, g * GROSSO, g * .4f * GROSSO, c); }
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
// ---- Câmera que não para. Trilha = deriva constante + voos que se somam: comece um antes de o outro acabar.
// Curva do voo: sai rápido, chega ao pico cedo e freia por muito tempo (medida nas referências: 10 a 16 quadros + freada).
inline float voo(float x) { x = limita(x); return suave(std::pow(x, .76f)); }
// Gesto de personagem: acelera, freia, passa um pouco do ponto e volta. d = duração em s (0,3 a 0,5); passa = 0 a 0,08.
inline float gesto(float t, float ini, float d, float passa = .04f) { float x = (t - ini) / d, k = limita(x); float s = k * k * k * (10 + k * (-15 + 6 * k)); return x < .8f ? s : s + passa * std::exp(-2.2f * (x - .8f)) * std::sin(PI * (x - .8f) / .7f); }
inline float sai(float x) { x = limita(x); return x * x * x * x; }       // voo de saída: acelera até o corte
inline float chega(float x) { x = limita(x); return 1 - std::pow(1 - x, 5.f); }   // voo de chegada: entra voando e freia
// Foco: voo até um ponto com zoom grande, sem perder o ponto de vista (x e y andam junto com 1/zoom). chegando = true: a cena já começa lá e sai.
struct Foco { float t0, d; V2 p; float z; Curva c; bool chegando = false; };
struct Voadora { Trilha x, y, z, g; float tremor = 1; std::vector<Foco> focos;  // z = log do zoom, g = graus
  V2 centro(float t, float& Z) const { float X = x(t), Y = y(t); Z = z(t); for (auto& f : focos) { float k = f.c((t - f.t0) / f.d); if (f.chegando) k = 1 - k; if (k <= 0) continue; float z1 = mistura(Z, f.z, k), a = std::exp(-Z), b = std::exp(-f.z), w = std::fabs(b - a) < 1e-6f ? k : (std::exp(-z1) - a) / (b - a); X = mistura(X, f.p.x, w); Y = mistura(Y, f.p.y, w); Z = z1; } return {X, Y}; }
  float zoom(float t) const { float Z; centro(t, Z); return std::exp(Z); }
  Matriz operator()(float t, float prof = 1) const {                     // prof < 1 = perto da lente (anda mais); > 1 = longe
    float Z; V2 c = centro(t, Z); float k = 1 / prof, q = tremor * std::exp(-Z), tx = 9 * q * (ruido(t * 1.1f, 3) - .5f), ty = 12 * q * (ruido(t * .9f, 9) - .5f);
    return move(540, 960) * gira(g(t) + tremor * .7f * (ruido(t * .7f, 17) - .5f)) * amplia(std::exp(Z * k)) * move(-540 - (c.x + tx - 540) * k, -960 - (c.y + ty - 960) * k); } };
inline Matriz inversa(const Matriz& m) { float d = m.a * m.d - m.b * m.c; Matriz r{m.d / d, -m.b / d, -m.c / d, m.a / d, 0, 0}; r.e = -(r.a * m.e + r.c * m.f); r.f = -(r.b * m.e + r.d * m.f); return r; }
// Rastro: borra na direção do movimento da câmera entre dois instantes. Aplicar antes da legenda.
inline void rastro(Tela& T, const Matriz& a, const Matriz& b) {
  Matriz D = b * inversa(a); float e = T.ampliaBase, W = T.w / e, H = T.h / e, L = 0; for (V2 p : {V2{0, 0}, V2{W, 0}, V2{0, H}, V2{W, H}}) L = std::max(L, comprimento(D(p) - p)); int n = (int)limita(L * e / RASTRO_PASSO, 0, RASTRO_MAX); if (n < 2) return;
  float q = std::min(1.f, 700 / L); auto o = T.px; for (int y = 0; y < T.h; y++) for (int x = 0; x < T.w; x++) { V2 p{x / e, y / e}, d = (D(p) - p) * (q * e); Cor s{0, 0, 0, 0}; for (int k = 0; k < n; k++) { float u = (k + .5f) / n - .5f; int X = (int)limita(x + d.x * u, 0, T.w - 1.f), Y = (int)limita(y + d.y * u, 0, T.h - 1.f); const Cor& c = o[(size_t)Y * T.w + X]; s.r += c.r; s.g += c.g; s.b += c.b; s.a += c.a; } float i = 1.f / n; T.px[(size_t)y * T.w + x] = {s.r * i, s.g * i, s.b * i, s.a * i}; }
}
inline void rastro(Tela& T, const Voadora& c, float t, float obturador = .7f) { float d = obturador / 48; rastro(T, c(t - d), c(t + d)); }
// Cenário maior que a tela: pintar uma vez (static) e olhar com a câmera.
struct Mundo { Tela f; float x0, y0, r; };
inline Mundo mundo(const Tela& T, float x0, float y0, float w, float h, float r, const std::function<void(Tela&)>& g) { r *= T.ampliaBase; Mundo m{Tela((int)(w * r), (int)(h * r)), x0, y0, r}; m.f.ampliaBase = r; m.f.m = amplia(r) * move(-x0, -y0); g(m.f); return m; }
inline void olha(Tela& T, const Mundo& w, const Matriz& cam, float op = 1) {
  Matriz i = inversa(cam); float e = 1 / T.ampliaBase; const Tela& f = w.f; for (int y = 0; y < T.h; y++) for (int x = 0; x < T.w; x++) { V2 p = i({(x + .5f) * e, (y + .5f) * e}); float u = limita((p.x - w.x0) * w.r - .5f, 0, f.w - 1.01f), v = limita((p.y - w.y0) * w.r - .5f, 0, f.h - 1.01f); int a = (int)u, b = (int)v; u -= a; v -= b; const Cor* q = &f.px[(size_t)b * f.w + a]; Cor c = mistura(mistura(q[0], q[1], u), mistura(q[f.w], q[f.w + 1], u), v); Cor& d = T.px[(size_t)y * T.w + x]; float k = 1 - c.a * op; d = {c.r * op + d.r * k, c.g * op + d.g * k, c.b * op + d.b * k, c.a * op + d.a * k}; }
}
// Contraluz: fio dourado do lado da luz, por cima do contorno. d = para onde a luz empurra (px do vídeo).
inline void contraluz(Tela& c, V2 d, Cor cor, float f) {
  auto o = c.px; int dx = (int)std::lround(d.x * c.ampliaBase), dy = (int)std::lround(d.y * c.ampliaBase); for (int y = 0; y < c.h; y++) for (int x = 0; x < c.w; x++) { size_t i = (size_t)y * c.w + x; float a = o[i].a; if (a <= 0) continue; int X = x - dx, Y = y - dy; float b = X < 0 || Y < 0 || X >= c.w || Y >= c.h ? 1 : o[(size_t)Y * c.w + X].a, k = a * (1 - b) * f; Cor& p = c.px[i]; p.r = mistura(p.r, cor.r * a, k); p.g = mistura(p.g, cor.g * a, k); p.b = mistura(p.b, cor.b * a, k); }
}
// Raios de luz na diagonal, com respiração lenta. Poeira: grãos claros boiando.
inline void raios(Tela& T, V2 o, float graus, float abre, int n, float L, Cor c, float f, float t) { for (int i = 0; i < n; i++) { float a = (graus + (i - (n - 1) / 2.f) * abre + 1.2f * std::sin(t * .5f + i)) * PI / 180, w = abre * (.28f + .12f * std::sin(t * .8f + i * 2)) * PI / 180, k = f * (.7f + .3f * std::sin(t * .9f + i * 1.7f)); V2 u{std::cos(a), std::sin(a)}; T.pinta(poligono({o, o + V2{std::cos(a - w), std::sin(a - w)} * L, o + V2{std::cos(a + w), std::sin(a + w)} * L}), Tinta([=](V2 p) { V2 d = p - o; float r = d.x * u.x + d.y * u.y, s = std::fabs(-d.x * u.y + d.y * u.x) / (r * std::tan(w) + 1); return alfa(c, k * limita(1 - r / L) * limita((1 - s) * 1.8f)); }), Modo::soma); } }
inline void poeira(Tela& T, float t, int n, float x, float y, float w, float h, Cor c, int s) { for (int i = 0; i < n; i++) { float X = x + std::fmod(sorteio(s, i) * w + t * sorteio(s + 1, i, -14, 22) + w, w), Y = y + std::fmod(sorteio(s + 2, i) * h - t * sorteio(s + 3, i, 6, 26) + h * 4, h); T.pinta(circulo({X + 14 * std::sin(t * .8f + i), Y}, sorteio(s + 4, i, 1.5f, 4.5f)), alfa(c, .25f + .55f * std::pow(.5f + .5f * std::sin(t * 1.3f + i * 1.9f), 2.f)), Modo::soma); } }
inline void corta(Tela& c, const Mascara& k) { for (int y = 0; y < c.h; y++) for (int x = 0; x < c.w; x++) { float a = k.em(x, y); Cor& p = c.px[(size_t)y * c.w + x]; p = {p.r * a, p.g * a, p.b * a, p.a * a}; } }
// Legenda: no máximo 4 palavras por vez; cada palavra entra em 3 quadros. Trocar fonte e cor pelas do canal.
struct Frase { float ini, fim; std::string s; };
inline void legendas(Quadro& q, const std::vector<Frase>& fs, float y = 1500, const char* fonte = "C:/Windows/Fonts/trebucbd.ttf") {
  static const Fonte F(fonte); Tela& T = q.tela; auto m0 = T.m; T.m = amplia(T.ampliaBase);
  for (auto& f : fs) { if (q.t < f.ini || q.t >= f.fim) continue; float larg = 0; std::vector<std::pair<std::string, float>> ps; std::string p; for (char c : f.s + " ") { if (c != ' ') { p += c; continue; } Forma g = F.texto(p, 78); float a = 1e9, b = -1e9; for (auto& k : g.c) for (auto& v : k) { a = std::min(a, v.x); b = std::max(b, v.x); } ps.push_back({p, b - a}); larg += b - a + 24; p.clear(); }
    float x = 540 - (larg - 24) / 2; int n = 0; for (auto& [w, l] : ps) { float k = limita((q.t - f.ini - .11f * n++) / .07f); if (k > 0) { T.guarda(); T.aplica(move(x + l / 2, y + 8 * (1 - k))); Forma g = F.texto(w, 78); { T.guarda(); T.aplica(move(0, 5)); T.contorno(g, 30, alfa(TINTA, .28f * k)); T.volta(); } T.contorno(g, 18, alfa(TINTA, k)); T.pinta(g, alfa(hex(0xf2b92c), k)); T.volta(); } x += l + 24; } }
  T.m = m0;
}
// Legenda da v1 (2 linhas): continua valendo para cenas antigas e para canal que usa 2 linhas.
// Legenda curta: mostarda com contorno preto, palavra por palavra. Trocar fonte e cor pelas do canal.
inline void legenda(Quadro& q, const std::vector<std::string>& linhas, float ini, float cada = .17f, float y = 1500, const char* fonte = "C:/Windows/Fonts/trebucbd.ttf") {
  static const Fonte F(fonte); Tela& T = q.tela; int n = 0;
  for (size_t l = 0; l < linhas.size(); l++) { std::string s, p; bool cheia = false; for (char c : linhas[l] + " ") { if (c != ' ') { p += c; continue; } if (q.t >= ini + cada * n++) { s += (s.empty() ? "" : " ") + p; } p.clear(); } (void)cheia;
    if (s.empty()) continue; Forma f = F.texto(s, 74); T.guarda(); T.aplica(move(540, y + l * 92)); T.contorno(f, 15, TINTA); T.pinta(f, hex(0xf2b92c)); T.volta(); }
}
inline void acabamento(Tela& T) { T.brilho(.84f, 30, .28f); T.vinheta(.14f); T.grao(.018f, 7); }
