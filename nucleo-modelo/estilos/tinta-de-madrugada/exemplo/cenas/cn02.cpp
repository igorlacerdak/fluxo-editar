#include "lavanderia.hpp"
// O peixe aperta o olho.
void cena(Quadro& q) {
  float t = doisEmDois(q); Senhor h; Peixe x; x.olho = 1 - .5f * mola((t - .55f) / .4f, .12f); x.olhar = -.15f;
  plano(q, {556, 748}, 2.7f, t, h, x, false, {}, .08f);
}
CENA(cena)
