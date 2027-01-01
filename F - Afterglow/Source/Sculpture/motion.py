"""Animate the four monument shots in a separate Blender scene.

plateau.cpp writes the original camera, focus and dressing for each shot.
Only Blender data is saved in the .blend. Playback needs no scripts or add-ons.
"""
import bpy
from math import tan, pi, sin, cos
from mathutils import Matrix, Vector
import numpy as np

UNIT = .2
TURN = Matrix.Rotation(pi/2,4,'X')
FIRST, STOP = 1164, 1700
FRAMES = STOP - FIRST
NAMES = ['Hand on the knee','Through the leaves','Above the Rhine','The hilltop']
GROWTH = {'aspen':'Aspen','summer':'Green bough','blades':'Meadow grass',
          'summit':'Moss and earth','verge':'Grasses, flowers and scree'}

def transform(row,origin):
    m=Matrix.Identity(4)
    for k in range(3):
        m.col[k].xyz=Vector(row[3*k:3*k+3])
    m.translation=Vector(row[9:12])*UNIT + origin
    return TURN @ m

def shader(name,ground):
    mat=bpy.data.materials.new(name)
    mat.use_nodes=True
    mat.diffuse_color=(.081,.167,.039,1)
    nt=mat.node_tree
    def new(kind,label,x,y=0):
        n=nt.nodes.new('ShaderNode'+kind)
        n.label=label
        n.location=(x,y)
        return n
    link=nt.links.new
    nt.nodes.clear()
    c=new('VertexColor','Pigment',-910,180)
    c.layer_name='Pigment'
    uv=new('TexCoord','Local coordinates',-1160,-155)
    if ground:
        noise=new('TexImage','Schist and moss',-830,-128)
        noise.image=next(i for i in bpy.data.images if 'mossy_rock_diff' in i.name)
        noise.projection='BOX'
        noise.projection_blend=.27
        link(uv.outputs['Object'],noise.inputs['Vector'])
        pattern=new('MixRGB','Soil and stone',-430,206)
        pattern.blend_type='MULTIPLY'
        pattern.inputs[0].default_value=.908
        link(c.outputs[0],pattern.inputs[1])
        link(noise.outputs[0],pattern.inputs[2])
        bump=new('Bump','Small stones',-405,-122)
        bump.inputs['Distance'].default_value=.012
        bump.inputs['Strength'].default_value=.37
        link(noise.outputs[0],bump.inputs['Height'])
    else:
        noise=new('TexNoise','Light between leaves',-850,-214)
        noise.inputs['Scale'].default_value=7.4
        noise.inputs['Detail'].default_value=2.6
        link(uv.outputs['Generated'],noise.inputs['Vector'])
        ramp=new('ValToRGB','Pale tips',-592,-200)
        ramp.color_ramp.elements[0].position=.24
        ramp.color_ramp.elements[0].color=(.37,.45,.38,1)
        ramp.color_ramp.elements[1].position=.693
        ramp.color_ramp.elements[1].color=(1.66,1.46,1.27,1)
        link(noise.outputs[0],ramp.inputs[0])
        pattern=new('MixRGB','Mottled leaf',-282,201)
        pattern.blend_type='MULTIPLY'
        pattern.inputs[0].default_value=1.
        link(c.outputs[0],pattern.inputs[1])
        link(ramp.outputs[0],pattern.inputs[2])
    surf=new('BsdfPrincipled','Matte ground' if ground else 'Waxy cuticle',20,193)
    link(pattern.outputs[0],surf.inputs['Base Color'])
    surf.inputs['Roughness'].default_value=.82 if ground else .61
    out=new('OutputMaterial','',835,170)
    if ground:
        link(bump.outputs[0],surf.inputs['Normal'])
        link(surf.outputs[0],out.inputs[0])
    else:
        surf.inputs['IOR'].default_value=1.401
        link(pattern.outputs[0],surf.inputs['Emission Color'])
        surf.inputs['Emission Strength'].default_value=.366
        back=new('BsdfTranslucent','Light passing through',40,347)
        link(pattern.outputs[0],back.inputs[0])
        mix=new('MixShader','Silver underside',516,170)
        mix.inputs[0].default_value=.34
        link(surf.outputs[0],mix.inputs[1])
        link(back.outputs[0],mix.inputs[2])
        link(mix.outputs[0],out.inputs[0])
    return mat

