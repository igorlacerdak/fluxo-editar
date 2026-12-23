#include "lavanderia.hpp"
// A máquina liga. O peixe gira sem mudar de cara. O senhor olha para nós.
void cena(Quadro& q) {
  float t = doisEmDois(q); Senhor h; Peixe x; bool on = t >= .6f; float m = limita((t - .85f) / 1.2f), u = std::max(0.f, t - .85f);
  x.gira = 420 * (u < 1.2f ? u * u / 2.4f : u - .6f); x.onda = 7 + 13 * m; x.olho = .62f;
  float susto = mola((t - .72f) / .4f, .16f);
  h.olho = .5f + 1.5f * susto; h.testa = 26 * susto; h.cabeca = -2 - 5 * susto; h.bigode = -5 * susto; h.respira = std::sin(t * 2.2f);
  V2 tr{(ruido(t * 24, 3) - .5f) * 12 * m, (ruido(t * 24, 8) - .5f) * 7 * m};
  plano(q, {960, 540}, 1, t, h, x, on, tr);
}
CENA(cena)
