"""Build a fully local, editable Cycles version of the three chamber shots.
The film renderer supplies its meshes, deformations, camera and timing.
Run via bash Chamber/film.sh from Source. Requires Blender 4.4 or newer.
"""
from pathlib import Path
import bpy
import numpy as np
import sys
import argparse
from math import radians
from mathutils import Vector, Matrix

FIRST = 1700
CUTS = (1,168,302,369)
LENGTH = CUTS[-1]-1
HERO = 1934-FIRST+1
NAMES = ['Winding stair', 'Silver spire', 'Rising through the lamps']
COLORS = [(0.153,0.18,0.24),(.94,.982,1.),(1.,.981,.924),(.107,.21,.06),
          (1.,.036,.094),(.119,.429,1.),(1.,.17,.19),(.31,.621,1.),
          (1.,.987,.963),(.04,.049,.064),(.751,.644,.49),(.64,.387,.157),
          (.026,.029,.048),(1.,.917,.816),(.009,.011,.014),(.847,.837,.766)]
PALETTE = ['Quicksilver','Crystal core','Cut glass','Saxifrage','Red trail','Blue trail',
           'Red star','Blue star','Panel','Nickel','Ivory enamel','Brass','Velvet','Pendant lamp','Black collar','Floating pollen']

def node(tree,kind,title,x,y):
    n=tree.nodes.new(kind)
    n.location=(x,y)
    n.label=title
    return n

