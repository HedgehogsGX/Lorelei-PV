"""Set up the sculpture lighting study with Blender 4.4.
Run Blender in background mode, passing the path to this file with --python.
Arguments after -- override the file locations. No embedded scripts are needed.
"""
from pathlib import Path
import argparse
import bpy
import json
from math import radians, pi
from mathutils import Vector, Euler
import sys

def options():
    p=argparse.ArgumentParser()
    base=Path(__file__).resolve().parents[1]
    p.add_argument('--art',type=Path,default=base/'Art')
    p.add_argument('--save',type=Path)
    p.add_argument('--motion',type=Path,help='Include the second scene exported by plateau.cpp')
    p.add_argument('--moving-shots',action='store_true',help='Render the second scene when sampling frames')
    p.add_argument('--renders',type=Path)
    p.add_argument('--shots',type=int,nargs='+',default=[1,2,5])
    p.add_argument('--width',type=int,default=768)
    p.add_argument('--samples',type=int,default=10)
    return p.parse_args(sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else [])

def add_node(nt,tag,xy,title):
    n=nt.nodes.new(tag)
    n.label=title
    n.location=xy
    return n

def atmosphere(scene,art):
    world=bpy.data.worlds.new('July light • Rhine plateau')
    world.use_nodes=True
    scene.world=world
    tree=world.node_tree
    tree.nodes.clear()
    link=tree.links.new
    def put(name,x,y,title):
        return add_node(tree,'ShaderNode'+name,(x,y),title)
    rays=put('LightPath',-390,290,'Sky plate only for the lens')
    direction=put('TexCoord',-1370,-200,'World direction')
    rotation=put('Mapping',-1130,-200,'Sky azimuth')
    rotation.vector_type='VECTOR'
    rotation.inputs['Rotation'].default_value[2]=1.38
    rotation.inputs['Scale'].default_value[1]=-1
    sky=put('TexEnvironment',-859,-200,'Kloofendal • July')
    sky.image=bpy.data.images.load(str(art/'July.hdr'))
    sky.image.pack()
    sky.interpolation='Linear'
    link(direction.outputs['Generated'],rotation.inputs['Vector'])
    link(rotation.outputs['Vector'],sky.inputs['Vector'])
    air=put('MixRGB',-537,-179,'Blue aerial perspective')
    air.blend_type='ADD'
    air.inputs[0].default_value=.91
    air.inputs[2].default_value=(.153,.263,.593,1)
    link(sky.outputs[0],air.inputs[1])
    power=put('Background',-295,-208,'Cloud transmission')
    link(air.outputs[0],power.inputs[0])
    power.inputs[1].default_value=.823
    fill=put('Background',-270,47,'Blue skylight in the shadow')
    fill.inputs[0].default_value=(.49,.531,1.0,1)
    fill.inputs[1].default_value=.68
    mix=put('MixShader',23,-28,'Sky & fill')
    link(rays.outputs[0],mix.inputs[0])
    link(fill.outputs[0],mix.inputs[1]);link(power.outputs[0],mix.inputs[2])
    out=put('OutputWorld',263,-2,'')
    link(mix.outputs[0],out.inputs[0])

def light(collection,name,kind,at,aim,rgb,power,size):
    obj=bpy.data.objects.new(name,bpy.data.lights.new(name,kind))
    collection.objects.link(obj)
    obj.location=at
    obj.rotation_euler=(Vector(aim)-Vector(at)).to_track_quat('-Z','Y').to_euler()
    obj.data.energy=power
    obj.data.color=rgb
    if kind=='SUN':
        obj.data.angle=radians(size)
    else:
        obj.data.shape='DISK'
        obj.data.size=size
    return obj

