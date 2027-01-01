"""Blender 4.4 garden take. Run Garden/build.py from the source package."""
import sys
from pathlib import Path
folder=Path(__file__).resolve().parent
sys.path.insert(0,str(folder.parent))
sys.dont_write_bytecode=True
from CameraStudy import *
root,dest=map(Path,sys.argv[sys.argv.index('--')+1:])
scene=prepare('The garden',268,8130)
rig=collection('01   /   Camera rail')
statue=collection('02   /   Limestone')
flowers=collection('03   /   The rose')
lamps=collection('04   /   Afternoon sun')
mats=palette()
mats[13]=material('Pale limestone',(.653,.541,.463),.022,.57)
mats[3]=material('Golden pollen',(.973,.527,.041),.36,.36)
mats[4]=material('Pollen in light',(1.,.752,.196),.18,.25,.36)
mats[15]=material('Calyx',(.074,.183,.024),0,.56)
mats[17]=material('Stem',(.115,.245,.045),0,.54)
rows=np.loadtxt(root/'moves.txt')
f=lambda beat:92+beat*3600/215-8129
mm=-.5*(54*9/32)*math.radians(.38)*215/3600/math.sin(math.radians(35.08*.5))**2
cams,cuts=cameras(scene,rig,rows,['I    In sunlight','II    The garden'],{f(488):-.082625*215/3600},
                  [{f(488):{'lens':mm}} for _ in range(2)])
scene['Lens change at beat 488']=mm
assert cuts==[1,135]
scene['Source frames']='8130 to 8397 inclusive'
scene['Camera switch']=float(f(488))
scene['Roll on the cut']=4.7341
scene['Lens gate in mm']=54.
for c in cams:
    c.data.dof.aperture_fstop=8.5
    c.data.display_size=.115
    c.parent.empty_display_size=.085
for beat in [482,484,486,489,490,492,494]:
    scene.timeline_markers.new('Beat '+str(beat),frame=round(f(beat)))

# Read only the upper part of the original carving. Keep its full
# triangle density and native position in front of the first camera.
stone=folder.parent/'Art'/'Monument.mesh'
n,m=np.fromfile(stone,dtype='<u4',count=2).astype('i8')
xyz=np.memmap(stone,mode='r',dtype='<f4',offset=8,shape=(n,7))[:,:3]
tri=np.memmap(stone,mode='r',dtype='<u4',offset=8+28*int(n),shape=(m,3))
valid=xyz[:,1]>-1.38
remap=valid.cumsum(dtype='i')-1
indices=tri[valid[tri].all(axis=1)]
coords=xyz[valid][:,[0,2,1]].copy()
coords[:,1]*=-1.
mesh=make_mesh('The monument',coords,remap[indices],np.full(len(indices),13,'i'),mats)
bust=put('Limestone   /   Upper carving',statue,mesh)
visible(bust,cuts,[0])
print('Carving',len(coords),len(indices),flush=True)
del xyz,tri,valid,remap,indices,coords

for code,name,col in [
    ('Outer','01   /   Guard petals',(.858,.237,.297)),
    ('Middle','02   /   Middle whorl',(.984,.448,.516)),
    ('Inner','03   /   Inner whorl',(1.,.619,.592)),
    ('Heart','04   /   Stamens',None),('Leaves','05   /   Calyx, stem and leaves',None)]:
    if col:
        mats[41]=material(name,col,.04,.51)
        mats[41].node_tree.nodes.get('Principled BSDF').inputs['Subsurface Weight'].default_value=.034
    if code=='Heart':mats[17]=material('Filaments',(.993,.669,.269),.12,.46)
    if code=='Leaves':mats[17]=material('Stem',(.115,.245,.045),0,.54)
    mesh,times,points=read_mesh(root,code,mats)
    assert len(times)==134 and min(times)==135 and max(times)==268
    mesh.polygons.foreach_set('use_smooth',np.ones(len(mesh.polygons),bool))
    obj=put(name,flowers,mesh)
    animate_shape(obj,times,points)
    visible(obj,cuts,[1])
    obj['Pose range']='Frames 135 to 268'
    print('Poses',code,len(times),flush=True)

for i,tag in enumerate(['Raking light','Backlight']):
    a=rows[rows[:,0]==i]
    data=bpy.data.lights.new(tag,'SUN')
    data.angle=.13;data.color=(1.,.762,.56)
    p=put(tag,lamps,data);p.rotation_mode='XYZ'
    angles=np.unwrap(np.asarray([tuple((-Vector(d)).to_track_quat('-Z','Y').to_euler()) for d in a[:,12:15]]),axis=0)
    action(p,tag)
    for k in range(3):sample(p,'rotation_euler',k,a[:,1],angles[:,k],.00031,'Window')
    action(data,tag+'   /   Strength')
    sample(data,'energy',0,a[:,1],a[:,15]*1.8,.0004,'Sunlight')
    visible(p,cuts,[i])
area('Sky fill',lamps,(-1.1,-2.3,2.8),(.1,-.28,.16),48,(.693,.766,1),3.4)
area('Return light',lamps,(2.8,-1.9,.58),(.11,-.13,0),36,(1,.698,.573),1.9)
scene.world.node_tree.nodes['Background'].inputs[0].default_value=(.34,.42,.59,1)
scene.world.node_tree.nodes['Background'].inputs[1].default_value=.39
soundtrack(scene,root/'Garden.wav')
finish(scene,cams,rows,188,dest,
"""THE GARDEN    /    480 to 496

Play at 60 fps. Local frames 1 to 134 show the carved eye. The rose
takes over at frame 135. Its camera and the portrait camera share one
roll action. The key sits at frame 134.16279, on beat 488. The turn
continues at 4.73 degrees per beat with the same lens change.

Select either camera for Bank. Select its parent for the travel and
aim curves. The lens and depth of field sit on the camera data. The
three whorls are independent. Each has 134 absolute shape keys.
Edit Evaluation Time to hold the centre closed or change the first
release. The music is packed. Frame 1 is film frame 8130.

The native render adds the garden, drifting petals, sky, surface
textures and final light treatment. This study keeps the two main
forms isolated for editing.
""")

