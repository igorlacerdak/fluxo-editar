r"""Limpa a narração montada sem mudar os tempos (vozes.md): tudo o que fica fora das palavras (respiração, estalos,
bolhas soltas do OmniVoice nas pontas das tomadas, 20-200 ms, até -7 dB) vira silêncio com fades curtos.
Ordem: voz_montar.py -> transcrever.py -> voz_limpar.py. Base: A05 (18/12), depois do usuário ouvir "respiração" nas pontas.
uso: python -I voz_limpar.py <narracao_montada.wav> <palavras.json> <narracao_final.wav> [--relatorio r.json]
Relatório (padrão: limpeza_<saída>.json ao lado da saída): pedaços silenciados (ruído fora da fala, pelo WhisperX, não
pelo Whisper medium) e trechos com voz fora das palavras mantidos (fala que o WhisperX não alinhou: conferir). Não sobrescreve.
Palavras (WhisperX): s/e por palavra. A borda de cada palavra é ajustada pela energia: estende enquanto o som
continua forte (> -42 dBFS sem buraco), para não comer o 's' final nem o ataque da primeira sílaba.
Som fora das palavras: > -55 dBFS por >= 20 ms -> silenciado (piso -90 dBFS), fades de 12 ms."""
import sys, json, numpy as np, soundfile as sf
import os
ent, pal, sai = sys.argv[1:4]
rel = sys.argv[sys.argv.index("--relatorio") + 1] if "--relatorio" in sys.argv else os.path.join(os.path.dirname(os.path.abspath(sai)), "limpeza_" + os.path.splitext(os.path.basename(sai))[0] + ".json")
for x in (sai, rel):
    if os.path.exists(x): sys.exit(f"já existe: {x}")
y, sr = sf.read(ent, dtype="float32"); assert y.ndim == 1
W = json.load(open(pal, encoding="utf-8")); W = W.get("palavras", W) if isinstance(W, dict) else W
h = int(0.005 * sr); n = len(y) // h
db = 20 * np.log10(np.sqrt((y[:n * h].reshape(n, h) ** 2).mean(1)) + 1e-9)
fala = np.zeros(n, bool)
for w in W:
    a, b = int(w["s"] / 0.005), int(w["e"] / 0.005)
    a = max(0, a - 6); b = min(n, b + 8)          # folga: 30 ms antes, 40 ms depois
    while a > 0 and db[a - 1] > -42 and db[max(0, a - 3):a].min() > -42: a -= 1   # ataque que o WhisperX não pegou
    while b < n and db[b] > -42 and db[b:min(n, b + 3)].min() > -42: b += 1          # cauda (s, x, vogal longa)
    fala[a:b] = True
# números: o WhisperX alinha mal ("4", "1899", "2004"): do fim da palavra anterior ao começo da seguinte é fala
for i, w in enumerate(W):
    if any(c.isdigit() for c in w["w"]):
        a = int((W[i - 1]["e"] if i else w["s"] - 0.3) / 0.005); b = int((W[i + 1]["s"] if i + 1 < len(W) else w["e"] + 0.3) / 0.005)
        fala[max(0, a):min(n, b)] = True
# junta buracos de fala menores que 60 ms (entre palavras ligadas)
k = 0
while k < n:
    if not fala[k]:
        j = k
        while j < n and not fala[j]: j += 1
        if 0 < k and j < n and (j - k) * 0.005 < 0.06: fala[k:j] = True
        k = j
    else: k += 1
# som fora das palavras com voz (tom) e >= 80 ms é fala que o WhisperX não alinhou: fica
import librosa
mantidos = []; k = 0
while k < n:
    if not fala[k] and db[k] > -55:
        j = k
        while j < n and not fala[j] and db[j] > -55: j += 1
        if (j - k) * 0.005 >= 0.08:
            seg = librosa.resample(y[k * h:j * h], orig_sr=sr, target_sr=16000)
            _, vo, _ = librosa.pyin(np.pad(seg, 800), fmin=70, fmax=400, sr=16000, frame_length=1024, hop_length=160)
            if np.nanmean(vo[5:-5]) > 0.5:
                fala[k:j] = True; mantidos.append(dict(ini=round(k * 0.005, 3), fim=round(j * 0.005, 3), pico_db=round(float(db[k:j].max()), 1)))
        k = j
    else: k += 1
# ganho: 1 na fala, 0 fora, com fades de 12 ms
g = np.repeat(fala.astype(np.float32), h); g = np.concatenate([g, np.ones(len(y) - len(g), np.float32) * g[-1]])
f = int(0.012 * sr); ker = np.ones(f, np.float32) / f
g = np.clip(np.convolve(g, ker, "same"), 0, 1)
# o que vai ser tirado (para o relatório)
tirado = []; k = 0; fora = (~fala) & (db > -55)
while k < n:
    if fora[k]:
        j = k
        while j < n and fora[j]: j += 1
        if j - k >= 8: tirado.append(dict(ini=round(k * 0.005, 3), fim=round(j * 0.005, 3), pico_db=round(float(db[k:j].max()), 1)))
        k = j
    else: k += 1
# estalo no ataque: depois de silêncio (>= 120 ms), a primeira sílaba entra com rampa de 5 ms, 5 ms antes do 1o som
ataques = 0; k = 1
while k < n:
    if fala[k] and not fala[k - 1]:
        j = k - 1
        while j > 0 and not fala[j]: j -= 1
        if (k - j) * 0.005 >= 0.12 or j == 0:
            i0 = k * h; seg = np.abs(y[i0:i0 + int(0.12 * sr)]); lim = 10 ** (-40 / 20)
            ac = np.where(seg > lim)[0]
            if len(ac):
                # 20/12 (A07): rampa de 5 ms começando 5 ms antes do 1o som; a de 25 ms comia a explosão do P/T/K ("Peça" -> "Essa")
                a0 = max(i0, i0 + ac[0] - int(0.005 * sr)); r = int(0.005 * sr)
                g[i0:a0] = 0; g[a0:a0 + r] *= (0.5 - 0.5 * np.cos(np.linspace(0, np.pi, len(g[a0:a0 + r])))).astype(np.float32); ataques += 1
    k += 1
print(f"{ataques} ataques suavizados")
piso = np.random.default_rng(3).standard_normal(len(y)).astype(np.float32) * 10 ** (-90 / 20)
z = y * g + piso * (1 - g)
sf.write(sai, z, sr, subtype="PCM_16")
if rel: json.dump(dict(entrada=ent, tirados=tirado, mantidos_voz=mantidos), open(rel, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
print(f"{len(mantidos)} trechos com voz fora das palavras mantidos; {len(tirado)} pedaços fora da fala silenciados; {sum(1 for t in tirado if t['pico_db'] > -35)} fortes (> -35 dB)")
