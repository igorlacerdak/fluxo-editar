"""Mixagem do som de um vídeo (ed-som), qualquer canal.

Uso:  python mixar.py <pasta_projeto> <plano.json> [--versao vNN] [--so-musica <saida.wav> <ini> <fim>]

O plano (escrito pelo Claude em _CLAUDE\\som\\plano_vNN.json):
{
 "voz": "_CLAUDE\\\\motion\\\\assets\\\\voz_v03.wav",   # relativo ao projeto
 "dur": 67.233,                                      # duração da sequência (s)
 "voz_cadeia": "highpass=f=70,acompressor=...",      # filtros FFmpeg na voz (opcional)
 "niveis": {"principal": -10, "apoio": -16, "grave": -12, "doce": -18},  # dB abaixo da voz (RMS da fala)
 "sfx": [{"id": "sfx01", "t": 0.0, "evento": "...", "camada": "principal",
          "som": "s0282" | "caminho", "alinha": "inicio" | "pico" | "fim",
          "ajuste_db": 0, "desloc_q": 0, "corta_ini": 0, "dur": null, "pan": 0}],
 "musica": {"som": "t0230" | "caminho", "ini": 0, "fala_db": -20, "pausa_db": -15,
            "fade_ini": 0.4, "fade_fim": 1.5, "fim": null},
 "fps": 30, "alvo_lufs": -14, "teto_dbtp": -1
}
- "pico": o pico do som cai em t (whoosh); "inicio": o começo útil cai em t (pop, clique);
  "fim": o fim útil cai em t (riser). desloc_q adianta (−) ou atrasa (+) em quadros.
- corta_ini pula segundos do começo útil; dur corta o som (fade de 30 ms).
- Nível: RMS da parte útil do som = RMS da fala + niveis[camada] + ajuste_db, com teto:
  o pico do efeito fica 1 dB abaixo do pico da voz.
- Ducking: a música fica em fala_db sob a fala e sobe para pausa_db nas pausas (> 0,35 s),
  com ataque de 80 ms e soltura de 450 ms.
- Fim: soma, ganho para o alvo (ebur128), limitador (alimiter) e nova medida; repete até o
  pico verdadeiro ficar ≤ teto.
Saídas em _CLAUDE\\som\\: mix_vNN.wav (48 kHz, 24 bits, estéreo), stems_vNN\\ (voz, sfx, musica),
relatorio_vNN.json, e os sons usados copiados em sons\\ (nunca mexe nos originais).
"""
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

import numpy as np

SR = 48000
INDICE = Path(__file__).resolve().parent.parent / "sons" / "indice.json"


def copiar_seguro(origem, destino):
    """Copia por um temporário próprio e troca no fim: várias mixagens do mesmo projeto podem rodar juntas."""
    if destino.exists():
        return
    tmp = destino.with_name(f"{destino.name}.{os.getpid()}.tmp")
    try:
        shutil.copy2(origem, tmp)
        for tentativa in range(20):
            try:
                os.replace(tmp, destino)
                return
            except PermissionError:   # no Windows: outra mixagem está pondo ou lendo o mesmo arquivo
                if destino.exists():
                    return
                time.sleep(0.1)
        os.replace(tmp, destino)
    finally:
        tmp.unlink(missing_ok=True)


def ler(arq, filtros=None):
    cmd = ["ffmpeg", "-v", "error", "-i", str(arq)]
    if filtros:
        cmd += ["-af", filtros]
    cmd += ["-ac", "2", "-ar", str(SR), "-f", "f32le", "-"]
    r = subprocess.run(cmd, capture_output=True)
    if r.returncode:
        raise RuntimeError(f"{arq}: {r.stderr.decode(errors='replace')[:300]}")
    return np.frombuffer(r.stdout, dtype=np.float32).reshape(-1, 2).copy()


