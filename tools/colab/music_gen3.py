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
 "talclock": "chiptune harbor town theme, gulls and lapping waves, bouncy bass, nautical melody, 108 bpm",
 "sedgelanding": "chiptune swamp town theme, bubbling bog, eerie marimba, slow groove, 92 bpm",
 "marlmills": "chiptune industrial city theme, bright electric arpeggios, busy rhythm, optimistic, 125 bpm",
 "sedgefell": "chiptune frozen highlands theme, glassy bells, cold wind pads, sparse melody, 78 bpm",
 "loamcut": "chiptune deep mine town theme, heavy anvil percussion, low brass-like bass, 100 bpm",
 "pyritehollow": "chiptune fortress city theme, stern march, dark brass-like leads, 112 bpm",
 "league": "epic chiptune pokemon league lobby theme, grand and triumphant, soaring melody, 130 bpm",
 "route_sea": "chiptune ocean voyage theme, rolling waves, adventurous melody, 118 bpm",
 "island": "mysterious chiptune island shrine theme, distant gulls, soft arpeggios, 85 bpm",
 "rift_dungeon": "tense chiptune underground rift dungeon theme, rumbling bass, dissonant stabs, 88 bpm",
 "rival_battle": "energetic chiptune rival battle theme, fast arpeggios, urgent drums, 160 bpm",
 "cult_theme": "creepy calm chiptune cult hideout theme, hypnotic repeating figure, choir-like pads, 76 bpm",
 "route_north": "chiptune highland route theme, brisk walking tempo, cheerful melody, 122 bpm",
 "elite_battle": "intense chiptune elite four battle theme, fast bass runs, dramatic melody, 170 bpm",
 "final_battle": "epic chiptune final champion battle theme, huge dramatic melody, driving drums, 175 bpm",
 "credits": "gentle chiptune ending credits theme, reflective, warm melody, 95 bpm",
}
os.makedirs("/content/out3", exist_ok=True)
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
        wp = f"/content/out3/{name}_{k}.wav"
        wav.write(wp, sr, (a * 32767).clip(-32768, 32767).astype("int16"))
        _, midi, _ = predict(wp, ICASSP_2022_MODEL_PATH, onset_threshold=0.35, frame_threshold=0.2,
                             minimum_note_length=70, melodia_trick=True, minimum_frequency=45, maximum_frequency=1800)
        n, notes = count(midi)
        sc = n if n <= 700 else 700 - (n - 700)
        print(name, k, "notes", n, flush=True)
        if best is None or sc > best[0]:
            best = (sc, k, midi, wp)
    best[2].write(f"/content/out3/{name}.mid")
    os.replace(best[3], f"/content/out3/{name}.wav")
    print("done", name, "chose", best[1], flush=True)
sh("ls /content/out3 | head -40")