def stone(figure,art):
    # The glTF contains baked pigments and crevice values. For the studio,
    # mix in real grain at two frequencies with object-space projection.
    mat=figure.active_material
    mat.name='Limestone • fine pores over weathering'
    tree=mat.node_tree
    tree.nodes.clear()
    link=tree.links.new
    def put(name,x,y,title):
        return add_node(tree,'ShaderNode'+name,(x,y),title)
    color=put('VertexColor',-829,280,'Stone and recesses')
    color.layer_name=figure.data.color_attributes[0].name
    xyz=put('TexCoord',-1364,-102,'Object space')
    tr=put('Mapping',-1107,-101,'Grain size')
    tr.inputs['Scale'].default_value=(3.805,)*3
    link(xyz.outputs['Object'],tr.inputs[0])
    tex=put('TexImage',-816,-26,'Mineral flecks')
    tex.image=bpy.data.images.load(str(art/'marble_rock_01_diff.jpg'))
    tex.image.pack()
    tex.projection='BOX'
    tex.projection_blend=.36
    link(tr.outputs[0],tex.inputs[0])
    grain=put('TexNoise',-783,-407,'Small pits')
    link(xyz.outputs['Object'],grain.inputs[0])
    grain.inputs['Scale'].default_value=211
    grain.inputs['Detail'].default_value=4.2
    grain.inputs['Roughness'].default_value=.671
    alter=put('MixRGB',-420,285,'Tint')
    alter.blend_type='MULTIPLY'
    alter.inputs[0].default_value=.247
    link(color.outputs['Color'],alter.inputs[1])
    link(tex.outputs[0],alter.inputs[2])
    chalk=put('MixRGB',-190,296,'Pale surfaces')
    chalk.inputs[0].default_value=.079
    chalk.inputs[2].default_value=(.854,.729,.689,1)
    link(alter.outputs[0],chalk.inputs[1])
    surface=put('BsdfPrincipled',119,304,'Weathered stone')
    link(chalk.outputs[0],surface.inputs['Base Color'])
    surface.inputs['Roughness'].default_value=.727
    surface.inputs['IOR'].default_value=1.491
    b1=put('Bump',-421,-237,'Cloth and stone')
    b1.inputs['Strength'].default_value=.47
    b1.inputs['Distance'].default_value=.00167
    link(tex.outputs[0],b1.inputs['Height'])
    b2=put('Bump',-174,-143,'Chiselled grain')
    b2.inputs['Strength'].default_value=.326
    b2.inputs['Distance'].default_value=.00146
    link(grain.outputs['Fac'],b2.inputs['Height'])
    link(b1.outputs[0],b2.inputs['Normal'])
    link(b2.outputs[0],surface.inputs['Normal'])
    out=put('OutputMaterial',490,262,'')
    link(surface.outputs[0],out.inputs[0])
    mat.diffuse_color=(.692,.641,.602,1)
    return mat