def gravar(arq, x, bits=24):
    arq.parent.mkdir(parents=True, exist_ok=True)
    fmt = "pcm_s24le" if bits == 24 else "pcm_s16le"
    p = subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "f32le", "-ar", str(SR), "-ac", "2", "-i", "-",
                        "-c:a", fmt, str(arq)], input=x.astype(np.float32).tobytes(), capture_output=True)
    if p.returncode:
        raise RuntimeError(p.stderr.decode(errors="replace"))


def medir_ebur(arq):
    r = subprocess.run(["ffmpeg", "-hide_banner", "-nostats", "-i", str(arq), "-af", "ebur128=peak=true",
                        "-f", "null", "-"], capture_output=True, text=True, encoding="utf-8", errors="replace")
    s = r.stderr[r.stderr.rfind("Summary"):]
    i = re.search(r"I:\s+(-?[\d.]+|-inf) LUFS", s)
    lra = re.search(r"LRA:\s+([\d.]+) LU", s)
    tp = re.search(r"Peak:\s+(-?[\d.]+|-inf) dBFS", s)
    f = lambda m: float(m.group(1)) if m else float("-inf")  # noqa: E731
    return {"lufs": f(i), "lra": f(lra), "dbtp": f(tp)}


def db(x):
    return 20 * np.log10(np.maximum(x, 1e-9))


def rms_quadros(m, hop):
    n = len(m) // hop
    return np.sqrt(np.mean(m[: n * hop].reshape(n, hop) ** 2, axis=1) + 1e-12)


def util(x):
    """início útil, fim útil e pico (amostras) de um som estéreo."""
    m = np.abs(x).max(axis=1)
    pk = m.max()
    acima = np.nonzero(m > pk * 10 ** (-40 / 20))[0]
    i0, i1 = int(acima[0]), int(acima[-1])
    hop = int(SR * 0.01)
    r = rms_quadros(x[i0:i1 + 1].mean(axis=1), hop)
    ipk = i0 + int(np.argmax(r)) * hop + hop // 2 if len(r) else i0
    return i0, i1, ipk


