// movimento.hpp — tempo e movimento: curvas, mola, trilha contínua, sorteio com semente, ruído.
#pragma once
#include "tela.hpp"
#include <cstring>

using Curva = float (*)(float);
inline float potencia(float x, float n) { return std::pow(x, n); }
// Mesmos nomes das curvas do GSAP usadas no oficio-motion.md.
inline float linear(float x) { return limita(x); }
inline float power2_out(float x) { x = limita(x); return 1 - potencia(1 - x, 3); }
inline float power3_out(float x) { x = limita(x); return 1 - potencia(1 - x, 4); }
inline float power3_in(float x) { x = limita(x); return potencia(x, 4); }
inline float power4_in(float x) { x = limita(x); return potencia(x, 5); }
inline float expo_out(float x) { x = limita(x); return x >= 1 ? 1 : 1 - std::pow(2.f, -10 * x); }
inline float suave(float x) { x = limita(x); return x * x * x * (x * (x * 6 - 15) + 10); }          // sai e chega macio
inline float seno(float x) { x = limita(x); return .5f - .5f * std::cos(PI * x); }
// Mola amortecida: passa do alvo e assenta. passa = 0,10 quer dizer 10% além.
inline float mola(float x, float passa = .1f, float voltas = 1.5f) {
  if (x <= 0) return 0; if (x >= 1) return 1; passa = limita(passa, .001f, .9f);
  float w = voltas * 2 * PI, k = -std::log(passa) * voltas * 2;                                     // 1º pico em x = 1/(2·voltas)
  float fim = std::exp(-k) * std::cos(w); return (1 - std::exp(-k * x) * std::cos(w * x)) + fim * x; // fecha exatamente em 1
}
// Vai de a até b começando em t0 e durando d.
inline float vai(float t, float t0, float d, float a, float b, Curva c = power3_out) { return a + (b - a) * c((t - t0) / d); }
inline float vaiMola(float t, float t0, float d, float a, float b, float passa = .1f) { return a + (b - a) * mola((t - t0) / d, passa); }
// Aparece e some: 0 → 1 → 0.
inline float janela(float t, float t0, float t1, float entra = .3f, float sai = .2f) { return expo_out((t - t0) / entra) * (1 - power3_in((t - (t1 - sai)) / sai)); }

// Trilha: movimentos que se somam sobre uma deriva. Comece um antes de o outro acabar e nada para.
struct Passo { float t0, d, soma; Curva c; };
struct Trilha {
  float inicio, deriva; std::vector<Passo> p;
  float operator()(float t) const { float v = inicio + deriva * t; for (auto& k : p) v += k.soma * k.c((t - k.t0) / k.d); return v; }
};
// Câmera 2D com profundidade: camada(z) com z = 1 no plano do assunto, > 1 mais longe, < 1 perto da lente.
struct Camera {
  V2 centro{540, 960}, olha{540, 960}; float zoom = 1, giro = 0;
  Matriz camada(float z = 1) const {
    float k = 1 / z, s = 1 + (zoom - 1) * k;
    return move(centro.x, centro.y) * gira(giro) * amplia(s) * move(-centro.x - (olha.x - centro.x) * k, -centro.y - (olha.y - centro.y) * k);
  }
};
inline float sorteio(int a, int b = 0) { uint32_t n = a * 374761393u + b * 668265263u + 974711u; n = (n ^ (n >> 13)) * 1274126177u; return ((n ^ (n >> 16)) & 0xffffff) / 16777216.f; }
inline float sorteio(int a, int b, float mi, float ma) { return mistura(mi, ma, sorteio(a, b)); }
inline float ruido(float x, float y = 0) {
  int i = (int)std::floor(x), j = (int)std::floor(y); float u = suave(x - i), v = suave(y - j);
  return mistura(mistura(sorteio(i, j), sorteio(i + 1, j), u), mistura(sorteio(i, j + 1), sorteio(i + 1, j + 1), u), v);
}
inline float nuvens(float x, float y, int oitavas = 4) { float s = 0, a = .5f; for (int i = 0; i < oitavas; i++) { s += a * ruido(x, y); x = x * 2 + 17; y = y * 2 + 31; a *= .5f; } return s; }
// Piscar natural: a cada ~3 s, com intervalo irregular. Devolve 1 aberto, 0 fechado.
inline float piscar(float t, int semente = 1, float cada = 3.2f) {
  int n = (int)std::floor(t / cada); float q = (n + .35f + .5f * sorteio(semente, n)) * cada, d = std::fabs(t - q); return limita((d - .03f) / .06f);
}
