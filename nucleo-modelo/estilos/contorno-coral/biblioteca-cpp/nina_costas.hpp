// Nina de 3/4 de costas, olhando para a esquerda: cabeça e cachos da folha de giro, casaco nas proporções de nina2.hpp. Origem no centro do rosto.
#pragma once
#include "nina2.hpp"
#include "nina_giro.hpp"
// Sombra chapada na camada pronta: escurece a beira contrária à luz. d em px do vídeo, apontando para a luz.
static void sombraCamada(Tela& c, V2 d, Cor s, float f, const Tela* tudo = nullptr) { auto o = tudo ? tudo->px : c.px; int dx = (int)std::lround(d.x * c.ampliaBase), dy = (int)std::lround(d.y * c.ampliaBase); for (int y = 0; y < c.h; y++) for (int x = 0; x < c.w; x++) { Cor& p = c.px[(size_t)y * c.w + x]; if (p.a <= 0) continue; int X = x - dx, Y = y - dy; float b = X < 0 || Y < 0 || X >= c.w || Y >= c.h ? 1 : o[(size_t)Y * c.w + X].a, k = (1 - b) * f; p.r *= mistura(1, s.r, k); p.g *= mistura(1, s.g, k); p.b *= mistura(1, s.b, k); } }
static void ninaCostas(Tela& T, const Nina2& n, float giro, float t, float bal, float e) {
  const float r = n.respira * 3 + n.ombro; const Matriz raiz = T.m; const Cor S = hex(0x9a6486); T.guarda(); T.aplica(move(0, 1100) * gira(n.tronco) * move(0, -1100)); Matriz base = T.m;
  auto cab = [&](Tela& c) { c.m = base; c.aplica(move(0, 200 + r) * gira(n.cabeca) * move(0, -200 + n.cabY)); };
  Nina h = n; h.cabelo = n.ponta.x; h.cabeloY = n.ponta.y; h.luzX = 0; const float g = norma180(giro);
  Tela tras = camada(T); cab(tras); cabeloAtras(tras, h, g, false); { Tela c = tras; sombraCamada(c, V2{-24, -20} * e, S, .55f); T.junta(c); }
  Tela co = camada(T); co.m = base; V2 ma{-352, 640 + r}, om{-84, 392 + r}, co2{-70, 700 + r};
  { Forma c; c.em({-120, 226 + r}).curva({-205, 262 + r}, {-276, 330 + r}, {-296, 470}).curva({-326, 660}, {-338, 860}, {-346 + n.barra, 1130}).linha({366 + n.barra, 1130}).curva({352, 860}, {338, 640}, {306, 440}).curva({280, 312 + r}, {190, 262 + r}, {110, 226 + r}); peca(co, c, MOSTARDA, 7, 301);
    dentro(co, c, [&] { tracinhos(co, -330, 380, 700, 740, 66, 84, 34, hex(0x7a4a1c), 321); }); linha(co, fio({196, 372 + r}, {222, 560}, {232, 800}, {238 + n.barra, 1130}), 6, 302); linha(co, fio({-262, 640}, {-276, 760}, {-280, 900}, {-286 + n.barra, 1130}), 5, 303); }
  // gola: faixa em volta do pescoço, subindo para trás
  peca(co, organica({{-150, 250 + r}, {-60, 214 + r}, {80, 210 + r}, {178, 244 + r}, {206, 330 + r}, {120, 366 + r}, {-20, 372 + r}, {-150, 352 + r}, {-186, 304 + r}}), hex(0xeab54a), 6, 304);
  // braço de cá: ombro, cotovelo dobrado, mão na alça do lampião
  { V2 f = co2 - ma; f = f * (1 / comprimento(f)); V2 w = ma + f * 78.f; auto pl = [&](float u) { u = limita(u); return u < .5f ? om + (co2 - om) * (u * 2) : co2 + (w - co2) * (u * 2 - 1); }; std::vector<V2> p; for (int i = 0; i < 25; i++) { V2 s{0, 0}; for (int k = -3; k < 4; k++) { float u = i / 24.f, q = std::min({u, 1 - u, .16f}); s = s + pl(u + k / 3.f * q); } p.push_back(s * (1 / 7.f)); }
    co.traco(p, 190, 128, TINTA); co.traco(p, 176, 114, mistura(MOSTARDA, hex(0x8a4a3a), .30f)); { std::vector<V2> b; for (V2 q : p) b.push_back(q + V2{-7, -8}); co.traco(b, 162, 100, MOSTARDA); } co.pinta(elipse(om + V2{0, 6}, 96, 74), MOSTARDA); linha(co, fio(om + V2{-92, 40}, om + V2{-90, -20}, om + V2{-50, -66}, om + V2{0, -76}), 5, 305); linha(co, fio(om + V2{94, 40}, om + V2{92, 0}, om + V2{76, -34}, om + V2{56, -54}), 5, 306);
    for (int i : {11, 13, 16}) { V2 a = p[i], v = p[i + 1] - p[i - 1]; float L = comprimento(v); V2 k{v.y / L, -v.x / L}; linha(co, {a + k * 62.f, a + k * 26.f}, 4, 310 + i, hex(0x7a4a1c)); }
    Matriz mw = move(w.x, w.y) * gira(std::atan2(f.y, f.x) * 180 / PI - 90); co.guarda(); co.aplica(mw); peca(co, organica({{-58, 14}, {-60, -14}, {-44, -30}, {0, -36}, {44, -30}, {60, -14}, {58, 14}}), hex(0x6b4416), 6, 330); co.volta(); co.traco({w, ma + f * 20.f}, 66, 66, TINTA); co.traco({w, ma + f * 16.f}, 54, 54, mistura(PELE, hex(0xb5484f), .25f));
    co.guarda(); co.aplica(mw); Forma ba; ba.em({-60, -14}).curva({-40, 2}, {40, 2}, {60, -14}).curva({66, 0}, {66, 18}, {61, 30}).curva({36, 42}, {-36, 42}, {-61, 30}).curva({-66, 18}, {-66, 0}, {-60, -14}); peca(co, ba, hex(0xeab54a), 6, 331); co.volta(); }
  // alça por dentro da mão fechada; daqui se vê o dorso, com o polegar do outro lado
  { Tela l = camada(T); l.m = base; l.aplica(move(ma.x, ma.y + 6) * gira(-n.tronco + bal)); lampiao(l, t, .07f); clima(l, hex(0xc8d0f4)); co.junta(l); }
  { Forma p = organica({{-46, -22}, {-20, -42}, {22, -40}, {50, -18}, {52, 20}, {26, 42}, {-22, 44}, {-50, 22}}).com(move(ma.x, ma.y)); peca(co, p, PELE, 6.5f, 340); dentro(co, p, [&] { co.pinta(caixa(ma.x - 80, ma.y + 14, 160, 50), mistura(PELE, hex(0xb5484f), .3f)); }); risca(co, p, 6.5f, 340); for (int i = 0; i < 3; i++) linha(co, fio(ma + V2{-50.f, -8.f + i * 15}, ma + V2{-38, -11.f + i * 15}, ma + V2{-28, -11.f + i * 15}, ma + V2{-20, -8.f + i * 15}), 4.4f, 341 + i); }
  sombraCamada(co, V2{-26, -20} * e, S, .55f); T.junta(co);
  { Tela c = camada(T); cab(c); cabecaGiro(c, h, g); tras.junta(c); sombraCamada(c, V2{-24, -20} * e, S, .55f, &tras); T.junta(c); }
  T.volta(); }