def main():
    args = sys.argv[1:]
    proj = Path(args[0])
    plano_arq = Path(args[1])
    versao = args[args.index("--versao") + 1] if "--versao" in args else "v01"
    plano = json.loads(plano_arq.read_text(encoding="utf-8"))
    som_dir = proj / "_CLAUDE" / "som"
    indice = {s["id"]: s for s in json.loads(INDICE.read_text(encoding="utf-8"))["sons"]}

    def achar(ref):
        if ref in indice:
            return Path(indice[ref]["caminho"]), indice[ref]
        p = Path(ref)
        if not p.is_absolute():
            p = proj / p
        return p, None

    fps = plano.get("fps", 30)
    N = int(round(plano["dur"] * SR))

    # ---- voz
    voz = ler(proj / plano["voz"], plano.get("voz_cadeia"))
    voz = np.pad(voz, ((0, max(0, N - len(voz))), (0, 0)))[:N]
    hop = int(SR * 0.01)
    vr = rms_quadros(voz.mean(axis=1), hop)
    vdb = db(vr)
    ativo = vdb > (np.percentile(vdb, 95) - 20)
    v_rms = float(db(np.sqrt(np.mean(vr[ativo] ** 2))))
    v_pico = float(db(np.abs(voz).max()))

    # ---- efeitos
    sfx_bus = np.zeros((N, 2), np.float32)
    rel, avisos, usados = [], [], {}
    niveis = plano.get("niveis", {})
    for s in plano.get("sfx", []):
        try:
            arq, meta = achar(s["som"])
            x = ler(arq)
        except Exception as e:  # noqa: BLE001
            avisos.append(f"{s['id']}: som não achado ({s['som']}): {e}")
            continue
        i0, i1, ipk = util(x)
        ini = i0 + int(s.get("corta_ini", 0) * SR)
        fim = i1 + 1
        if s.get("dur"):
            fim = min(fim, ini + int(s["dur"] * SR))
        seg = x[ini:fim].copy()
        if len(seg) < 16:
            avisos.append(f"{s['id']}: trecho vazio")
            continue
        f1 = min(int(SR / fps), len(seg) // 4)  # fade de 1 quadro no começo
        seg[:f1] *= np.linspace(0, 1, f1)[:, None]
        f2 = min(int(0.03 * SR) if s.get("dur") else int(SR / fps), len(seg) // 3)
        seg[-f2:] *= np.linspace(1, 0, f2)[:, None]
        al = s.get("alinha", "inicio")
        ref = {"inicio": 0, "pico": max(0, ipk - ini), "fim": len(seg)}[al]
        t = s["t"] + s.get("desloc_q", 0) / fps
        p0 = int(round(t * SR)) - ref
        r_seg = float(db(np.sqrt(np.mean(seg ** 2))))
        alvo = v_rms + niveis.get(s.get("camada", "principal"), -10) + s.get("ajuste_db", 0)
        g = alvo - r_seg
        pk = float(db(np.abs(seg).max())) + g
        teto = v_pico - 1
        if pk > teto and not s.get("acima_ok"):
            g -= pk - teto
        pan = float(s.get("pan", 0))
        seg = seg * (10 ** (g / 20))
        seg[:, 0] *= min(1, 1 - pan)
        seg[:, 1] *= min(1, 1 + pan)
        a, b = max(0, p0), min(N, p0 + len(seg))
        if b <= a:
            avisos.append(f"{s['id']}: fora do vídeo")
            continue
        sfx_bus[a:b] += seg[a - p0:b - p0]
        nome = arq.name
        if nome not in usados:
            usados[nome] = arq
        rel.append({"id": s["id"], "evento": s.get("evento"), "camada": s.get("camada"), "som": s["som"],
                    "arquivo": nome, "t": round(t, 3), "comeca": round(p0 / SR, 3), "termina": round(p0 / SR + len(seg) / SR, 3),
                    "ganho_db": round(g, 1), "nivel_rel_voz": round(r_seg + g - v_rms, 1),
                    "licenca": (meta or {}).get("licenca"), "credito": (meta or {}).get("credito", False),
                    "texto_credito": (meta or {}).get("texto_credito"), "fonte": (meta or {}).get("url") or (meta or {}).get("fonte")})

    # avisos: repetido em 20 s, dois principais colados
    for i, a in enumerate(rel):
        for b in rel[i + 1:]:
            if a["arquivo"] == b["arquivo"] and abs(a["t"] - b["t"]) < 20 and re.sub(r"[a-z]+$", "", a["id"]) != re.sub(r"[a-z]+$", "", b["id"]):
                avisos.append(f"repetido em {abs(a['t'] - b['t']):.1f} s: {a['id']} e {b['id']} ({a['arquivo']})")
            if a["camada"] == b["camada"] == "principal" and abs(a["t"] - b["t"]) < 0.15:
                avisos.append(f"dois principais colados: {a['id']} e {b['id']}")

    # ---- música
    mus_bus = np.zeros((N, 2), np.float32)
    mi = plano.get("musica")
    mus_rel = None
    if mi:
        arq, meta = achar(mi["som"])
        m = ler(arq)
        m = m[int(mi.get("ini", 0) * SR):]
        fim_m = int((mi.get("fim") or plano["dur"]) * SR)
        m = np.pad(m, ((0, max(0, fim_m - len(m))), (0, 0)))[:fim_m]
        m_rms = float(db(np.sqrt(np.mean(rms_quadros(m.mean(axis=1), hop) ** 2))))
        # envelope de fala com hold de 0,35 s
        hold = int(0.35 / 0.01)
        fala = ativo.copy()
        for k in np.nonzero(ativo)[0]:
            fala[k:k + hold] = True
        alvo_db = np.where(fala, mi.get("fala_db", -20), mi.get("pausa_db", -15)).astype(float)
        env = np.empty_like(alvo_db)
        cur = alvo_db[0]
        ka, kr = 1 - np.exp(-0.01 / 0.08), 1 - np.exp(-0.01 / 0.45)
        for k, v in enumerate(alvo_db):
            cur += (v - cur) * (ka if v < cur else kr)
            env[k] = cur
        g = v_rms + env - m_rms
        gl = np.interp(np.arange(len(m)), np.arange(len(g)) * hop + hop / 2, g)
        m = m * (10 ** (gl / 20))[:, None]
        fi, ff = int(mi.get("fade_ini", 0.4) * SR), int(mi.get("fade_fim", 1.5) * SR)
        m[:fi] *= np.linspace(0, 1, fi)[:, None]
        m[-ff:] *= np.linspace(1, 0, ff)[:, None] ** 2
        mus_bus[:len(m)] += m
        usados[arq.name] = arq
        mus_rel = {"som": mi["som"], "arquivo": arq.name, "titulo": (meta or {}).get("titulo"),
                   "ini": mi.get("ini", 0), "fala_db": mi.get("fala_db", -20), "pausa_db": mi.get("pausa_db", -15),
                   "licenca": (meta or {}).get("licenca"), "credito": (meta or {}).get("credito", False),
                   "texto_credito": (meta or {}).get("texto_credito"), "fonte": (meta or {}).get("url") or (meta or {}).get("fonte")}

    # ---- soma, alvo e limitador
    stems = som_dir / f"stems_{versao}"
    gravar(stems / "voz.wav", voz)
    gravar(stems / "sfx.wav", sfx_bus)
    gravar(stems / "musica.wav", mus_bus)
    soma = voz + sfx_bus + mus_bus
    tmp = stems / "_soma.wav"
    gravar(tmp, soma)
    alvo = plano.get("alvo_lufs", -14)
    teto = plano.get("teto_dbtp", -1)
    med = medir_ebur(tmp)
    ganho = alvo - med["lufs"]
    lim = teto - 1.0
    saida = som_dir / f"mix_{versao}.wav"
    for _ in range(6):
        filt = f"volume={ganho:.2f}dB,alimiter=limit={10 ** (lim / 20):.4f}:attack=1:release=60:level=false"
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(tmp), "-af", filt, "-ar", str(SR), "-c:a", "pcm_s24le",
                        str(saida)], check=True)
        fin = medir_ebur(saida)
        ok_tp = fin["dbtp"] <= teto
        ok_i = abs(fin["lufs"] - alvo) <= 0.3
        if ok_tp and ok_i:
            break
        if not ok_tp:
            lim -= (fin["dbtp"] - teto) + 0.2
        if not ok_i:
            ganho += alvo - fin["lufs"]
    tmp.unlink()

    # cópias dos sons usados
    dest = som_dir / "sons"
    dest.mkdir(parents=True, exist_ok=True)
    for nome, p in usados.items():
        copiar_seguro(p, dest / nome)

    rep = {"versao": versao, "plano": str(plano_arq), "voz": {"rms_fala_db": round(v_rms, 1), "pico_db": round(v_pico, 1),
           "cadeia": plano.get("voz_cadeia")}, "ganho_final_db": round(ganho, 2), "limitador_dbfs": round(lim, 2),
           "final": fin, "sfx": rel, "musica": mus_rel, "avisos": avisos,
           "stems": {k: medir_ebur(stems / f"{k}.wav") for k in ("voz", "sfx", "musica")}}
    (som_dir / f"relatorio_{versao}.json").write_text(json.dumps(rep, ensure_ascii=False, indent=1), encoding="utf-8")
    print(f"{saida.name}: {fin['lufs']} LUFS, pico {fin['dbtp']} dBTP, LRA {fin['lra']} · {len(rel)} sons · "
          f"ganho {ganho:+.1f} dB, limitador {lim:.1f} dBFS")
    for a in avisos:
        print("  !", a)


if __name__ == "__main__":
    main()
