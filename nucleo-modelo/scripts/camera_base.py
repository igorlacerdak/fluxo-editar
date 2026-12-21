#!/usr/bin/env python3
r"""Câmera do apresentador (ed-camera §1–§5), tipos `rosto` e `corte` (pessoa). Todos os canais.

  python -B camera_base.py <pasta_do_video> <plano.json> [--versao v01]
      -> _CLAUDE\camera\camera_<versao>.json  (+ resumo no terminal)

O plano (escrito pelo Claude, em _CLAUDE\camera\plano_<versao>.json) traz:
  perfil      {aberto, fechado, chegada, t_chegada, olhos, lenta_vel, lenta_max, lenta_min_plano, limite}
  telas_cheias [[ini, fim], ...]  tempo da SEQUÊNCIA; sob elas a câmera não aparece
  segmentos   {"s002": {"plano": "fechado"|"aberto"|<escala>, "chegada": "acima"|"baixo"|"dentro"|"nenhuma", "quant": 0.08}}
  movimentos  [{id, tipo, t, dur, ...}]  tipos:
     punch    +quant (0.06) em dur (0.3) expo.out, mantendo o rosto onde está
     aproxima +quant (0.03) em dur (1.0) sine.inOut, mantendo o rosto (sem evento de som)
     zoom     até escala `para` em dur (1.0) power2.out, enquadrando como plano fechado (olhos a `olhos`; `enquadra: false` mantém o rosto
              onde está); `deriva` (+0.02 em 2 s) em camada própria. Trava logo depois: começar a trava perto do fim do zoom
     recua    até `para` (1.0), centro de volta ao meio, power2.inOut
     terco    escala `para`, rosto em `x` (0.667 = terço direito) em dur, power2.inOut; segura até o corte ou `ate`
     acelera  antes de um corte/tela cheia: +quant (0.06) e desloca (dx, dy px da fonte; o conteúdo anda ao contrário) power4.in, terminando em t+dur
     lenta    aproximação lenta [t, ate] na camada própria (lenta_vel por s)
     trava    rosto parado na tela de t até `ate` (entra em 0,25 s; solta em 0,4 s se não terminar num corte)
  Todo movimento parte de onde a câmera está (avaliado no tempo de início).

Lê: projeto.json (cortes.plano), o plano de cortes e prep\rastreio.json. Sequência = segmentos colados em quadros inteiros (tempo.py).
Saída por quadro da sequência: [escala, tx, ty] para `translate(tx,ty) scale(s)` com origem no centro do quadro;
também cams (o que cada camNN fez), eventos para o som e avisos (borda, plano sem mudança no corte, salto no meio do plano, escala acima do limite).
Base automática: primeiro plano visível e todo plano depois de tela cheia abrem; nos outros cortes alterna pelo lugar onde a câmera
de fato terminou; plano fechado com os olhos a `olhos` da altura (limitado pela borda); aproximação lenta sozinha em planos > lenta_min_plano.
"""
import sys, json, math, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from tempo import quadro, segundos  # noqa: E402

PERFIL = dict(aberto=1.0, fechado=1.15, chegada=0.08, t_chegada=0.3, olhos=0.35, lenta_vel=0.004, lenta_max=0.05,
              lenta_min_plano=6.0, limite=1.20)


# ------------------------------------------------------------------ curvas (as do GSAP)
def ease(nome, p):
    p = min(1.0, max(0.0, p))
    if nome in (None, "none", "linear"): return p
    if nome.startswith("power"):
        k, tipo = nome[5:].split(".")
        n = int(k) + 1
        if tipo == "in": return p ** n
        if tipo == "out": return 1 - (1 - p) ** n
        return (2 * p) ** n / 2 if p < .5 else 1 - (2 * (1 - p)) ** n / 2
    if nome == "punch":  # expo.out com entrada de ~2 quadros (velocidade casada): estala sem pular num quadro só
        p1, A = 0.25, 0.536
        return A * (p / p1) ** 2 if p < p1 else A + (1 - A) * ease("expo.out", (p - p1) / (1 - p1))
    if nome == "expo.out": return 1.0 if p >= 1 else 1 - 2 ** (-10 * p)
    if nome == "expo.in": return 0.0 if p <= 0 else 2 ** (10 * (p - 1))
    if nome == "sine.inOut": return -(math.cos(math.pi * p) - 1) / 2
    if nome == "sine.out": return math.sin(p * math.pi / 2)
    raise SystemExit(f"curva desconhecida: {nome}")