def breeze(obj,v,positions):
    # Each linked tree shares animated shape keys. The fine gust follows
    # the faster of the two harmonics in the Metal leaf wind.
    obj.shape_key_add(name='At rest',from_mix=False)
    amp=(v[:,6]*UNIT/3.8).astype('f')
    phase=v[:,0]*4.23+v[:,1]*1.54
    a,b=np.sin(phase),np.cos(phase)
    c,d=.013*np.sin(3*phase),.019*np.sin(2.5*phase)
    z=np.zeros_like(a)
    def key(label,x,y,z,fun):
        k=obj.shape_key_add(name=label,from_mix=False)
        k.slider_min=-1
        k.slider_max=1
        value=positions+np.column_stack((x,y,z))*amp[:,None]
        k.data.foreach_set('co',value.astype('f').ravel())
        for f in [*range(1,FRAMES,5),FRAMES]:
            k.value=fun(1.8*(FIRST+f-1)/60.)
            k.keyframe_insert('value',frame=f,group='Summer breeze')
    key('Sway A',.029*a,.037*b,z,cos)
    key('Sway B',.029*b,-.037*a,z,sin)
    key('Flutter',d,z,c,lambda t:sin(2.5*t))

def prototype(folder,tag,mat):
    with (folder/(tag+'.dat')).open('rb') as src:
        nv,nf=map(int,np.fromfile(src,'<u4',2))
        v=np.fromfile(src,'<f4',10*nv).reshape(nv,10)
        tri=np.fromfile(src,'<u4',3*nf).astype('i')
        assert len(tri)==3*nf and not src.read(1)
    pos=np.ascontiguousarray(v[:,:3]*UNIT)
    mesh=bpy.data.meshes.new(GROWTH[tag])
    mesh.vertices.add(nv)
    mesh.vertices.foreach_set('co',pos.ravel())
    mesh.loops.add(3*nf)
    mesh.loops.foreach_set('vertex_index',tri)
    mesh.polygons.add(nf)
    mesh.polygons.foreach_set('loop_start',np.arange(0,3*nf,3,dtype='i'))
    mesh.update(calc_edges=True)
    if tag=='summit':
        mesh.polygons.foreach_set('use_smooth',np.full(nf,True,dtype=bool))
    color=np.ones((nv,4),dtype='f')
    color[:,:3]=v[:,3:6]
    leaf=(v[:,7]==1)
    # A central vein and lighter serrations from the film's leaf UVs.
    mid=np.abs(v[leaf,8]-.5)
    vein=np.power((1+np.cos(v[leaf,9]*44-mid*22))*.5,16)
    color[leaf,:3]*=(.84+.32*v[leaf,9]+.17*vein+.21*(mid<.055))[:,None]
    colors=mesh.color_attributes.new(name='Pigment',type='BYTE_COLOR',domain='POINT')
    colors.data.foreach_set('color',color.ravel())
    mesh.materials.append(mat)
    return mesh,v,pos

def only_in(obj,begin,end):
    states={1:begin>1,begin:False}
    if end<=FRAMES:states[end]=True
    for f,hide in states.items():
        for attr in ('hide_viewport','hide_render'):
            setattr(obj,attr,hide)
            obj.keyframe_insert(data_path=attr,frame=f,group='Cut')

