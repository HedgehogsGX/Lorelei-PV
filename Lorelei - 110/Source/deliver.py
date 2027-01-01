"""Rebuild both 110-second versions. Run from this folder with python3 -B deliver.py."""
import os, subprocess as sp, tempfile, argparse
from pathlib import Path
from fractions import Fraction
import project as p
HERE=Path(__file__).resolve().parent
FILMS=[
    ('LORELEI - 110.mp4','LORELEI - C - Reference first.wav','LORELEI • 110'),
    ('LORELEI - 110 - F.mp4','LORELEI - F.wav','LORELEI • 110 • F arrangement')]
CHAPTERS=[
    (0,'At the waterline'),(864,'The postcard'),(1400,'Wind through the reeds'),
    (1672,'A glance'),(1938,'The reflection'),(2468,'Bells'),(2670,'Through the leaves'),
    (3072,'The hill'),(3208,'The spire'),(3742,'The lamp'),(4008,'Pullback'),
    (4278,'Ivory steps'),(4548,'The descent'),(4814,'The rift'),(4948,'Shards'),
    (5216,'The landing'),(5282,'Lorelei'),(5354,'The second pass'),
    (5618,'The stair'),(5750,'Fragments'),(5904,'Sunlight'),(6288,'The threshold'),
    (6422,'Are You Ready?')]
# Each row is (start in film, exclusive end, clip, first frame of source).
ROLLS={
    'water':[(0,2670,'river',0)],
    'hill':[(2670,4278,'island',0)],
    'silver':[(4278,6422,'flight',0),(6422,6600,None,0)],
}
TAKES={'river':(0,2670),'island':(2670,4278),'flight':(4278,6422)}
FF=['ffmpeg','-nostdin','-loglevel','error','-y']
def run(*args,**kwargs):
    sp.run([str(a) for a in args],check=True,cwd=HERE,**kwargs)
def build(cache):
    run('bash','build.sh',cache/'camera')
    run('clang++','-std=c++17','-O3','-fobjc-arc','Develop.mm','-framework','Metal',
        '-framework','Foundation','-o',cache/'printer')
def take(cache,name):
    a,b=TAKES[name]
    run('bash','encode.sh',cache/'camera',1920,2,3,60,.54,a,b,cache/(name+'.mp4'),13,
        env=dict(os.environ,LORELEI_VERSION='B'))
def feed(cache,pipe,a,b,key,start):
    if key is None:
        blank=bytes(1920*1080*4)
        for _ in range(b-a):pipe.write(blank)
        pipe.flush()
        return
    source=cache/(key+'.mp4')
    args=[*FF,'-threads','3','-ss',p.fmt(Fraction(start,60)),'-i',source,
          '-map','0:v:0','-an','-frames:v',b-a,'-filter_threads','2','-vf',
          'scale=in_color_matrix=bt709:in_range=tv:out_range=pc:flags=accurate_rnd+full_chroma_int,format=rgba',
          '-fps_mode','passthrough','-f','rawvideo','-']
    run(*args,stdout=pipe)
def develop(cache,name):
    chunks=ROLLS[name]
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
    for name,track,title in FILMS:
        p.TRACK=HERE/track
        p.sound(['-f','concat','-safe','0','-i',cat],dest/name,0,last,1920,60,meta,None,title)
def execute(cache,dest,steps):
    cache.mkdir(parents=True,exist_ok=True)
    dest.mkdir(parents=True,exist_ok=True)
    for step in steps:
        if step=='build':build(cache)
        elif step=='all':
            build(cache)
            for key in TAKES:take(cache,key)
            for name in ROLLS:develop(cache,name)
            assemble(cache,dest,6600)
        elif step in TAKES:take(cache,step)
        elif step in ROLLS:develop(cache,step)
        elif step=='film':assemble(cache,dest,6600)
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
