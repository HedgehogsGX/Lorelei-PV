"""Blender 4.4 session for the drop. Run with River/build.py."""
import sys, csv
from collections import defaultdict
from pathlib import Path
folder=Path(__file__).resolve().parent
sys.path.insert(0,str(folder.parent))
sys.dont_write_bytecode=True
from CameraStudy import *
root,dest=map(Path,sys.argv[sys.argv.index('--')+1:])
scene=prepare('The river dial',1072,9201)
rig=collection('01   /   Camera rail')
music=collection('02   /   Score')
dome=collection('03   /   Flooded observatory')
river=collection('04   /   On the river')
aisle=collection('05   /   Across the arcade')
light=collection('06   /   Light')
mats=palette()
mats[18]=material('Hills',(.037,.092,.183),0,.91)
mats[17]=material('Walnut',(.133,.057,.037),.1,.41)
mats[14]=material('Slate',(.097,.089,.184),.14,.57)
rows=np.loadtxt(root/'moves.txt')
f=lambda beat:92+beat*3600/215-9200
joins={f(560):-.353*215/3600,f(576):.305*215/3600,f(592):.241*215/3600}
cams,cuts=cameras(scene,rig,rows,['I    The sapphire','II    Compass','III    On the river','IV    The arcade'],joins)
scene['Source frames']='9201 to 10272 inclusive'
channels=put('Score   /   Accent envelopes',music)
action(channels,'Note envelopes   /   60 fps')
frame_rows=rows[np.isclose(rows[:,1]%1,0)]
assert len(frame_rows)==1072
for i,key in enumerate(['Bass','Accent','Bright','Run','Air','Travel of upper ring','Bass advance']):
    channels[key]=0.0
    y=frame_rows[:,12+i]
    sample(channels,'["'+key+'"]',0,frame_rows[:,1],y,.0021,key)
for b in range(548,608,4):
    if b%16:scene.timeline_markers.new('Beat %s'%b,frame=round(f(b)))

items=defaultdict(list)
for line in (root/'actors.txt').read_text().splitlines():
    tag,i,j,*data=line.split()
    code=0 if int(i)<2 else int(i)
    if tag=='arch' and int(i)==1:continue
    items[(code,tag,int(j))].append([float(n) for n in data])
cache={}
def static(name):
    if name not in cache:cache[name]=read_mesh(root,name,mats)[0]
    return cache[name]

def transfer(o,data,uses):
    times=data[:,0]
    loc=data[:,1:4]
    basis=data[:,4:].reshape(-1,3,3).transpose(0,2,1)
    length=np.linalg.norm(basis[:,:,0],axis=1)
    assert (length>0).all()
    rot=basis/length[:,None,None]
    quat=np.asarray([tuple(Matrix(r).to_quaternion()) for r in rot])
    for j in range(1,len(quat)):
        if np.dot(quat[j-1],quat[j])<0:quat[j]*=-1
    o.location=loc[0]
    o.rotation_mode='QUATERNION'
    o.rotation_quaternion=quat[0]
    o.scale=[length[0]]*3
    visible(o,cuts,uses)
    if len(data)<2:return
    for prop,group,values,tolerance in [
        ('location','Travel',loc,.00068),
        ('rotation_quaternion','Gimbal',quat,.00011),
        ('scale','Expansion',np.stack([length]*3,axis=1),.0005)]:
        for axis,y in enumerate(values.T):
            if np.ptp(y)>tolerance:sample(o,prop,axis,times,y,tolerance,group)
objects={}
title=dict(hull='Skiff',card='Card',arch='Stone arch',rhine='Riverbanks',rose='Escapement',
           sapphire='Sapphire',ecliptic='Engraved meridian',equator='Inner ring',horizon='Horizon ring')
for (shot,tag,j),values in sorted(items.items()):
    g=[dome,dome,river,aisle][shot]
    name=title.get(tag,tag)+('  %02d'%(j+1) if tag=='arch' else '')
    o=put(name,g,static(tag))
    transfer(o,np.array(values),[0,1] if not shot else [shot])
    objects[shot,tag,j]=o
print('Set',len(objects),'actors',flush=True)
for tag,title in [('stream','Red and blue courses'),('iris','Clock iris')]:
    geo,times,points=read_mesh(root,tag,mats)
    o=put(title,aisle,geo)
    visible(o,cuts,[3]);animate_shape(o,times,points)
    print(tag,len(points),'shapes',flush=True)
    del points

# Source order and selection are the same as in Score/Perform.h.
with (folder.parent/'Score'/'Orchestration.csv').open() as fd:sheet=list(csv.DictReader(fd))
upper=[v for v in sheet if v['event'] in ('accent','bright')]
run=[v for v in sheet if v['event']=='run']
def envelope(t,e):
    d=t-(float(e['frame'])-9200)
    w=float(e['weight'])*np.exp(-np.maximum(0.,d-.16)/(5.61 if e['event']=='accent' else 3.44))
    smooth=lambda q:np.clip(q,0,1)**2*(3-2*np.clip(q,0,1))
    return w*smooth((d+1.09)/.96)*smooth((21-d)/6.)
