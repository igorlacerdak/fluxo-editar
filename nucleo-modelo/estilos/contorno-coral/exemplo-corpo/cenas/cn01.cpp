#include "farol.hpp"
#include "nina_corpo.hpp"
void cena(Quadro& q) {
  Tela& T = q.tela; T.tudo(degrade({0, 0}, {0, 2520}, hex(0xee8f8a), hex(0xffc58e))); static const Fonte F0("C:/Windows/Fonts/trebucbd.ttf");
  const char* nome[13] = {"de frente", "3/4", "andando", "largada", "correndo", "acenando", "com o lampião", "neutro", "feliz", "bravo", "assustado", "triste", "desconfiado"};
  for (int i = 0; i < 13; i++) {
    bool em = i > 6; float cx = em ? 320 + (i - 7) * 552.f : 230 + i * 470.f, CY = em ? 2370 : 1190; Postura P; Nina& n = P.n; n.boca = .7f; n.vira = .8f; n.olhar = {.35f, 0}; P.t = .4f; P.H.y = -566; int e = i - 7;
    auto frente = [&] { P.frente = true; P.H.y = -574; P.a.a.x = -62; P.b.a.x = 62; P.aP = -14; P.dP = 8; P.aL = 14; P.dL = -6; };
    if (i == 0) { frente(); n.vira = 0; n.olhar = {0, 0}; }
    if (i == 2) { P.a = {{150, -78}, -14, true}; P.b = {tornozelo(-215, 0, 30), 30, true}; P.H.y = -528; P.inc = 3; P.gi = 1; P.aP = -24; P.dP = 14; P.aL = 28; P.dL = 30; n.cabelo = -10; }
    if (i == 3) { P.a = {tornozelo(-190, 0, 24), 24, true}; P.b = {{130, -64}, 0, true}; P.H.y = -488; P.inc = 14; P.aP = -42; P.dP = 74; P.aL = 40; P.dL = 80; n.boca = .5f; n.sob = 2; n.giro = 8; n.cabelo = -12; }
    if (i == 4) { P.a = {{215, -235}, 4, false}; P.b = {tornozelo(-250, 0, 58), 58, true}; P.H.y = -575; P.inc = 12; P.gi = 1; P.aP = -48; P.dP = 78; P.aL = 46; P.dL = 98; P.solta = 1; P.ba = .4f; n.cabelo = -34; n.abre = .6f; n.boca = 1; n.sob = 8; }
    if (i == 5) { P.aL = 122; P.dL = 34; P.maoL = 1; n.boca = 1; n.abre = .6f; n.sob = 9; n.cabeca = 3; }
    if (i == 6) { P.lampiao = true; P.aL = 104; P.dL = 44; n.boca = 1; n.abre = .5f; n.sobe = .4f; n.olhar = {.5f, -.5f}; n.sob = 8; P.inc = -2; }
    if (e == 0) { frente(); n.vira = .15f; n.olhar = {0, 0}; n.boca = .05f; }
    if (e == 1) { frente(); n.vira = .2f; n.olhar = {0, -.1f}; n.boca = 1; n.abre = .75f; n.sob = 11; n.giro = -4; n.cabeca = 4; P.aP = -128; P.dP = -30; P.maoP = 1; P.aL = 128; P.dL = 30; P.maoL = 1; n.cabeloY = -8; }
    if (e == 2) { frente(); n.vira = .3f; n.olhar = {.2f, .05f}; n.boca = -.8f; n.sob = -16; n.giro = 27; n.olho = .8f; n.sobe = -.35f; P.inc = 3; P.aP = -26; P.dP = 30; P.aL = 30; P.dL = -26; }
    if (e == 3) { P.inc = -7; n.vira = .6f; n.olho = 1.32f; n.sob = 20; n.giro = -13; n.boca = -.4f; n.abre = .75f; P.aP = 20; P.dP = 104; P.aL = 58; P.dL = 92; P.maoL = 1; n.cabeloY = -14; }
    if (e == 4) { P.inc = 5; n.vira = .5f; n.cabeca = 9; n.sobe = -.7f; n.olhar = {.2f, .7f}; n.olho = .78f; n.giro = -14; n.sob = 4; n.boca = -.8f; P.aP = 4; P.dP = 6; P.aL = 10; P.dL = 6; P.H.y = -556; }
    if (e == 5) { P.inc = -4; n.vira = -.25f; n.cabeca = -5; n.olhar = {1, 0}; n.olho = .5f; n.sob = 2; n.giro = 6; n.boca = -.15f; P.aP = -6; P.dP = 20; P.aL = 12; P.dL = 14; }
    T.pinta(elipse({cx, CY + 2}, 130, 16), hex(0x2a1838, .3f)); Tela c = camada(T); c.aplica(move(cx - (i == 6 ? 40 : 0), CY) * amplia(.60f)); GROSSO = 1.15f; ninaCorpo(c, P); contraluz(c, {-3, 3}, FIO, .6f); T.junta(c);
    if (i == 6) halo(T, {cx + 215, 560}, 230, hex(0xffa840), .4f);
    Forma g = F0.texto(nome[i], 44); T.guarda(); T.aplica(move(cx, CY + 88)); T.pinta(g, TINTA); T.volta(); } acabamento(T);
}
CENA(cena)