def grove(folder,scene,origin,cuts,group):
    green=shader('Aspen • sun through the leaves',False)
    earth=shader('Plateau • mossy path',True)
    linked={}
    def collection(i):
        c=bpy.data.collections.new(f'{i+1:02d}   /   {NAMES[i]}')
        group.children.link(c)
        return c
    places={i:collection(i) for i in (1,2,3)}
    for line in (folder/'Plateau.txt').read_text().splitlines():
        shot,tag,clear,front,*values=line.split()
        ix=int(shot)
        fresh=tag not in linked
        if fresh:
            mesh,v,pos=prototype(folder,tag,earth if tag=='summit' else green)
            linked[tag]=mesh
        obj=bpy.data.objects.new(GROWTH[tag]+(' • foreground' if int(front) else ''),linked[tag])
        places[ix].objects.link(obj)
        if fresh and tag in {'aspen','summer','blades'}:breeze(obj,v,pos)
        obj.matrix_world=transform(list(map(float,values)),origin)
        obj.visible_shadow=not int(clear)
        only_in(obj,cuts[ix],cuts[ix+1])

def film_cameras(scene,folder,group,origin):
    samples=np.loadtxt(folder/'Cameras.txt')
    assert samples.shape==(FRAMES,30)
    assert np.array_equal(samples[:,0],np.arange(FIRST,STOP))
    cams=[]
    cuts=[]
    for take in range(4):
        rows=samples[samples[:,1]==take]
        first=int(rows[0,0])+1-FIRST
        cuts.append(first)
        title=f'{take+1:02d}   /   {NAMES[take]}'
        lens=bpy.data.cameras.new(title)
        cam=bpy.data.objects.new(title,lens)
        group.objects.link(cam)
        lens.clip_start=.0016
        lens.clip_end=240
        lens.display_size=.067
        lens.passepartout_alpha=1
        lens.sensor_fit='HORIZONTAL'
        lens.sensor_width=54.
        lens.dof.use_dof=True
        lens.dof.aperture_blades=9
        cam['Master in']=int(rows[0,0])
        cam['Master out (inclusive)']=int(rows[-1,0])
        cam['Film timebase']='60 fps, zero-based'
        cam.rotation_mode='QUATERNION'
        prev=None
        for row in rows:
            f=int(row[0])-FIRST+1
            matrix=transform(row[5:17],origin)
            cam.location=matrix.translation
            q=matrix.to_quaternion()
            if prev and prev.dot(q)<0:q.negate()
            cam.rotation_quaternion=q
            prev=q
            cam.keyframe_insert('location',frame=f,group='Camera move')
            cam.keyframe_insert('rotation_quaternion',frame=f,group='Camera move')
            lens.lens=lens.sensor_width*9/32/tan(row[2]*.5)
            lens.dof.focus_distance=UNIT*row[3]
            # The shader specifies the radius of the circle of confusion
            # at infinity, in pixels for an image 1920 pixels across.
            ap=lens.lens**2*1920/(2*lens.sensor_width*1000*lens.dof.focus_distance*row[4])
            lens.dof.aperture_fstop=max([.89,.89,2.9,.47][take],ap)
            lens.keyframe_insert('lens',frame=f,group='Lens')
            lens.keyframe_insert('dof.focus_distance',frame=f,group='Lens')
            lens.keyframe_insert('dof.aperture_fstop',frame=f,group='Lens')
        mark=scene.timeline_markers.new(title,frame=first)
        mark.camera=cam
        cams.append(cam)
    scene.camera=cams[0]
    assert cuts==[1,68,236,403], cuts
    return cuts+[FRAMES+1],samples

def lights(samples,rig,cuts,light):
    sun=light(rig,'Daylight • four setups','SUN',(6,-4,5),(0,0,0),(1.,.75,.7),5.42,4.8)
    for i in range(4):
        row=samples[cuts[i]-1]
        ray=TURN.to_3x3() @ Vector(row[17:20])
        sun.rotation_euler=(-ray).to_track_quat('-Z','Y').to_euler()
        sun.data.color=tuple(row[20:23])
        sun.data.energy=2.93*row[23]
        for frame in [cuts[i],cuts[i+1]-1]:
            sun.keyframe_insert('rotation_euler',frame=frame)
            sun.data.keyframe_insert('color',frame=frame)
            sun.data.keyframe_insert('energy',frame=frame)
    light(rig,'Warm return','AREA',(-1.31,-3.67,1.62),(0,-.2,3.23),(1,.651,.523),51,3.14)
    light(rig,'Rim light','AREA',(-.16,2.78,4.32),(0,0,3.17),(.536,.693,1),87,1.43)