def grounds(collection,art):
    """Low terrace behind the pedestal. The portrait lens sits below it."""
    from math import sin,cos,hypot,tau
    from random import Random
    pr=Random(764)
    def make(title,verts,faces):
        data=bpy.data.meshes.new(title)
        data.from_pydata(verts,[],faces)
        data.update()
        o=bpy.data.objects.new(title,data)
        collection.objects.link(o)
        return o
    def grade(x,y):
        base=max(0,min(1,(hypot(x,y)-.93)/1.46))
        return -.0005+base*max(0,min(1,(y+2.33)*3.1))*(.046*sin(3*x+.8*y)+.028*sin(6*x-1.61*y)+.0137*cos(7*y)+.063*sin(.91*y-1.317*x))+.079*max(0,y-3)
    cols=196
    rows=161
    V=[];F=[]
    for j in range(rows):
        y=-2.417+14.93*j/(rows-1)
        for i in range(cols):
            x=24.6*(i/(cols-1)-.5)
            h=grade(x,y)
            n=len(V)
            V.append((x,y,h))
            if i and j:F.append((n-1-cols,n-cols,n,n-1))
    base=make('Plateau • moss on schist',V,F)
    for face in base.data.polygons: face.use_smooth=True
    mat=bpy.data.materials.new('The bank • moss and shale')
    mat.diffuse_color=(.133,.173,.067,1)
    mat.use_nodes=True
    base.data.materials.append(mat)
    tree=mat.node_tree
    link=tree.links.new
    xyz=add_node(tree,'ShaderNodeTexCoord',(-1091,127),'Object space')
    tex=add_node(tree,'ShaderNodeTexImage',(-826,162),'The ground')
    tex.image=bpy.data.images.load(str(art/'mossy_rock_diff.jpg'))
    tex.image.pack()
    tex.projection='BOX'
    tex.projection_blend=.26
    link(xyz.outputs['Object'],tex.inputs[0])
    alter=add_node(tree,'ShaderNodeMixRGB',(-447,242),'Moss')
    alter.blend_type='MULTIPLY'
    alter.inputs[0].default_value=.91
    alter.inputs[2].default_value=(.74,.859,.47,1)
    link(tex.outputs[0],alter.inputs[1])
    surface=tree.nodes['Principled BSDF']
    link(alter.outputs[0],surface.inputs['Base Color'])
    surface.inputs['Roughness'].default_value=.86
    b1=add_node(tree,'ShaderNodeBump',(-372,-149),'Chips')
    b1.inputs['Strength'].default_value=.52
    b1.inputs['Distance'].default_value=.017
    link(tex.outputs[0],b1.inputs['Height'])
    link(b1.outputs[0],surface.inputs['Normal'])
    # Tapered blades stamped along the sides, outside of the camera path.
    colors=[(.183,.21,.038),(.098,.131,.036),(.094,.126,.021),(.416,.31,.091),(.136,.174,.051)]
    V=[];F=[];mc=[]
    for k in range(5226):
        x=pr.uniform(-6.18,5.97)
        y=pr.uniform(-2.212,8.13)
        if abs(x)<1.38+.26*sin(2.716*y) and y<.41:continue
        length=pr.uniform(.047,.194)*(1.+.6*max(0,min(1,y/4)))
        for j in range(7):
            ang=tau*pr.random()
            c=cos(ang);s=sin(ang)
            a=x+.059*c
            b=y+.056*s
            z=grade(a,b)-.008
            h=pr.uniform(.43,1.36)*length
            width=h*pr.uniform(.011,.056)
            w=h*pr.uniform(.16,.9)
            start=len(V)
            col=pr.randrange(len(colors))
            for l in range(4):
                v=l/3
                t=w*v*v
                px=a+c*t+.036*v*v
                py=b+s*t
                ww=width*(1.0-.986*v*v)
                for side in [-1,1]:V.append((px+ww*s*side,py-ww*c*side,z+h*v))
                if l:
                    n=start+2*l
                    F.append((n-2,n-1,n+1,n))
                    mc.append(col)
    grass=make('Plateau • summer grass',V,F)
    for i,col in enumerate(colors):
        m=bpy.data.materials.new(f'Grass • {i+1}')
        m.diffuse_color=(*col,1)
        m.use_nodes=True
        surf=m.node_tree.nodes['Principled BSDF']
        surf.inputs['Base Color'].default_value=(*col,1)
        surf.inputs['Roughness'].default_value=.72
        surf.inputs['Emission Color'].default_value=(*col,1)
        surf.inputs['Emission Strength'].default_value=.21
        grass.data.materials.append(m)
    for f,c in zip(grass.data.polygons,mc):f.material_index=c

def place(obj,collection):
    for other in obj.users_collection:
        other.objects.unlink(obj)
    collection.objects.link(obj)

def set_view(scene,figure,cam):
    bpy.ops.object.select_all(action='DESELECT')
    bpy.context.view_layer.objects.active=figure
    for area in bpy.context.screen.areas:
        if area.type!='VIEW_3D': continue
        space=area.spaces.active
        space.overlay.show_overlays=False
        space.shading.type='SOLID'
        space.shading.color_type='VERTEX'
        space.shading.light='STUDIO'
        space.shading.show_cavity=True
        space.shading.cavity_type='WORLD'
        space.shading.cavity_ridge_factor=.6
        space.shading.cavity_valley_factor=1.28
        space.clip_start=.001
        region=space.region_3d
        region.view_location=Vector((0,-.01,3.17))
        region.view_distance=1.031
        space.camera=cam
        region.view_perspective='CAMERA'
        region.view_camera_zoom=10

