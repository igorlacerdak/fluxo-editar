// motor.hpp — inclua só este arquivo na cena, escreva `void cena(Quadro& q)` e feche com `CENA(cena)`.
// Cada cena vira um programa que manda os quadros crus para o FFmpeg (quem chama é o render_cpp.py).
#pragma once
#include "movimento.hpp"
#include "pincel.hpp"
#include "rosto.hpp"
#include "texto.hpp"
#include <atomic>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <string>
#include <thread>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

struct Palavra { const char* p; float ini, fim; };
#ifdef TEMPOS
#include TEMPOS                                 // gerado: PALAVRAS da cena, com o tempo contado do início dela
#else
inline const std::vector<Palavra> PALAVRAS;
#endif
// Hora em que a palavra é dita nesta cena (n = 1 é a primeira vez). Sem a palavra: devolve 'se_faltar'.
inline float fala(const std::string& p, int n = 1, float se_faltar = 0) { for (auto& k : PALAVRAS) if (p == k.p && --n == 0) return k.ini; return se_faltar; }

struct Quadro {
  Tela& tela; float t, dur; int n; float W, H;  // t em segundos desde o início da cena; W×H do vídeo final
};
using FuncaoCena = void (*)(Quadro&);

inline int roda(int argc, char** argv, FuncaoCena cena) {
  auto op = [&](const char* k, const char* p) { for (int i = 1; i + 1 < argc; i++) if (std::string(argv[i]) == k) return std::string(argv[i + 1]); return std::string(p); };
  int W = std::stoi(op("--w", "1080")), H = std::stoi(op("--h", "1920")), total = std::stoi(op("--total", "90")), borrao = std::max(1, std::stoi(op("--borrao", "1")));
  float esc = std::stof(op("--escala", "1")), fps = std::stof(op("--fps", "30")); bool comAlfa = op("--alfa", "0") == "1";
  std::vector<int> lista; std::string l = op("--quadros", "");
  if (l.empty()) for (int i = 0; i < total; i++) lista.push_back(i);
  else for (size_t i = 0; i < l.size();) { size_t v = l.find(',', i); if (v == std::string::npos) v = l.size(); lista.push_back(std::stoi(l.substr(i, v - i))); i = v + 1; }
  int w = (int)std::lround(W * esc) / 2 * 2, h = (int)std::lround(H * esc) / 2 * 2, canais = comAlfa ? 4 : 3;
  int nt = std::min((int)lista.size(), std::max(1, std::stoi(op("--nucleos", "0")) > 0 ? std::stoi(op("--nucleos", "0")) : (int)std::thread::hardware_concurrency() - 1));
#ifdef _WIN32
  _setmode(_fileno(stdout), _O_BINARY);
#endif
  std::mutex mu; std::condition_variable cv; std::atomic<int> prox{0}; int escrito = 0; bool erro = false; std::string msg;
  auto trabalha = [&] {
    std::vector<uint8_t> out((size_t)w * h * canais); Tela tela(w, h), soma(w, h);
    for (int i; (i = prox++) < (int)lista.size();) {
      try {
        if (borrao > 1) std::fill(soma.px.begin(), soma.px.end(), Cor{0, 0, 0, 0});
        for (int s = 0; s < borrao; s++) {        // desfoque de movimento: meio quadro de obturador
          std::fill(tela.px.begin(), tela.px.end(), Cor{0, 0, 0, 0}); tela.m = amplia(esc); tela.ampliaBase = esc; tela.pilha.clear(); tela.recorte = nullptr;
          Quadro q{tela, (lista[i] + (borrao > 1 ? .5f * s / borrao : 0)) / fps, total / fps, lista[i], (float)W, (float)H}; cena(q);
          if (borrao > 1) for (size_t k = 0; k < tela.px.size(); k++) { Cor &a = soma.px[k], c = tela.px[k]; a.r += c.r / borrao; a.g += c.g / borrao; a.b += c.b / borrao; a.a += c.a / borrao; }
        }
      } catch (const std::exception& e) { std::lock_guard<std::mutex> g(mu); erro = true; msg = e.what(); cv.notify_all(); return; }
      auto& px = borrao > 1 ? soma.px : tela.px;
      for (size_t k = 0; k < px.size(); k++) { Cor c = px[k]; float d = comAlfa && c.a > 0 ? 1 / c.a : 1; uint8_t* o = &out[k * canais];
        // pontilhado mínimo: evita faixas em degradê
        float r = (((k * 2654435761u) >> 20) & 255) / 255.f; auto B = [&](float v) { return (uint8_t)(limita(v * d) * 254.99f + r * .999f); };
        o[0] = B(c.r); o[1] = B(c.g); o[2] = B(c.b); if (comAlfa) o[3] = (uint8_t)std::lround(limita(c.a) * 255); }
      std::unique_lock<std::mutex> g(mu); cv.wait(g, [&] { return erro || escrito == i; }); if (erro) return;
      if (std::fwrite(out.data(), 1, out.size(), stdout) != out.size()) { erro = true; msg = "o FFmpeg fechou antes do fim"; }
      escrito++; cv.notify_all();
    }
  };
  std::vector<std::thread> ts; for (int i = 0; i < nt; i++) ts.emplace_back(trabalha); for (auto& k : ts) k.join();
  std::fflush(stdout); if (erro) { std::fprintf(stderr, "ERRO na cena: %s\n", msg.c_str()); return 1; } return 0;
}
#define CENA(f) int main(int argc, char** argv) { return roda(argc, argv, f); }
