# Recorte de pessoa + cadeira para video rosto: RVM (pessoa) + SAM 2.1 small (cadeira), escolhido pelo usuário em 17/12/2026.
# Uso: python recortar_rvm_sam.py <video> <rastreio.json> <saida_dir> <tmp_dir> <nome> <ini> <fim> [versao]
# Saida: <nome>_frente_<v>.webm (VP9 com alfa, 1920x1080, 30 fps), <nome>_alfa_<v>.mp4 (mascara cinza), <nome>_info_<v>.json
import sys, os, json, time, shutil, subprocess, numpy as np, torch, torch.nn.functional as F
from scipy import ndimage as nd
from PIL import Image
from pathlib import Path as _P
MODELOS = _P(__file__).resolve().parent.parent / "modelos"
RVM = str(MODELOS / "rvm")
sys.path.insert(0, RVM + "/repo/RobustVideoMatting-master")
from model import MattingNetwork
from sam2.build_sam import build_sam2_video_predictor

VID, RAS, OUT, TMP, NOME = sys.argv[1:6]
INI, FIM = float(sys.argv[6]), float(sys.argv[7]); V = sys.argv[8] if len(sys.argv) > 8 else "v01"
W, H, dev, PRE, FPS = 1920, 1080, "cuda", 1.0, 30
os.makedirs(OUT, exist_ok=True); t0 = time.time()

def ler(ini, dur):
    b = subprocess.run(["ffmpeg", "-v", "error", "-ss", str(max(ini, 0)), "-t", str(dur), "-i", VID, "-an", "-vf", f"fps={FPS}",
                        "-f", "rawvideo", "-pix_fmt", "rgb24", "-"], stdout=subprocess.PIPE).stdout
    return np.frombuffer(b, np.uint8).reshape(-1, H, W, 3)
def box(x, r): return F.avg_pool2d(F.pad(x, (r,) * 4, mode="reflect"), 2 * r + 1, 1)
def guided(I, p, r, e):
    mI, mp = box(I, r), box(p, r)
    a = (box(I * p, r) - mI * mp) / (box(I * I, r) - mI * mI + e); b = mp - a * mI
    return box(a, r) * I + box(b, r)

fr = ler(INI - PRE, FIM - INI + PRE); n0 = int(round(PRE * FPS))
# 1) RVM com 1 s de aquecimento
rvm = MattingNetwork("mobilenetv3").eval().to(dev)
rvm.load_state_dict(torch.load(RVM + "/rvm_mobilenetv3.pth", map_location=dev))
rec = [None] * 4; A = []
with torch.no_grad():
    for i in range(len(fr)):
        x = torch.from_numpy(fr[i]).to(dev).permute(2, 0, 1)[None].float() / 255
        _, pha, *rec = rvm(x, *rec, downsample_ratio=0.25)
        if i >= n0: A.append(pha[0, 0].half())
A = torch.stack(A); fr = fr[n0:]; N = len(fr)
del rvm; torch.cuda.empty_cache()
# 2) SAM 2: cadeira, cliques no encosto dos dois lados da cabeca (pelo rastreio do rosto), negativo no rosto
ras = json.load(open(RAS, encoding="utf-8"))["amostras"]
a = min(ras, key=lambda a: abs(a["t"] - INI))["rosto"]; x0, y0, x1, y1 = a["caixa"]
cx, w = (x0 + x1) / 2 * 960, (x1 - x0) * 960
pts = np.array([[cx - w * .66, y0 * 540 + 60], [cx + w * .66, y0 * 540 + 60], [cx, (y0 + y1) / 2 * 540]], np.float32)
d = f"{TMP}/{NOME}"; shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
for i in range(N): Image.fromarray(fr[i]).resize((960, 540), Image.BILINEAR).save(f"{d}/{i:05d}.jpg", quality=92)
sam = build_sam2_video_predictor("configs/sam2.1/sam2.1_hiera_s.yaml", str(MODELOS / "sam2" / "sam2.1_hiera_small.pt"), device=dev)
CH = torch.zeros(N, 540, 960, device=dev)
with torch.inference_mode(), torch.autocast("cuda", dtype=torch.bfloat16):
    st = sam.init_state(video_path=d)
    sam.add_new_points_or_box(st, frame_idx=0, obj_id=1, points=pts, labels=np.array([1, 1, 0], np.int32))
    for fi, ids, lg in sam.propagate_in_video(st): CH[fi] = (lg[0, 0] > 0).float()
