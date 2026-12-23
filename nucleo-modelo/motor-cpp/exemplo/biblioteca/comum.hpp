#pragma once
#include "motor.hpp"
// Fonte do Windows. No Mac ou Linux, troque pelo caminho de um .ttf pesado instalado.
inline const Fonte& titulo() { static const Fonte f("C:/Windows/Fonts/ariblk.ttf"); return f; }
// Título que entra letra a letra com mola.
inline void letreiro(Tela& T, const std::string& s, V2 o, float corpo, float t, Cor cor, Cor borda, float g) {
  auto l = titulo().porLetra(s, corpo); 
  for (int passo = 0; passo < 2; passo++) for (size_t i = 0; i < l.size(); i++) {
    float e = mola((t - i * .03f) / .45f, .12f); if (e <= 0) continue; T.guarda(); T.aplica(move(o.x + l[i].first, o.y + (1 - e) * 40) * amplia(e));
    if (!passo) { if (g > 0) T.contorno(l[i].second, g, borda); } else T.pinta(l[i].second, cor); T.volta(); }
}
