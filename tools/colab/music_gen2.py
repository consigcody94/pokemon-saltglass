# Runs on the Colab T4: MusicGen (Hugging Face) -> WAV -> basic-pitch -> MIDI. PyPI + HF Hub only.
import subprocess, sys, os, json
def sh(c):
    r = subprocess.run(c, shell=True, capture_output=True, text=True); print(r.stdout[-600:], r.stderr[-400:])
sh("pip install -q --no-deps basic-pitch 2>&1 | tail -2")
sh("pip install -q onnxruntime resampy librosa mir_eval pretty_midi scipy 2>&1 | tail -2")
import basic_pitch; print("basic_pitch ok")
import torch, scipy.io.wavfile as wav
from transformers import AutoProcessor, MusicgenForConditionalGeneration
print("cuda", torch.cuda.is_available())
proc = AutoProcessor.from_pretrained("facebook/musicgen-small")
model = MusicgenForConditionalGeneration.from_pretrained("facebook/musicgen-small").to("cuda")
TRACKS = {
 "siltbarrow": "8-bit chiptune town theme, calm salt flat village at dawn, gentle arpeggios, warm bassline, loopable, 100 bpm",
 "lab": "chiptune research station theme, curious and thoughtful, soft bells and pulse bass, 90 bpm",
 "gorseford": "upbeat chiptune route theme, walking through scrubland, bright lead melody, driving bass, 120 bpm",
 "galenabarrow": "chiptune quarry town theme, sturdy and hopeful, steady drums, brass-like square lead, 105 bpm",
 "cavern": "dark chiptune cave theme, dripping water, low drones, sparse tense melody, 80 bpm",
 "pumice": "windswept chiptune route theme, open terrace, flowing arpeggios, light percussion, 115 bpm",
 "cobaltreach": "industrial chiptune smelter town theme, heavy pulse bass, metallic percussion, determined melody, 110 bpm",
 "gym": "intense chiptune gym battle theme, fast drums, aggressive square lead, 150 bpm",
 "sanctum": "mysterious chiptune shrine theme, slow ethereal pads, distant bell melody, 70 bpm",
 "legend_battle": "epic chiptune legendary battle theme, driving drums, dramatic melody, 165 bpm",
}
os.makedirs("/content/out2", exist_ok=True)
from basic_pitch.inference import predict
from basic_pitch import ICASSP_2022_MODEL_PATH
def count(pm):
    n=[x for i in pm.instruments for x in i.notes]
    return len(n), n
for name, prompt in TRACKS.items():
    best=None
    for k in range(2):
        inp = proc(text=[prompt], padding=True, return_tensors="pt").to("cuda")
        with torch.no_grad():
            audio = model.generate(**inp, do_sample=True, guidance_scale=3, max_new_tokens=1500)
        a = audio[0, 0].cpu().numpy()
        sr = model.config.audio_encoder.sampling_rate
        wp = f"/content/out2/{name}_{k}.wav"
        wav.write(wp, sr, (a * 32767).clip(-32768, 32767).astype("int16"))
        _, midi, _ = predict(wp, ICASSP_2022_MODEL_PATH, onset_threshold=0.35, frame_threshold=0.2,
                             minimum_note_length=70, melodia_trick=True, minimum_frequency=45, maximum_frequency=1800)
        n, notes = count(midi)
        sc = n if n <= 700 else 700 - (n - 700)
        print(name, k, "notes", n, flush=True)
        if best is None or sc > best[0]:
            best = (sc, k, midi, wp)
    best[2].write(f"/content/out2/{name}.mid")
    os.replace(best[3], f"/content/out2/{name}.wav")
    print("done", name, "chose", best[1], flush=True)
sh("ls /content/out2 | head -40")