# ------------------------------------------------------------------ dados
def carregar(pasta):
    P = pathlib.Path(pasta); C = P / "_CLAUDE"
    proj = json.load(open(C / "projeto.json", encoding="utf-8"))
    nome = pathlib.Path(proj.get("cortes", {}).get("plano") or sorted(C.glob("cortes_v*.json"))[-1].name).name
    cortes = json.load(open(C / nome, encoding="utf-8"))
    ra = json.load(open(C / "prep" / "rastreio.json", encoding="utf-8"))
    return P, C, proj, cortes, ra


def mapear(cortes, fps):
    out, acc = [], 0
    for sg in cortes["segmentos"]:
        qs, qe = quadro(sg["s"], fps), quadro(sg["e"], fps)
        out.append(dict(id=sg["id"], fs=sg["s"], q0=acc, q1=acc + qe - qs)); acc += qe - qs
    return out, acc


def trilha_rosto(mapa, nq, fps, ra, W, H):
    """olhos (x, y) em px da fonte por quadro da sequência; buracos seguram o vizinho; suavização sem atraso (ida e volta)."""
    am = {}
    for a in ra["amostras"]:
        r = a.get("rosto")
        if r: am[round(a["t"] * 30)] = ((r["olhos"][0][0] + r["olhos"][1][0]) / 2 * W, (r["olhos"][0][1] + r["olhos"][1][1]) / 2 * H)
    v = [None] * nq
    for m in mapa:
        for q in range(m["q0"], m["q1"]):
            k = round((m["fs"] + segundos(q - m["q0"], fps)) * 30)
            v[q] = am.get(k) or am.get(k - 1) or am.get(k + 1)
    ok = [i for i, x in enumerate(v) if x]
    if not ok: raise SystemExit("rastreio sem rosto")
    for i in range(nq):
        if v[i] is None: v[i] = v[min(ok, key=lambda j: abs(j - i))]
    out = []
    for m in mapa:  # suaviza dentro de cada segmento (não atravessa o corte)
        seg = v[m["q0"]:m["q1"]]
        if not seg: continue
        a, ida = 0.25, []
        cur = seg[0]
        for x in seg: cur = (cur[0] + a * (x[0] - cur[0]), cur[1] + a * (x[1] - cur[1])); ida.append(cur)
        cur, volta = ida[-1], []
        for x in reversed(ida): cur = (cur[0] + a * (x[0] - cur[0]), cur[1] + a * (x[1] - cur[1])); volta.append(cur)
        out += list(reversed(volta))
    return out


# ------------------------------------------------------------------ geometria: estado = (escala, cx, cy) = ponto da fonte no centro da tela
class Geo:
    def __init__(s, W, H): s.W, s.H = W, H

    def prender(s, e, cx, cy):
        mx, my = s.W / 2 / e, s.H / 2 / e
        return (e, min(max(cx, mx), s.W - mx), min(max(cy, my), s.H - my))

    def tela(s, st, x, y):  # ponto da fonte -> tela
        e, cx, cy = st
        return (s.W / 2 + e * (x - cx), s.H / 2 + e * (y - cy))

    def enquadrar(s, e, olho, olhos=0.35, fx=0.5):
        """olhos a `olhos` da altura e rosto em `fx` da largura (limitado pela borda)."""
        if e <= 1.0001: return (1.0, s.W / 2, s.H / 2)
        return s.prender(e, olho[0] - (fx - .5) * s.W / e, olho[1] - (olhos - .5) * s.H / e)

    def ancorar(s, st, e2, ponto):
        """nova escala mantendo `ponto` (fonte) no mesmo lugar da tela."""
        px, py = s.tela(st, *ponto)
        return s.prender(e2, ponto[0] - (px - s.W / 2) / e2, ponto[1] - (py - s.H / 2) / e2)