del sam, st; torch.cuda.empty_cache(); shutil.rmtree(d, ignore_errors=True)
# placa do quarto vazio (fonte.quarto_vazio do projeto): veto de fundo claro que o RVM pega entre os dedos borrados
PJ = json.load(open(os.path.join(os.path.dirname(RAS), "..", "projeto.json"), encoding="utf-8"))
qv = PJ.get("fonte", {}).get("quarto_vazio"); PL = None
if qv and qv[1] - qv[0] > 3:
    b = subprocess.run(["ffmpeg", "-v", "error", "-ss", str(qv[0] + 1), "-t", str(qv[1] - qv[0] - 1.5), "-i", VID, "-an", "-vf", "fps=4",
                        "-f", "rawvideo", "-pix_fmt", "rgb24", "-"], stdout=subprocess.PIPE).stdout
    PL = torch.from_numpy(np.median(np.frombuffer(b, np.uint8).reshape(-1, H, W, 3), 0).astype(np.float32) / 255).to(dev).permute(2, 0, 1)
REF = (slice(0, 180), slice(660, 960))  # alto da parede/poster: casar a exposicao da camera com a placa
# 3) juntar: pessoa (RVM) + cadeira suave; fecha o fio cabeca/encosto e os furos pequenos (entre os dedos, sobre a cadeira)
M = []; furos = 0
for i in range(N):
    G = (torch.from_numpy(fr[i]).to(dev).permute(2, 0, 1).float() / 255 * torch.tensor([.3, .59, .11], device=dev).view(3, 1, 1)).sum(0)[None, None]
    p = F.interpolate(CH[i][None, None], (H, W), mode="bilinear")
    u = torch.maximum((A[i].float() > .5).float()[None, None], (p > .5).float())
    k = 25; u = -F.max_pool2d(-F.max_pool2d(u, k, 1, k // 2), k, 1, k // 2)
    perto = (F.max_pool2d(p, 41, 1, 20) > .5).float()
    ub = u[0, 0].bool().cpu().numpy(); lb, n = nd.label(~ub)
    if n:
        q = nd.sum(~ub, lb, range(1, n + 1)); Lm = nd.mean(G[0, 0].cpu().numpy(), lb, range(1, n + 1))
        pq = [k2 + 1 for k2 in range(n) if q[k2] < 6000 and lb[0, 0] != k2 + 1 and Lm[k2] < .25]  # so furo escuro (cadeira), nunca parede clara
        if pq: furos += len(pq); u = torch.maximum(u, torch.from_numpy(np.isin(lb, pq)).to(dev).float()[None, None])
    escuro = ((.32 - G) / .08).clamp(0, 1)  # o fechamento so preenche o que e escuro (cabelo/encosto), nunca parede clara
    p = torch.maximum(p, u * perto) * escuro  # cadeira e fechamento: so pixel escuro (a cadeira e preta); a pessoa vem do RVM
    c = guided(G, p, 6, 1e-3)[0, 0].clamp(0, 1)
    m = torch.maximum(A[i].float(), c)
    if PL is not None:
        x = torch.from_numpy(fr[i]).to(dev).permute(2, 0, 1).float() / 255
        g = (x[:, REF[0], REF[1]].mean((1, 2)) / (PL[:, REF[0], REF[1]].mean((1, 2)) + 1e-4)).view(3, 1, 1)
        dif = box((x - PL * g).abs().amax(0, keepdim=True)[None], 1)[0, 0]
        veto = ((.09 - dif) / .04).clamp(0, 1) * ((G[0, 0] - .45) / .1).clamp(0, 1)
        m = m * (1 - box(veto[None, None], 2)[0, 0])
    mb = (m > .5).cpu().numpy(); lb, n = nd.label(~mb)  # furo escuro que sobrou na mascara final (cadeira sob a mao)
    if n:
        q = nd.sum(~mb, lb, range(1, n + 1)); Lm = nd.mean(G[0, 0].cpu().numpy(), lb, range(1, n + 1))
        pq = [k2 + 1 for k2 in range(n) if q[k2] < 6000 and lb[0, 0] != k2 + 1 and Lm[k2] < .25]
        if pq: furos += len(pq); h = torch.from_numpy(np.isin(lb, pq)).to(dev).float(); m = torch.maximum(m, box(h[None, None], 2)[0, 0])
    M.append(m)
M = torch.stack(M)
# 4) estabilidade: media centrada de 3 quadros, exceto onde mexe rapido (sem rastro)
P = torch.cat([M[:1], M, M[-1:]]); S = P[:-2] * .25 + P[1:-1] * .5 + P[2:] * .25
M = torch.where((P[2:] - P[:-2]).abs() > .25, M, S).clamp(0, 1)
al = (M * 255 + .5).byte().cpu().numpy()
np.save(f"{TMP}/{NOME}_alfa.npy", al)
# 5) gravar frente com alfa (VP9) e mascara
enc = lambda a, pix, out: subprocess.Popen(["ffmpeg", "-v", "error", "-y", "-f", "rawvideo", "-pix_fmt", pix, "-s", f"{W}x{H}", "-r", str(FPS), "-i", "-"] + a + [out], stdin=subprocess.PIPE)
ef = enc(["-c:v", "libvpx-vp9", "-pix_fmt", "yuva420p", "-crf", "16", "-b:v", "0", "-g", "30", "-row-mt", "1", "-auto-alt-ref", "0"], "rgba", f"{OUT}/{NOME}_frente_{V}.webm")
em = enc(["-c:v", "libx264", "-crf", "12", "-pix_fmt", "yuv420p"], "gray", f"{OUT}/{NOME}_alfa_{V}.mp4")
def blur(x, r):  # caixa grande barata: reduz, borra, volta
    s = F.interpolate(x[None], (H // 4, W // 4), mode="area")
    s = torch.cat([box(s[:, k:k + 1], r) for k in range(s.shape[1])], 1)
    return F.interpolate(s, (H, W), mode="bilinear")[0]
for i in range(N):
    # descontaminar: na borda semitransparente (dedos borrados sobre a parede clara) a cor vem da pessoa opaca vizinha
    x = torch.from_numpy(fr[i]).to(dev).permute(2, 0, 1).float() / 255; a = M[i][None]
    core = (a > .95).float(); est = blur(x * core, 4) / (blur(core, 4) + 1e-3)
    k = ((a - .6) / .35).clamp(0, 1); f = torch.where(blur(core, 4) > .02, est * (1 - k) + x * k, x)
    f = (f.clamp(0, 1) * 255 + .5).byte().permute(1, 2, 0).cpu().numpy()
    ef.stdin.write(np.concatenate([f, al[i][..., None]], 2).tobytes()); em.stdin.write(al[i].tobytes())
for e in (ef, em): e.stdin.close(); e.wait()
info = {"metodo": "RVM mobilenetv3 (pessoa, 1 s de aquecimento, downsample 0.25) + SAM 2.1 small (cadeira) + fechamento 25 px + filtro guiado + media de 3 quadros + veto da placa do quarto vazio + furos escuros fechados + descontaminacao de cor na borda",
        "fonte_s": INI, "fonte_e": FIM, "quadros": N, "fps": FPS, "furos_fechados": furos, "pontos_sam_960": pts.tolist(),
        "segundos": round(time.time() - t0, 1), "s_por_s": round((time.time() - t0) / (FIM - INI), 1)}
json.dump(info, open(f"{OUT}/{NOME}_info_{V}.json", "w"), indent=1); print(json.dumps(info))
