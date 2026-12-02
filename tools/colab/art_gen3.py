# Runs on Colab (L4): SDXL + pixel-art LoRA from the Hugging Face Hub -> trainer portraits. PyPI + HF only.
import subprocess, os, sys
def sh(c):
    r = subprocess.run(c, shell=True, capture_output=True, text=True); print(r.stdout[-500:], r.stderr[-300:], flush=True)
sh("pip uninstall -y -q torchao 2>&1 | tail -1")
sh("pip install -q -U diffusers transformers accelerate safetensors peft 2>&1 | tail -1")
import torch
from diffusers import StableDiffusionXLPipeline
pipe = StableDiffusionXLPipeline.from_pretrained("stabilityai/stable-diffusion-xl-base-1.0", torch_dtype=torch.float16, variant="fp16").to("cuda")
pipe.load_lora_weights("nerijs/pixel-art-xl", weight_name="pixel-art-xl.safetensors")
pipe.fuse_lora(lora_scale=1.0)
STYLE = "pixel art, single character, 16-bit JRPG trainer sprite, front view, full body, standing, centered, plain pure white background, vivid colors, clean dark outline"
CHARS = {
 "shawn": "lean man bog botanist gym leader, green rubber waders, wide-brimmed hat, glass specimen jars on belt, vine whip, confident grin",
 "miriam": "young woman ice and ghost gym leader, pale ice-blue hair, white fur-trimmed winter coat over a party dress, frost crystals, playful smirk",
}
os.makedirs("/content/art3", exist_ok=True)
for name, desc in CHARS.items():
    for k in range(4):
        g = torch.Generator("cuda").manual_seed(1000 * hash(name) % 99991 + k)
        img = pipe(prompt=f"{STYLE}, {desc}", negative_prompt="3d render, photo, blurry, text, watermark, multiple characters, character sheet, sprite sheet, reference sheet, multiple views, turnaround, items, props grid, background scenery, monochrome, teal tint, green tint, desaturated",
                   num_inference_steps=28, guidance_scale=7, generator=g, height=1024, width=1024).images[0]
        img.save(f"/content/art3/{name}_{k}.png")
    print("done", name, flush=True)
sh("ls /content/art | wc -l")
