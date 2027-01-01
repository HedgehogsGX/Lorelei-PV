"""Common Blender 4.4 tools for the 60 fps shot studies.
The reference renderer is Project.mm. All coordinates in the edit scenes
are Blender metres, with the original +Y up mapped to Blender +Z.
"""
import math, struct
from pathlib import Path
import bpy
import numpy as np
from mathutils import Vector,Quaternion,Matrix

def prepare(name, duration, base):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    s=bpy.context.scene
    s.name=name
    s.frame_start=1
    s.frame_end=duration
    s.render.fps=60
    s.render.fps_base=1.0
    s.render.resolution_x=1920
    s.render.resolution_y=1080
    s.render.resolution_percentage=100
    s.render.engine='BLENDER_EEVEE_NEXT'
    s.render.image_settings.file_format='PNG'
    s.render.filepath='//Study/'
    s.render.use_sequencer=False
    s.sync_mode='AUDIO_SYNC'
    s.use_audio_scrub=True
    s.view_settings.view_transform='AgX'
    s.view_settings.look='AgX - Medium High Contrast'
    s.view_settings.exposure=.21
    s['First film frame']=int(base)
    s['Tempo']=215.
    s['Beat zero in film']=92
    s['Film frame']='Local frame + '+str(base-1)
    w=bpy.data.worlds.new('Blue hour')
    w.use_nodes=True
    w.node_tree.nodes['Background'].inputs[0].default_value=(.027,.06,.14,1)
    w.node_tree.nodes['Background'].inputs[1].default_value=.56
    s.world=w
    return s

def collection(name, parent=None):
    g=bpy.data.collections.new(name)
    (parent or bpy.context.scene.collection).children.link(g)
    return g

def put(name,g,data=None):
    obj=bpy.data.objects.new(name,data)
    g.objects.link(obj)
    if data is None:obj.empty_display_type='PLAIN_AXES';obj.empty_display_size=.61
    return obj

def material(name,col,metal=.0,rough=.4,power=0):
    mat=bpy.data.materials.new(name)
    mat.diffuse_color=(*col,1)
    mat.metallic=metal;mat.roughness=rough
    mat.use_nodes=True
    shader=mat.node_tree.nodes.get('Principled BSDF')
    shader.inputs['Base Color'].default_value=(*col,1)
    shader.inputs['Roughness'].default_value=rough
    shader.inputs['Metallic'].default_value=metal
    if power:
        shader.inputs['Emission Color'].default_value=(*col,1)
        shader.inputs['Emission Strength'].default_value=power
    return mat

def palette():
    items={0:('Lapis enamel',(.016,.069,.216),.2,.18),1:('Moon silver',(.63,.69,.78),.81,.19),
    2:('Palladium',(.74,.81,.91),.93,.28),3:('Brass',(.84,.473,.155),.78,.239),
    4:('Lamplight',(1.,.723,.337),.1,.21,2.26),5:('Scarlet',(.99,.029,.042),.12,.21,4.3),
    6:('Cobalt',(.039,.371,1.),.2,.21,4.9),7:('Quartz',(.41,.75,.97),.51,.14,.164),
    8:('Obsidian',(.021,.024,.054),.43,.16),9:('Pearl',(.793,.82,.931),.31,.21,.06),
    11:('Oiled timber',(.31,.133,.062),.1,.47),12:('Print',(.72,.541,.239),.06,.56),
    13:('Stone',(.647,.542,.487),.01,.441),20:('Iolite',(.117,.326,.649),.27,.23,.14),
    21:('Mercury',(.251,.237,.427),.76,.143),23:('Silk',(.417,.018,.057),.04,.489),
    29:('Blued steel',(.028,.049,.099),.56,.246),30:('Opal',(.39,.671,.881),.54,.24,.05),
    33:('Alabaster',(.827,.826,.793),.009,.327),34:('Ruby',(.816,.023,.058),.34,.139,.053),
    52:('Sapphire',(.017,.196,.861),.36,.082,.28)}
    return {k:material(*v) for k,v in items.items()}

def make_mesh(name,xyz,faces,mat,materials):
    mesh=bpy.data.meshes.new(name)
    labs,slots=np.unique(mat,return_inverse=True)
    mesh.vertices.add(len(xyz))
    mesh.vertices.foreach_set('co',np.ascontiguousarray(xyz,dtype='f').ravel())
    mesh.loops.add(len(faces)*3)
    mesh.loops.foreach_set('vertex_index',np.ascontiguousarray(faces,dtype='i').ravel())
    mesh.polygons.add(len(faces))
    mesh.polygons.foreach_set('loop_start',np.arange(0,3*len(faces),3,dtype='i'))
    for m in labs:mesh.materials.append(materials.get(int(m),materials[2]))
    mesh.polygons.foreach_set('material_index',slots.astype('i').ravel())
    mesh.polygons.foreach_set('use_smooth',np.isin(mat,[1,2,4,5,6,9,13,20,21,30]).ravel())
    mesh.update(calc_edges=True)
    return mesh

