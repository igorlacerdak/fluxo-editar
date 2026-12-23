#include "lavanderia.hpp"
// O senhor aperta de volta; o bigode treme.
void cena(Quadro& q) {
  float t = doisEmDois(q); Senhor h; h.testa = 24 * (1 - mola((t - .4f) / .4f, .1f)); h.cabeca = -4 + 2.5f * mola((t - .45f) / .5f, .1f);
  h.olho = 1 - .5f * mola((t - .4f) / .4f, .12f); float k = janela(t, .95f, 1.5f, .1f, .15f); h.bigode = k * 5 * std::sin(t * 44); h.respira = std::sin(t * 2.2f);
  plano(q, {1262, 345}, 2.15f, t, h, {});
}
CENA(cena)
