#!/usr/bin/env python3
"""Folha de contato numerada (uma imagem só) das opções de assets de um vídeo, sobre o fundo do canal.

Uso: folha_contato.py <spec.json> <saida.png>
spec = {
  "titulo": "edito-com-ia · assets r01 · responda por número (ex.: a1 1, a3 2)",
  "cores": {"fundo": "#0C0C0E", "card": "#141418", "destaque": "#FFE81F", "texto": "#F5F5F2", "dim": "#8A8F98"},
  "itens": [{"id": "a1", "descricao": "Adobe Premiere Pro", "opcoes": [
      {"arquivo": "C:/.../x.svg", "fonte": "Iconify logos", "licenca": "CC0", "res": "vetor"}]}]
}
Cada opção aparece no fundo escuro do vídeo e, no canto, num quadrado claro (para ver logo escuro).
Resolução: se "res" faltar, lê do arquivo (viewBox do SVG ou cabeçalho do PNG).
Renderiza com o Chrome (ou Edge) sem interface; só biblioteca padrão.
Armadilhas: não distorcer (object-fit: contain); texto legível; não baixar nada aqui (os arquivos já são locais).
"""
import sys, json, re, struct, subprocess, tempfile, html
from pathlib import Path

NAVEGADORES = [r"C:\Program Files\Google\Chrome\Application\chrome.exe",
               r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
               r"C:\Program Files\Microsoft\Edge\Application\msedge.exe"]
CORES = {"fundo": "#0C0C0E", "card": "#141418", "destaque": "#FFE81F", "texto": "#F5F5F2", "dim": "#8A8F98"}
CW, CH, GAP, ESQ = 300, 200, 18, 230


def resolucao(p: Path) -> str:
    try:
        if p.suffix.lower() == ".svg":
            t = p.read_text(encoding="utf-8", errors="ignore")[:3000]
            m = re.search(r'viewBox="([^"]+)"', t)
            if m:
                v = m.group(1).replace(",", " ").split()
                return f"vetor {float(v[2]):g}×{float(v[3]):g}"
            return "vetor"
        b = p.read_bytes()[:32]
        if b[:8] == b"\x89PNG\r\n\x1a\n":
            w, h = struct.unpack(">II", b[16:24])
            return f"{w}×{h} px"
    except Exception:
        pass
    return "?"


def main():
    spec = json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
    saida = Path(sys.argv[2]).resolve()
    c = {**CORES, **spec.get("cores", {})}
    cols = max(len(i["opcoes"]) for i in spec["itens"])
    W = ESQ + cols * (CW + GAP) + GAP
    linha = CH + 70 + GAP
    H = 60 + len(spec["itens"]) * linha + GAP
    e = html.escape
    rows = []
    for it in spec["itens"]:
        cards = []
        for n, o in enumerate(it["opcoes"], 1):
            p = Path(o["arquivo"]).resolve()
            res = o.get("res") or resolucao(p)
            cards.append(f"""<div class="op"><div class="card"><img src="{p.as_uri()}"><div class="claro"><img src="{p.as_uri()}"></div></div>
<div class="lab"><b>{n}</b><span>{e(o.get('fonte',''))}</span><span class="d">{e(o.get('licenca',''))} · {e(res)}</span></div></div>""")
        rows.append(f"""<div class="row"><div class="info"><div class="id">{e(it['id'])}</div><div class="desc">{e(it.get('descricao',''))}</div></div>{''.join(cards)}</div>""")
    doc = f"""<!doctype html><html><head><meta charset="utf-8"><style>
body{{margin:0;background:{c['fundo']};color:{c['texto']};font-family:'JetBrains Mono',Consolas,monospace;width:{W}px}}
h1{{font-size:17px;color:{c['destaque']};margin:0;padding:20px {GAP}px 0;font-weight:700}}
.row{{display:flex;gap:{GAP}px;padding:{GAP}px;height:{CH+70}px}}
.info{{width:{ESQ-GAP*2}px}} .id{{font-size:30px;font-weight:700;color:{c['destaque']}}} .desc{{font-size:14px;margin-top:8px;line-height:1.4}}
.card{{position:relative;width:{CW}px;height:{CH}px;background:{c['card']};border:1px solid {c['destaque']}59;box-sizing:border-box;display:flex;align-items:center;justify-content:center}}
.card>img{{width:62%;height:62%;object-fit:contain}}
.claro{{position:absolute;right:6px;bottom:6px;width:58px;height:58px;background:#fff;display:flex;align-items:center;justify-content:center;border-radius:4px}}
.claro img{{width:46px;height:46px;object-fit:contain}}
.lab{{display:flex;flex-direction:column;font-size:12px;margin-top:6px;width:{CW}px}} .lab b{{font-size:20px;color:{c['destaque']};position:absolute;margin-left:-0px}}
.lab span{{margin-left:28px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}} .lab .d{{color:{c['dim']}}}
.op{{position:relative}}
</style></head><body><h1>{e(spec.get('titulo',''))}</h1>{''.join(rows)}</body></html>"""
    tmp = Path(tempfile.mkdtemp()) / "folha.html"
    tmp.write_text(doc, encoding="utf-8")
    nav = next((n for n in NAVEGADORES if Path(n).exists()), None)
    if not nav:
        sys.exit("sem Chrome/Edge")
    subprocess.run([nav, "--headless=new", "--disable-gpu", "--hide-scrollbars", "--allow-file-access-from-files",
                    f"--window-size={W},{H}", f"--screenshot={saida}", tmp.as_uri()], check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=120)
    print("ok", saida, (W, H))


if __name__ == "__main__":
    main()
