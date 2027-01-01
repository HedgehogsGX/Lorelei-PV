"""Export the short 1080p60 review clips from a finished film."""
from pathlib import Path
from fractions import Fraction
import argparse, math, subprocess as sp,sys,tempfile
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent))
from project import START,QUARTER,TOTAL,check_video,FPS
def tick(b):return math.ceil((START+QUARTER*b)*FPS)
clips={'rose':('Through the rose',tick(160),tick(224)),
       'eclipse':('Eclipse',tick(320),tick(384)),
       'garden':('The garden',tick(478),tick(498)),
       'river':('The river dial',tick(540),tick(612)),
       'ending':('The last chime',tick(656),TOTAL)}
def export(src,dst,clip):
    title,a,b=clips[clip]
    dst=dst/(title+'.mp4')
    if dst.resolve()==src.resolve():raise ValueError('Use a separate destination for the excerpt.')
    with tempfile.TemporaryDirectory(dir=dst.parent) as t:
        picture=Path(t)/'picture.mp4'
        movie=Path(t)/'movie.mp4'
        n=b-a
        ff=['ffmpeg','-v','error','-nostdin','-xerror','-y']
        # The garden includes two beats of the previous shot. The other
        # ranges start on forced IDRs and can be lifted losslessly.
        codec=['-c:v','copy'] if clip!='garden' else [
            '-c:v','libx264','-crf','13','-preset','fast','-threads','4','-g','120','-profile:v','high',
            '-pix_fmt','yuv420p','-r','60','-colorspace','bt709','-color_primaries','bt709',
            '-color_trc','bt709','-color_range','tv']
        sp.run(ff+['-threads','3','-ss',f'{a/60:.9f}','-i',src,'-map','0:v:0','-frames:v',str(n),
                   '-map_chapters','-1','-map_metadata','-1',*codec,'-video_track_timescale','60000',
                   '-movie_timescale','60000',picture],check=True)
        check_video(picture,n)
        trim=f'atrim=start_sample={a*800}:end_sample={b*800},asetpts=N/SR/TB'
        if clip!='ending':trim+=f',afade=t=in:ss=0:ns=2400,afade=t=out:ss={n*800-6400}:ns=6400'
        sp.run(ff+['-i',picture,'-i',src,'-map','0:v:0','-map','1:a:0','-map_metadata','-1',
                   '-map_chapters','-1','-af',trim,'-c:v','copy','-c:a','aac','-b:a','320k',
                   '-metadata','title=LORELEI • '+title,'-metadata','artist=Camellia',
                   '-video_track_timescale','60000','-movie_timescale','60000','-movflags','+faststart+write_colr',movie],check=True)
        check_video(movie,n,audio=True)
        movie.replace(dst)
    print(dst,n,'frames',flush=True)
if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--film',type=Path,default=here.parents[1]/'LORELEI.mp4')
    parser.add_argument('--out',type=Path,default=here.parents[1])
    parser.add_argument('--clip',choices=clips,action='append')
    args=parser.parse_args()
    check_video(args.film,TOTAL,audio=True)
    args.out.mkdir(exist_ok=True,parents=True)
    for k in args.clip or list(clips):export(args.film,args.out,k)
