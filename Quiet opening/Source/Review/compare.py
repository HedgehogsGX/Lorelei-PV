"""Compare the silent opening reference with the master at 60 fps.
Requires Pillow, NumPy, OpenCV, FFmpeg and the system fonts on macOS.
"""
from pathlib import Path
from measure import edges
import numpy as np
import argparse,tempfile
here=Path(__file__).resolve().parent
home=here.parents[1]
def tick(b):return max(0,int(np.ceil(92+b*3600/215)))
def beat(f):return (np.asarray(f)-92)*215/3600.
def stamp(f):
    second,sub=divmod(f,60);minute,sec=divmod(second,60)
    return '%d:%02d.%02d'%(minute,sec,round(sub*100/60))
cuts=edges(here.parent)
previousCuts=[8,16,24,32,40,48,64,68,78,88]+[x for x in cuts if x>=96]
curves=[np.loadtxt(here/(s+'.csv'),delimiter=',',skiprows=1)[:,2:9] for s in ('Original','Revision')]
peaks=np.loadtxt(here.parent/'Score'/'Frames.csv',skiprows=1,delimiter=',')[:,3]
from PIL import Image,ImageDraw,ImageFont,ImageColor
from math import sin,cos,pi,ceil,floor,tau
import subprocess as sp,cv2

allclips=[
    (-6,16,8,0,'On the Rhine','The wide view holds through the first six seconds. The skiff moves gently against the hill.'),
    (16,32,24,0,'The postcard','The camera follows the boat. The painting stays steady as the lens moves closer.'),
    (32,48,40,0,'Brass','A single slow pass catches the light at the foot of the brass ring.'),
    (48,64,56,0,'Waterline','Watch the edge of the hull. The reflection moves while the horizon stays level.'),
    (64,96,76,0,'Above the river','The hand gives way to the whole figure. The camera drifts back as the light rises.')]
ink='#0b101c'; gold='#ffcb80';blue='#9bcafa';ivory='#f7efe1';ash='#b4c0d3';mist='#7c8ba4';line='#303a4c'
top=154;bottom=top+540
# Two 960 x 540 views and a linked drawing, updated on every film frame.
FONTS='/System/Library/Fonts/'
ss=2
def font(kind,size,s=ss):
    family,idx={'book':('Supplemental/Baskerville.ttc',0),'face':('Supplemental/Didot.ttc',0),
                'body':('Avenir Next.ttc',5),'mono':('Menlo.ttc',0),'cap':('Avenir Next.ttc',2)}[kind]
    return ImageFont.truetype(FONTS+family,int(size*s),index=idx)