def paint_sky(scene,samples,cuts):
    # In the telephoto shot the plate is sampled through a slightly wider
    # field of view. Recreate that lens from the animated camera directions.
    scene.world=scene.world.copy()
    scene.world.name='July • four camera angles'
    tree=scene.world.node_tree
    nodes={n.label:n for n in tree.nodes}
    source=nodes['World direction']
    source.location.x-=518
    rot=nodes['Sky azimuth']
    stretch=tree.nodes.new('ShaderNodeVectorMath')
    stretch.label='Sky field of view'
    stretch.operation='SCALE'
    stretch.location=(-1647,-203)
    shift=tree.nodes.new('ShaderNodeVectorMath')
    shift.label='Track the lens axis'
    shift.operation='ADD'
    shift.location=(-1373,-196)
    link=tree.links.new
    link(source.outputs['Generated'],stretch.inputs[0])
    link(stretch.outputs['Vector'],shift.inputs[0])
    link(shift.outputs['Vector'],rot.inputs[0])
    fill=nodes['Blue skylight in the shadow']
    fill.inputs[1].default_value=.736
    sky=nodes['Blue aerial perspective']
    sky.inputs[2].default_value=(.056,.208,.571,1)
    nodes['Cloud transmission'].inputs[1].default_value=.82
    for i in range(4):
        row=samples[cuts[i]-1]
        rot.inputs['Rotation'].default_value[2]=row[25]-2*pi*.347
        stretch.inputs['Scale'].default_value=max(1.,float(row[26]))
        fill.inputs[0].default_value=[(.843,.664,.565,1.),(.42,.483,1.,1.),(.368,.449,1.,1.),(.492,.584,1.,1.)][i]
        for f in (cuts[i],cuts[i+1]-1):
            rot.inputs['Rotation'].keyframe_insert('default_value',frame=f,index=2)
            stretch.inputs['Scale'].keyframe_insert('default_value',frame=f)
            fill.inputs[0].keyframe_insert('default_value',frame=f)
    for f,row in enumerate(samples,1):
        vec=Vector((0,0,0))
        if row[26]>1:
            vec=TURN.to_3x3() @ (Vector(row[11:14])*(row[26]-1)+Vector((0,-.251,0)))
        shift.inputs[1].default_value=vec
        shift.inputs[1].keyframe_insert('default_value',frame=f)