for zone in [0,2]:
    parent=objects[zone,'ecliptic',0];g=dome if zone==0 else river
    for j in range(24):
        a=j*math.tau/24
        p=put('Pin  %02d'%(j+1),g,static('point'))
        p.parent=parent
        p.location=(.94*math.cos(a),-.055,.94*math.sin(a))
        p.rotation_euler=(math.pi/2,-a+math.pi/2,0)
        visible(p,cuts,[0,1] if zone==0 else [2])
        t=np.arange(1,1073,dtype='d')
        y=np.zeros_like(t)
        for k,e in enumerate(upper):
            if k*5%24==j and 9179<=int(e['frame'])<10005:y=np.maximum(y,envelope(t,e))
        for axis in range(3):sample(p,'scale',axis,t,.003+.89*y,.006,'Strike')

def ring(g,name,o,r,normal='level',w=.014):
    curve=bpy.data.curves.new(name,'CURVE');curve.dimensions='3D'
    curve.bevel_depth=w;curve.bevel_resolution=2
    p=curve.splines.new('POLY');p.points.add(143)
    coords=np.linspace(0,math.tau,144,endpoint=False)
    for j,a in enumerate(coords):
        p.points[j].co=(r*math.cos(a),r*math.sin(a) if normal=='level' else 0,0 if normal=='level' else r*math.sin(a),1)
    p.use_cyclic_u=True
    curve.materials.append(mats[4])
    w=put(name,g,curve)
    w.location=o;return w
for i,r in enumerate([1.013,1.07,1.29]):
    a=ring(dome,'Compass   /   %d'%(i+1),(0,0,.134),5.87*r)
    visible(a,cuts,[0,1])
    t=np.array([1,f(554.13),f(560),1072])
    for axis in range(3):linear(a,'scale',axis,t,[.001,.001,1,1],'Lift')
for j in range(16):
    if j%3==1:
        a=ring(aisle,'Guide   /   %d'%j,(0,-4.03+(j-5)*5.96,5.11),4.116,'up',.024)
        visible(a,cuts,[3])
for j,event in enumerate(run):
    for side in range(2):
        a=math.pi*j/len(run)+side*math.pi
        o=put('Reed  %02d   %s'%(j+1,'A' if side==0 else 'B'),aisle,static('point'))
        o.location=(4.34*math.cos(a),-(-56.64+.87),6.379+4.34*math.sin(a))
        o.rotation_euler=(math.pi/2,-a+math.pi/2,0)
        visible(o,cuts,[3])
        t=float(event['source_frame'])-9200
        for ax in range(3):linear(o,'scale',ax,[t-1,t+.69,t+6,t+15],[.001,6.5,4.2,3.1],'Reed')
water=material('River',(.013,.091,.16),.67,.144)
geo=bpy.data.meshes.new('River')
geo.from_pydata([(-160,-160,0),(160,-160,0),(160,160,0),(-160,160,0)],[],[(0,1,2,3)])
geo.materials.append(water)
put('The Rhine',light,geo)
world=scene.world
world.color=(.036,.087,.16)
world.node_tree.nodes['Background'].inputs[1].default_value=1.14
data=bpy.data.lights.new('Sun','SUN');data.energy=2.9;data.angle=.091
sun=put('Sun',light,data)
sun.rotation_euler=(.57,-.68,-.43)
area('Soft gold',light,(-5.37,-5.71,11.4),(0,0,3.7),1361,(1,.617,.396),6.7)
area('Silver',light,(6.28,3.71,8.67),(0,0,3.7),1796,(.316,.467,1),4.93)
area('Arcade',light,(-2.4,48.66,8.17),(0,56.61,5.4),1951,(.61,.87,1),7.16)
soundtrack(scene,root/'River.wav')
finish(scene,cams,rows,168,dest,
"""LORELEI     /     The river dial
The third drop spans local frames 1–1072. At 60 fps the three edits
are on frames 269, 537 and 805, on musical quarters 560, 576 and 592.

Select any camera and open the Graph Editor. All four use one local
roll action with subframe keys. Each parent has independent travel,
pan and tilt. The lens carries focus and focal length. In Score, the
envelopes separate bass, upper notes, the last run and high energy.
The pin brightness is represented by scale. The 21 pairs of reeds
use the fractional note times from the audio analysis.

This scene is for camera editing. It retains the main moving meshes,
architecture and skiff. Reflections, sky lighting, secondary ornament,
the engraved card, particles and the film grade belong to the Metal film.
""")

