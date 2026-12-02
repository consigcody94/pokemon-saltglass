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
 "margot": "sturdy woman quarry master, grey work overalls, hard hat, rock hammer on shoulder",
 "rajiv": "tall man smelter superintendent, orange heat-proof coat, welding goggles on forehead, tongs",
 "sherri": "woman lockkeeper chief, blue waterproof coat, ice-blue scarf, lantern, canal keys",
 "shawn": "man bog botanist, green rubber waders, wide hat, specimen jars, vines",
 "paul": "man grid dispatcher, yellow vest, headset, electric panel clipboard, tousled hair",
 "arnold": "old man glacier warden, white fur parka, ice axe, frosted beard",
 "jingbai": "broad man deep-bore foreman, dirt-streaked overalls, drill rig helmet, heavy gloves",
 "ozan": "stern man bastion magistrate, black and steel judicial robes, high collar, gavel",
 "alvin_lloyd": "soft-spoken man in a grey suit, round glasses, actuary, thin smile, ledger under arm",
 "tareq": "young man in a junior inspector coat, pellucid badge, short dark hair, determined",
 "tanaka": "commander in a grey security uniform, peaked cap, stern, gloves",
 "wolfgang": "engineer in a technician jacket, tool belt, pressure gauge, tired eyes",
 "giles": "weathered union tactician in a patched coat, dark scarf, wary expression",
 "saad": "wiry courier with a satchel, injured arm bandaged, windblown hair",
 "heidi_byron": "woman hydrologist in a field coat, goggles on head, clipboard, curly hair",
 "maureen": "high priestess in grey salt-cloth robes, veil, calm unsettling smile, lantern",
 "order_acolyte": "hooded acolyte in grey salt-cloth robes, plain mask, hands folded",
 "warden_a": "stoic sanctum warden in dark armor with glowing runes, shield",
 "elite_1": "elite four member, dramatic cape, ice themed, cold elegant pose",
 "elite_2": "elite four member, dramatic coat, ghost themed, eerie pose",
 "elite_3": "elite four member, heavy armor, steel themed, imposing pose",
 "elite_4": "elite four member, flowing robes, dragon themed, regal pose",
 "player_m": "teenage boy surveyor, backpack, field vest, cap, friendly",
 "player_f": "teenage girl surveyor, backpack, field vest, ponytail, friendly",
}
os.makedirs("/content/art2", exist_ok=True)
for name, desc in CHARS.items():
    for k in range(2):
        g = torch.Generator("cuda").manual_seed(1000 * hash(name) % 99991 + k)
        img = pipe(prompt=f"{STYLE}, {desc}", negative_prompt="3d render, photo, blurry, text, watermark, multiple characters, character sheet, sprite sheet, reference sheet, multiple views, turnaround, items, props grid, background scenery, monochrome, teal tint, green tint, desaturated",
                   num_inference_steps=28, guidance_scale=7, generator=g, height=1024, width=1024).images[0]
        img.save(f"/content/art2/{name}_{k}.png")
    print("done", name, flush=True)
sh("ls /content/art | wc -l")
