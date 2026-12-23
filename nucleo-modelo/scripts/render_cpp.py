#!/usr/bin/env python3
r"""Motor de animação em C++ (ed-animar, ed-render): compila cada cena, renderiza em todos os núcleos e junta com o FFmpeg.

  render_cpp.py verificar                                  compilador, FFmpeg e núcleos
  render_cpp.py nova <pasta>                               projeto com uma cena de exemplo
  render_cpp.py prova <pasta> <cena>:<s>[,<s>...] ...      quadros soltos numa folha só (segundos da cena)
  render_cpp.py comparar <pasta> <cena>:<s> <referencia>   nosso quadro ao lado da referência (imagem)
  render_cpp.py rascunho <pasta> [--so cn02,cn05]          metade do tamanho
  render_cpp.py final <pasta> [--so ...] [--borrao 4]      tamanho cheio (borrao = desfoque de movimento)

<pasta>: plano.json + cenas\<id>.cpp + biblioteca\*.hpp (personagens e objetos aprovados).
plano.json: {"largura":1080,"altura":1920,"fps":30,"audio":"opcional.wav","palavras":"opcional palavras.json",
             "alfa":false,"cenas":[{"id":"cn01","ini":0,"fim":3.2}, ...]}   tempos em segundos do vídeo
Só refaz a cena que mudou (código dela, biblioteca, motor, tempos ou modo). "alfa": true grava cada cena em ProRes 4444
com transparência, para entrar por cima de HyperFrames/Remotion, e não junta. Nunca sobrescreve um vídeo junto (_v01, _v02...).
Só biblioteca padrão do Python.
"""
import argparse, concurrent.futures as cf, hashlib, json, os, re, shutil, subprocess, sys, tempfile, time
from pathlib import Path

AQUI = Path(__file__).resolve().parent
MOTOR = next((p for p in (AQUI / "motor", AQUI.parent / "motor-cpp" / "motor") if p.is_dir()), AQUI / "motor")
JANELA = {"creationflags": subprocess.CREATE_NO_WINDOW} if os.name == "nt" else {}

EXEMPLO = '''#include "motor.hpp"

void cena(Quadro& q) {
  Tela& T = q.tela; float t = q.t;
  T.tudo(degrade({0, 0}, {0, q.H}, hex(0x2b3a67), hex(0xf2a65a)));
  Trilha x{300, 20, {{.2f, 1.2f, 300, suave}}};
  T.toon(circulo({x(t), 960}, 180 * mola(t / .7f, .12f)), hex(0xffd23f), hex(0xe8a317), {-40, -40}, 14);
}
CENA(cena)
'''


def erro(m): sys.exit("ERRO: " + m)


def compilador():
    for n in (os.environ.get("CXX"), "g++", "clang++"):
        if n and shutil.which(n): return shutil.which(n)
    base = Path(os.environ.get("LOCALAPPDATA", "")) / "Microsoft/WinGet/Packages"   # winget instala, mas o terminal aberto não vê
    achou = sorted(base.glob("BrechtSanders.WinLibs*/mingw64/bin/g++.exe")) if os.name == "nt" else []
    if achou: return str(achou[-1])
    erro("sem compilador de C++. Windows: winget install BrechtSanders.WinLibs.POSIX.UCRT | Mac: xcode-select --install | Linux: pacote g++")


def ambiente(cxx):
    e = dict(os.environ); e["PATH"] = str(Path(cxx).parent) + os.pathsep + e.get("PATH", ""); return e


def le_plano(pasta):
    arq = pasta / "plano.json"
    if not arq.exists(): erro(f"não achei {arq}")
    p = json.loads(arq.read_text(encoding="utf-8")); fps = float(p.get("fps", 30)); fim_ant = None; ids = set()
    for c in p["cenas"]:
        if not re.fullmatch(r"[\w-]+", c["id"]) or c["id"] in ids: erro(f"id de cena inválido ou repetido: {c['id']}")
        ids.add(c["id"])
        # quadro pelo tempo do vídeo inteiro: o arredondamento não acumula de uma cena para a outra
        c["q0"], c["q1"] = round(c["ini"] * fps), round(c["fim"] * fps); c["n"] = c["q1"] - c["q0"]
        if c["n"] < 1: erro(f"{c['id']}: duração zero")
        if not p.get("alfa") and fim_ant is not None and c["q0"] != fim_ant: erro(f"{c['id']}: buraco ou sobreposição com a cena anterior (quadro {fim_ant} × {c['q0']})")
        fim_ant = c["q1"]
        if not (pasta / "cenas" / f"{c['id']}.cpp").exists(): erro(f"falta cenas/{c['id']}.cpp")
    p["fps"] = fps; p.setdefault("largura", 1080); p.setdefault("altura", 1920)
    return p


