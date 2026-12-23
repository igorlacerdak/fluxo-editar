// texto.hpp — letras como formas, lidas direto de um arquivo .ttf (contornos "glyf"; .otf com CFF não serve).
// Fonte variável sai no peso padrão dela: para título pesado, use o arquivo estático (ex.: Montserrat-Black.ttf).
#pragma once
#include "tela.hpp"
#include <fstream>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string>

class Fonte {
  std::vector<uint8_t> b; std::map<std::string, size_t> tab; size_t mapa = 0; int formato = 0, nh = 0, nGlifos = 0, locaLonga = 0;
  int u8(size_t p) const { return p < b.size() ? b[p] : 0; }
  int u16(size_t p) const { return u8(p) << 8 | u8(p + 1); }
  int i16(size_t p) const { return (int16_t)u16(p); }
  uint32_t u32(size_t p) const { return (uint32_t)u16(p) << 16 | u16(p + 2); }
  size_t t(const char* n) const { auto i = tab.find(n); if (i == tab.end()) throw std::runtime_error(std::string("fonte sem a tabela ") + n + " (use um .ttf)"); return i->second; }

  int indice(uint32_t c) const {
    if (formato == 12) { uint32_t n = u32(mapa + 12); for (uint32_t i = 0; i < n; i++) { size_t p = mapa + 16 + i * 12; if (c >= u32(p) && c <= u32(p + 4)) return u32(p + 8) + c - u32(p); } return 0; }
    int n = u16(mapa + 6) / 2; size_t fim = mapa + 14, ini = fim + 2 * n + 2, delta = ini + 2 * n, desl = delta + 2 * n;
    for (int i = 0; i < n; i++) if ((int)c <= u16(fim + 2 * i)) {
      int s = u16(ini + 2 * i); if ((int)c < s) return 0; int o = u16(desl + 2 * i);
      if (!o) return (c + u16(delta + 2 * i)) & 0xffff;
      int g = u16(desl + 2 * i + o + 2 * (c - s)); return g ? (g + u16(delta + 2 * i)) & 0xffff : 0;
    }
    return 0;
  }
  Forma glifo(int g, int nivel = 0) const {
    Forma f; if (g < 0 || g >= nGlifos || nivel > 5) return f;
    size_t l = t("loca"), a = locaLonga ? u32(l + 4 * g) : 2 * u16(l + 2 * g), z = locaLonga ? u32(l + 4 * g + 4) : 2 * u16(l + 2 * g + 2);
    if (a == z) return f; size_t p = t("glyf") + a; int nc = i16(p); p += 10;
    if (nc < 0) {                              // letra composta: é assim que vêm as acentuadas
      for (int mais = 1; mais;) {
        int fl = u16(p), id = u16(p + 2); p += 4; Matriz k;
        if (fl & 1) { k.e = i16(p); k.f = i16(p + 2); p += 4; } else { k.e = (int8_t)u8(p); k.f = (int8_t)u8(p + 1); p += 2; }
        if (!(fl & 2)) k.e = k.f = 0;
        auto f2 = [&] { float v = i16(p) / 16384.f; p += 2; return v; };
        if (fl & 8) k.a = k.d = f2(); else if (fl & 64) { k.a = f2(); k.d = f2(); } else if (fl & 128) { k.a = f2(); k.b = f2(); k.c = f2(); k.d = f2(); }
        f.soma(glifo(id, nivel + 1).com(k)); mais = fl & 32;
      }
      return f;
    }
    std::vector<int> fim(nc); for (int& e : fim) { e = u16(p); p += 2; }
    int n = nc ? fim.back() + 1 : 0; p += 2 + u16(p); std::vector<int> fl; std::vector<V2> v(n);
    while ((int)fl.size() < n && p < b.size()) { int k = u8(p++); fl.push_back(k); if (k & 8) for (int r = u8(p++); r-- && (int)fl.size() < n;) fl.push_back(k); }
    fl.resize(n);
    int s = 0; for (int i = 0; i < n; i++) { if (fl[i] & 2) { int d = u8(p++); s += fl[i] & 16 ? d : -d; } else if (!(fl[i] & 16)) { s += i16(p); p += 2; } v[i].x = (float)s; }
    s = 0; for (int i = 0; i < n; i++) { if (fl[i] & 4) { int d = u8(p++); s += fl[i] & 32 ? d : -d; } else if (!(fl[i] & 32)) { s += i16(p); p += 2; } v[i].y = (float)s; }
    int i0 = 0;
    for (int e : fim) {
      int m = e - i0 + 1; if (m > 1) {
        auto P = [&](int i) { return v[i0 + (i % m + m) % m]; }; auto on = [&](int i) { return fl[i0 + (i % m + m) % m] & 1; };
        int k = 0; while (k < m && !on(k)) k++;
        V2 ini = k < m ? P(k) : (P(0) + P(m - 1)) * .5f; if (k == m) k = -1; f.em(ini);
        for (int i = 1; i <= m; i++) { if (on(k + i)) { f.linha(P(k + i)); continue; }
          if (k < 0 && i > m) break; V2 c = P(k + i), prox = i == m ? ini : on(k + i + 1) ? P(k + i + 1) : (c + P(k + i + 1)) * .5f; f.quad(c, prox); }
      }
      i0 = e + 1;
    }
    return f;
  }