def material(i):
    c=COLORS[i]
    m=bpy.data.materials.new(PALETTE[i])
    m.diffuse_color=(*c,1)
    m.use_nodes=True
    t=m.node_tree
    t.nodes.clear()
    link=t.links.new
    def put(name,title,x,y):
        return node(t,'ShaderNode'+name,title,x,y)
    out=put('OutputMaterial','',530,50)
    surf=put('BsdfPrincipled','Surface',244,50)
    link(surf.outputs[0],out.inputs['Surface'])
    def settings(**kv):
        for k,v in kv.items():surf.inputs[k.replace('_',' ')].default_value=v
    settings(Base_Color=(*c,1),Roughness=.48)
    if i==0:
        settings(Base_Color=(.279,.296,.332,1),Metallic=.883,Roughness=.102,Coat_Weight=.327,
                 Coat_Roughness=.071,Thin_Film_Thickness=275.,Thin_Film_IOR=1.39)
        # The motion is stored in shape keys. Generated coordinates move with
        # the mesh, so a new view still picks up the same ripples.
        xyz=put('TexCoord','At rest',-1110,75)
        scale=put('VectorMath','Flow across the folds',-878,75)
        scale.operation='MULTIPLY'
        scale.inputs[1].default_value=(1.89,2.04,9.87)
        link(xyz.outputs['Generated'],scale.inputs[0])
        pattern=put('TexNoise','Small waves',-646,75)
        link(scale.outputs[0],pattern.inputs['Vector'])
        pattern.inputs['Scale'].default_value=6.61
        pattern.inputs['Detail'].default_value=2.
        pattern.inputs['Roughness'].default_value=.431
        normal=put('Bump','Polished surface',-101,-121)
        normal.inputs['Distance'].default_value=.008
        normal.inputs['Strength'].default_value=.21
        link(pattern.outputs[0],normal.inputs['Height'])
        link(normal.outputs[0],surf.inputs['Normal'])
        glaze=put('MapRange','Optical thickness',-322,293)
        glaze.inputs['To Min'].default_value=119.
        glaze.inputs['To Max'].default_value=727.
        link(pattern.outputs[0],glaze.inputs[0])
        link(glaze.outputs[0],surf.inputs['Thin Film Thickness'])
        # A source behind the shaft leaves a fine spectrum on the grazing
        # silver. The falloff follows the surface when it bends.
        f=put('LayerWeight','Grazing angle',-611,652)
        f.inputs['Blend'].default_value=.381
        prism=put('ValToRGB','Diffraction',-332,697)
        chroma=prism.color_ramp
        chroma.interpolation='B_SPLINE'
        chroma.elements[0].color=(.128,.119,.134,1)
        chroma.elements[1].color=(.143,.142,.167,1)
        for z,color in [(.160,(.086,.078,.114)),(.211,(.623,.117,.183)),(.229,(.53,.467,.072)),(.247,(.081,.74,.419)),(.269,(.119,.193,.773)),(.292,(.091,.089,.11)),(.385,(.072,.078,.117)),(.551,(.074,.068,.079))]:
            chroma.elements.new(z).color=(*color,1)
        link(f.outputs['Facing'],prism.inputs[0])
        link(prism.outputs[0],surf.inputs['Emission Color'])
        u=put('SeparateXYZ','Position on the coil',-884,925)
        link(xyz.outputs['Generated'],u.inputs[0])
        mid=put('Math','Across the crystal',-621,995)
        mid.operation='SUBTRACT'
        mid.inputs[1].default_value=.511
        link(u.outputs['X'],mid.inputs[0])
        ab=put('Math','Distance from the column',-362,1067)
        ab.operation='ABSOLUTE'
        link(mid.outputs[0],ab.inputs[0])
        shine=put('MapRange','Reflected light',-63,871)
        shine.interpolation_type='SMOOTHERSTEP'
        shine.inputs['From Min'].default_value=.018
        shine.inputs['From Max'].default_value=.165
        shine.inputs['To Min'].default_value=.937
        shine.inputs['To Max'].default_value=.139
        link(ab.outputs[0],shine.inputs[0])
        link(shine.outputs[0],surf.inputs['Emission Strength'])
    elif i in (1,2):
        settings(Roughness=.083,Metallic=.113,Transmission_Weight=.097,IOR=1.573,Coat_Weight=.053,
                 Emission_Strength=2.498 if i==1 else 1.857)
        xyz=put('TexCoord','Local cuts',-1370,102)
        scale=put('VectorMath','Parallel fractures',-1110,112)
        scale.operation='MULTIPLY'
        scale.inputs[1].default_value=(1.56,1.66,3.824)
        link(xyz.outputs['Generated'],scale.inputs[0])
        n=put('TexNoise','Cleaved edges',-894,117)
        link(scale.outputs[0],n.inputs['Vector'])
        n.inputs['Scale'].default_value=15.867
        n.inputs['Detail'].default_value=3.91
        n.inputs['Distortion'].default_value=1.15
        p=put('ValToRGB','Internal dispersion',-645,248)
        ramp=p.color_ramp
        ramp.interpolation='LINEAR'
        ramp.elements.remove(ramp.elements[1])
        stops=[(.333,(.002,.003,.006)),(.435,(.007,.006,.014)),(.443,(.786,.001,.092)),
               (.468,(1.,.717,.018)),(.482,(.071,.884,.238)),(.498,(.009,.427,.976)),
               (.514,(.06,.011,.943)),(.527,(.223,.011,.112)),(.539,(.007,.011,.015)),
               (.568,(.656,.933,.869)),(.585,(1.,.976,.941))]
        if i==2:stops=[(.331,(.001,.002,.004)),(.424,(.023,.028,.031)),(.463,(1.,.931,.806)),(.639,(.971,.989,1.))]
        for j,(pos,color) in enumerate(stops):
            point=ramp.elements.new(pos) if j else ramp.elements[0]
            point.position=pos
            point.color=(*color,1)
        link(n.outputs[0],p.inputs[0])
        normal=put('Bump','Internal planes',-111,-190)
        normal.inputs['Distance'].default_value=.023
        normal.inputs['Strength'].default_value=.28
        link(n.outputs[0],normal.inputs['Height'])
        link(normal.outputs[0],surf.inputs['Normal'])
        link(p.outputs[0],surf.inputs['Base Color'])
        link(p.outputs[0],surf.inputs['Emission Color'])
        up=put('SeparateXYZ','Height up the shaft',-887,-457)
        link(xyz.outputs['Generated'],up.inputs[0])
        grad=put('MapRange','Light from the opening',-318,-479)
        grad.interpolation_type='SMOOTHERSTEP'
        grad.inputs['From Min'].default_value=.199
        grad.inputs['From Max'].default_value=.632
        grad.inputs['To Min'].default_value=.107 if i==1 else .466
        grad.inputs['To Max'].default_value=4.31 if i==1 else 3.4
        link(up.outputs['Z'],grad.inputs[0])
        link(grad.outputs[0],surf.inputs['Emission Strength'])
    elif i in (3,8,13):
        pigment=put('VertexColor','Film colour',-166,150)
        pigment.layer_name='Colour'
        link(pigment.outputs[0],surf.inputs['Base Color'])
        if i==3:
            settings(Roughness=.417,Coat_Weight=.314,Emission_Strength=.103)
            pigment.location.x=-497
            tone=put('MixRGB','Green shadows',-234,75)
            tone.blend_type='MULTIPLY'
            tone.inputs[0].default_value=1.
            tone.inputs[2].default_value=(.429,.534,.212,1.)
            link(pigment.outputs[0],tone.inputs[1])
            link(tone.outputs[0],surf.inputs['Base Color'])
        else:
            settings(Roughness=.141,Emission_Strength=.763 if i==8 else 1.001)
        link(pigment.outputs[0],surf.inputs['Emission Color'])
    elif i in (4,5):
        t.nodes.remove(surf)
        surf=put('Emission','Light trail',188,51)
        surf.inputs[0].default_value=(*c,1.)
        pigment=put('VertexColor','Brightness along orbit',-436,48)
        pigment.layer_name='Colour'
        gain=put('Math','Film response',-173,48)
        gain.operation='MULTIPLY'
        gain.inputs[1].default_value=1.031 if i==4 else .713
        gain.use_clamp=True
        link(pigment.outputs[0],gain.inputs[0])
        link(gain.outputs[0],surf.inputs[1])
        link(surf.outputs[0],out.inputs['Surface'])
    elif i in (6,7):
        settings(Base_Color=(.071,.052,.08,1),Roughness=.21,
                 Emission_Color=(*c,1),Emission_Strength=216. if i==6 else 228.)
    elif i==15:
        t.nodes.remove(surf)
        pigment=put('VertexColor','Drifting mineral dust',-605,39)
        pigment.layer_name='Colour'
        ember=put('Emission','Catchlight',-276,-67)
        ember.inputs[1].default_value=.741
        link(pigment.outputs[0],ember.inputs[0])
        air=put('BsdfTransparent','',-276,103)
        grain=put('MixShader','Faint light',51,43)
        grain.inputs[0].default_value=.164
        link(air.outputs[0],grain.inputs[1])
        link(ember.outputs[0],grain.inputs[2])
        link(grain.outputs[0],out.inputs[0])
    elif i in (9,10,11,12,14):
        metal,rough={9:(.777,.21),10:(.217,.196),11:(.894,.257),12:(.016,.91),14:(.416,.38)}[i]
        settings(Metallic=metal,Roughness=rough,Coat_Weight=.228 if i in (9,10) else .0)
    return m

