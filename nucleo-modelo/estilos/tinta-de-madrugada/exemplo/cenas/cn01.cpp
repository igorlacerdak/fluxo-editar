#include "lavanderia.hpp"
// Os dois se encaram. Ninguém cede.
void cena(Quadro& q) {
  float t = doisEmDois(q); Senhor h; Peixe x;
  h.olho = pisca(t, 1.5f, .12f); h.respira = std::sin(t * 2.2f); h.testa = 24 * mola((t - 3.0f) / .5f, .14f); h.cabeca = -4 * mola((t - 3.05f) / .6f, .1f);
  x.olho = pisca(t, 2.35f, .12f);
  plano(q, {960, 540}, 1, t, h, x);
}
CENA(cena)
