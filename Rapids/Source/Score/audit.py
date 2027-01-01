"""Measure the rendered film. Usage: python3 audit.py BEFORE.mp4 AFTER.mp4
The original and the revision must share the same 60 fps timebase.
The audio features come from measure.py. No motion data is read from a rig.
"""
from pathlib import Path
import csv, re, subprocess as sp, argparse
import numpy as np
from scipy.signal import find_peaks
from scipy.ndimage import maximum_filter1d
here=Path(__file__).resolve().parent
frames=np.loadtxt(here/'Frames.csv',delimiter=',',skiprows=1)
N=len(frames)
grid=frames[:,1]
accents=frames[:,3].astype(bool)
near=maximum_filter1d(accents,3,mode='constant')
def as_frame(beat):return int(np.ceil(92+beat*3600/215))
def declared():
    raw=(here.parent/'Sequence.h').read_text().split('constexpr float edges[]={')[1].split('};')[0]
    return np.array([float(x.strip().rstrip('f')) for x in raw.split(',') if x.strip()])
def activity(movie):
    cmd=['ffmpeg','-v','error','-nostdin','-threads','3','-i',movie,'-an',
         '-vf','scale=256:144:flags=area,format=gray','-f','rawvideo','pipe:1']
    output=[]
    with sp.Popen(cmd,stdout=sp.PIPE) as proc:
        prev=None
        while True:
            buf=proc.stdout.read(256*144)
            if not buf:break
            a=np.frombuffer(buf,'u1').astype('i2')
            d=0. if prev is None else float(np.mean(np.abs(a-prev)))
            output.append((d,float(a.mean())))
            prev=a
        if proc.wait():raise ValueError(movie)
    return np.asarray(output)
def events(delta,original=False):
    # The film source specifies the exact changes of setup, including
    # punches to titles. Use these in preference to inferring hard cuts.
    edges=declared()
    if original:edges=[8,16,24,32,40,48,64,68,78,88]+[b for b in edges if b>=96]
    cuts=[as_frame(x) for x in edges]
    cs=np.zeros(N,bool)
    cs[np.asarray(cuts)]=True
    mask=~maximum_filter1d(cs,3)
    mask[:2]=False;mask[-1]=False
    peaks=find_peaks(delta,height=1.)[0]
    pulse=np.zeros(N,bool);pulse[peaks]=True
    return cs,mask,pulse&mask
def stats(e,mask):
    num=e.sum();hits=(e&near).sum()
    p=sum(near&mask)/max(1,mask.sum())
    freq=hits/max(1,num)
    # Simple occupancy comparison as in the notes. Peaks are temporally
    # dependent. This is not a calibrated hypothesis test.
    z=(hits-p*num)/max(.001,np.sqrt(num*p*(1-p)))
    return int(num),int(hits),round(p,5),round(freq,5),round(freq/max(.0001,p),3),round(z,3)
def periodic(t):
    return [float(np.abs(np.mean(np.exp(2j*np.pi*t/T)))) for T in (1,2,4,8)]
def window_corr(d,g):
    count=len(d)//300
    grouped=lambda t:t[:300*count].reshape(-1,300).mean(axis=1)
    return float(np.corrcoef(grouped(d),grouped(g))[0,1]) if count>=4 else None
def run(before,after):
    scopes=[('Whole film',-6,736),('Rose',160,224),('Eclipse',320,384),
            ('Late score',520,720),('River dial',544,608),('Escapement',608,640),('Last chime',656,720)]
    table=[];tracks=[]
    for i,name in enumerate(('Original','Revision')):
        signal=(before,after)[i]
        if len(signal)!=N:raise ValueError((name,len(signal),N))
        d=signal[:,0]
        cuts,valid,pulse=events(d,not i)
        tracks.extend([d,signal[:,1],cuts.astype('i'),pulse.astype('i')])
        print(name,'R for 1, 2, 4, 8 beats',np.round(periodic(grid[cuts]),3),
              '5s correlation',round(window_corr(d,frames[:,7]),3))
        for label,start,stop in scopes:
            region=(grid>=start)&(grid<stop)
            for mode,include,ev in [('Within shot',valid,pulse),('Edit',np.ones_like(valid),cuts)]:
                m=stats(ev&region,include&region)
                table.append([name,label,mode,*m])
                if mode=='Within shot':print(label,m)
    with (here/'Alignment.csv').open('w') as fd:
        writer=csv.writer(fd)
        writer.writerow(['version','section','event_type','count','aligned','chance_fraction','actual_fraction','lift','z_descriptive'])
        writer.writerows(table)
    with (here/'Activity.csv').open('w') as fd:
        writer=csv.writer(fd)
        writer.writerow(['frame','beat','accent']+[p+'_'+k for p in ['before','after'] for k in ['change','luma','cut','peak']])
        writer.writerows(zip(np.arange(N),grid,accents.astype('i'),*[np.round(k,5) for k in tracks]))
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('before',type=Path)
    parser.add_argument('after',type=Path)
    args=parser.parse_args()
    run(activity(args.before),activity(args.after))