def palavras(pasta, plano):
    if not plano.get("palavras"): return []
    d = json.loads((pasta / plano["palavras"]).read_text(encoding="utf-8")); d = d if isinstance(d, list) else d.get("palavras") or d.get("words")
    def v(w, *k): return next(w[x] for x in k if x in w)
    return [(re.sub(r"[^\w-]", "", str(v(w, "w", "word", "palavra"))).lower(), float(v(w, "s", "start", "ini")), float(v(w, "e", "end", "fim"))) for w in d]


def compila(pasta, cena, ws, cxx):
    """Compila só se algo mudou. Devolve (programa, impressão digital)."""
    build = pasta / "_build"; build.mkdir(exist_ok=True); ini, fim = cena["ini"], cena["fim"]
    linhas = "".join(f'  {{{json.dumps(w, ensure_ascii=False)}, {s - ini:.3f}f, {e - ini:.3f}f}},\n' for w, s, e in ws if ini - .05 <= s < fim)
    tempos = "inline const std::vector<Palavra> PALAVRAS{\n" + linhas + "};\n"
    fonte = pasta / "cenas" / f"{cena['id']}.cpp"; h = hashlib.sha256(tempos.encode() + cxx.encode() + b"pilha-ok")
    for f in [fonte, *sorted((pasta / "biblioteca").glob("**/*.hpp")), *sorted(MOTOR.glob("*.hpp"))]: h.update(f.name.encode() + f.read_bytes())
    dig = h.hexdigest()[:12]; exe = build / f"{cena['id']}_{dig}.exe"
    if exe.exists(): return exe, dig
    tmp = build / f"{cena['id']}_tempos.hpp"; tmp.write_text(tempos, encoding="utf-8")
    parcial = exe.with_suffix(".parcial.exe")
    # -O3 + instruções desta máquina: é aqui que está a maior parte da velocidade
    # GCC no Windows alinha a pilha em 16 bytes e grava AVX como se fossem 32: cai de vez em quando. A 2ª opção evita isso.
    win = ["-static", *([] if "clang" in Path(cxx).name else ["-Wa,-muse-unaligned-vector-move"])] if os.name == "nt" else []
    r = subprocess.run([cxx, "-std=c++20", "-O3", "-march=native", "-ffast-math", *win, "-pthread", f'-DTEMPOS="{tmp.name}"', "-I", str(build), "-I", str(MOTOR), "-I", str(pasta / "biblioteca"), str(fonte), "-o", str(parcial)],
                       capture_output=True, text=True, encoding="utf-8", errors="replace", env=ambiente(cxx), **JANELA)
    if r.returncode: erro(f"{cena['id']} não compilou:\n" + "\n".join(r.stderr.splitlines()[:25]))
    os.replace(parcial, exe)
    for velho in build.glob(f"{cena['id']}_*.exe"):
        if velho != exe and re.fullmatch(re.escape(cena["id"]) + r"_[0-9a-f]{12}\.exe", velho.name):
            try: velho.unlink()
            except OSError: pass
    return exe, dig


def compila_todas(pasta, plano, cenas):
    cxx = compilador(); ws = palavras(pasta, plano)
    with cf.ThreadPoolExecutor(max(1, min(4, os.cpu_count() or 1))) as ex:
        return dict(zip([c["id"] for c in cenas], ex.map(lambda c: compila(pasta, c, ws, cxx), cenas)))


def canaliza(exe, args, ff, pasta):
    """Programa da cena -> FFmpeg, conferindo os dois lados."""
    with tempfile.TemporaryFile() as e1, tempfile.TemporaryFile() as e2:
        a = subprocess.Popen([str(exe), *args], stdout=subprocess.PIPE, stderr=e1, cwd=pasta, **JANELA)
        b = subprocess.Popen(ff, stdin=a.stdout, stderr=e2, cwd=pasta, **JANELA); a.stdout.close(); rb, ra = b.wait(), a.wait()
        if ra or rb: e1.seek(0); e2.seek(0); erro((e1.read() + b"\n" + e2.read()).decode("utf-8", "replace").strip()[-1500:] or f"códigos {ra}/{rb}" + (" (a cena acessou memória inválida: índice fora da lista?)" if ra in (3221225477, -11) else ""))


