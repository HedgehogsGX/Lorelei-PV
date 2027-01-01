"""The rose and the aisle. Run with Rose/build.py in Blender 4.4."""
import sys
from pathlib import Path
folder=Path(__file__).resolve().parent
sys.path.insert(0,str(folder.parent))
sys.dont_write_bytecode=True
from CameraStudy import *

root,dest=map(Path,sys.argv[sys.argv.index('--')+1:])
s=prepare('The rose and the aisle',1071,2772)
rig=collection('01   /   Camera rail')
nave=collection('02   /   Flooded nave')
first=collection('03   /   Window')
second=collection('04   /   Aisle')
lamps=collection('05   /   Lighting')
rows=np.loadtxt(root/'moves.txt')
materials=palette()
angle=92+192*3600/215-2771
# One shared tangent for lens and bank. Travel and aim are expressed in
# each camera's local coordinate frame. All slopes here are per frame.
step=215/3600
mm=-.5*(54*9/32)*.110*step/math.sin(math.radians(48.87*.5))**2
locks=[]
for track,vector in enumerate([(-.17764,.95897,-.22095),(.19397,.94567,-.26094)]):
    poses=rows[rows[:,0]==track];p=poses[np.argmin(abs(poses[:,1]-angle))]
    d={axis:velocity*4.94*step for axis,velocity in zip('xyz',vector)}
    d.update(lens=mm,pitch=.214*step,yaw=.062*step/math.sin(p[6]))
    locks.append({angle:d})
cams,cuts=cameras(s,rig,rows,['I    Rose window','II    Aisle'],{angle:.438*step},locks)
s['Lens change at beat 192']=mm
s['Shared roll key']=angle
s['Angular speed at beat 192']=-.438*180/math.pi
s['Source frames']='2772 to 3842 inclusive'
print('Building the nave',flush=True)

def load(name):return read_mesh(root,name,materials)
for asset,label in [('rib','Gothic bay'),('aisle','Walkway')]:
    mesh=load(asset)[0]
    for i in range(23):
        o=put(label+'  %02d'%(i+1),nave,mesh)
        o.location.y=-33.6+6.72*i

# Surface at world water level. A half-height plane also clips the
# submerged base of the monument in the shaded viewport.
surface=material('Water',(.008,.028,.063),.61,.16)
geo=bpy.data.meshes.new('Pool')
geo.from_pydata([(-15,-44,.001),(15,-44,.001),(15,142,.001),(-15,142,.001)],[],[(0,1,2,3)])
geo.materials.append(surface)
water=put('Water',nave,geo)
o=put('Pedestal',first,load('well')[0]);visible(o,cuts,[0])

def monument():
    # Voxel clustering, in original object space. The hero stone has
    # 3.4 M triangles in the film and needs a lighter navigation mesh.
    with (folder.parent/'Art'/'Monument.mesh').open('rb') as f:
        n,m=struct.unpack('<II',f.read(8))
        p=np.fromfile(f,'<f4',7*n).reshape(n,7)[:,:3].copy()
        faces=np.fromfile(f,'<u4',3*m).reshape(m,3)
    q=np.rint((p-p.min(axis=0))/.032).astype('i8')
    token=q[:,0]+q[:,1]*1024+q[:,2]*1024*1024
    _,inv,counts=np.unique(token,return_inverse=True,return_counts=True)
    inv=inv.ravel().astype('i')
    pts=np.stack([np.bincount(inv,p[:,i])/counts for i in (0,2,1)],axis=1)
    pts[:,1]*=-1
    tri=inv[faces]
    keep=(tri[:,0]!=tri[:,1]) & (tri[:,1]!=tri[:,2]) & (tri[:,0]!=tri[:,2])
    tri=tri[keep]
    # Suppress doubled faces at merged creases.
    form=np.sort(tri,axis=1).astype('i8')
    identifier=form[:,0]+len(pts)*(form[:,1]+len(pts)*form[:,2])
    tri=tri[np.unique(identifier,return_index=True)[1]]
    mesh=make_mesh('Monument   /   reduced',pts,tri,np.full(len(tri),13,'i'),materials)
    o=put('Lorelei',first,mesh)
    o.rotation_euler.z=-.129
    o.location=(0,-2.43,4.45)
    o.scale=(.411,)*3
    visible(o,cuts,[0])
    print('Monument proxy',len(tri),'faces',flush=True)
monument()

static=load('rose')[0]
for i,tag,g,pos in [(0,'A',first,(0,0,7.63)),(1,'B',second,(0,106.2,5.24))]:
    o=put('Rose  '+tag,g,static)
    o.location=pos
    data=rows[rows[:,0]==i]
    times=data[:,1]
    visible(o,cuts,[i])
    sample(o,'rotation_euler',1,times,-np.unwrap(data[:,12]),.00063,'Metal')
    for axis in range(3):sample(o,'scale',axis,times,data[:,13],.00151,'Kick')
    for label,key in [('Iris','rose'),('Light paths','trail')]:
        mesh,t,pts=load(key+tag)
        a=put(label+'  '+tag,g,mesh)
        visible(a,cuts,[i]);animate_shape(a,t,pts)
        print(a.name,len(pts),'shapes',flush=True)
        del pts

