// Base do estilo "tinta de madrugada": cores comuns e o lápis (pinta e contorna com nanquim).
#pragma once
#include "motor.hpp"
static const Cor TINTA = hex(0x15121c), PRETO = hex(0x262b39);
struct Lapis { Tela& T; int s; float g; Tinteiro o;
  void f(const Forma& a, const Tinta& t) { T.pinta(a, t); nanquim(T, a, g, TINTA, s++, o); }
  void l(const std::vector<V2>& p, float k = 1) { nanquim(T, p, g * k, TINTA, s++, o); } };
static std::vector<V2> reta(V2 a, V2 b) { return {a, b}; }
