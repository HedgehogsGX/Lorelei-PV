"""Translate the measured attacks into local instrument cues.
Does not change clip lengths. The original grid remains the macro clock.
"""
from pathlib import Path
import csv
from math import floor
import numpy as np
root=Path(__file__).resolve().parent
attacks=np.loadtxt(root/'Peaks.csv',delimiter=',',skiprows=1)
data=np.loadtxt(root/'Frames.csv',delimiter=',',skiprows=1)
def f(b):return 92+b*3600/215
def b(q):return (q-92)*215/3600
def nearest(x):return floor(x+.5)
def sheet():
    cues=[]
    def add(t,kind,weight):
        frame=nearest(t)
        if t<f(520)-1.75 or t>=f(720):return
        cues.append((frame,kind,float(min(weight,1.29)),float(t)))
    # The carrier. A beat with no plausible low-band attack gets a dim
    # engraving only. A sustained note should never fire a false crash.
    for n in range(520,720):
        choices=attacks[np.abs(attacks[:,0]-n)<.143]
        if len(choices):
            row=choices[np.argmax(.62*choices[:,4]+.38*choices[:,6])]
            if row[4]>.32:
                add(row[2],'bass',(.55+.51*row[4])*(1 if n%4==0 else .78))
                continue
        add(f(n),'grid',.27 if n%4==0 else .142)
    # Every top-four-percent local onset appears at its own video frame.
    # Retain the offbeats. No snapping a second time to the musical grid.
    for j in np.where(data[:,3]>0)[0]:
        add(j,'accent',.59+.424*data[j,2])
    # Lighter attacks use the secondary rail. Leave at least four frames
    # between its own markers, even in a triplet run.
    blocked=[q for q,kind,_,_ in cues if kind=='accent']
    for row in sorted(attacks,key=lambda v:-v[5]):
        if row[0]<520 or row[0]>720 or row[5]<.684:continue
        i=nearest(row[2])
        if any(abs(other-i)<4 for other in blocked):continue
        add(row[2],'bright',.55*row[5])
        blocked.append(i)
    # The lead comes to the front in the 4-beat run to the clock.
    # A separate bank of pins plays the quiet notes in between the accents.
    for row in attacks:
        if 603.85 <= row[0] < 607.9:add(row[2],'run',.49+.43*row[6])
    cues.sort()
    return cues
def write():
    cues=sheet()
    ids=dict(grid=0,bass=1,accent=2,bright=3,run=4)
    with (root/'Orchestration.csv').open('w') as handle:
        w=csv.writer(handle)
        w.writerow(['frame','time_seconds','beat','event','weight','source_frame'])
        for i,k,p,t in cues:w.writerow([i,round(i/60,5),round(b(i),5),k,round(p,5),round(t,4)])
    # A lower-rate envelope for perceived brightness density. Align its
    # samples to four 60 Hz frames. Filtered on both sides in measure.py.
    lowest=round(f(515));density=data[lowest::4,8]
    with (root/'Events.h').open('w') as out:
        out.write('#pragma once\n// Regenerate with Score/measure.py and Score/arrange.py.\nnamespace score {\n')
        out.write('struct Note { int frame; int kind; float gain; };\nconstexpr Note notes[]={\n')
        for j,(frame,k,p,t) in enumerate(cues):
            out.write('{%d,%d,%.5ff},'%(frame,ids[k],p))
            if j%6==5:out.write('\n')
        out.write('\n};\nconstexpr int start=%d;\nconstexpr float density[]={\n'%lowest)
        for j,p in enumerate(density):
            out.write('%.5ff,'%p)
            if j%10==9:out.write('\n')
        out.write('\n};\nconstexpr float run[]={\n')
        for frame,k,p,t in cues:
            if k=='run': out.write('%.4ff,'%t)
        out.write('\n};\n}\n')
    for l,r in [(520,544),(544,560),(560,568),(568,576),(576,592),(592,608),(608,640),(640,656),(656,720)]:
        print(l,r,{k:sum(1 for i,t,p,s in cues if k==t and f(l)-1.5<=i<f(r)-1.5) for k in ids})
if __name__=='__main__': write()