def read_mesh(path,name,palette):
    with (path/(name+'.geo')).open('rb') as raw:
        n,m=struct.unpack('<II',raw.read(8))
        tri=np.fromfile(raw,'<u4',m*3).reshape(-1,3)
        material=np.fromfile(raw,[('m','<u4'),('tint','<f4',(3,))])['m']
    buf=np.fromfile(path/(name+'.xyz'),'<f4').reshape(-1,1+3*n)
    coords=buf[:,1:].reshape(len(buf),n,3)
    if not np.isfinite(coords).all() or tri.max()>=n or len(material)!=m:
        raise ValueError(name)
    return make_mesh(name,coords[0],tri,material,palette),buf[:,0].copy(),coords

def action(owner,name):
    action=bpy.data.actions.new(name)
    track=owner.animation_data_create()
    if hasattr(action,'slots'):
        slot=action.slots.new(id_type=owner.id_type,name=owner.name)
    track.action=action
    if hasattr(action,'slots'):track.action_slot=slot
    return action

def sample(owner,property,axis,frames,values,tolerance,group,locks=None):
    # Hermite -> cubic handles with one velocity at every knot. Select
    # additional knots by maximum residual at actual frame times. Keep the
    # fractional edit points fixed, even between two rendered pictures.
    x=np.asarray(frames,'d')
    y=np.asarray(values,'d')
    assert len(x)==len(y) and (np.diff(x)>0).all() and np.isfinite(y).all()
    f=owner.animation_data.action.fcurves.new(property,index=axis,action_group=group)
    grads=np.gradient(y,x,edge_order=2 if len(x)>2 else 1)
    chosen={0,len(x)-1}
    if locks:
        for t,slope in locks.items():
            j=np.argmin(abs(x-t))
            assert abs(x[j]-t)<1e-3
            chosen.add(int(j))
            if slope is not None:grads[j]=slope
    seq=sorted(chosen);work=list(zip(seq,seq[1:]))
    while work:
        i,j=work.pop()
        if j-i<2:continue
        delta=x[j]-x[i]
        t=(x[i+1:j]-x[i])/delta
        z=y[i]+(y[j]-y[i])*t*t*(3.-2.*t)+delta*t*(1.-t)*((1.-t)*grads[i]-t*grads[j])
        err=abs(z-y[i+1:j])
        pivot=np.argmax(err)
        if err[pivot]>tolerance:
            k=int(i+1+pivot)
            chosen.add(k)
            work.extend([(i,k),(k,j)])
    points=sorted(chosen)
    f.keyframe_points.add(len(points))
    for k,i in enumerate(points):
        key=f.keyframe_points[k]
        key.co=(x[i],y[i])
        key.interpolation='BEZIER'
        key.handle_left_type='FREE';key.handle_right_type='FREE'
        l=(x[i]-x[points[k-1]])/3 if k else .33
        r=(x[points[k+1]]-x[i])/3 if k+1<len(points) else .33
        key.handle_left=(x[i]-l,y[i]-l*grads[i])
        key.handle_right=(x[i]+r,y[i]+r*grads[i])
    f.update()
    diff=max(abs(f.evaluate(float(t))-v) for t,v in zip(x,y))
    if diff>tolerance*1.17+.000035:raise ValueError((owner.name,property,axis,diff))
    return f

def linear(owner,prop,axis,frames,values,group,step=False):
    f=owner.animation_data.action.fcurves.new(prop,index=axis,action_group=group)
    f.keyframe_points.add(len(frames))
    f.keyframe_points.foreach_set('co',np.column_stack([frames,values]).astype('f').ravel())
    for k in f.keyframe_points:k.interpolation='CONSTANT' if step else 'LINEAR'
    f.update()
    return f

def animate_shape(o,times,points):
    block=o.shape_key_add(name='Reference',from_mix=False)
    keys=o.data.shape_keys
    keys.use_relative=False
    block.interpolation='KEY_LINEAR'
    at=[block.frame]
    for t,xyz in zip(times[1:],points[1:]):
        k=o.shape_key_add(name='Frame %04d'%t,from_mix=False)
        k.interpolation='KEY_LINEAR'
        k.data.foreach_set('co',np.ascontiguousarray(xyz,'f').ravel())
        at.append(k.frame)
    action(keys,o.name+'   /   Deformation')
    linear(keys,'eval_time',0,times,at,'Sample times')

def visible(o,cuts,enabled):
    if o.animation_data is None or o.animation_data.action is None:action(o,o.name+'   /   Cues')
    for key in ['hide_render','hide_viewport']:
        linear(o,key,0,cuts,[int(i not in enabled) for i in range(len(cuts))],'Takes',True)

