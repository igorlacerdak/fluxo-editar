#!/usr/bin/env python3
"""Estado do vídeo (ed-*, todos os canais). Lê e muda _CLAUDE/projeto.json sem abrir o arquivo inteiro.
Estado do vídeo (_CLAUDE/projeto.json), para todos os canais e tipos.

Uso:
  estado.py <pasta> init <canal> <tipo> <formato> <perfil> <motor> <versao_motor>
  estado.py <pasta> status
  estado.py <pasta> <bloco> [--json]
  estado.py <pasta> --item <id>
  estado.py <pasta> --set <caminho.com.pontos> <valor_json_ou_texto>
  estado.py <pasta> --etapa <etapa>=<status>
  estado.py <pasta> --pendencia <etapa> "<texto>"
  estado.py <pasta> --resolver <id>
"""
import json, sys, os, datetime

ETAPAS_TIPO = {
    "rosto":   ["iniciar", "roteiro", "preparar", "cortes", "mapa", "assets", "recorte", "animar", "camera",
                "render_rascunho", "som", "render_final"],
    "narrado": ["iniciar", "roteiro", "preparar", "mapa", "assets", "animar", "camera", "render_rascunho", "som", "render_final"],
    "corte":   ["iniciar", "roteiro", "preparar", "cortes", "mapa", "assets", "animar", "camera", "render_rascunho", "som", "render_final"],
    "animado": ["iniciar", "roteiro", "preparar", "mapa", "animar", "render_rascunho", "som", "render_final"],
}
FORMATOS = {"horizontal", "vertical", "os_dois"}
STATUS = {"pendente", "em_andamento", "aguardando_aprovacao", "aguardando_usuario", "concluido", "nao_precisa"}
# etapa -> etapas que ficam desatualizadas se ela mudar depois
DEPENDE = {"roteiro": ["preparar", "cortes", "mapa"],
           "preparar":["cortes", "mapa", "animar", "camera", "som"],
           "cortes": ["mapa", "recorte", "animar", "camera", "som"],
           "mapa": ["assets", "recorte", "animar", "camera", "som"],
           "recorte": ["animar"], "animar": ["camera", "som"], "camera": ["som"]}
BLOCOS = ["fonte", "roteiro", "transcricao", "cortes", "mapa", "midia", "assets", "recorte",
          "animacoes", "camera", "render", "sfx", "musica"]


def caminho(pasta): return os.path.join(pasta, "_CLAUDE", "projeto.json")
def ler(pasta):
    with open(caminho(pasta), encoding="utf-8") as f: return json.load(f)
def gravar(pasta, d):
    p = caminho(pasta); tmp = p + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f: json.dump(d, f, ensure_ascii=False, indent=1)
    os.replace(tmp, p)
def agora(): return datetime.datetime.now().isoformat(timespec="seconds")


def init(pasta, canal, tipo, formato, perfil, motor, versao):
    if os.path.exists(caminho(pasta)): sys.exit("projeto.json já existe: nada foi sobrescrito.")
    if tipo not in ETAPAS_TIPO: sys.exit(f"tipo inválido: {tipo} (use {', '.join(ETAPAS_TIPO)})")
    if formato not in FORMATOS: sys.exit(f"formato inválido: {formato} (use {', '.join(sorted(FORMATOS))})")
    os.makedirs(os.path.join(pasta, "_CLAUDE"), exist_ok=True)
    d = {"projeto": {"nome": os.path.basename(os.path.abspath(pasta)), "canal": canal, "tipo": tipo,
                     "formato": formato, "perfil": perfil, "criado": agora()},
         "ferramentas": {"motor": motor, "versao_motor": versao},
         "etapas": {e: {"status": "pendente", "atualizado": None} for e in ETAPAS_TIPO[tipo]},
         "pendencias": []}
    for b in BLOCOS:
        d[b] = {"itens": []} if b in ("mapa", "assets", "animacoes", "sfx") else (
               {"movimentos": []} if b == "camera" else {})
    gravar(pasta, d); print("criado", caminho(pasta))


