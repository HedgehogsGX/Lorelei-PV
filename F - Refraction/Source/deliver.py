"""Rebuild the Refraction cut. Run from this folder with python3 -B deliver.py."""
import os, subprocess as sp, sys, tempfile, argparse, hashlib
from pathlib import Path
from fractions import Fraction
import project as p
HERE=Path(__file__).resolve().parent
BASE=HERE.parents[1]/'F - Afterglow'/'B - Daylight.mp4'
FULL='LORELEI - Refraction.mp4'
OPENING='Opening - 1m50.mp4'
CHAPTERS=[
    (0,'At the waterline'),(864,'The postcard'),(1400,'Wind through the reeds'),
    (1672,'A glance'),(1938,'The reflection'),(2468,'Bells'),(2670,'Through the leaves'),
    (3072,'The hill'),(3208,'The spire'),(3742,'The lamp'),(4008,'Pullback'),
    (4278,'Ivory steps'),(4548,'The descent'),(4814,'The rift'),(4948,'Shards'),
    (5216,'The landing'),(5282,'Lorelei'),(5354,'The second pass'),
    (5618,'The stair'),(5750,'Fragments'),(5904,'Sunlight'),(6288,'The threshold'),
    (6600,'The narrows'),(6962,'The rising lights'),(7498,'The piano returns'),
    (7766,'Dew'),(8034,'A wreath'),(8301,'Petals on the water'),
    (8569,'The flooded gallery'),(9373,'A curtain of glass'),(9641,'Above the stair'),(9775,'The hand'),
    (10043,'A drop'),(10177,'Reprise'),(10445,'The inner stair'),
    (10847,'Sun court'),(11249,'Chimes'),(11785,'The oarlock'),
    (12052,'The release'),(12588,'The last wide shot'),(13124,'One petal')]
# Material from Daylight is decoded at its original 60 fps. The garden moves
# by 288 beats. Partial-frame phase error is below one third of a frame.
# Each row is (start in film, exclusive end, clip, first frame of source).
ROLLS={
    'water':[(0,2670,'river',0)],
    'hill':[(2670,4278,'island',0)],
    'silver':[(4278,6422,'flight',0),(6422,6600,None,0)],
    'piano':[(6600,7498,'B',6600),(7498,10177,'B',2676)],
    'sun':[(10177,11249,'surge',0),(11249,12052,'B',11249)],
    'end':[(12052,13124,'release',0),(13124,13370,'B',13124)]
}
TAKES={'river':(0,2670),'island':(2670,4278),'flight':(4278,6422),
       'surge':(10177,11249),'release':(12052,13124)}
FF=['ffmpeg','-nostdin','-loglevel','error','-y']
def run(*args,**kwargs):
    sp.run([str(a) for a in args],check=True,cwd=HERE,**kwargs)
def build(cache):
    run('bash','build.sh',cache/'camera')
    run('clang++','-std=c++17','-O3','-fobjc-arc','Develop.mm','-framework','Metal',
        '-framework','Foundation','-o',cache/'printer')
def take(cache,name):
    a,b=TAKES[name]
    run('bash','encode.sh',cache/'camera',1920,2,4,60,.54,a,b,cache/'takes'/(name+'.mp4'),13,
        env=dict(os.environ,LORELEI_VERSION='B'))
def feed(cache,pipe,a,b,key,start):
    if key is None:
        blank=bytes(1920*1080*4)
        for _ in range(b-a):pipe.write(blank)
        pipe.flush()
        return
    source=BASE if key=='B' else cache/'takes'/(key+'.mp4')
    args=[*FF,'-threads','3','-ss',p.fmt(Fraction(start,60)),'-i',source,
          '-map','0:v:0','-an','-frames:v',b-a,'-filter_threads','2','-vf',
          'scale=in_color_matrix=bt709:in_range=tv:out_range=pc:flags=accurate_rnd+full_chroma_int,format=rgba',
          '-fps_mode','passthrough','-f','rawvideo','-']
    run(*args,stdout=pipe)