def piece(folder,label,name,group,materials,parent=None):
    path=folder/(label+'.dat')
    with path.open('rb') as raw:
        nv,nf=map(int,np.fromfile(raw,'<u4',2))
        points=np.fromfile(raw,'<f4',nv*7).reshape(nv,7)
        faces=np.fromfile(raw,'<i4',3*nf).reshape(nf,3)
        keys=[]
        while True:
            data=np.fromfile(raw,'<u4',1)
            if not data.size:break
            pos=np.fromfile(raw,'<f4',3*nv).reshape(nv,3)
            if not np.isfinite(pos).all():raise ValueError('Invalid positions')
            keys.append((int(data[0]),pos))
    assert len(keys)>0 and faces.min()>=0 and faces.max()<nv
    assert all(a[0]<b[0] for a,b in zip(keys,keys[1:]))
    # Preserve the small chamfers and the separate faces of the quartz. Weld
    # the longitudinal seams of the silver only, keeping the folds separate.
    initial=keys[0][1]
    used=np.arange(nv)
    if label=='Silver':
        token=np.column_stack([np.rint(initial*10000).astype('i'),np.rint(points[:,6]*10000).astype('i')])
        _,used,redirect=np.unique(token,axis=0,return_index=True,return_inverse=True)
        faces=redirect.ravel()[faces].astype('i')
        points=points[used]
        initial=initial[used]
        nv=len(used)
    mats=points[faces[:,0],5].astype('i')
    v,slots=np.unique(mats,return_inverse=True)
    mesh=bpy.data.meshes.new(name)
    mesh.vertices.add(nv)
    mesh.vertices.foreach_set('co',np.ascontiguousarray(initial.ravel(),dtype='f'))
    mesh.loops.add(nf*3)
    mesh.loops.foreach_set('vertex_index',faces.ravel())
    mesh.polygons.add(nf)
    mesh.polygons.foreach_set('loop_start',np.arange(0,3*nf,3,dtype='i'))
    for j in v:mesh.materials.append(materials[int(j)])
    mesh.polygons.foreach_set('material_index',slots.astype('i').ravel())
    mesh.polygons.foreach_set('use_smooth',np.isin(mats,[0,3,4,5,6,7]).ravel())
    attr=mesh.color_attributes.new(name='Colour',type='FLOAT_COLOR',domain='POINT')
    col=np.ones((nv,4),'f')
    col[:,:3]=points[:,:3]
    attr.data.foreach_set('color',col.ravel())
    uv=mesh.uv_layers.new(name='Film')
    uv.data.foreach_set('uv',np.ascontiguousarray(points[faces.ravel(),3:5],dtype='f').ravel())
    mesh.update(calc_edges=True)
    obj=bpy.data.objects.new(name,mesh)
    group.objects.link(obj)
    if parent:obj.parent=parent
    obj['Data source']=label
    if len(keys)>1:
        obj.shape_key_add(name='First sample',from_mix=False)
        track=mesh.shape_keys
        track.use_relative=False
        track.name=name+' • motion'
        track.key_blocks[0].interpolation='KEY_LINEAR'
        for j,(f,xyz) in enumerate(keys):
            if j:
                key=obj.shape_key_add(name=f'Frame {f:03}',from_mix=False)
                key.interpolation='KEY_LINEAR'
                key.data.foreach_set('co',np.ascontiguousarray(xyz[used].ravel(),dtype='f'))
            track.eval_time=track.key_blocks[j].frame
            track.keyframe_insert('eval_time',frame=f,group='Shape samples')
        linear(track,'Shape')
    return obj