def plate(item,number,total):
    l,r,m,channel,name,desc=item
    first,last=tick(l),tick(r)
    pic=Image.new('RGB',(1920*ss,540*ss),ink)
    d=ImageDraw.Draw(pic)
    def lab(x,y,text,style,size,color=ivory,anchor='l',tracking=0):
        f=font(style,size)
        if not tracking:
            d.text((x*ss,y*ss),text,color,font=f,anchor=anchor+'m')
        else:
            length=sum(f.getlength(t) for t in text)+(len(text)-1)*tracking*ss
            x*=ss;x-=length*{'l':0,'m':.5,'r':1}[anchor]
            for t in text:
                d.text((x,y*ss),t,color,font=f,anchor='lm')
                x+=f.getlength(t)+tracking*ss
    def trace(vertices,c,th=1):
        d.line([(round(x*ss),round(y*ss)) for x,y in vertices],fill=c,width=round(ss*th),joint='curve')
    def ring(x,y,w,col):
        d.ellipse(((x-w)*ss,(y-w)*ss,(x+w)*ss,(y+w)*ss),fill=col)
    # A watch rose, shared with the player.
    cx,cy=81,57
    for a in range(12):
        sa=a*tau/12
        def petal(z):
            da=sa+.169*sin(z);r=5+26*.5*(1-cos(z))
            return (cx+r*cos(da),cy+r*sin(da))
        trace([petal(u*tau/72) for u in range(73)],gold,1.3)
    for rr in [34,36]:
        trace([(cx+rr*cos(t*tau/136),cy+rr*sin(t*tau/136)) for t in range(137)],'#a68e69',.8)
    ring(cx,cy,3,gold)
    lab(145,60,'LORELEI','face',32,ivory,'l',7)
    lab(960,57,name,'book',59,ivory,'m')
    lab(1716,55,stamp(tick(m)),'mono',27,ash,'r')
    trace([(1747,40),(1747,72)],'#485366',1.5)
    lab(1877,55,f'{number:02} / {total:02}','mono',24,gold,'r')
    for x,col,text in [(0,blue,'Previous'),(960,gold,'Quiet opening')]:
        trace([(x+3,152),(x+957,152)],col,3)
        ring(x+49,123,4.8,col)
        lab(x+68,124,text.upper(),'cap',21,col,'l',3.7)
    titles={0:'Camera roll',1:'Roll speed',3:'Camera speed',4:'Pan and tilt speed'}
    units={0:'°',1:'°/beat',3:' units/beat',4:'°/beat'}
    label=titles[channel]
    lab(46,244,label,'book',45)
    yy=306;words=desc.split(' ');f=font('body',28);s=''
    for word in words+['']:
        new=(s+' '+word).strip()
        if f.getlength(new)/ss>553 or word=='':
            lab(47,yy,s,'body',28,ash);yy+=42;s=word
        else:s=new
    ring(52,466,4.5,gold)
    lab(71,466,'Audio accent','body',21,ash)
    lab(258,466,'215 BPM    /    60 FPS','mono',20,mist,'l',1)
    # Signed speed or absolute bearing. Never draw a spline across a cut.
    c=np.stack([arr[first:last,channel] for arr in curves])
    L,T,R,J=772,229,1865,454
    q=np.nanmax(np.abs(c))
    if channel in [3,4]:
        hi=next(n for n in [2,4,6,10,20,30,40,60,80,100,120,160,200,300] if n>q)
        lo=0;marks=[0,hi/2,hi]
    else:
        hi=next(n for n in [1,2,3,4,5,6,8,10,15,20,30,40,45,50,60,70,80,90,100,120,135,150,180,210] if n>q)
        lo=-hi;marks=[-hi,0,hi]
    def sx(b):return L+(R-L)*(b-l)/(r-l)
    def sy(v):return T+(J-T)*((hi-v)/(hi-lo))
    for v in marks:
        y=sy(v)
        lab(L-17,y,f'{v:g}'+units[channel],'mono',19,ash,'r')
        trace([(L,y),(R,y)],'#495064' if v==0 else line,1.4 if v==0 else 1.0)
    for k in range(l,r+1):
        xx=sx(k);bar=(k-l)%4==0
        if k==m:
            for y in range(T-7,J+7,9):trace([(xx,y),(xx,y+4)],'#96836a',1.4)
        elif bar: trace([(xx,T),(xx,J)],line,1.0)
        trace([(xx,J),(xx,J+(8 if bar else 4))],mist,1)
        if bar:lab(xx,J+36,str(k),'mono',20,gold if k==m else ash,'m')
    lab(L-47,J+36,'Beat','body',19,mist,'r')
    for frame in first+np.flatnonzero(peaks[first:last]):
        px=sx(beat(frame))
        ring(px,J+10,3.4,gold)
    dots=[[],[]]
    for idx,data in enumerate(c):
        cutframes=set(tick(t) for t in (cuts if idx else previousCuts))
        pts=[]
        for j,value in enumerate(data):
            x=sx(beat(j+first));y=sy(value) if np.isfinite(value) else None
            if (j+first in cutframes) or y is None:
                if len(pts)>1:trace(pts,[blue,gold][idx],3)
                pts=[]
            if y is not None:pts.append((x,y))
            dots[idx].append((x,y))
        if len(pts)>1:trace(pts,[blue,gold][idx],3)
    lab(sx(m),T-34,'BEAT  '+str(m),'cap',18,gold,'m',2)
    ans=np.array(pic.resize((1920,540),Image.Resampling.LANCZOS),copy=True)
    return ans,dots,T,J
def animate(art,j):
    s,dots,t,end=art
    im=s.copy()
    x=dots[0][j][0]
    def sc(a):return int(round(a*16))
    cv2.line(im,(sc(x),sc(t-8)),(sc(x),sc(end+8)),(232,230,223),1,cv2.LINE_AA,shift=4)
    for i,color in enumerate([blue,gold]):
        x,y=dots[i][j]
        if y!=None:
            cv2.circle(im,(sc(x),sc(y)),sc(8.2),ImageColor.getrgb(ink),-1,cv2.LINE_AA,shift=4)
            cv2.circle(im,(sc(x),sc(y)),sc(5.4),ImageColor.getrgb(color),-1,cv2.LINE_AA,shift=4)
    return im
