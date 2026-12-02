"""Runs ON a Colab L4 (detached). SDXL base + IP-Adapter (style ref /content/boy.png) -> 6 girl
player concepts at /content/out/girl_<n>.png; log /content/log.txt; /content/DONE at the end."""
import subprocess, sys, os, time, traceback
LOG = open("/content/log.txt", "a", buffering=1)
def log(*a): print(time.strftime("%H:%M:%S"), *a, file=LOG, flush=True)
try:
    subprocess.run([sys.executable, "-m", "pip", "install", "-q", "-U", "diffusers", "transformers", "accelerate"], check=True)
    import torch
    from PIL import Image
    from diffusers import StableDiffusionXLPipeline, AutoencoderKL
    vae = AutoencoderKL.from_pretrained("madebyollin/sdxl-vae-fp16-fix", torch_dtype=torch.float16)
    pipe = StableDiffusionXLPipeline.from_pretrained("stabilityai/stable-diffusion-xl-base-1.0", vae=vae,
        torch_dtype=torch.float16, variant="fp16", use_safetensors=True).to("cuda")
    pipe.load_ip_adapter("h94/IP-Adapter", subfolder="sdxl_models", weight_name="ip-adapter_sdxl.bin")
    pipe.set_ip_adapter_scale(0.45)
    ref = Image.open("/content/boy.png").convert("RGB")
    P = ("anime game character art, full body standing teenage girl, field surveyor, shoulder-length copper red hair "
         "in a low side ponytail with a white crystal hair clip, cropped rust orange field vest with many pockets over a "
         "white long sleeve shirt, teal high-waisted shorts, black leggings, brown ankle boots, fingerless gloves, "
         "rolled paper map under one arm, determined grin, clean bold black outlines, flat cel shading, "
         "plain pure white background, whole figure visible head to toe, single character")
    NEG = ("boy, male, two people, multiple characters, sprite sheet, turnaround, cropped, cut off feet, hat, cap, "
           "bandana, text, watermark, logo, background scenery, floor, shadow, photo, 3d render, blurry, lowres, extra limbs")
    os.makedirs("/content/out", exist_ok=True)
    log("loaded")
    for k, seed in enumerate((11, 23, 37, 41, 59, 73)):
        img = pipe(P, negative_prompt=NEG, ip_adapter_image=ref, height=1216, width=896, num_inference_steps=34,
                   guidance_scale=7.0, generator=torch.Generator("cuda").manual_seed(seed)).images[0]
        img.save(f"/content/out/girl_{k}.png"); log("gen", k)
except Exception:
    log("ERROR", traceback.format_exc())
finally:
    open("/content/DONE", "w").write("1")