def linear(obj,label):
    a=obj.animation_data.action
    a.name=obj.name+' • '+label
    for curve in a.fcurves:
        for k in curve.keyframe_points:
            k.interpolation='CONSTANT' if 'hide_' in curve.data_path or k.co[0] in (CUTS[1]-1,CUTS[2]-1) else 'LINEAR'

def expose(obj,takes):
    for j in range(3):
        obj.hide_render=obj.hide_viewport=(j not in takes)
        for channel in ('hide_render','hide_viewport'):
            obj.keyframe_insert(channel,frame=CUTS[j],group='Cut')
    linear(obj,'Cues')

def number(row):return int(row[0])-FIRST+1

def motion(obj,rows,column,scale=None):
    for i in range(3):
        data=rows[rows[:,1]==i]
        angles=np.unwrap(data[:,column])
        for r,a in zip(data,angles):
            obj.rotation_euler[2]=a
            obj.keyframe_insert('rotation_euler',index=2,frame=number(r),group='Vertical axis')
            if scale is not None:
                obj.scale=(r[scale],)*3
                obj.keyframe_insert('scale',frame=number(r),group='Uniform scale')
    linear(obj,'Turntable')

def lenses(scene,collection,rows):
    for j,title in enumerate(NAMES):
        data=rows[rows[:,1]==j]
        label=f'{j+1:02d}   /   '+title
        lens=bpy.data.cameras.new(label)
        cam=bpy.data.objects.new(label,lens)
        collection.objects.link(cam)
        cam.rotation_mode='QUATERNION'
        lens.clip_start=.02
        lens.clip_end=139.
        lens.display_size=.39
        lens.passepartout_alpha=1.
        lens.sensor_fit='HORIZONTAL'
        lens.sensor_width=54.
        lens.dof.use_dof=True
        lens.dof.aperture_blades=9
        lens.dof.aperture_rotation=.32
        cam['Master frames']=str(int(data[0,0]))+'–'+str(int(data[-1,0]))
        previous=None
        for row in data:
            f=number(row)
            q=Matrix(row[5:14].reshape(3,3).T.tolist()).to_quaternion()
            if previous and previous.dot(q)<0:q.negate()
            previous=q
            cam.location=Vector(row[14:17])
            cam.rotation_quaternion=q
            cam.keyframe_insert('location',frame=f,group='Dolly')
            cam.keyframe_insert('rotation_quaternion',frame=f,group='Tilt')
            lens.lens=lens.sensor_width*9/(32*row[2])
            lens.dof.focus_distance=row[3]
            aperture=lens.lens**2*1920/(2*lens.sensor_width*1000*row[3]*row[4])
            lens.dof.aperture_fstop=max(.57,aperture)
            lens.keyframe_insert('lens',frame=f,group='Lens')
            lens.keyframe_insert('dof.focus_distance',frame=f,group='Lens')
            lens.keyframe_insert('dof.aperture_fstop',frame=f,group='Lens')
        linear(cam,'Camera move')
        linear(lens,'Lens')
        scene.timeline_markers.new(title,frame=number(data[0])).camera=cam
        if j==0:scene.camera=cam