def make(part,index,count,folder,orig,new):
    l,r,m,ch,title,sub=part
    a,b=tick(l),tick(r);n=b-a
    art=plate(part,index,count)
    file=folder/f'v{index:02}.mp4'
    tx=lambda f:f'{f/60:.9f}'
    filters=(f'[0:v]trim=end_frame={n},setpts=PTS-STARTPTS,scale=960:540:flags=lanczos,setsar=1[a];'
             f'[1:v]trim=end_frame={n},setpts=PTS-STARTPTS,scale=960:540:flags=lanczos,setsar=1[b];'
             f'[a][b]hstack=shortest=1,drawbox=x=959:y=0:w=2:h=ih:c=0x0b101c:t=fill[pair];'
             f'[2:v]scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p,split[t][u];'
             f'[t]crop=1920:{top}:0:0[head];[u]crop=1920:{540-top}:0:{top}[foot];'
             '[head][pair][foot]vstack=inputs=3:shortest=1[v]')
    args=['ffmpeg','-y','-v','error','-xerror','-filter_complex_threads','2','-threads','2','-ss',tx(a),'-i',orig,
        '-threads','2','-ss',tx(a),'-i',new,
        '-f','rawvideo','-vcodec','rawvideo','-video_size','1920x540','-framerate','60','-pix_fmt','rgb24','-i','pipe:0',
        '-filter_complex',filters,'-map','[v]','-map_chapters','-1','-map_metadata','-1','-an','-frames:v',str(n),
        '-c:v','libx264','-crf','16','-preset','fast','-threads','4','-g','120','-keyint_min','8',
        '-pix_fmt','yuv420p','-r','60','-color_range','tv','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709',
        '-video_track_timescale','60000','-movie_timescale','60000',str(file)]
    pr=sp.Popen(args,stdin=sp.PIPE)
    for j in range(n):pr.stdin.write(animate(art,j).data)
    pr.stdin.close()
    assert pr.wait()==0
    frames=int(sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_entries','stream=nb_frames','-of','csv=p=0',file]))
    assert frames==n,(frames,n)
    return n
def assemble(parts,folder,dest,master):
    ff=['ffmpeg','-nostdin','-hide_banner','-v','error','-xerror','-y']
    song=np.frombuffer(sp.check_output(ff+['-i',master,'-vn','-map','0:a:0','-ac','2','-ar','48000','-f','f32le','pipe:1']),'<f4').reshape(-1,2)
    listing='ffconcat version 1.0\n'
    meta=';FFMETADATA1\n'
    n=0
    with (folder/'sound.f32').open('wb') as fd:
        for i,(l,r,m,ch,title,sub) in enumerate(parts,1):
            a,b=tick(l),tick(r)
            d=b-a
            listing+=f"file 'v{i:02}.mp4'\nduration {d/60:.10f}\n"
            start=n;n+=d
            meta+=f'[CHAPTER]\nTIMEBASE=1/60000\nSTART={1000*start}\nEND={1000*n}\ntitle={title}\n'
            excerpt=song[a*800:b*800].copy()
            if i==len(parts):
                right=6500
                excerpt[-right:]*=np.cos(np.linspace(0,np.pi*.5,right)[:,None])**2
            fd.write(excerpt.tobytes())
    (folder/'clips.ffconcat').write_text(listing)
    (folder/'chapters.ffmeta').write_text(meta)
    sp.run(ff+['-f','concat','-i',folder/'clips.ffconcat','-f','f32le','-ar','48000','-ac','2','-i',folder/'sound.f32',
        '-f','ffmetadata','-i',folder/'chapters.ffmeta','-map','0:v:0','-map','1:a:0','-map_chapters','2','-map_metadata:g','-1',
        '-metadata','title=LORELEI • Camera comparison','-metadata','artist=Camellia','-c:v','copy','-c:a','aac','-b:a','320k',
        '-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-movflags','+faststart+write_colr',
        '-video_track_timescale','60000','-movie_timescale','60000',dest],check=True)
    print('complete',dest,n)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--original',type=Path,default=here/'Reference.mp4')
    p.add_argument('--revision',type=Path,default=home/'LORELEI.mp4')
    p.add_argument('--out',type=Path,default=home/'Compare.mp4')
    p.add_argument('--plates',type=Path,help='Inspect the graph layout without rendering video')
    args=p.parse_args()
    if args.out.resolve() in {args.revision.resolve(),args.original.resolve()}:
        p.error('Choose a separate path for the comparison')
    if args.plates:args.plates.mkdir(exist_ok=True,parents=True)
    with tempfile.TemporaryDirectory() as tmp:
        work=Path(tmp)
        for i,part in enumerate(allclips,1):
            print(i,part[4],flush=True)
            if args.plates:
                art=plate(part,i,len(allclips))
                Image.fromarray(animate(art,107)).save(args.plates/f'header{i}.png')
            else:
                make(part,i,len(allclips),work,args.original,args.revision)
        if not args.plates:
            assemble(allclips,work,args.out,args.revision)
