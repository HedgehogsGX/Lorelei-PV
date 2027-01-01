"""A continuous A/B on a single F timebase. Both pictures are frame accurate."""
import subprocess as sp
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
from finish import HERE,refraction,dest,f,stage
a,z=41*60,134*60
output=HERE.parent/'F - Before and After.mp4'
ink=(12,16,21);old=(174,196,206);new=(250,213,160);white=(238,239,235);muted=(160,174,185)
title=ImageFont.truetype('/System/Library/Fonts/Supplemental/Baskerville.ttc',45)
def avenir(px,w=5):
    return ImageFont.truetype('/System/Library/Fonts/Avenir Next.ttc',px,index=w)
small=avenir(19,2);body=avenir(25);counter=ImageFont.truetype('/System/Library/Fonts/Menlo.ttc',23)
keys=[(a,'Bells'),(f(0),'First drop'),(f(47.75),'Vocal pickups'),(f(64),'Gallery'),
      (f(96),'Spire'),(f(128),'Stairs'),(f(144),'Falling drop'),(f(160),'Arches'),(f(176),'Postcard'),
      (f(192),'Underwater'),(f(207.75),'Vocal pickups'),(f(224),'Bass drop'),(f(272),'Ascent'),
      (f(288),'Piano return')]
def tc(n):return '%d:%02d'%(n//3600,(n//60)%60)
def ribbon():
    plate=Image.new('RGB',(1920,160),ink)
    d=ImageDraw.Draw(plate)
    for x,col,name,label in [(0,old,'Refraction','B E F O R E'),(960,new,'Resonance','A F T E R')]:
        d.rounded_rectangle((x+38,24,x+42,59),2,fill=col)
        d.text((x+64,42),name,font=title,anchor='lm',fill=white)
        d.text((x+920,43),label,anchor='rm',font=small,fill=col)
    d.text((40,122),'F   /   '+tc(a)+' – '+tc(z),font=small,anchor='lm',fill=muted)
    d.line((233,108,233,134),fill=(65,80,89),width=2)
    def X(n):return round(519+(n-a)*1221/(z-a))
    d.line((X(a),121,X(z),121),fill=(69,80,88),width=2)
    for when,_ in keys:
        d.line((X(when),115,X(when),127),fill=muted,width=2)
    last=None
    for n in range(a,z):
        cue=next(txt for k,txt in reversed(keys) if k<=n)
        current=tc(n),cue
        if current!=last:
            strip=plate.copy();d=ImageDraw.Draw(strip)
            d.text((260,121),cue,font=body,anchor='lm',fill=white)
            d.text((1880,122),current[0],font=counter,anchor='rm',fill=white)
            last=current
        shot=strip.copy();d=ImageDraw.Draw(shot)
        x=X(n)
        d.line((X(a),121,x,121),fill=new,width=3)
        d.ellipse((x-5,116,x+5,126),fill=new)
        yield shot.tobytes()
def encode(folder,proof=False):
    folder=folder.resolve()
    if not proof:stage.check_video(dest,13370,audio=True)
    target=folder/'ab-test.mp4' if proof else output
    limit=a+90 if proof else z
    args=['ffmpeg','-v','error','-nostdin','-y','-filter_complex_threads','3']
    for path in (refraction,dest,stage.TRACK):
        args.extend(['-threads','3','-ss',str(a//60),'-t',str((limit-a)/60),'-i',str(path)])
    args.extend(['-f','rawvideo','-pix_fmt','rgb24','-s','1920x160','-framerate','60','-i','pipe:0'])
    notes=folder/'compare.txt'
    notes.write_text(stage.chapter_table(a,limit,index=[('f'+str(n),name) for n,name in keys]))
    args.extend(['-f','ffmetadata','-i',str(notes)])
    graph=('[0:v]scale=960:540:flags=lanczos,setsar=1,format=yuv420p[A];'
           '[1:v]scale=960:540:flags=lanczos,setsar=1,format=yuv420p[B];'
           '[A][B]hstack,drawbox=x=959:y=0:w=2:h=ih:color=0x0c1015:t=fill[ab];'
           '[3:v]scale=out_color_matrix=bt709:out_range=tv,format=yuv420p,split=2[title][footer];'
           '[title]crop=1920:84:0:0[top];[footer]crop=1920:76:0:84[bottom];'
           '[top][ab][bottom]vstack=inputs=3:shortest=1[v]')
    args.extend(['-filter_complex',graph,'-map','[v]','-map','2:a:0','-map_metadata:g','-1','-map_chapters','4',
        '-metadata','title=LORELEI • F / Before and after','-metadata','artist=Camellia',
        '-c:v','libx264','-profile:v','high','-threads','6','-preset','veryfast','-crf','15','-g','90',
        '-pix_fmt','yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-color_range','tv',
        '-c:a','aac','-b:a','320k','-ar','48000','-video_track_timescale','60000','-movie_timescale','60000',
        '-movflags','+faststart',str(target)])
    with sp.Popen(args,stdin=sp.PIPE) as proc:
        for i,frame in enumerate(ribbon()):
            proc.stdin.write(frame)
            if proof and i==89:break
        proc.stdin.close()
        if proc.wait():raise RuntimeError('A/B export')
    count=90 if proof else z-a
    s=stage.probe(target)
    v,audio=s['streams'][:2]
    assert int(v['nb_frames'])==count and v['width']==1920 and v['height']==700
    assert abs(float(audio['duration'])-count/60)<.04
    assert [c['tags']['title'] for c in s['chapters']]==[name for j,name in keys if j<limit]
    print(target,count,'frames')
if __name__=='__main__':
    import sys
    encode(Path(sys.argv[1]),'--proof' in sys.argv)