def build(art,motion_folder=None):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene=bpy.context.scene
    scene.name='Loreley • a study in stone'
    scene.render.engine='CYCLES'
    scene.cycles.device='CPU'
    scene.cycles.max_bounces=4
    scene.cycles.diffuse_bounces=2
    scene.cycles.glossy_bounces=2
    scene.cycles.samples=64
    scene.cycles.use_denoising=True
    scene.cycles.use_adaptive_sampling=True
    scene.cycles.adaptive_threshold=.017
    scene.render.film_transparent=False
    scene.render.resolution_x=1920
    scene.render.resolution_y=1080
    scene.render.resolution_percentage=100
    scene.render.fps=24
    scene.render.image_settings.file_format='PNG'
    scene.render.filepath='//Study-'
    scene.view_settings.view_transform='AgX'
    scene.view_settings.look='AgX - Medium High Contrast'
    scene.view_settings.exposure=.428
    scene.unit_settings.system='METRIC'
    def collection(name):
        c=bpy.data.collections.new(name)
        scene.collection.children.link(c)
        return c
    model=collection('01   /   Stone')
    lens=collection('02   /   Portrait lenses')
    rig=collection('03   /   Plateau light')
    path=art/'Loreley.glb'
    with path.open('rb') as f:
        f.seek(12)
        n=int.from_bytes(f.read(4),'little')
        f.read(4)
        source=json.loads(f.read(n))
    bpy.ops.import_scene.gltf(filepath=str(path))
    figure=next(obj for obj in scene.objects if obj.type=='MESH')
    figure.name='Loreley • 1979 monument study'
    figure['Reference']='Mariano Pinton, Loreley (1979). Artist reconstruction for LORELEI.'
    figure['Scale']='Approximate. One modelling unit in the film is 20 cm here.'
    place(figure,model)
    stone(figure,art)
    atmosphere(scene,art)
    grounds(collection('04   /   Ground'),art)
    light(rig,'Sun through cloud','SUN',(9.13,-4.67,4.8),(0,0,0),(1,.706,.654),5.86,5.26)
    light(rig,'Warm reflected light','AREA',(-1.31,-3.67,1.62),(0,-.2,3.23),(1,.582,.46),66,3.14)
    light(rig,'Hair • silver rim','AREA',(-.16,2.78,4.32),(0,0,3.17),(.536,.693,1),114,1.43)
    cams=[]
    for i in [3,1,2,4,7,6,8,9,5,0,10,11]:
        row=source['cameras'][i]
        cam=scene.objects[row['name']]
        place(cam,lens)
        cam.data.dof.use_dof=True
        cam.data.dof.focus_distance=row['extras']['focusDistance']
        cam.data.dof.aperture_fstop=[12,4.8,5.6,8.6,9.7,6.9,12.3,6.7,6.3,6.0,16,16][i]
        cam.data.dof.aperture_blades=9
        cam.data.display_size=.056
        cam.data.passepartout_alpha=1
        cam['Cue']=row['extras']['cue']
        cams.append(cam)
    for extra in tuple(bpy.data.collections):
        if len(extra.objects)==0 and not extra.children:
            bpy.data.collections.remove(extra)
    scene.frame_start=1
    scene.frame_end=len(cams)
    for i,cam in enumerate(cams,1):
        cam.name=f'{i:02d}   /   {cam.name}'
        mark=scene.timeline_markers.new(cam.name,frame=i)
        mark.camera=cam
    scene.camera=cams[0]
    movie=None
    if motion_folder:
        sys.dont_write_bytecode=True
        sys.path.insert(0,str(Path(__file__).resolve().parent))
        import motion
        movie=motion.build(scene,source,model,motion_folder.resolve(),light)
        sys.path.pop(0)
        bpy.context.window.scene=scene
    scene.frame_set(1)
    set_view(scene,figure,cams[0])
    return scene,movie

def main():
    args=options()
    scene,movie=build(args.art.resolve(),args.motion)
    if not args.save and not args.renders:
        args.save=args.art.resolve().parents[1]/'Loreley.blend'
    if args.save:
        bpy.context.preferences.filepaths.save_version=0
        for image in bpy.data.images:
            if image.packed_file:
                image.filepath_raw='//Source/Art/'+Path(image.filepath).name
        bpy.ops.wm.save_as_mainfile(filepath=str(args.save.resolve()),compress=True,relative_remap=False)
    if args.renders:
        if args.moving_shots:
            if not movie:
                raise ValueError('--moving-shots needs --motion')
            scene=movie
            bpy.context.window.scene=scene
        scene.render.resolution_x=args.width
        scene.render.resolution_y=args.width*9//16
        scene.cycles.samples=args.samples
        scene.render.use_persistent_data=True
        for f in args.shots:
            scene.frame_set(f)
            scene.render.filepath=str(args.renders.resolve()/f'cycle-{f}.png')
            print('CAMERA',scene.camera.name,scene.render.filepath,flush=True)
            bpy.ops.render.render(write_still=True)
if __name__=='__main__':
    main()
