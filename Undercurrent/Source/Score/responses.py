"""Measure how many audio accents have a neighbouring picture change.
This asks the inverse question to audit.py. One row per musical event,
even when there are several kinds of response on a single video frame.
"""
from pathlib import Path
import csv
from collections import defaultdict
import numpy as np
here=Path(__file__).resolve().parent

def closest(f,idx):
    k=np.searchsorted(idx,f)
    near=idx[max(0,k-1):k+1]
    if not len(near): return None
    return min((int(i-f) for i in near),key=lambda v:abs(v))
def map_events():
    with (here/'Orchestration.csv').open() as fi:
        notes=defaultdict(list)
        for f,t,b,kind,p,source in list(csv.reader(fi))[1:]:
            notes[int(f)].append(kind)
    a=np.loadtxt(here/'Activity.csv',delimiter=',',skiprows=1)
    peaks=[np.where(a[:,k]>.5)[0] for k in (6,10)]
    times=np.flatnonzero(a[:,2]>.5)
    delta=np.asarray([[closest(f,m) for m in peaks] for f in times],int)
    # Positive = the picture peak is later than the accent. Discard a
    # nearest response outside the +/- 6 frame reading window in the log.
    with (here/'Responses.csv').open('w') as fo:
        w=csv.writer(fo)
        w.writerow(['frame','seconds','beat','cues','before_offset_frames','after_offset_frames','before_within_one','after_within_one','before_edit','after_edit'])
        for f,(left,right) in zip(times,delta):
            row=a[f]
            w.writerow([f,round(f/60,6),row[1],'+'.join(notes[f]) or 'accent',
                        left if abs(left)<=6 else '',right if abs(right)<=6 else '',
                        int(abs(left)<=1),int(abs(right)<=1),int(row[5]),int(row[9])])
    both=[]
    with (here/'Coverage.csv').open('w') as fo:
        w=csv.writer(fo)
        w.writerow(['range','start_beat','end_exclusive','accent_count',
                    'before_exact','after_exact','before_within_one','after_within_one'])
        for name,lo,hi in [('Whole film',-6,736),('Opening',-6,160),('Rose',160,224),('Flood',224,288),
                           ('Eclipse',320,384),('Garden',480,496),('Late score',520,720),
                           ('River dial',544,608),('Sapphire',544,560),('Compass',560,576),
                           ('River',576,592),('Arcade',592,608),('Gears',608,640),
                           ('Last chime',656,720),('Red dial',656,672),('Blue dial',672,688),
                           ('Spiral and key',688,704),('Dive',704,720)]:
            sub=delta[(a[times,1]>=lo)&(a[times,1]<hi)]
            r=[name,lo,hi,len(sub),*(sub==0).sum(0),*(abs(sub)<=1).sum(0)]
            w.writerow(r)
            both.append(r)
    return both
if __name__=='__main__':
    for row in map_events():print(*row)