def gallery(scene,group):
    world=bpy.data.worlds.new('The dark chamber')
    scene.world=world
    world.use_nodes=True
    t=world.node_tree
    sky=t.nodes['Background']
    sky.inputs[0].default_value=(.024,.022,.022,1)
    sky.inputs[1].default_value=.578
    def panel(label,location,power,w,h,color,aim=(0,0,0)):
        lamp=bpy.data.lights.new(label,'AREA')
        ob=bpy.data.objects.new(label,lamp)
        group.objects.link(ob)
        ob.location=location
        ob.rotation_euler=(Vector(aim)-Vector(location)).to_track_quat('-Z','Y').to_euler()
        lamp.shape='RECTANGLE'
        lamp.size=w
        lamp.size_y=h
        lamp.color=color
        lamp.energy=power
    panel('Atrium',(1,-.1,7.2),531,4.3,3.3,(.99,.947,.851))
    panel('Cool strip',(-4.1,1.7,.61),167,.411,6.731,(.761,.827,1.))
    panel('Copper rim',(3.91,.4,1.47),103,.361,5.8,(1.,.816,.673))
    panel('Upper slit',(-.31,-5.3,1.9),134,2.41,.171,(.854,.919,1.))
    panel('Reflected slit',(-2.1,-3.57,-1.47),35,2.256,.097,(.71,.761,1.))
    panel('Lower fold',(2.66,2.11,-3.71),141,.29,3.71,(.716,.841,1.))

