# Refina uma arte de capa (SEM texto) no gerador de imagem do Codex local (gpt-image), mantendo a composição.
# O texto da capa é sempre colado depois, localmente (o gerador erra letra e acento).
# uso: python codex_refinar.py <arte.png> <saida.png> ["nota extra sobre a imagem"]
# Precisa do Codex CLI logado (codex login) com o recurso image_generation ligado (codex features list).
import os, subprocess, sys, shutil, time
from pathlib import Path

ent, sai = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(); nota = sys.argv[3] if len(sys.argv) > 3 else ""
sai.parent.mkdir(parents=True, exist_ok=True)
PROMPT = f"""Use your image generation tool to make a refined, higher quality version of the attached image.
It is the background art of a YouTube thumbnail made from real gameplay frames of the video game GTA 6 (a 3:2 canvas).
Keep EXACTLY the same composition: same framing, camera angle, subjects, their positions, sizes and silhouettes, same colors and mood,
so it can be overlaid pixel by pixel on the original. Improve only: sharpness and fine detail, cinematic lighting and contrast,
volumetric light, clean noise and compression artifacts, a polished professional thumbnail look.
Do NOT add text, letters, numbers, logos, watermarks, UI, frames or borders. Do NOT add or remove objects or people. Do not change faces.
{nota}
Output a 3:2 landscape image (1536x1024). Save the final PNG to exactly this path: {sai}
When it is saved, answer only with the path."""
cmd = [shutil.which("codex") or "codex", "exec", "--skip-git-repo-check", "--sandbox", "workspace-write", "-C", str(sai.parent), "-i", str(ent), "-"]
t0 = time.time()
r = subprocess.run(cmd, input=PROMPT, capture_output=True, text=True, encoding="utf-8", errors="replace")
(sai.parent / f"{sai.stem}_codex.log").write_text(r.stdout + "\n---\n" + r.stderr, encoding="utf-8")
print(("ok" if sai.exists() else "FALHOU"), sai, f"{time.time() - t0:.0f}s")
sys.exit(0 if sai.exists() else 1)
