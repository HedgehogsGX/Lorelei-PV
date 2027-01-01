"""Prepare curves from the opening cut, and set the two inscription plates.
Run from Source with python3 prepare.py. The render reads the cached curves and masks.
"""
import numpy as np
from scipy.ndimage import gaussian_filter1d, maximum_filter1d
import subprocess
from PIL import Image, ImageDraw, ImageFont
from pathlib import Path

def music():
    fs=48000
    a=subprocess.check_output(['ffmpeg','-v','error','-i','LORELEI - C - Reference first.wav','-f','f32le','-ar','48000','-ac','1','-'])
    x=np.frombuffer(a,dtype='f')
    n=2048
    hop=200
    frames=np.lib.stride_tricks.sliding_window_view(np.pad(x,n//2),n)[::hop]
    buckets=[25,125,350,1600,5500,14800]
    parts=[]
    for q in range(0,len(frames),1200):
        sp=np.abs(np.fft.rfft(frames[q:q+1200]*np.hanning(n),axis=-1))[:,:700]/n
        energy=np.stack([np.linalg.norm(sp[:,round(i/48000*n):round(j/48000*n)],axis=1) for i,j in zip(buckets,buckets[1:])],axis=1)
        parts.append(np.hstack([energy,np.log1p(1400*sp)]).astype('f'))
    s=np.concatenate(parts)
    bands=s[:,:5];flux=np.maximum(0,np.diff(s[:,5:],axis=0,prepend=0)).sum(axis=1)
    def norm(a): return np.clip(a/np.percentile(a,99.75),0,1)
    def ring(a,seconds):
        b=a.copy()
        m=np.exp(-1/(240*seconds))
        for i in range(1,len(a)):b[i]=max(a[i],b[i-1]*m)
        return b
    low,body,strings,lead,hats=[norm(gaussian_filter1d(p,2)) for p in bands.T]
    attack=norm(gaussian_filter1d(flux,1.1))
    attack=ring(norm(np.maximum(attack-0.78*gaussian_filter1d(attack,20),0)),.072)
    kick=ring(norm(np.maximum(low-gaussian_filter1d(low,13)*.71,0)),.078)
    drive=norm(gaussian_filter1d(lead+hats+low+body,39))
    rms=np.sqrt(np.sum(bands**2,axis=1))
    flash=norm(gaussian_filter1d(rms,3))
    np.stack((kick,attack,low,strings,lead,hats,drive,flash),axis=-1).astype('f').tofile('Music.f32')
    print('Decoded duration',len(x)/fs,'s, beat spacing',60/215,'s')
def titling():
    base='/System/Library/Fonts/Supplemental/'
    def tracked(draw,y,text,font,idx,px,extra,fill=255,x=2048):
        f=ImageFont.truetype(base+font,px,index=idx)
        widths=[f.getlength(l) for l in text]
        x-=(sum(widths)+extra*(len(text)-1))/2
        for l,w in zip(text,widths):
            draw.text((x,y),l,font=f,anchor='ls',fill=fill)
            x+=w+extra
    im=Image.new('L',(4096,1536))
    d=ImageDraw.Draw(im)
    tracked(d,832,'LORELEI','Didot.ttc',0,635,86)
    tracked(d,1143,'CAMELLIA','Baskerville.ttc',0,104,64,245)
    im.save('Art/Lettering.png')
    im=Image.new('L',(4096,1024))
    d=ImageDraw.Draw(im)
    tracked(d,590,'LORELEI','Didot.ttc',0,510,149)
    im.save('Art/Call.png')
    im=Image.new('L',(4096,1536))
    d=ImageDraw.Draw(im)
    tracked(d,528,'Artist','Baskerville.ttc',0,336,27,246)
    tracked(d,1147,'Camellia','Baskerville.ttc',0,641,33)
    im.save('Art/Music.png')
    im=Image.new('L',(4096,1536))
    d=ImageDraw.Draw(im)
    tracked(d,777,'AWC Original Music','Baskerville.ttc',0,231,65,246)
    tracked(d,1027,'AWC Chart Team · Phantasticus Initium','Baskerville.ttc',0,126,35,224)
    im.save('Art/Original.png')
if __name__=='__main__':
    music()
    titling()
