"""Two original loop scores. Render through the same GBA voicegroup as the rest of Osterra."""
from midi_to_gba import LEAD, HARM, BASS, PAD, TPB, write

def score(name, path):
    parts={c:[] for c in (LEAD,HARM,BASS,PAD)}
    def note(c, beat, pitch, length, velocity):
        parts[c].append((round(beat*TPB),round(length*TPB),pitch,velocity))
    if name=='sanctum':
        # A suspended D-minor call. Let the answering harp occupy the empty half-bar.
        roots=(50,46,53,48,50,46,43,45)
        calls=((69,72),(67,65),(69,76),(74,67),(69,72),(77,74),(67,70),(64,69))
        thirds=(53,50,57,52,53,50,46,49)
        for b,(root,(a,z),third) in enumerate(zip(roots,calls,thirds)):
            t=b*4;note(BASS,t,root-12,3,53);note(PAD,t+.5,third,2.5,38)
            for j,(pitch,dur) in enumerate(((a,.65),(z,1.2))):note(LEAD,t+.5+j,pitch,dur,73-j*8)
            note(HARM,t+2.75,root+12,.36,67);note(HARM,t+3.25,third+12,.48,50)
        bpm=72
    else:
        # Bore machinery in groups of 3+3+2, with the sanctum call compressed over it.
        roots=(38,38,34,36,38,41,43,45)
        for b,r in enumerate(roots):
            t=b*4
            for onset in (0,1.5,3):
                note(BASS,t+onset,r,.58,82 if onset==0 else 66)
                note(HARM,t+onset+.75,r+19,.23,60)
            if b%2==0:
                note(LEAD,t+1,69,.65,72);note(LEAD,t+2,72,1.3,79)
            else:
                note(PAD,t,r+12,2.75,48);note(LEAD,t+2.5,67 if b<7 else 64,.9,64)
        bpm=88
    write(parts,[],32*TPB,bpm,str(path))
