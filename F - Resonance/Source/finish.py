"""Build the three native camera passes and conform the existing 60fps films to F."""
import argparse, subprocess as sp
from pathlib import Path
from score import HERE, develop, N, f
import sys
sys.path.insert(0,str(HERE/'Stage'))
import project as stage

project=HERE.parents[1]
refraction=project/'F - Refraction/LORELEI - Refraction.mp4'
daylight=project/'F - Afterglow/B - Daylight.mp4'
dest=HERE.parent/'LORELEI - Resonance.mp4'
chapters=[(0,'At the waterline'),(1406,'Reeds'),(2468,'Bells'),(2676,'Bloom'),
         (f(47.75),'Four reflections'),(f(64),'Flooded gallery'),(f(96),'Spire'),
         (f(128),'Ivory steps'),(f(152),'Impact'),(f(176),'The print'),(f(192),'Below the boat'),
         (f(224),'The narrows'),(f(272),'Ascent'),(7492,'The piano returns'),(8032,'The spiral'),
         (9100,'Crossing'),(9636,'The rift'),(10176,'Reprise'),(f(512),'Chimes'),
         (f(544),'The oarlock'),(f(560),'Release'),(f(624),'One petal')]
def run(*args):
    sp.run([str(v) for v in args],cwd=HERE,check=True)
def finish(cache,review=False):
    cache.mkdir(parents=True,exist_ok=True)
    files=[refraction,daylight,cache/'bloom.mp4',cache/'release.mp4',cache/'river.mp4']
    for v in files[:2]:stage.check_video(v,N)
    for name,first,last in [(files[2],2676,3479),(files[3],12052,13124),(files[4],5087,5891)]:
        if not name.is_file():
            run('bash','Stage/build.sh',cache/'stage')
            run('env','LORELEI_VERSION=B','bash','Stage/encode.sh',cache/'stage',1920,2,4,60,'.51',first,last,name,13)
        stage.check_video(name,last-first)
    run('bash','build.sh',cache/'conform')
    develop().tofile(cache/'edl')
    picture=cache/'picture.mp4'
    force='expr:'+ '+'.join('eq(n,%d)'%p for p,_ in chapters)
    encode=['ffmpeg','-nostdin','-y','-v','error','-f','rawvideo','-s','1920x1080',
        '-pix_fmt','yuv420p','-framerate','60','-i','pipe:0','-filter_threads','2',
        '-map','0:v','-c:v','libx264','-preset','veryfast','-profile:v','high','-threads','6',
        '-crf','14','-g','96','-keyint_min','8','-force_key_frames',force,'-forced-idr','1',
        '-colorspace','bt709','-color_range','tv','-color_primaries','bt709','-color_trc','bt709',
        '-video_track_timescale','60000','-an',str(picture)]
    if review:
        encode+=['-map','0:v','-vf','scale=192:108:flags=area,format=rgb24','-threads','1',
                 '-c:v','rawvideo','-f','rawvideo',str(cache/'print.raw')]
    with sp.Popen([cache/'conform',cache/'edl',*files,'0',str(N)],cwd=HERE,stdout=sp.PIPE) as develop_process:
        with sp.Popen(encode,stdin=develop_process.stdout,cwd=HERE) as encoder:
            develop_process.stdout.close()
            if encoder.wait() or develop_process.wait():raise RuntimeError('Printing failed')
    stage.check_video(picture,N)
    notes=cache/'chapters.txt'
    notes.write_text(stage.chapter_table(0,N,index=[('f'+str(frame),title) for frame,title in chapters]))
    stage.sound(['-i',picture],dest,0,N,1920,60,notes,refraction,'LORELEI • Resonance')
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('cache',type=Path)
    ap.add_argument('--review',action='store_true')
    args=ap.parse_args()
    finish(args.cache.resolve(),args.review)