def status(pasta):
    d = ler(pasta); p = d["projeto"]; f = d["ferramentas"]
    print(f"{p['nome']} · canal {p['canal']} · tipo {p['tipo']} · formato {p['formato']} · "
          f"{f.get('motor')} {f.get('versao_motor')}")
    for e, s in d["etapas"].items():
        print(f"  {e:16} {s['status']:22} {s.get('atualizado') or ''}")
    for e, deps in DEPENDE.items():
        te = d["etapas"].get(e, {}).get("atualizado")
        for x in deps:
            if x not in d["etapas"]: continue
            tx = d["etapas"][x].get("atualizado")
            if te and tx and d["etapas"][x]["status"] == "concluido" and te > tx:
                print(f"  ALERTA: '{e}' mudou depois de '{x}' ser concluída: revisar '{x}'.")
    pend = [q for q in d["pendencias"] if not q.get("resolvida")]
    if pend:
        print("Pendências:"); [print(f"  {q['id']} [{q['etapa']}] {q['texto']}") for q in pend]
    cad = os.path.join(pasta, "_CLAUDE", "aprendizados.md")
    if os.path.exists(cad):
        n = sum(1 for l in open(cad, encoding="utf-8") if l.startswith("- [ ]"))
        print(f"Aprendizados anotados (a aplicar): {n}")
    prox = next((e for e, s in d["etapas"].items() if s["status"] not in ("concluido", "nao_precisa")), None)
    print(f"Próxima etapa: {prox or 'nenhuma (vídeo pronto)'}")


def bloco(pasta, nome, como_json):
    d = ler(pasta); b = d.get(nome)
    if b is None: sys.exit(f"bloco '{nome}' não existe")
    if como_json: print(json.dumps(b, ensure_ascii=False, indent=1)); return
    lista = next((k for k in ("itens", "movimentos") if isinstance(b, dict) and k in b), None)
    if lista:
        print(f"{nome}: {len(b[lista])} {lista}")
        for it in b[lista]:
            print(f"  {it.get('id')}: {it.get('tipo','')} {it.get('inicio','')}–{it.get('fim','')} "
                  f"{it.get('status','')} · {str(it.get('ideia', it.get('texto','')))[:70]}")
        resto = {k: v for k, v in b.items() if k != lista}
        if resto: print("  outros campos:", ", ".join(resto))
    else:
        print(json.dumps(b, ensure_ascii=False, indent=1)[:3000])


def item(pasta, iid):
    d = ler(pasta)
    for b in d.values():
        if isinstance(b, dict):
            for lista in ("itens", "movimentos", "segmentos"):
                for it in b.get(lista, []):
                    if isinstance(it, dict) and it.get("id") == iid:
                        print(json.dumps(it, ensure_ascii=False, indent=1)); return
    sys.exit(f"item '{iid}' não encontrado")


def set_(pasta, cam, valor):
    d = ler(pasta)
    try: v = json.loads(valor)
    except json.JSONDecodeError: v = valor
    alvo = d; partes = cam.split(".")
    for p in partes[:-1]: alvo = alvo.setdefault(p, {})
    alvo[partes[-1]] = v; gravar(pasta, d); print("ok", cam)


def etapa(pasta, arg):
    e, s = arg.split("=", 1)
    d = ler(pasta)
    if e not in d["etapas"] or s not in STATUS: sys.exit(f"etapa ou status inválido: {arg}")
    d["etapas"][e] = {"status": s, "atualizado": agora()}; gravar(pasta, d); print("ok", e, s)


def pendencia(pasta, e, texto):
    d = ler(pasta); n = len(d["pendencias"]) + 1
    d["pendencias"].append({"id": f"p{n:02d}", "etapa": e, "texto": texto, "criada": agora()})
    gravar(pasta, d); print(f"p{n:02d}")


def resolver(pasta, pid):
    d = ler(pasta)
    for q in d["pendencias"]:
        if q["id"] == pid: q["resolvida"] = agora(); gravar(pasta, d); print("ok", pid); return
    sys.exit(f"pendência '{pid}' não encontrada")


if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"): sys.stdout.reconfigure(encoding="utf-8")
    a = sys.argv[1:]
    if len(a) < 2: sys.exit(__doc__)
    pasta, cmd = a[0], a[1]
    if cmd == "init": init(pasta, *a[2:8])
    elif cmd == "status": status(pasta)
    elif cmd == "--item": item(pasta, a[2])
    elif cmd == "--set": set_(pasta, a[2], a[3])
    elif cmd == "--etapa": etapa(pasta, a[2])
    elif cmd == "--pendencia": pendencia(pasta, a[2], a[3])
    elif cmd == "--resolver": resolver(pasta, a[2])
    else: bloco(pasta, cmd, "--json" in a)