 public:
  float em = 1000, sobe = 800;                 // unidades por "em" e altura da maiúscula
  Fonte(const std::string& arq) {
    std::ifstream f(arq, std::ios::binary); if (!f) throw std::runtime_error("fonte nao encontrada: " + arq);
    b.assign(std::istreambuf_iterator<char>(f), {});
    for (int i = 0, n = u16(4); i < n; i++) { size_t p = 12 + i * 16; tab[std::string(b.begin() + p, b.begin() + p + 4)] = u32(p + 8); }
    em = (float)u16(t("head") + 18); locaLonga = i16(t("head") + 50); nh = u16(t("hhea") + 34); nGlifos = u16(t("maxp") + 4); t("glyf");
    size_t c = t("cmap"); for (int i = 0, n = u16(c + 2); i < n; i++) { size_t s = c + u32(c + 8 + i * 8); int k = u16(s); if (k == 12 || (k == 4 && formato != 12)) { formato = k; mapa = s; } }
    if (!formato) throw std::runtime_error("fonte sem mapa Unicode");
    float topo = 0; for (auto& k : glifo(indice('H')).c) for (auto& p : k) topo = std::max(topo, p.y); if (topo > 0) sobe = topo;
  }
  static std::vector<uint32_t> letras(const std::string& s) {
    std::vector<uint32_t> r; for (size_t i = 0; i < s.size();) { uint8_t c = s[i]; int n = c < 0x80 ? 1 : c < 0xe0 ? 2 : c < 0xf0 ? 3 : 4; uint32_t v = n == 1 ? c : c & (0xff >> (n + 1)); for (int k = 1; k < n && i + k < s.size(); k++) v = v << 6 | (s[i + k] & 0x3f); r.push_back(v); i += n; } return r;
  }
  float avanco(uint32_t c) const { int g = std::min(indice(c), nh - 1); return u16(t("hmtx") + 4 * g) / em; }
  float largura(const std::string& s, float corpo, float espaco = 0) const { float w = 0; for (uint32_t c : letras(s)) w += avanco(c) * corpo + espaco; return w - (w > 0 ? espaco : 0); }
  // Uma forma por letra, centrada em (0,0) pela altura da maiúscula: dá para animar cada uma.
  std::vector<std::pair<float, Forma>> porLetra(const std::string& s, float corpo, float espaco = 0) const {
    std::vector<std::pair<float, Forma>> r; float x = -largura(s, corpo, espaco) / 2, k = corpo / em;
    for (uint32_t c : letras(s)) { float a = avanco(c) * corpo; r.push_back({x + a / 2, glifo(indice(c)).com(move(-a / 2, sobe * k / 2) * amplia(k, -k))}); x += a + espaco; } return r;
  }
  Forma texto(const std::string& s, float corpo, float espaco = 0) const { Forma f; for (auto& [x, g] : porLetra(s, corpo, espaco)) f.soma(g.com(move(x, 0))); return f; }
};
