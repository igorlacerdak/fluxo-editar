#include "lavanderia.hpp"
// Ele olha para nós. Pisca. É só mais uma madrugada.
void cena(Quadro& q) {
  float t = doisEmDois(q); Senhor h; float vira = suave((t - .5f) / .25f), corpo = suave((t - .6f) / .45f);   // o olho vai antes da cabeça
  h.olho = (2 - 1.2f * suave((t - .3f) / .3f)) * pisca(t, 1.55f, .12f); h.testa = 26 * (1 - suave((t - .35f) / .3f)); h.cabeca = -7 + 10 * corpo; h.olhar = {-.62f + .64f * vira, .15f * vira}; h.bigode = -5 * (1 - vira); h.respira = std::sin(t * 2.2f);
  plano(q, {1262, 345}, 2.15f, t, h, {});
}
CENA(cena)
