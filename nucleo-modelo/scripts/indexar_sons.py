"""Índice único dos sons de todas as bibliotecas (ed-som).

Uso:  python indexar_sons.py [--forcar]
Saída: <núcleo>\\sons\\indice.json

Lê os catalogo.json de cada biblioteca (e as pastas sem catálogo, com a licença
do LICENCAS.md), decodifica cada arquivo com o FFmpeg e mede:
  - dur: duração total; ini: início útil (primeira amostra acima de pico−40 dB);
  - util: duração útil (do início útil até cair abaixo de pico−40 dB de vez);
  - pico: tempo do início útil até o pico do envelope RMS (10 ms);
  - forma: seco (pico < 60 ms), crescendo (pico > 45% da duração útil), medio;
  - brilho: centróide espectral (Hz) da janela do pico;
  - rms_db / pico_db: nível (dBFS) da parte útil;
  - trilhas: bpm aproximado (autocorrelação do envelope de ataques).
Nada é copiado: o índice guarda o caminho de origem. Arquivo repetido entre
bibliotecas (mesmo conteúdo) entra uma vez, com as outras cópias em "copias".
Reaproveita as medidas já feitas (mesmo caminho, tamanho e data) salvo --forcar.
Ids estáveis: o mesmo caminho mantém o id entre indexações (com --forcar, os ids recomeçam).
"""
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path

import numpy as np

NUCLEO = Path(__file__).resolve().parent.parent
SAIDA = NUCLEO / "sons" / "indice.json"
SR = 22050


def _bibliotecas():
    """Lê sons/bibliotecas.json: lista de {nome, raiz+catalogo} ou {nome, pasta, licenca, credito}."""
    arq = NUCLEO / "sons" / "bibliotecas.json"
    lista = json.loads(arq.read_text(encoding="utf-8")) if arq.exists() else []
    for b in lista:
        for k in ("raiz", "catalogo", "pasta"):
            if b.get(k):
                b[k] = Path(b[k])
    return lista + [{"nome": "nucleo", "pasta": NUCLEO / "sons", "licenca": None, "credito": False}]


BIBLIOTECAS = _bibliotecas()
EXT = {".wav", ".mp3", ".ogg", ".flac", ".m4a"}


def decodificar(arq):
    r = subprocess.run(["ffmpeg", "-v", "error", "-i", str(arq), "-ac", "1", "-ar", str(SR), "-f", "f32le", "-"],
                       capture_output=True)
    if r.returncode != 0:
        raise RuntimeError(r.stderr.decode(errors="replace")[:200])
    return np.frombuffer(r.stdout, dtype=np.float32)


def db(x):
    return float(20 * np.log10(max(float(x), 1e-9)))