def develop(cache,name):
    chunks=ROLLS[name]
    # An optional pair of corrected takes can replace parts of a workprint.
    if name=='water' and all((cache/'takes'/(k+'.mp4')).is_file() for k in ('paper','double')):
        chunks=[(0,864,'river',0),(864,1314,'paper',0),(1314,2274,'river',1314),
                (2274,2468,'double',0),(2468,2670,'river',2468)]
    first,end=chunks[0][0],chunks[-1][1]
    out=cache/(name+'.mp4')
    print(name,first,end,flush=True)
    vf='scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p'
    args=[*FF,'-f','rawvideo','-pix_fmt','rgba','-s:v','1920x1080','-framerate','60','-i','pipe:0',
          '-filter_threads','2','-vf',vf,'-an','-c:v','libx264','-profile:v','high','-preset','veryfast',
          '-threads','5','-crf','14','-g','90','-keyint_min','10','-colorspace','bt709','-color_range','tv',
          '-color_primaries','bt709','-color_trc','bt709','-video_track_timescale',60000,'-movflags','+faststart',out]
    with sp.Popen([str(a) for a in args],stdin=sp.PIPE,cwd=HERE) as enc:
        with sp.Popen([str(cache/'printer'),'1920','1080',str(first),str(end-first)],
                      stdin=sp.PIPE,stdout=enc.stdin,cwd=HERE) as grade:
            enc.stdin.close()
            try:
                for chunk in chunks:feed(cache,grade.stdin,*chunk)
            finally:
                grade.stdin.close()
            if grade.wait():raise RuntimeError('Lens pass failed')
        if enc.wait():raise RuntimeError('Encode failed')
    p.check_video(out,end-first)
def checksum(file):
    return sp.check_output(['ffmpeg','-v','error','-i',str(file),'-map','0:a:0','-c:a','copy',
                            '-f','hash','-hash','sha256','-']).decode().strip()
def assemble(cache,dest,last):
    listing=['ffconcat version 1.0']
    first=0
    for name,rows in ROLLS.items():
        start,end=rows[0][0],rows[-1][1]
        if start>=last:break
        assert first==start
        frames=end-start
        p.check_video(cache/(name+'.mp4'),frames)
        listing+=["file '"+name+".mp4'",'duration '+p.fmt(Fraction(frames,60))]
        first=end
    assert first==last
    cat=cache/'print.ffconcat'
    cat.write_text('\n'.join(listing)+'\n')
    meta=cache/'chapters.ffmeta'
    meta.write_text(p.chapter_table(0,last,index=[('f'+str(t),title) for t,title in CHAPTERS]))
    full=last==p.TOTAL
    out=dest/(FULL if full else OPENING)
    p.sound(['-f','concat','-safe','0','-i',cat],out,0,last,1920,60,meta,
            BASE if full else None,'LORELEI • Refraction' if full else 'LORELEI • Refraction • Opening')
    if full:
        if checksum(out)!=checksum(BASE):raise RuntimeError('The F audio changed')
        print('F audio matches the Daylight master.',flush=True)
def execute(cache,dest,steps):
    (cache/'takes').mkdir(parents=True,exist_ok=True)
    dest.mkdir(parents=True,exist_ok=True)
    for step in steps:
        if step=='build':build(cache)
        elif step=='all':
            build(cache)
            for key in TAKES:take(cache,key)
            for name in ROLLS:develop(cache,name)
            assemble(cache,dest,6600);assemble(cache,dest,p.TOTAL)
        elif step in TAKES:take(cache,step)
        elif step in ROLLS:develop(cache,step)
        elif step=='opening':assemble(cache,dest,6600)
        elif step=='film':assemble(cache,dest,p.TOTAL)
        else:raise ValueError(step)
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('steps',nargs='*',default=['all'])
    parser.add_argument('--cache',type=Path)
    parser.add_argument('--dest',type=Path,default=HERE.parent/'Rebuild')
    args=parser.parse_args()
    if args.cache:execute(args.cache.resolve(),args.dest.resolve(),args.steps)
    else:
        with tempfile.TemporaryDirectory(dir=HERE) as tmp:
            execute(Path(tmp),args.dest.resolve(),args.steps)
