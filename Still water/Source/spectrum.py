"""Prepare the column heights of the Glass visualizer from the local master."""
from pathlib import Path
import subprocess
import numpy as np

root=Path(__file__).resolve().parent
master=root.parent.parent/'Quiet opening'/'LORELEI.mp4'
if not master.exists():
    master=root/'LORELEI.mp3'
a=np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-i',str(master),'-map','0:a:0',
                                      '-ac','1','-ar','48000','-f','f32le','-']),dtype='<f4')
n=4096
frames=12394
x=np.pad(a,(n//2,n+max(0,frames*800-len(a))))
freq=np.fft.rfftfreq(n,1/48000)
limits=np.geomspace(36,15800,81)
filters=np.zeros((n//2+1,80),dtype=np.float32)
for i,(low,high) in enumerate(zip(limits,limits[1:])):
    center=np.sqrt(low*high)
    curve=np.maximum(0,1-np.abs(center-freq)/max(high-low,15.6))
    filters[:,i]=curve/curve.sum()
e=[]
window=np.hanning(n).astype('f')
for j in range(0,frames,192):
    offsets=800*np.arange(j,min(frames,j+192))
    snippets=x[offsets[:,None]+np.arange(n)]*window
    power=np.abs(np.fft.rfft(snippets,axis=1))**2
    e.append(np.einsum('ik,kj->ij',power.astype('f'),filters,optimize=False))
db=10*np.log10(np.concatenate(e)+1.e-10)
ref=np.percentile(db,99.7,axis=0)
heights=np.clip(1+(db-ref)/40,0,1.13)**1.78
for i in range(1,frames):
    heights[i]=np.maximum(heights[i],heights[i-1]*.862)
h=np.pad(heights,((1,1),(1,1)),mode='edge')
v=.16*h[:-2]+.64*h[1:-1]+.2*h[2:]
v=.151*v[:,:-2]+.698*v[:,1:-1]+.151*v[:,2:]
assert v.shape==(frames,80) and np.isfinite(v).all()
v.astype('<f4').tofile(root/'Spectrum.f32')
print('Prepared %d frames. Median heights at 3, 51 and 200 seconds'%len(v),np.median(v[[180,3060,12000]],axis=1))