def tamanho(plano, esc): return tuple(int(plano[k] * esc + .5) // 2 * 2 for k in ("largura", "altura"))


def base_args(plano, cena, esc, borrao=1, alfa=False):
    return ["--w", str(plano["largura"]), "--h", str(plano["altura"]), "--fps", repr(plano["fps"]), "--total", str(cena["n"]), "--escala", str(esc), "--borrao", str(borrao), "--alfa", "1" if alfa else "0"]


def acha(plano, i): return next((c for c in plano["cenas"] if c["id"] == i), None) or erro(f"cena {i} não está no plano")


def prova(pasta, pedidos, saida=None, esc=.5):
    plano = le_plano(pasta); alvo = {}
    for p in pedidos:
        i, ts = p.split(":"); c = acha(plano, i); alvo.setdefault(i, []).extend(min(c["n"] - 1, max(0, round(float(x.replace(",", ".")) * plano["fps"]))) for x in ts.split(","))
    ex = compila_todas(pasta, plano, [acha(plano, i) for i in alvo]); w, h = tamanho(plano, esc); d = pasta / "_provas"; d.mkdir(exist_ok=True); tmp = Path(tempfile.mkdtemp(dir=d))
    n = 0
    for i, qs in alvo.items():
        canaliza(ex[i][0], base_args(plano, acha(plano, i), esc) + ["--quadros", ",".join(map(str, qs))],
                 ["ffmpeg", "-v", "error", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", f"{w}x{h}", "-i", "-", "-start_number", str(n), str(tmp / "%04d.png")], pasta); n += len(qs)
    out = Path(saida) if saida else d / f"prova_{time.strftime('%H%M%S')}.png"; col = min(n, 6 if h > w else 3); lin = -(-n // col)
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(tmp / "%04d.png"), "-vf", f"tile={col}x{lin}:padding=8:color=0x808080", "-frames:v", "1", str(out)], check=True, **JANELA)
    shutil.rmtree(tmp); print(out); return out


def comparar(pasta, pedido, ref):
    if "," in pedido: erro("compare um quadro por vez")
    d = pasta / "_provas"; d.mkdir(exist_ok=True); nosso = prova(pasta, [pedido], d / "_nosso.png", 1); out = d / f"comparacao_{time.strftime('%H%M%S')}.png"
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(Path(ref).resolve()), "-i", str(nosso), "-filter_complex", "[0]scale=-2:960[a];[1]scale=-2:960[b];[a][b]hstack", "-frames:v", "1", str(out)], check=True, **JANELA)
    print("referência à esquerda, nosso à direita:", out)