def finishing(scene,samples):
    scene.use_nodes=True
    tree=scene.node_tree
    tree.nodes.clear()
    link=tree.links.new
    def part(tag,title,x,y):
        n=tree.nodes.new('CompositorNode'+tag)
        n.location=(x,y)
        n.label=title
        return n
    plate=part('RLayers','The monument',-1370,200)
    plate.scene=scene
    glow=part('Glare','Diffusion',-1000,200)
    glow.glare_type='FOG_GLOW'
    glow.quality='HIGH'
    glow.inputs['Size'].default_value=.48
    glow.inputs['Threshold'].default_value=1.26
    glow.inputs['Strength'].default_value=.18
    link(plate.outputs['Image'],glow.inputs['Image'])
    wash=part('MixRGB','Cool shadows',-715,196)
    wash.blend_type='ADD'
    link(glow.outputs['Image'],wash.inputs[1])
    wash.inputs[0].default_value=1.
    wash.inputs[2].default_value=(.009,.01,.023,1)
    edge=part('EllipseMask','Sun above the hill',-985,-283)
    edge.x=.921
    edge.y=.908
    edge.mask_width=.593
    edge.mask_height=.484
    blur=part('Blur','Lens haze',-740,-276)
    blur.filter_type='FAST_GAUSS'
    blur.use_relative=True
    blur.factor_x=36.
    blur.factor_y=57.
    link(edge.outputs[0],blur.inputs[0])
    flare=part('MixRGB','Trace of sun',-409,207)
    flare.blend_type='ADD'
    link(blur.outputs[0],flare.inputs[0])
    link(wash.outputs[0],flare.inputs[1])
    hit=part('MixRGB','Light on the downbeat',-132,218)
    hit.blend_type='ADD'
    hit.inputs[2].default_value=(.727,.632,.58,1)
    link(flare.outputs[0],hit.inputs[1])
    gate=part('BoxMask','The frame opens',-117,-31)
    gate.mask_width=1.01
    matte=part('MixRGB','Aperture',147,212)
    matte.blend_type='MULTIPLY'
    matte.inputs[0].default_value=1.
    link(hit.outputs[0],matte.inputs[1])
    link(gate.outputs[0],matte.inputs[2])
    out=part('Composite','',403,210)
    link(matte.outputs[0],out.inputs[0])
    def transition(x):
        u=min(1.,max(0.,x))
        return u*u*(3-2*u)
    for f,row in enumerate(samples,1):
        if f<=74 or f==FRAMES:
            gate.mask_height=(1.002-.382*transition((68.34-row[24])/(68.34-67.01)))*.5625
            gate.keyframe_insert('mask_height',frame=f)
        color=row[28]
        flare.inputs[2].default_value=(color*1.39,color*.552,color*.513,1)
        flare.inputs[2].keyframe_insert('default_value',frame=f)
        hit.inputs[0].default_value=max(0.,row[27])
        hit.inputs[0].keyframe_insert('default_value',frame=f)

def build(study,source,stone,folder,light):
    scene=bpy.data.scenes.new('02   /   The monument • 60 fps')
    scene.world=study.world
    scene.render.engine='CYCLES'
    scene.cycles.samples=48
    scene.cycles.max_bounces=4
    scene.cycles.diffuse_bounces=2
    scene.cycles.glossy_bounces=2
    scene.cycles.use_denoising=True
    scene.cycles.adaptive_threshold=.02
    scene.unit_settings.system='METRIC'
    scene.render.resolution_x=1920
    scene.render.resolution_y=1080
    scene.render.resolution_percentage=100
    scene.render.fps=60
    scene.render.image_settings.file_format='PNG'
    scene.render.filepath='//Monument/Frame-'
    scene.render.use_motion_blur=True
    scene.render.motion_blur_shutter=.44
    scene.view_settings.view_transform='AgX'
    scene.view_settings.look='AgX - Medium High Contrast'
    scene.view_settings.exposure=.45
    scene.frame_start=1
    scene.frame_end=FRAMES
    scene.sync_mode='FRAME_DROP'
    scene['Original frames']=f'{FIRST}–{STOP-1} incl. / 60 fps'
    scene['Timing']='Blender frame 1 corresponds to 00:19:24 in the film.'
    scene.collection.children.link(stone)
    def group(title):
        c=bpy.data.collections.new(title)
        scene.collection.children.link(c)
        return c
    origin=Vector(source['extras']['filmOrigin'])
    cuts,samples=film_cameras(scene,folder,group('02   /   Camera moves'),origin)
    lights(samples,group('03   /   Daylight'),cuts,light)
    grove(folder,scene,origin,cuts,group('04   /   Grove'))
    wav=folder/'Monument.wav'
    if wav.exists():
        editor=scene.sequence_editor_create()
        tracks=editor.strips if hasattr(editor,'strips') else editor.sequences
        strip=tracks.new_sound('Camellia • LORELEI',str(wav),1,1)
        strip.sound.pack()
        strip.sound.filepath='//Monument.wav'
        strip.show_waveform=True
    paint_sky(scene,samples,cuts)
    finishing(scene,samples)
    bpy.context.window.scene=scene
    # In background mode an inactive scene has no evaluation graph until
    # one is requested. Store the actual opening pose with the animation.
    graph=bpy.context.evaluated_depsgraph_get()
    scene.frame_set(2)
    scene.frame_set(1)
    graph.update()
    study.name='01   /   Portrait studies'
    return scene
