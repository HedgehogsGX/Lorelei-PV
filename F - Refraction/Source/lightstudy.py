"""Measure the lighting in a local reference. The render uses no video from it.
The stored cues are 12 numbers per sample, aggregated over most of the picture.
Only needed to rebuild the included Lighting.f32. Requires NumPy and Pillow.
"""
import subprocess as sp
from pathlib import Path
import numpy as np
import sys
from PIL import Image,ImageDraw,ImageFont
root=Path(__file__).resolve().parent
def lighting(ref):
    n,w,h=3300,320,180
    if ref.suffix=='.raw':
        frames=np.memmap(ref,dtype='u1',mode='r',shape=(n,h,w,3))
    else:
        frames=np.frombuffer(sp.check_output(['ffmpeg','-v','error','-i',str(ref),'-t','110','-map','0:v:0','-an','-vf','fps=30,scale=320:180:flags=area,format=rgb24','-f','rawvideo','-']),dtype='u1').reshape(n,h,w,3)
    table=np.zeros((n,4,3),dtype='f')
    for i in range(n):
        # Stay above the captions. Use a smaller window during the hand shot.
        a,b=(43,137) if 1234<=i<1335 else ((17,125) if i>=2677 else (10,140))
        core=frames[i,a:b,10:310].astype('f')/255
        middle=core.shape[0]//2
        mean=core.mean((0,1))
        table[i]=[mean,core.std((0,1)),
                  core[:,150:].mean((0,1))-core[:,:150].mean((0,1)),
                  core[:middle].mean((0,1))-core[middle:].mean((0,1))]
    # Suppress tiny codec fluctuations. Protect cuts, frame flashes and fades.
    for _ in range(2):
        p,q=table[1:-1],table[2:]+table[:-2]
        dif=np.max(np.abs(table[2:,0]-table[:-2,0]),axis=1)
        amt=(.22*np.exp(-np.square(dif/.095)))[:,None,None]
        table[1:-1]=p*(1-2*amt)+q*amt
    table.tofile(root/'Lighting.f32')

def card():
    label='Are You Ready?'
    face=ImageFont.truetype('/System/Library/Fonts/Supplemental/Baskerville.ttc',108)
    title=Image.new('L',(1536,256))
    d=ImageDraw.Draw(title)
    gap=37
    size=sum(d.textlength(c,font=face) for c in label)+(len(label)-1)*gap
    x=(title.width-size)/2
    for c in label:
        d.text((x,124),c,font=face,anchor='lm',fill=242)
        x+=d.textlength(c,font=face)+gap
    (root/'Call.gray').write_bytes(title.resize((384,64),Image.Resampling.LANCZOS).tobytes())
if __name__=='__main__':
    lighting(Path(sys.argv[1]))
    card()
