"""Read the local mix, measure onsets and write the 60 fps cue sheet.
Audio is read on a 480 Hz lattice, independent of the video frames.
Python 3, numpy, scipy, ffmpeg. Outputs stay in this directory.
"""
from pathlib import Path
import subprocess as sp
import sys,csv
import numpy as np
from scipy.fft import rfft
from scipy.ndimage import gaussian_filter1d as gs, maximum_filter1d
from scipy.signal import find_peaks,correlate
HOME=Path(__file__).resolve().parent
AUDIO=HOME.parent/'LORELEI.mp3'
BPM=215.;fps=60;sr=48000;hop=100;rate=480;frames=12394
def beat(f):return (np.asarray(f)-92)*BPM/3600.
def frame(b):return 92+np.asarray(b)*3600/BPM
def unit(x,q=99.5):
    return x/(np.percentile(x,q)+1e-12)
def measure():
    x=np.frombuffer(sp.check_output(['ffmpeg','-nostdin','-v','error','-i',AUDIO,'-vn','-ar','48000','-ac','1','-f','f32le','pipe:1']),'<f4')
    n=2048
    a=np.lib.stride_tricks.sliding_window_view(np.pad(x,n//2),n)[::hop]
    freq=np.fft.rfftfreq(n,1/sr)
    ranges=[(35,165),(165,750),(750,4000),(4000,16000)]
    masks=[(freq>l)&(freq<=r) for l,r in ranges]
    e=np.zeros((len(a),4));o=np.zeros_like(e)
    h=np.hanning(n).astype('f')
    for i in range(0,len(a),768):
        prev=max(0,i-3)
        spect=abs(rfft(a[prev:i+768]*h,axis=1))/n
        w=np.log1p(1200*spect)
        # Rectified positive spectral change over 6.25 ms, normalised in each band.
        flux=np.maximum(0,w[3:]-w[:-3])
        for j,mask in enumerate(masks):
            e[i:i+768,j]=np.linalg.norm(spect[i-prev:,mask],axis=1)
            o[max(3,i):i+768,j]=flux[:,mask].mean(axis=1)
    o=gs(o,1.8,axis=0)
    # The difference is taken between two window centres. Move the onset
    # back to the midpoint and sample the video only after that correction.
    o=(np.roll(o,-1,axis=0)+np.roll(o,-2,axis=0))*.5
    o[-2:]=0
    env=np.stack([unit(row) for row in o.T],axis=1)
    # Combined spectral onset for comparisons, low-band change for impacts.
    combined=unit(np.sum(o*np.array([m.sum() for m in masks]),axis=1))
    assert np.all(np.isfinite(combined)) and np.all(np.isfinite(e))
    bass=unit(env[:,0]*.66+env[:,1]*.34)
    treble=unit(env[:,3]*.68+env[:,2]*.32)
    return e,combined,bass,treble
def acf(a,b0,b1):
    v=a[max(0,round(frame(b0)*8)):round(frame(b1)*8)]
    x=v-gs(v,58)
    y=correlate(x,x,method='fft')[len(x)-1:]
    y=y/y[0]
    pk=find_peaks(y,distance=12)[0]
    pk=pk[(pk>60)&(pk<580)]
    i=pk[np.argsort(y[pk])[::-1]][:7]
    peak=i+.5*(y[i-1]-y[i+1])/(y[i-1]-2*y[i]+y[i+1])
    return ' '.join('%.2f/%.2f'%(60*rate/p,r) for p,r in zip(peak,y[i]))
def atframes(a):
    return np.interp(np.arange(frames)*8,np.arange(len(a)),a)
def analyse():
    e,o,b,h=measure()
    hifreq=unit(e[:,3]);lows=unit(e[:,0]);allvol=unit(np.linalg.norm(e,axis=1))
    dens=unit(gs(hifreq,rate*.135))
    dense=unit(gs(hifreq,rate*.067))
    def val(v):return np.round(atframes(v),5)
    print('ACF candidates  BPM/correlation')
    for s,t in [(-6,736),(160,288),(320,384),(544,608),(656,720)]:
        print(s,t,acf(o,s,t))
    # Top four percent of 60 fps samples AND local maxima. Do not
    # round the distance between events. Each event is placed independently.
    combined=val(o)
    loud=find_peaks(combined,height=np.percentile(combined,96))[0]
    accents=np.zeros(frames,dtype=int);accents[loud]=1
    o2=np.maximum(0,o-.55*gs(o,24))
    attack=unit(.62*unit(o2)+.38*b)
    strongest=find_peaks(attack,prominence=.22,distance=21,height=.31)[0]
    strong=np.interp(strongest,np.arange(len(o)),o)
    pkframes=strongest/8
    score=beat(pkframes)
    take={}
    for i,(peak,f,s) in enumerate(zip(strongest,pkframes,score)):
        if abs(s-round(s))<.138 and attack[peak]>.33:
            n=round(s)
            if n not in take or attack[peak]>attack[take[n]]:take[n]=peak
    print('Local maxima ≥96th percentile',len(loud),'grid attacks within 0.138 beats',len(take))
    print('Beat and frame offsets in the drop')
    for lo in range(544,720,8):
        a,c=int(frame(lo)*8),int(frame(lo+8)*8)
        pts=np.where((score>=lo-.12)&(score<lo+7.88)&(attack[strongest]>.46))[0]
        print('%3d b %.2f h %.2f  '%(lo,lows[a:c].mean(),hifreq[a:c].mean())+
              ' '.join('%4.2f%s'%(s-lo,'L' if b[p]>h[p]*1.23 else 'H' if h[p]>b[p]*1.23 else 'M') for s,p in zip(score[pts],strongest[pts])))
    with (HOME/'Frames.csv').open('w') as handle:
        w=csv.writer(handle)
        w.writerow(['frame','beat','flux','top4_local','bass_flux','bright_flux','bass','over4k','density','level'])
        w.writerows(zip(np.arange(frames),np.round(beat(np.arange(frames)),5),combined,accents,val(b),val(h),val(lows),val(hifreq),val(dens),val(allvol)))
    with (HOME/'Peaks.csv').open('w') as handle:
        w=csv.writer(handle);w.writerow(['beat','time_s','fractional_frame','flux','low_flux','high_flux','strength','density'])
        for p in strongest:w.writerow([round(x,5) for x in (beat(p/8),p/480,p/8,o[p],b[p],h[p],attack[p],dense[p])])
    # Write the best-supported landing or its nominal grid fallback.
    with (HOME/'Beats.csv').open('w') as handle:
        w=csv.writer(handle);w.writerow(['beat','nominal_frame','nearest_frame','measured_peak','delta_ms','source','onset','bass_attack','treble_attack','bright_density','top4_local_frame'])
        for n in range(-5,int(beat(frames-1))+1):
            f=frame(n);k=take.get(n,round(f*8))
            nearby=loud[np.abs(loud-f)<=2.45]
            hi=nearby[combined[nearby].argmax()] if len(nearby) else ''
            w.writerow([n,round(f,5),round(f),round(k/8,3) if n in take else '',round((k/8-f)/.06,2) if n in take else '',
                        'attack' if n in take else 'grid',round(o[k],4),round(b[k],4),round(h[k],4),round(dense[k],4),hi])
if __name__=='__main__':analyse()
