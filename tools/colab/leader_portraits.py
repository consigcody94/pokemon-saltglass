"""Run with colab run --gpu T4 --timeout 900. Stdout includes generated PNG records."""
import sys, subprocess, base64, io
subprocess.run([sys.executable,'-m','pip','install','-q','diffusers','peft','accelerate','safetensors'],check=True)
import torch
from diffusers import StableDiffusionXLPipeline
print(torch.cuda.get_device_name(),flush=True)
p=StableDiffusionXLPipeline.from_pretrained('stabilityai/stable-diffusion-xl-base-1.0',variant='fp16',torch_dtype=torch.float16,use_safetensors=True)
p.load_lora_weights('nerijs/pixel-art-xl',weight_name='pixel-art-xl.safetensors')
p.enable_model_cpu_offload()
for name,seed,desc in [('shawn',1701,'lean male wetland botanist, ochre brimmed field hat, dark green waders, terracotta scarf, glass specimen jar held up to the light'),('miriam',3209,'playful ice medium with ice-blue hair, high white fur collar, dark plum party dress, one hand balancing a shard of pale blue ice')]:
 for k in range(2):
  img=p('pixel art, single full-body video game battle trainer sprite, compact bold silhouette, facing slightly left, feet visible, clean dark pixel outlines, 16 colors, plain solid white background, '+desc,negative_prompt='multiple people, sprite sheet, text, scenery, cropped legs, photo, gradient, frames',width=768,height=768,num_inference_steps=24,guidance_scale=7,generator=torch.Generator('cpu').manual_seed(seed+k)).images[0]
  f=io.BytesIO();img.resize((384,384)).convert('P',palette=1,colors=96).save(f,format='PNG'); print('SPRITE:'+name+str(k)+':'+base64.b64encode(f.getvalue()).decode(),flush=True)