def finishing(scene,rows):
    # True depth of field in the camera, followed by diffusion,
    # spectral fringing, a high window and the two musical accents.
    scene.use_nodes=True
    t=scene.node_tree
    t.nodes.clear()
    link=t.links.new
    def put(kind,title,x,y):
        return node(t,'CompositorNode'+kind,title,x,y)
    plate=put('RLayers','Silver and glass',-1040,320)
    lens=put('Lensdist','Edge dispersion',-751,321)
    lens.use_fit=True
    lens.inputs['Distortion'].default_value=.0021
    lens.inputs['Dispersion'].default_value=.0146
    link(plate.outputs['Image'],lens.inputs[0])
    glow=put('Glare','Faint halos',-487,335)
    glow.glare_type='FOG_GLOW'
    glow.quality='HIGH'
    glow.inputs['Size'].default_value=.677
    glow.inputs['Threshold'].default_value=.974
    glow.inputs['Strength'].default_value=.718
    link(lens.outputs[0],glow.inputs[0])
    edge=put('EllipseMask','Tapered top light',-969,-149)
    edge.x=.519
    edge.y=1.023
    edge.mask_width=.644
    edge.mask_height=.124
    blur=put('Blur','Light in haze',-723,-153)
    blur.filter_type='FAST_GAUSS'
    blur.use_relative=True
    blur.factor_x=31.
    blur.factor_y=39.
    link(edge.outputs[0],blur.inputs[0])
    mist=put('MixRGB','A high window',-151,312)
    mist.blend_type='ADD'
    for j,amount in enumerate([.354,1.23,.468]):
        for f in [CUTS[j],CUTS[j+1]-1]:
            mist.inputs[2].default_value=(.453*amount,.446*amount,.423*amount,1)
            mist.inputs[2].keyframe_insert('default_value',frame=f)
    link(blur.outputs[0],mist.inputs[0])
    link(glow.outputs[0],mist.inputs[1])
    halo=put('EllipseMask','Light from the spire',-688,-454)
    halo.x=.5
    halo.y=.551
    halo.mask_width=.136
    halo.mask_height=.269
    radial=put('Blur','Bloom behind the silver',-442,-466)
    radial.filter_type='FAST_GAUSS'
    radial.use_relative=True
    radial.factor_x=18.7
    radial.factor_y=26.
    link(halo.outputs[0],radial.inputs[0])
    bleed=put('MixRGB','Backlight',82,348)
    bleed.blend_type='ADD'
    bleed.inputs[2].default_value=(.041,.044,.051,1)
    link(radial.outputs[0],bleed.inputs[0])
    link(mist.outputs[0],bleed.inputs[1])
    flash=put('MixRGB','Musical accents',363,329)
    flash.blend_type='ADD'
    flash.inputs[2].default_value=(1.,.971,.916,1)
    link(bleed.outputs[0],flash.inputs[1])
    for r in rows:
        f=number(r)
        flash.inputs[0].default_value=float(r[22])
        flash.inputs[0].keyframe_insert('default_value',frame=f)
    out=put('Composite','',641,320)
    link(flash.outputs[0],out.inputs[0])

