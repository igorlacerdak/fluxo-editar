// pincel.hpp — acabamento feito à mão: linha de tinta irregular, pintura com pinceladas, separação de cor nas bordas.
#pragma once
#include "movimento.hpp"

// Pontos a cada 'passo' px ao longo da linha, para a irregularidade não depender de como ela foi desenhada.
inline std::vector<V2> reamostra(std::vector<V2> p, float passo, bool fecha = false) {
  if (fecha && !p.empty()) p.push_back(p[0]); std::vector<V2> r; if (p.empty()) return r; r.push_back(p[0]); float falta = passo;
  for (size_t i = 0; i + 1 < p.size(); i++) { V2 a = p[i], d = p[i + 1] - a; float L = comprimento(d), x = falta; while (L > 0 && x <= L) { r.push_back(a + d * (x / L)); x += passo; } falta = x - L; }
  r.push_back(p.back()); return r;
}
struct Tinteiro {
  float treme = 1.1f;   // quanto a linha sai do lugar (px)
  float seco = .25f;    // 0 = linha cheia; 1 = muito falhada
  float dupla = .5f;    // 0 = um traço só; 1 = segundo traço por quase toda a linha
};
// Linha de nanquim. Mesma 'semente' = mesma linha; troque a cada 2 desenhos para a linha "respirar".
inline void nanquim(Tela& T, const std::vector<V2>& p0, float g, Cor c, int semente, Tinteiro o = {}, bool fecha = false) {
  auto p = reamostra(p0, 5, fecha); int n = (int)p.size(); if (n < 2) return; float s = semente * 13.7f;
  for (int passada = 0; passada < (o.dupla > 0 ? 2 : 1); passada++) {
    float k = passada ? .5f : 1, am = o.treme * (passada ? 2.4f : 1); std::vector<V2> q(n);
    for (int i = 0; i < n; i++) { V2 d = p[std::min(i + 1, n - 1)] - p[std::max(i - 1, 0)]; float L = std::max(.001f, comprimento(d)), v = (ruido(i * .13f, s + passada * 50) - .5f) * 2 * am; q[i] = p[i] + V2{-d.y / L, d.x / L} * v; }
    for (int i = 0; i + 1 < n; i++) {
      if (passada && ruido(i * .045f, s + 90) > o.dupla) continue;
      float ponta = fecha ? 1 : limita(.35f + std::min(i, n - 2 - i) * .16f), w = g * k * ponta * (.62f + .76f * ruido(i * .07f, s + 20)), falha = ruido(i * .3f, s + 70);
      w *= mistura(.4f, 1, limita(falha / std::max(.01f, o.seco)));   // seca afinando, sem abrir buraco
      T.traco({q[i], q[i + 1]}, std::max(.8f, w), c);
    }
  }
}
inline void nanquim(Tela& T, const Forma& f, float g, Cor c, int semente, Tinteiro o = {}) { for (auto& k : f.c) nanquim(T, k, g, c, semente++, o, true); }
// Tinta com manchas largas e pinceladas na direção 'graus'. forca 0,05–0,2.
inline Tinta pintura(Tinta base, float forca, int semente, float graus = 90) {
  float r = graus * PI / 180, cx = std::cos(r), sx = std::sin(r);
  return Tinta([=](V2 p) { Cor c = base.fn ? base.fn(p) : base.cor; float u = p.x * cx + p.y * sx, v = -p.x * sx + p.y * cx, lar = .03f + .03f * ruido(u * .002f, v * .003f), n = (nuvens(p.x * .004f + semente, p.y * .004f, 4) - .47f) * 1.7f + (ruido(u * .012f + 3 * ruido(v * .02f), v * lar + semente * 9) - .5f) * .3f; n = 1 + n * forca * 2; return Cor{c.r * n, c.g * n, c.b * n, c.a}; });
}
// Vermelho e azul levemente fora do lugar, crescendo do centro para a borda (px na borda). 1–3 já aparece.
inline void separaCor(Tela& T, float px) {
  auto o = T.px; float k = px * T.ampliaBase;
  for (int y = 0; y < T.h; y++) for (int x = 0; x < T.w; x++) { float d = k * (.35f + .65f * std::fabs((x + .5f) / T.w * 2 - 1)); auto L = [&](float X) { X = limita(X, 0, T.w - 1.f); int a = (int)X, b = std::min(a + 1, T.w - 1); return mistura(o[(size_t)y * T.w + a], o[(size_t)y * T.w + b], X - a); }; Cor& c = T.px[(size_t)y * T.w + x]; c.r = L(x - d).r; c.b = L(x + d).b; }
}