def render(pasta, modo, so, borrao):
    plano = le_plano(pasta); alfa = bool(plano.get("alfa")); esc = .5 if modo == "rascunho" else 1; w, h = tamanho(plano, esc); cenas = plano["cenas"]
    pedidas = [acha(plano, i) for i in so.split(",")] if so else cenas; t0 = time.time(); ex = compila_todas(pasta, plano, pedidas); print(f"compilado em {time.time() - t0:.1f} s", flush=True)
    d = pasta / "_cenas"; d.mkdir(exist_ok=True); ext = "mov" if alfa else "mp4"; pronto = {}
    for c in pedidas:                             # uma cena por vez: cada uma já usa todos os núcleos
        exe, dig = ex[c["id"]]; chave = hashlib.sha256(f"{dig}|{w}x{h}|{plano['fps']}|{c['n']}|{borrao}|{alfa}".encode()).hexdigest()[:10]
        out = d / f"{c['id']}_{modo}_{chave}.{ext}"; pronto[c["id"]] = out
        if out.exists(): print(f"{c['id']}: sem mudança", flush=True); continue
        parcial = out.with_name(out.stem + ".parcial." + ext); t1 = time.time()
        cod = ["-c:v", "prores_ks", "-profile:v", "4444", "-pix_fmt", "yuva444p10le"] if alfa else ["-vf", "scale=out_color_matrix=bt709:out_range=tv", "-c:v", "libx264", "-preset", "veryfast" if modo == "rascunho" else "slow", "-crf", "23" if modo == "rascunho" else "16", "-pix_fmt", "yuv420p", "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709"]
        canaliza(exe, base_args(plano, c, esc, borrao, alfa), ["ffmpeg", "-v", "error", "-y", "-f", "rawvideo", "-pix_fmt", "rgba" if alfa else "rgb24", "-s", f"{w}x{h}", "-r", repr(plano["fps"]), "-i", "-", *cod, str(parcial)], pasta)
        os.replace(parcial, out); print(f"{c['id']}: {c['n']} quadros em {time.time() - t1:.1f} s", flush=True)
    if so or alfa: print("\n".join(str(p) for p in pronto.values())); return
    v = 1
    while (out := pasta / f"{pasta.resolve().name}_{modo}_v{v:02d}.mp4").exists(): v += 1
    lista = d / "_lista.txt"; lista.write_text("".join(f"file '{p.name}'\n" for p in pronto.values()), encoding="utf-8")
    # as cenas saem do mesmo codificador com os mesmos ajustes: juntar sem recodificar é seguro aqui
    som = ["-i", str((pasta / plano["audio"]).resolve())] if plano.get("audio") else []; dur = (cenas[-1]["q1"] - cenas[0]["q0"]) / plano["fps"]
    subprocess.run(["ffmpeg", "-v", "error", "-n", "-f", "concat", "-safe", "0", "-i", str(lista), *(["-ss", str(cenas[0]["ini"])] if som else []), *som, "-map", "0:v", *(["-map", "1:a", "-c:a", "aac", "-b:a", "192k", "-ar", "48000", "-af", "apad"] if som else []), "-c:v", "copy", "-t", f"{dur:.4f}", "-movflags", "+faststart", str(out)], check=True, **JANELA)
    q = int(subprocess.run(["ffprobe", "-v", "error", "-count_packets", "-select_streams", "v", "-show_entries", "stream=nb_read_packets", "-of", "csv=p=0", str(out)], capture_output=True, text=True, **JANELA).stdout.strip().strip(",") or 0); esp = sum(c["n"] for c in cenas)
    print(f"{out}  |  {q} quadros" + ("" if q == esp else f"  ATENÇÃO: esperava {esp}") + f"  |  total {time.time() - t0:.1f} s")
    if q != esp: sys.exit(1)


def main():
    sys.stdout.reconfigure(encoding="utf-8"); sys.stderr.reconfigure(encoding="utf-8")
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); s = a.add_subparsers(dest="c", required=True)
    s.add_parser("verificar"); s.add_parser("nova").add_argument("pasta")
    p = s.add_parser("prova"); p.add_argument("pasta"); p.add_argument("quadros", nargs="+")
    p = s.add_parser("comparar"); p.add_argument("pasta"); p.add_argument("quadro"); p.add_argument("referencia")
    for m in ("rascunho", "final"): p = s.add_parser(m); p.add_argument("pasta"); p.add_argument("--so"); p.add_argument("--borrao", type=int, default=1)
    o = a.parse_args()
    if o.c == "verificar":
        cxx = compilador(); print(cxx); print(subprocess.run([cxx, "--version"], capture_output=True, text=True, env=ambiente(cxx), **JANELA).stdout.splitlines()[0]); print("FFmpeg:", shutil.which("ffmpeg") or "FALTA"); print("núcleos:", os.cpu_count(), "| motor:", MOTOR); return
    pasta = Path(o.pasta).resolve()
    if o.c == "nova":
        if (pasta / "plano.json").exists(): erro("já existe um projeto aí")
        (pasta / "cenas").mkdir(parents=True, exist_ok=True); (pasta / "biblioteca").mkdir(exist_ok=True); (pasta / "cenas/cn01.cpp").write_text(EXEMPLO, encoding="utf-8")
        (pasta / "plano.json").write_text(json.dumps({"largura": 1080, "altura": 1920, "fps": 30, "cenas": [{"id": "cn01", "ini": 0, "fim": 2}]}, indent=1), encoding="utf-8"); print(pasta)
    elif o.c == "prova": prova(pasta, o.quadros)
    elif o.c == "comparar": comparar(pasta, o.quadro, o.referencia)
    else: render(pasta, o.c, o.so, o.borrao)


if __name__ == "__main__": main()