rings=[load('aperture0')[0],load('aperture1')[0]]
teeth=load('teeth')[0]
panel=put('Halo',first,rings[1])
panel.location=(0,.26,7.63)
panel.scale=(4.019,)*3
visible(panel,cuts,[0])
A=rows[rows[:,0]==0]
sample(panel,'rotation_euler',1,A[:,1],-.346*(A[:,1]+2771)/60,.00021,'Outer rim')
B=rows[rows[:,0]==1]
time=(B[:,1]+2771)/60
t=B[:,2]-192
speed=t+.64*(.152*np.sin(t*np.pi*.5)+.027*np.sin(t*np.pi))
for j,z in enumerate([14.19,2.37,-11.93,-25.31,-34.8,-43.7,-55.14,-67.8,-82.43,-90.77],1):
    p=(0,-z,5.21 if j==6 else 4.44+.811*math.sin(1.83*j+2.13))
    radius=4.64+.241*np.sin(time*1.7+j)
    for label,mesh,rot in [('Gate',rings[j%2],time*(.81 if j%2 else -.64)),('Indices',teeth,(1 if j%2 else -1)*.132*speed)]:
        if j%3==0 and label=='Indices':continue
        o=put(label+'  %02d'%j,second,mesh)
        o.location=p
        visible(o,cuts,[1])
        sample(o,'rotation_euler',1,B[:,1],-rot,.00076,'Portal')
        for axis in range(3):sample(o,'scale',axis,B[:,1],radius,.00179,'Radius')
for j in range(10):
    y=13.3*j-9.
    area('Clerestory %02d'%j,lamps,(3.97,y,10.71),(0,y+3,2.81),931,(.643,.772,1),6.7)
    if j%2:area('Warm rim %02d'%j,lamps,(-4.24,y+4.86,6.77),(0,y-2,4.39),734,(1,.316,.163),5.4)
area('Rose wash',lamps,(-2.49,-5.84,9.67),(0,-1.62,4.73),1495,(1,.753,.51),4.15)
# Timing reference, separate from the camera actions. Hinges move
# through the absolute shape keys on Iris A and Iris B.
window_file=folder.parent/'Score'/'Window.csv'
attacks=np.loadtxt(window_file,skiprows=1,delimiter=',',usecols=(0,2,3,4))
s['Scored strokes']=len(attacks)
for part,group,start,end in [('Rose',first,2772,3307),('Aisle',second,3307,3843)]:
    events=attacks[(attacks[:,0]>=start)&(attacks[:,0]<end)]
    guide=bpy.data.objects.new(part+'   /   Music cues',None)
    group.objects.link(guide)
    guide.empty_display_type='PLAIN_AXES'
    guide.empty_display_size=.03
    guide.hide_render=True
    guide['About']='Timing reference. The corresponding poses are keyed on the iris and light paths.'
    action(guide,part+'   /   Accents')
    times=np.arange(start,end)
    for j in range(8):
        v=np.zeros(len(times))
        for f,pair,gain,upper in events:
            if int(pair)==j:v[int(f)-start]=gain
        prop='Sector %02d'%(j+1)
        guide[prop]=0.
        linear(guide,'["'+prop+'"]',0,times-2771,v,'Score',True)
soundtrack(s,root/'The rose.wav')
for b in [164,168,172,176,180,184,188,196,200,204,208,212,216,220]:
    s.timeline_markers.new(str(b),frame=round(92+b*3600/215-2771))
finish(s,cams,rows,422,dest,
"""LORELEI     /     The rose and the aisle

The camera is selected. Open the Graph Editor and expand Bank.
The same Z rotation action is attached to both camera bodies. The
timeline switches from window to aisle at frame 536. The bank passes
a single handle at local frame 535.88372, precisely on beat 192.
Its incoming and outgoing slopes match at 25.1 degrees per beat.
The Blender Z sign is the inverse of the image roll used in the film.
The two focal lengths and their slopes meet at the same fractional
frame. Travel speed is 4.94 units per beat, with the pan and tilt
directions matched in the local coordinates of the two shots.

Move each parent to change travel or aim independently. Select its
camera data to adjust focal length and focus. Play the packed music
with the 60 fps timeline. The edit scene uses reduced stone, a simple
water plane and a pose per frame for the iris and light trails.
Select Rose / Music cues or Aisle / Music cues to see the eight
accent sectors in the Graph Editor. The 86 strokes are a timing
guide. Edit actual deformation using the absolute shape keys.
For finished lighting, reflections and effects, use Source/project.py.
""")

