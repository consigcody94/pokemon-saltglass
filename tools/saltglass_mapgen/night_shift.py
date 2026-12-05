"""The Night Shift uses an existing door so town warp indices and old saves stay valid."""
from pathlib import Path
import json,textwrap
HERE=Path(__file__).resolve().parent
def scripts(dim):
 s=(HERE/'night_shift.inc').read_text().replace('setmetatile 11, 4, @DIM@, FALSE','\n\t'.join(f'setmetatile {x}, {y}, {t}, {c}' for x,y,t,c in dim))
 lines=[];strings=[]
 for line in s.splitlines():
  if line.startswith('!') or line.startswith('?'):
   label=f'Night_Text{len(strings)}';cmd='MSGBOX_YESNO' if line.startswith('?') else 'MSGBOX_DEFAULT'
   lines.append(f'\tmsgbox {label}, {cmd}')
   pages=[]
   for paragraph in line[1:].strip().split('|'):
    words=textwrap.wrap(paragraph,32,break_long_words=False)
    pages.extend('\\n'.join(words[i:i+2]) for i in range(0,len(words),2))
   strings.append(label+':\n\t.string "'+'\\p'.join(pages)+'$"')
  else:lines.append(line)
 return '\n'.join(lines+strings)+'\n'
def apply(maps):
 import interiors,kit,night_art
 rows,border,dim=night_art.generate()
 lid=interiors._write_layout('NightShift',16,10,rows,border)
 path=Path(kit.LAYOUTS_JSON);data=json.loads(path.read_text());entry=next(i for i in data['layouts'] if i['id']==lid);entry['secondary_tileset']='gTileset_NightShift';kit._LAY[lid]=entry;path.write_text(json.dumps(data,indent=2))
 m={s['name']:s for s in maps}
 def people(g,x,y,name):return dict(gfx='OBJ_EVENT_GFX_'+g,x=x,y=y,script='Night_'+name)
 def spot(x,y,name):return dict(x=x,y=y,script='Night_'+name)
 m['TalclockSpecial0'].update(layout=lid,warps=[],warps_xy=[(4,9,'Talclock',4),(5,9,'Talclock',4)],keep_objects=[],keep_bg=[],objects=[people('VAR_0',12,3,'Miriam'),people('SAILOR',3,6,'Crew'),people('SPECIES(FROSLASS)',10,3,'Ghost')],signs=[spot(2,3,'Undertow'),spot(1,3,'Undertow'),spot(3,3,'Undertow'),spot(5,3,'Lock'),spot(6,3,'Lock'),spot(7,3,'Lock'),spot(8,3,'Lock'),spot(1,7,'Ledger'),spot(8,7,'Locker'),spot(12,7,'GaugeA'),spot(13,7,'Lever'),spot(14,7,'GaugeB'),spot(14,3,'Sink')],scripts=scripts(dim))
 town=m['Talclock'];town['scripts']=town['scripts'].replace('TALCLOCK$',r'TALCLOCK\pNight Shift at the ferry exchange.\nFive paces west of the Mart.$')
 t=m['Marlmills'];label='Marlmills_EventScript_Tareq::\n\tlock\n\tfaceplayer';assert label in t['scripts'];t['scripts']=t['scripts'].replace(label,label+'\n\tcall Night_Tareq')
 gym=m['GypsumwickGym'];label='GypsumwickGym_EventScript_OstLeader::';assert label in gym['scripts'];gym['scripts']=gym['scripts'].replace(label,label+'\n\tcall Night_Gym')

def ward_post(m, scripts):
 """Before the fourth badge, the aide meets the player on the public side of the checkpoint."""
 if m['name'] != 'OsterraRoute5':
  return scripts
 m['object_events'].append(dict(graphics_id='OBJ_EVENT_GFX_SG_TAREQ',x=1,y=13,elevation=3,
  movement_type='MOVEMENT_TYPE_FACE_UP',movement_range_x=0,movement_range_y=0,
  trainer_type='TRAINER_TYPE_NONE',trainer_sight_or_berry_tree_id='0',
  script='OsterraRoute5_WardPost',flag='FLAG_BADGE04_GET'))
 return scripts + r"""
OsterraRoute5_WardPost::
	lock
	faceplayer
	call Night_Tareq
	msgbox OsterraRoute5_WardPost_Text, MSGBOX_DEFAULT
	release
	end

OsterraRoute5_WardPost_Text:
	.string "TAREQ: The guards check badges.\nI just carry the ward post.\pLetters go through. Trainers,\nnot so much.$"
"""