def medir(arq, trilha=False):
    x = decodificar(arq)
    dur = len(x) / SR
    if len(x) == 0:
        return {"dur": 0.0, "erro": "vazio"}
    hop = int(SR * 0.01)
    n = len(x) // hop
    if n < 2:
        return {"dur": round(dur, 3), "erro": "curto"}
    rms = np.sqrt(np.mean(x[: n * hop].reshape(n, hop) ** 2, axis=1) + 1e-12)
    pk = float(np.max(np.abs(x)))
    lim = pk * 10 ** (-40 / 20)
    acima = np.nonzero(np.abs(x) > lim)[0]
    i0, i1 = int(acima[0]), int(acima[-1])
    ini = i0 / SR
    util = (i1 - i0) / SR
    k0 = i0 // hop
    kpk = k0 + int(np.argmax(rms[k0: max(k0 + 1, i1 // hop + 1)]))
    tpico = max(0.0, kpk * 0.01 - ini)
    forma = "seco" if tpico < 0.06 else ("crescendo" if util > 0 and tpico > 0.45 * util else "medio")
    # brilho: centróide na janela de 80 ms em volta do pico
    c = kpk * hop
    w = x[max(0, c - int(0.04 * SR)): c + int(0.04 * SR)]
    if len(w) > 64:
        esp = np.abs(np.fft.rfft(w * np.hanning(len(w))))
        f = np.fft.rfftfreq(len(w), 1 / SR)
        brilho = float(np.sum(f * esp) / max(np.sum(esp), 1e-9))
    else:
        brilho = 0.0
    seg = x[i0:i1 + 1]
    m = {"dur": round(dur, 3), "ini": round(ini, 3), "util": round(util, 3), "pico": round(tpico, 3),
         "forma": forma, "brilho": int(brilho), "rms_db": round(db(np.sqrt(np.mean(seg ** 2))), 1),
         "pico_db": round(db(pk), 1)}
    if trilha:
        m["bpm"] = bpm(x)
    return m


def bpm(x):
    hop = 512
    n = len(x) // hop
    if n < 200:
        return None
    e = np.sqrt(np.mean(x[: n * hop].reshape(n, hop) ** 2, axis=1))
    on = np.maximum(np.diff(np.log(e + 1e-6)), 0)
    on = on - on.mean()
    fps = SR / hop
    ac = np.correlate(on, on, mode="full")[len(on) - 1:]
    lo, hi = int(fps * 60 / 180), int(fps * 60 / 60)
    if hi >= len(ac):
        return None
    lag = lo + int(np.argmax(ac[lo:hi]))
    return round(60 * fps / lag, 1)


def hash_arq(p):
    h = hashlib.md5()
    with open(p, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def entradas():
    for bib in BIBLIOTECAS:
        if "catalogo" in bib:
            cat = json.loads(bib["catalogo"].read_text(encoding="utf-8"))
            for grupo in ("sfx", "trilhas"):
                for s in cat.get(grupo, []):
                    p = bib["raiz"] / s["arquivo"]
                    yield bib["nome"], grupo, p, {
                        "categoria": s.get("tipo") or s.get("clima"), "titulo": s.get("titulo"),
                        "fonte": s.get("fonte"), "url": s.get("url"), "licenca": s.get("licenca"),
                        "credito": bool(s.get("credito")), "texto_credito": s.get("texto_credito")}
        else:
            raiz = bib["pasta"]
            if not raiz.exists():
                continue
            for p in sorted(raiz.rglob("*")):
                if p.suffix.lower() not in EXT or "_nao_usar" in p.parts:
                    continue
                rel = p.relative_to(raiz).parts
                grupo = "trilhas" if "trilhas" in rel else "sfx"
                cat_dir = rel[-2] if len(rel) >= 2 else ""
                meta = {}
                lado = p.with_suffix(p.suffix + ".json")  # sons novos do núcleo: <arquivo>.json com a licença
                if lado.exists():
                    meta = json.loads(lado.read_text(encoding="utf-8"))
                yield bib["nome"], grupo, p, {
                    "categoria": meta.get("categoria", cat_dir), "titulo": meta.get("titulo"),
                    "fonte": meta.get("fonte", str(raiz)), "url": meta.get("url"),
                    "licenca": meta.get("licenca", bib["licenca"]), "credito": bool(meta.get("credito", bib["credito"])),
                    "texto_credito": meta.get("texto_credito")}


def main():
    forcar = "--forcar" in sys.argv
    antigo = {}
    if SAIDA.exists() and not forcar:
        for s in json.loads(SAIDA.read_text(encoding="utf-8")).get("sons", []):
            antigo[s["caminho"]] = s
    sons, por_hash, falhas = [], {}, []
    for bib, grupo, p, meta in entradas():
        if not p.exists():
            falhas.append(f"não existe: {p}")
            continue
        st = p.stat()
        chave = str(p)
        a = antigo.get(chave)
        if a and a.get("_tam") == st.st_size and a.get("_mtime") == int(st.st_mtime):
            reg = a
        else:
            try:
                med = medir(p, trilha=(grupo == "trilhas"))
            except Exception as e:  # noqa: BLE001
                falhas.append(f"{p}: {e}")
                continue
            reg = {"caminho": chave, "_tam": st.st_size, "_mtime": int(st.st_mtime), "_hash": hash_arq(p), **med}
        reg.update({"biblioteca": bib, "grupo": grupo, "nome": p.stem, **{k: v for k, v in meta.items() if v is not None}})
        h = reg["_hash"]
        if h in por_hash:
            por_hash[h].setdefault("copias", [])
            if chave not in por_hash[h]["copias"]:
                por_hash[h]["copias"].append(chave)
            continue
        por_hash[h] = reg
        sons.append(reg)
    # ids estáveis: som que já estava no índice (mesmo caminho) mantém o id;
    # som novo ganha o próximo número livre. Assim um plano antigo não muda de som.
    usados = set()
    for s in sons:
        velho = antigo.get(s["caminho"], {}).get("id")
        if velho and velho not in usados:
            s["id"] = velho
            usados.add(velho)
        else:
            s.pop("id", None)
    prox = max([int(i[1:]) for i in usados if i[1:].isdigit()] or [0]) + 1
    for s in sons:
        if "id" not in s:
            s["id"] = f"{'t' if s['grupo'] == 'trilhas' else 's'}{prox:04d}"
            usados.add(s["id"])
            prox += 1
    SAIDA.parent.mkdir(parents=True, exist_ok=True)
    SAIDA.write_text(json.dumps({"gerado_por": "indexar_sons.py", "sr_medida": SR, "sons": sons, "falhas": falhas},
                                ensure_ascii=False, indent=1), encoding="utf-8")
    n_sfx = sum(1 for s in sons if s["grupo"] == "sfx")
    print(f"{len(sons)} sons ({n_sfx} efeitos, {len(sons) - n_sfx} trilhas); falhas: {len(falhas)} -> {SAIDA}")
    for f in falhas[:20]:
        print("  !", f)


if __name__ == "__main__":
    main()