# ------------------------------------------------------------------ cálculo
def calcular(pasta, plano):
    P, C, proj, cortes, ra = carregar(pasta)
    fps = plano.get("fps", 30); W, H = plano.get("w", 1920), plano.get("h", 1080)
    pf = dict(PERFIL); pf.update(plano.get("perfil", {}))
    mapa, nseq = mapear(cortes, fps)
    nq = max(nseq, plano.get("quadros", nseq))
    olho = trilha_rosto(mapa, nseq, fps, ra, W, H)
    olho += [olho[-1]] * (nq - nseq)
    g = Geo(W, H)
    T = lambda q: segundos(q, fps)
    Q = lambda t: quadro(t, fps)
    coberto = [False] * nq
    for a, b in plano.get("telas_cheias", []):
        for q in range(max(0, Q(a)), min(nq, Q(b))): coberto[q] = True
    segp = plano.get("segmentos", {})
    movs = sorted(plano.get("movimentos", []), key=lambda m: m["t"])
    avisos, eventos, cams = [], [], []

    E = [None] * nq          # estado principal por quadro (escala, cx, cy)
    L = [1.0] * nq           # camada lenta (multiplicador)
    TRV = [None] * nq        # (peso, px, py) da trava
    fim_anterior, depois_de_tela = None, True
    for k, m in enumerate(mapa):
        q0, q1 = m["q0"], (m["q1"] if k + 1 < len(mapa) else nq)
        vis = [q for q in range(q0, q1) if not coberto[q]]
        cfg = segp.get(m["id"], {})
        if not vis:
            for q in range(q0, q1): E[q] = fim_anterior or (1.0, W / 2, H / 2)
            depois_de_tela = True; continue
        qv = vis[0]
        o = olho[qv]
        # plano do corte
        pl = cfg.get("plano")
        if pl is None:
            if fim_anterior is None or depois_de_tela: pl = "aberto"
            else: pl = "aberto" if fim_anterior[0] >= (pf["aberto"] + pf["fechado"]) / 2 else "fechado"
        e0 = pf.get(pl, pl) if isinstance(pl, str) else float(pl)
        alvo = g.enquadrar(e0, o, pf["olhos"])
        if fim_anterior is not None and not depois_de_tela and qv == q0:
            mud = abs(alvo[0] - fim_anterior[0]) / fim_anterior[0]
            if mud < 0.05: avisos.append(f"{m['id']} ({T(q0):.2f}s): o corte muda só {mud * 100:.1f}% de escala")
        # trilha de tweens do segmento: (t0, t1, curva, de, para)
        tws = []
        cheg = cfg.get("chegada", "nenhuma")
        quant = cfg.get("quant", pf["chegada"]); tc = cfg.get("t_chegada", pf["t_chegada"])
        ini = alvo
        if cheg == "acima": ini = g.prender(alvo[0] * (1 + quant), alvo[1], alvo[2])
        elif cheg == "dentro": ini = g.prender(max(1.0, alvo[0] * (1 - quant)), alvo[1], alvo[2])
        elif cheg == "baixo":
            d = cfg.get("desloca", 55)
            ini = g.prender(alvo[0], alvo[1], alvo[2] - d)
            if abs(ini[2] - (alvo[2] - d)) > .5: avisos.append(f"{m['id']}: chegada de baixo limitada pela borda ({alvo[2] - ini[2]:.0f} de {d} px)")
        if cheg != "nenhuma":
            tws.append((T(qv), T(qv) + tc, cfg.get("curva", "expo.out"), ini, alvo))
            cams.append(dict(id=cfg.get("id", f"{m['id']}_chegada"), tipo=f"chegada_{cheg}", t=round(T(qv), 3), dur=tc,
                             de=round(ini[0], 3), para=round(alvo[0], 3)))
            eventos.append(dict(t=round(T(qv), 3), tipo="camera_chegada" if cheg != "baixo" else "camera_sobe_freia",
                                forca="leve", dur=tc, desc=f"câmera chega {'de baixo e freia' if cheg == 'baixo' else 'um pouco mais perto e assenta'} no plano novo ({m['id']})"))

        def estado(t):
            st = ini
            for a, b, c, de, pa in tws:
                if t < a: break
                if t >= b: st = pa
                else:
                    p = ease(c, (t - a) / (b - a)); st = tuple(x + (y - x) * p for x, y in zip(de, pa))
            return st

        tf = T(q1)
        for mv in [x for x in movs if T(q0) <= x["t"] < tf]:
            t0 = mv["t"]; d = mv.get("dur"); tipo = mv["tipo"]
            st0 = estado(t0); oo = olho[min(nq - 1, Q(t0))]
            info = dict(id=mv["id"], tipo=tipo, t=round(t0, 3))
            if tipo == "punch":
                d = d or 0.3; pa = g.ancorar(st0, st0[0] * (1 + mv.get("quant", 0.06)), oo); c = mv.get("curva", "punch")
                eventos.append(dict(t=round(t0, 3), tipo="camera_punch", forca="media", dur=d, desc=f"punch da câmera na palavra ({mv.get('palavra', '')})"))
            elif tipo == "aproxima":  # aproximação suave e visível, sem evento de som
                d = d or 1.0; pa = g.ancorar(st0, st0[0] * (1 + mv.get("quant", 0.03)), oo); c = mv.get("curva", "sine.inOut")
            elif tipo == "zoom":
                d = d or 1.0; c = mv.get("curva", "power2.out")
                pa = g.enquadrar(mv["para"], oo, pf["olhos"]) if mv.get("enquadra", True) else g.ancorar(st0, mv["para"], oo)
                if mv.get("deriva"): mv["_lenta"] = (t0, min(tf, t0 + mv.get("t_deriva", 2.0)), mv["deriva"] / mv.get("t_deriva", 2.0))
                eventos.append(dict(t=round(t0, 3), tipo="camera_zoom_enfase", forca="forte", dur=d, desc=f"zoom de ênfase rápido no rosto ({mv.get('palavra', '')})"))
            elif tipo == "recua":
                d = d or 0.6; e2 = mv.get("para", 1.0); pa = g.enquadrar(e2, oo, pf["olhos"]) if e2 > 1 else (1.0, W / 2, H / 2)
                c = mv.get("curva", "power2.inOut")
                eventos.append(dict(t=round(t0, 3), tipo="camera_recua", forca="leve", dur=d, desc="a câmera recua para o plano aberto"))
            elif tipo == "terco":
                d = d or 0.5; pa = g.enquadrar(mv["para"], oo, pf["olhos"], mv.get("x", 2 / 3)); c = mv.get("curva", "power2.inOut")
                px = g.tela(pa, *oo)[0] / W
                info["rosto_x"] = round(px, 3)
                if abs(px - mv.get("x", 2 / 3)) > 0.03: avisos.append(f"{mv['id']}: rosto só chega a {px * 100:.0f}% da largura (borda), pedido {mv.get('x', 2 / 3) * 100:.0f}%")
                eventos.append(dict(t=round(t0, 3), tipo="camera_desliza", forca="leve", dur=d, desc="a câmera aproxima e leva o rosto para o lado, abrindo espaço"))
            elif tipo == "acelera":
                d = d or 0.22; e2 = st0[0] * (1 + mv.get("quant", 0.06))
                pa = g.prender(e2, st0[1] + mv.get("dx", 0), st0[2] + mv.get("dy", 0)); c = mv.get("curva", "power4.in")
                eventos.append(dict(t=round(t0, 3), tipo="camera_acelera", forca="media", dur=d, desc="a câmera acelera para dentro antes do corte"))
            elif tipo == "lenta":
                mv["_lenta"] = (t0, min(tf, mv["ate"]), mv.get("vel", pf["lenta_vel"])); cams.append(dict(info, ate=mv["ate"])); continue
            elif tipo == "trava":
                mv["_trava"] = True; cams.append(dict(info, ate=mv["ate"])); continue
            else:
                raise SystemExit(f"tipo desconhecido: {tipo}")
            # o tween novo parte do estado em t0 e, por vir depois na lista, vale sobre o anterior a partir daí
            tws.append((t0, t0 + d, c, st0, pa))
            info.update(dur=d, curva=c, de=round(st0[0], 3), para=round(pa[0], 3))
            cams.append(info)

        for q in range(q0, q1): E[q] = estado(T(q))
        # camada lenta: automática em plano longo sem lenta pedida
        lentas = [mv["_lenta"] for mv in movs if "_lenta" in mv and T(q0) <= mv["t"] < tf]
        if not lentas and len(vis) / fps > pf["lenta_min_plano"] and cfg.get("lenta", True):
            lentas = [(T(vis[0]) + 0.5, T(vis[-1]), pf["lenta_vel"])]
            cams.append(dict(id=f"{m['id']}_lenta", tipo="lenta", t=round(lentas[0][0], 3), ate=round(lentas[0][1], 3), auto=True))
        for q in range(q0, q1):
            t = T(q); mult = 1.0
            for a, b, v in lentas: mult *= 1 + v * (min(max(t, a), b) - a)
            L[q] = min(mult, 1 + pf["lenta_max"])
        # trava no rosto
        for mv in [x for x in movs if x.get("_trava") and T(q0) <= x["t"] < tf]:
            a, b = mv["t"], min(tf, mv["ate"]); qa = Q(a)
            sa = E[qa]; sa = (sa[0] * L[qa], sa[1], sa[2])
            px, py = g.tela(sa, *olho[qa])
            solta = 0.0 if b >= tf - 1e-6 else mv.get("solta", 0.4)
            for q in range(qa, min(q1, Q(b + solta))):
                t = T(q)
                w = ease("power2.out", (t - a) / mv.get("entra", 0.25))
                if t > b: w *= 1 - ease("power2.inOut", (t - b) / solta)
                TRV[q] = (w, px, py)
        fim = E[q1 - 1]; fim_anterior = (fim[0] * L[q1 - 1], fim[1], fim[2]); depois_de_tela = coberto[q1 - 1]

    # ------------------------------------------------------------------ final por quadro
    quadros, borda, acima = [], 0, []
    for q in range(nq):
        e, cx, cy = E[q]; e *= L[q]
        if TRV[q]:
            w, px, py = TRV[q]; ox, oy = olho[q]
            cx += w * ((ox - (px - W / 2) / e) - cx); cy += w * ((oy - (py - H / 2) / e) - cy)
        st = g.prender(e, cx, cy)
        if abs(st[1] - cx) > 1 or abs(st[2] - cy) > 1: borda += 1
        if e > pf["limite"] + 1e-6 and not coberto[q]: acima.append(q)
        quadros.append(st)
    # salto = mudança grande que começa de repente (aceleração), fora do corte e dos 2 quadros de chegada
    inicio = {m["q0"] for m in mapa} | {q for q in range(1, nq) if coberto[q - 1] and not coberto[q]}
    dv = [0.0] + [abs(quadros[q][0] / quadros[q - 1][0] - 1) for q in range(1, nq)]
    for q in range(2, nq):
        if coberto[q] or coberto[q - 1] or any(q - i in inicio for i in range(3)): continue
        if dv[q] > 0.03 and dv[q - 1] < dv[q] / 3: avisos.append(f"salto de escala no meio do plano em {T(q):.2f}s ({dv[q] * 100:.1f}% num quadro)")
    if borda: avisos.append(f"{borda} quadros seguraram a câmera na borda (trava/deslocamento limitados)")
    if acima:
        faixas, a0 = [], acima[0]
        for x, y in zip(acima, acima[1:] + [None]):
            if y != x + 1: faixas.append((T(a0), T(x) + 1 / fps)); a0 = y
        for a, b in faixas: avisos.append(f"escala acima de {pf['limite'] * 100:.0f}% de {a:.2f} a {b:.2f}s (máx {max(quadros[Q(a)][0], quadros[Q(b) - 1][0]) * 100:.0f}%) — nitidez: anotar")
    palco = [[round(e, 4), round(-e * (cx - W / 2), 1), round(-e * (cy - H / 2), 1)] for e, cx, cy in quadros]
    eventos = [x for x in eventos if not coberto[min(nq - 1, Q(x["t"]))]]
    return dict(fps=fps, quadros=nq, origem=[W / 2, H / 2], transform="translate(tx,ty) scale(s)", palco=palco,
                cams=cams, eventos=sorted(eventos, key=lambda x: x["t"]), avisos=avisos,
                cortes=[round(T(m["q0"]), 3) for m in mapa])


def main():
    a = sys.argv[1:]
    if len(a) < 2: sys.exit(__doc__)
    ver = a[a.index("--versao") + 1] if "--versao" in a else "v01"
    plano = json.load(open(a[1], encoding="utf-8"))
    r = calcular(a[0], plano)
    out = pathlib.Path(a[0]) / "_CLAUDE" / "camera" / f"camera_{ver}.json"
    if out.exists() and "--sobrescrever" not in a: sys.exit(f"já existe: {out} (use outra --versao)")
    out.parent.mkdir(parents=True, exist_ok=True)
    json.dump(r, open(out, "w", encoding="utf-8"), ensure_ascii=False, separators=(",", ":"))
    print(f"{out.name}: {r['quadros']} quadros · {len(r['cams'])} movimentos · {len(r['eventos'])} eventos")
    for c in r["cams"]:
        print("  ", c["id"], c["tipo"], c["t"], {k: v for k, v in c.items() if k not in ("id", "tipo", "t")})
    for x in r["avisos"]: print("  AVISO:", x)
    es = [p[0] for p in r["palco"]]
    print(f"  escala: mín {min(es):.3f} · máx {max(es):.3f}")


if __name__ == "__main__":
    main()