def cameras(s,group,rows,names,joins,handles=None):
    cams=[]
    # The two sides have separate dolly/tilt tracks in world space. A
    # single action on local Z spans all cameras through their marker cuts.
    banks=[rows[rows[:,0]==i][:,[1,8]] for i in range(len(names))]
    for a,b in zip(banks,banks[1:]):
        assert abs(a[-1,0]-b[0,0])<1e-4 and abs(a[-1,1]-b[0,1])<.0006,(a[-1],b[0])
    roll=np.vstack([a[:-1] for a in banks[:-1]]+[banks[-1]])
    cuts=[]
    for i,label in enumerate(names):
        sample_rows=rows[rows[:,0]==i]
        f=sample_rows[:,1]
        data=bpy.data.cameras.new(label)
        data.sensor_fit='HORIZONTAL';data.sensor_width=54.
        data.clip_start=.012;data.clip_end=391.;data.display_size=.49
        data.passepartout_alpha=1.
        data.dof.use_dof=True
        data.dof.aperture_fstop=5.61
        cam=put(label,group,data)
        rig=put(label+'   /   Dolly',group)
        cam.parent=rig
        rig.rotation_mode='XYZ'
        cam.rotation_mode='XYZ'
        action(rig,rig.name)
        def fixed(channel):
            if handles:
                return {key:rule[channel] for key,rule in handles[i].items() if channel in rule}
            return None
        for a in range(3):sample(rig,'location',a,f,sample_rows[:,3+a],.00114,'Travel',fixed('xyz'[a]))
        for a,j in [(0,6),(2,7)]:sample(rig,'rotation_euler',a,f,np.unwrap(sample_rows[:,j]),.000088,'Look',fixed('pitch' if a==0 else 'yaw'))
        action(data,label+'   /   Optics')
        sample(data,'lens',0,f,sample_rows[:,9],.0037,'Lens',fixed('lens'))
        sample(data,'dof.focus_distance',0,f,sample_rows[:,10],.0037,'Focus')
        if i==0:
            act=action(cam,'Bank   /   Shared across cuts')
            curve=sample(cam,'rotation_euler',2,roll[:,0],np.unwrap(roll[:,1]),.000084,'Bank',joins)
            print('Shared roll',len(curve.keyframe_points),'knots',flush=True)
            s.camera=cam
        else:
            track=cam.animation_data_create()
            track.action=act
            if hasattr(track,'action_slot') and hasattr(cams[0].animation_data,'action_slot'):
                track.action_slot=cams[0].animation_data.action_slot
        cut=int(math.ceil(f[0]))
        s.timeline_markers.new(label,frame=cut).camera=cam
        cuts.append(cut);cams.append(cam)
    return cams,cuts

def area(name,g,p,aim,energy,color,size):
    data=bpy.data.lights.new(name,'AREA')
    data.energy=energy
    data.color=color
    data.shape='DISK';data.size=size
    o=put(name,g,data)
    o.location=p
    o.rotation_euler=(Vector(aim)-Vector(p)).to_track_quat('-Z','Y').to_euler()
    return o

def soundtrack(scene,src):
    editor=scene.sequence_editor_create()
    tracks=editor.strips if hasattr(editor,'strips') else editor.sequences
    strip=tracks.new_sound('Camellia  /  LORELEI',str(src),1,1)
    strip.sound.pack()
    strip.sound.filepath='//'+src.name
    strip.show_waveform=True
    return strip

def finish(scene,cams,rows,hero,out,manual):
    # Probe evaluated camera matrices after parenting, action linkage and
    # timeline binding. The top-left orientation basis is in Blender axes.
    for i in range(len(cams)):
        r=rows[rows[:,0]==i]
        for k in (1,len(r)//2,len(r)-2):
            t,x=r[k,1],r[k]
            scene.frame_set(round(t));bpy.context.view_layer.update()
            assert scene.camera==cams[i]
            mat=np.array(scene.camera.matrix_world)
            expected=Matrix.Rotation(float(x[7]),3,'Z') @ Matrix.Rotation(float(x[6]),3,'X') @ Matrix.Rotation(float(x[8]),3,'Z')
            err=np.max(np.abs(mat[:3,:3]-np.array(expected)))
            delta=np.max(np.abs(mat[:3,3]-x[3:6]))
            assert err<.00032 and delta<.0015 and abs(scene.camera.data.lens-x[9])<.0045,(i,k,err,delta)
    scene.frame_set(hero)
    bpy.context.view_layer.update()
    camera=scene.camera
    bpy.context.view_layer.objects.active=camera;camera.select_set(True)
    bpy.data.texts.new('Start here').write(manual)
    for area in bpy.context.screen.areas:
        if area.type!='VIEW_3D':continue
        sp=area.spaces.active
        sp.camera=camera
        sp.overlay.show_overlays=False
        sp.shading.type='SOLID'
        sp.shading.light='STUDIO'
        sp.shading.studio_light='paint.sl'
        sp.shading.color_type='MATERIAL'
        sp.shading.show_cavity=True
        sp.shading.cavity_type='WORLD'
        sp.shading.curvature_ridge_factor=1.44
        sp.shading.background_type='WORLD'
        sp.region_3d.view_perspective='CAMERA'
        sp.region_3d.view_camera_zoom=8
        sp.clip_end=470
    bpy.context.preferences.filepaths.save_version=0
    bpy.ops.wm.save_as_mainfile(filepath=str(out),compress=True,relative_remap=False)
    print('Saved study',out,flush=True)

