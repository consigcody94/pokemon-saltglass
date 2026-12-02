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
proc = AutoProcessor.from_pretrained("facebook/musicgen-medium")
model = MusicgenForConditionalGeneration.from_pretrained("facebook/musicgen-medium").to("cuda").half()
TRACKS = {
 "title": "heroic hopeful 8-bit chiptune title theme for a monster-catching adventure across white salt flats, glassy crystal bell arpeggios, soaring square-wave lead melody, warm pulse bass, steady snare drums, triumphant and catchy, loopable, 112 bpm",
}
os.makedirs("/content/outT", exist_ok=True)
from basic_pitch.inference import predict
from basic_pitch import ICASSP_2022_MODEL_PATH
def count(pm):
    n=[x for i in pm.instruments for x in i.notes]
    return len(n), n
for name, prompt in TRACKS.items():
    best=None
    for k in range(4):
        inp = proc(text=[prompt], padding=True, return_tensors="pt").to("cuda")
        with torch.no_grad():
            audio = model.generate(**inp, do_sample=True, guidance_scale=3, max_new_tokens=1500)
        a = audio[0, 0].float().cpu().numpy()
        sr = model.config.audio_encoder.sampling_rate
        wp = f"/content/outT/{name}_{k}.wav"
        wav.write(wp, sr, (a * 32767).clip(-32768, 32767).astype("int16"))
        _, midi, _ = predict(wp, ICASSP_2022_MODEL_PATH, onset_threshold=0.35, frame_threshold=0.2,
                             minimum_note_length=70, melodia_trick=True, minimum_frequency=45, maximum_frequency=1800)
        n, notes = count(midi)
        sc = n if n <= 700 else 700 - (n - 700)
        print(name, k, "notes", n, flush=True)
        if best is None or sc > best[0]:
            best = (sc, k, midi, wp)
    best[2].write(f"/content/outT/{name}.mid")
    import shutil; shutil.copy(best[3], f"/content/outT/{name}.wav")
    print("done", name, "chose", best[1], flush=True)
sh("ls /content/outT | head -40")
