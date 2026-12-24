"""Cenário 3D do estilo contorno-coral: gera os quadros crus que o C++ usa como fundo, frente e meio.
  python -X utf8 tres/roda.py                 todos os quadros (3 processos em paralelo, na placa de vídeo)
  python -X utf8 tres/roda.py 0,48,120        só esses quadros (para as provas)
  python -X utf8 tres/roda.py --saida E:/x    outra pasta para os quadros (padrão: _3d dentro do projeto)
Cada quadro ocupa de 16 a 25 MB: 21 s dão ~10 GB. Depois do vídeo aprovado a pasta _3d pode ser apagada: este comando refaz.
Precisa de Node, Chrome e de three + playwright: rode `npm install` em tres/ uma vez, ou aponte KIT_3D para uma pasta que já os tenha. Testado só no Windows."""
import json, shutil, subprocess, sys, time
from pathlib import Path
raiz = Path(__file__).resolve().parent.parent; a = sys.argv[1:]; saida = raiz / "_3d"
if "--saida" in a: i = a.index("--saida"); saida = Path(a[i + 1]).resolve(); del a[i:i + 2]
p = json.loads((raiz / "plano.json").read_text(encoding="utf-8")); total = round(p["fps"] * max(c["fim"] for c in p["cenas"]))
quadros = [int(x) for x in a[0].split(",")] if a else list(range(total)); saida.mkdir(parents=True, exist_ok=True)
falta = len(quadros) * 25e6 - shutil.disk_usage(saida).free + 5e9
if falta > 0: sys.exit(f"ERRO: falta espaço em {saida.drive}: libere ~{falta / 1e9:.0f} GB ou use --saida em outro disco")
t0 = time.time(); n = min(3, len(quadros)); logs = [saida / f"log{i}.txt" for i in range(n)]
ps = [subprocess.Popen(["node", str(raiz / "tres/renderiza.mjs"), str(saida), ",".join(map(str, quadros[i::n]))], stdout=open(logs[i], "w", encoding="utf-8"), stderr=subprocess.STDOUT) for i in range(n)]
cod = [q.wait() for q in ps]; txt = [l.read_text(encoding="utf-8", errors="replace") for l in logs]
vazios = [q for q in quadros for c in ("fundo", "frente") if not (saida / f"{c}_{q:04d}.rgba").is_file() or (saida / f"{c}_{q:04d}.rgba").stat().st_size != p["largura"] * p["altura"] * 4]
if any(cod) or any("ERRO" in t for t in txt) or vazios: sys.exit("ERRO no 3D. Quadros incompletos: " + str(sorted(set(vazios))[:10]) + "\n" + "\n".join(t[-600:] for t in txt))
# a hora entra no arquivo para o render_cpp.py perceber que o cenário mudou e não reaproveitar cena velha
(raiz / "biblioteca/pasta3d.hpp").write_text(f'// Gerado por tres/roda.py em {time.strftime("%d/%m/%Y %H:%M:%S")}\n#pragma once\n#define PASTA3D "{saida.as_posix()}"\n', encoding="utf-8")
print(f"{len(quadros)} quadros 3D em {time.time() - t0:.0f} s  ->  {saida}")
