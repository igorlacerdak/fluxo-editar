// rosto.hpp — expressão em peças separadas. O personagem do canal desenha os olhos e a boca como quiser;
// aqui ficam só os números de cada expressão e a troca entre elas com mola.
#pragma once
#include "movimento.hpp"

struct Expressao {
  float sobrancelhaY, sobrancelhaGiro;  // altura (px, + sobe) e ângulo (graus, + = bravo)
  float assimetria;                     // quanto só a sobrancelha direita sobe (px)
  float olho, pupila;                   // abertura e tamanho (1 = normal)
  float bocaL, bocaA, bocaCurva;        // largura e abertura (1 = normal; 0 = fechada), curva (+ sorri)
};
inline constexpr Expressao NEUTRO{0, 0, 0, 1, 1, 1, 0, .25f};
inline constexpr Expressao FELIZ{10, -6, 0, .92f, 1.1f, 1.35f, .75f, 1};
inline constexpr Expressao BRAVO{-16, 24, 0, .72f, .85f, 1, .15f, -.8f};
inline constexpr Expressao ASSUSTADO{30, -12, 0, 1.4f, .5f, .7f, 1.5f, -.1f};
inline constexpr Expressao TRISTE{6, -24, 0, .8f, 1.15f, .8f, 0, -.9f};
inline constexpr Expressao DESCONFIADO{-8, 8, 26, .55f, .9f, .75f, 0, -.2f};

inline Expressao mistura(const Expressao& a, const Expressao& b, float t) {
  return {mistura(a.sobrancelhaY, b.sobrancelhaY, t), mistura(a.sobrancelhaGiro, b.sobrancelhaGiro, t), mistura(a.assimetria, b.assimetria, t), std::max(0.f, mistura(a.olho, b.olho, t)),
          std::max(.1f, mistura(a.pupila, b.pupila, t)), std::max(.1f, mistura(a.bocaL, b.bocaL, t)), std::max(0.f, mistura(a.bocaA, b.bocaA, t)), mistura(a.bocaCurva, b.bocaCurva, t)};
}
// Combina peças: sobrancelha de uma, olho de outra, boca de outra (bravo + feliz = vilão).
inline Expressao combina(const Expressao& sob, const Expressao& olho, const Expressao& boca) {
  return {sob.sobrancelhaY, sob.sobrancelhaGiro, sob.assimetria, olho.olho, olho.pupila, boca.bocaL, boca.bocaA, boca.bocaCurva};
}
struct Troca { float t; Expressao e; };
// Expressão no tempo t; cada troca leva 'd' segundos e passa um pouco do alvo.
inline Expressao atuacao(float t, const std::vector<Troca>& l, float d = .4f, float passa = .14f) {
  Expressao e = l[0].e; for (size_t i = 1; i < l.size(); i++) if (t > l[i].t) e = mistura(e, l[i].e, mola((t - l[i].t) / d, passa)); return e;
}