def build(source):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene=bpy.context.scene
    scene.name='LORELEI   /   The winding stair'
    scene.render.engine='CYCLES'
    scene.cycles.device='CPU'
    scene.cycles.samples=48
    scene.cycles.max_bounces=5
    scene.cycles.diffuse_bounces=2
    scene.cycles.glossy_bounces=3
    scene.cycles.transmission_bounces=3
    scene.cycles.sample_clamp_indirect=2.57
    scene.cycles.use_denoising=True
    scene.cycles.use_adaptive_sampling=True
    scene.cycles.adaptive_threshold=.026
    scene.render.resolution_x=1920
    scene.render.resolution_y=1080
    scene.render.resolution_percentage=100
    scene.render.fps=60
    scene.render.image_settings.file_format='PNG'
    scene.render.filepath='//Chamber/Frame-'
    scene.render.use_motion_blur=True
    scene.render.motion_blur_shutter=.44
    scene.view_settings.view_transform='AgX'
    scene.view_settings.look='AgX - Medium High Contrast'
    scene.view_settings.exposure=.041
    scene.sync_mode='FRAME_DROP'
    scene.frame_start=1
    scene.frame_end=LENGTH
    scene['Timing']=f'Frame 1 = master frame {FIRST}. Frame 68 = wide. Frame {HERO} = spire detail.'
    scene['Study']='The three original camera moves in Cycles with editable materials. The master uses Metal.'
    rows=np.loadtxt(source/'Cameras.txt')
    assert rows.shape==(LENGTH,27) and np.array_equal(rows[:,0],np.arange(FIRST,FIRST+LENGTH))
    assert [number(rows[rows[:,1]==i][0]) for i in range(3)]==list(CUTS[:-1])
    palette=[material(j) for j in range(len(PALETTE))]
    for i in range(2):
        tree=palette[4+i].node_tree
        gain=next(n for n in tree.nodes if n.label=='Film response').inputs[1]
        level=gain.default_value
        for row in rows[:CUTS[1]]:
            gain.default_value=level*row[25+i]
            gain.keyframe_insert('default_value',frame=number(row))
        linear(tree,'Orbit intensity')
    def collection(name):
        c=bpy.data.collections.new(name)
        scene.collection.children.link(c)
        return c
    center=collection('01   /   Spire')
    rotor=bpy.data.objects.new('Axis • spin and size',None)
    rotor.empty_display_type='CIRCLE'
    rotor.empty_display_size=1.29
    center.objects.link(rotor)
    motion(rotor,rows,17,18)
    metal=piece(source,'Silver','Liquid silver',center,palette,rotor)
    piece(source,'Quartz','Quartz and light pipes',center,palette,rotor)
    piece(source,'Ivy','Saxifrage',center,palette,rotor)
    lenses(scene,collection('02   /   Cameras'),rows)
    room=collection('03   /   Atrium')
    for tag,title,column in [('lanterns','Pendant lamps',19),('halls','Pillars',20)]:
        ob=piece(source,tag,title,room,palette)
        motion(ob,rows,column)
        expose(ob,[0,2])
    for j,title in enumerate(NAMES):
        group=collection(f'{4+j:02d}   /   {title}')
        for tag,label in [('Lamp','Organ stops'),('Steps','Stairway'),('Red','Red orbit'),('Blue','Blue orbit'),('Dust','Metal filings'),('Grains','Pollen')]:
            key=f'{j}-{tag}'
            if not (source/(key+'.dat')).exists():continue
            obj=piece(source,key,f'{j+1:02d}  {label}',group,palette)
            if tag=='Steps':motion(obj,rows,21)
            if tag=='Grains':obj.visible_shadow=False
            expose(obj,[j])
    gallery(scene,collection('07   /   Lighting'))
    finishing(scene,rows)
    wav=source/'Chamber.wav'
    editor=scene.sequence_editor_create()
    tracks=editor.strips if hasattr(editor,'strips') else editor.sequences
    strip=tracks.new_sound('Camellia • LORELEI',str(wav),1,1)
    strip.sound.pack()
    strip.sound.filepath='//Chamber.wav'
    strip.show_waveform=True
    scene.frame_set(HERO-1)
    scene.frame_set(HERO)
    bpy.context.view_layer.update()
    bpy.context.view_layer.objects.active=metal
    for area in bpy.context.screen.areas:
        if area.type!='VIEW_3D':continue
        space=area.spaces.active
        space.overlay.show_overlays=False
        space.shading.type='SOLID'
        space.shading.color_type='MATERIAL'
        space.shading.light='STUDIO'
        space.shading.show_cavity=True
        space.shading.cavity_type='WORLD'
        space.shading.cavity_ridge_factor=.67
        space.shading.cavity_valley_factor=1.1
        space.shading.show_object_outline=False
        region=space.region_3d
        region.view_location=(0.,0.,0.)
        region.view_distance=6.7
        region.view_perspective='CAMERA'
        region.view_camera_zoom=12
    return scene

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('source',type=Path)
    parser.add_argument('--save',type=Path)
    parser.add_argument('--renders',type=Path)
    parser.add_argument('--shots',type=int,nargs='+',default=[HERO])
    parser.add_argument('--width',type=int,default=640)
    parser.add_argument('--samples',type=int,default=8)
    args=parser.parse_args(sys.argv[sys.argv.index('--')+1:])
    scene=build(args.source.resolve())
    if args.save:
        bpy.context.preferences.filepaths.save_version=0
        bpy.ops.wm.save_as_mainfile(filepath=str(args.save.resolve()),compress=True,relative_remap=False)
    if args.renders:
        scene.render.resolution_x=args.width
        scene.render.resolution_y=args.width*9//16
        scene.cycles.samples=args.samples
        scene.render.use_persistent_data=True
        for f in args.shots:
            scene.frame_set(f)
            scene.render.filepath=str(args.renders.resolve()/f'chamber-{f}.png')
            print('CAMERA',scene.camera.name,f,flush=True)
            bpy.ops.render.render(write_still=True)

if __name__=='__main__':main()
