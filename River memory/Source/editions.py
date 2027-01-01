"""Rebuild the three prints with the same compressed audio and exact time base."""
import os, argparse, subprocess, tempfile
from pathlib import Path
from fractions import Fraction
import math
import project as film

root=Path(__file__).resolve().parent
names={'A':'A - Amber.mp4','B':'B - Daylight.mp4','C':'C - Glass.mp4'}
cuts=[0,1700,2772,3843,5451,6522,7594,9201,10273,11077,12394]
units=range(len(cuts)-1)
grade='scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p'
def segment(exe,stage,version,unit):
    lo,hi=cuts[unit:unit+2]
    pair=version=='AB'
    samples=8 if version=="C" else 4
    print(f'{version} / {unit}  [{lo}, {hi})  {samples} samples',flush=True)
    args=['ffmpeg','-nostdin','-v','error','-y','-f','rawvideo','-pix_fmt','rgba','-s:v',f'1920x{2160 if pair else 1080}','-framerate','60','-i','pipe:0']
    if pair: args+=['-filter_complex_threads','3','-filter_complex',
            f'[0:v]split=2[u][v];[u]crop=1920:1080:0:0,{grade}[A];[v]crop=1920:1080:0:1080,{grade}[B]']
    else: args+=['-filter_threads','2','-vf',grade]
    for key in version:
        if pair: args.extend(['-map',f'[{key}]'])
        args+=['-c:v','libx264','-preset','fast','-crf','15','-profile:v','high','-threads','3' if pair else '4',
               '-g','90','-keyint_min','10','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709',
               '-color_range','tv','-video_track_timescale','60000','-movflags','+faststart','-an',str(stage/f'{key}{unit}.mp4')]
    with subprocess.Popen([str(exe),'1920','2',str(samples),'60','.54','-',str(lo),str(hi)],
                    env=dict(os.environ,LORELEI_VERSION=version),stdout=subprocess.PIPE,cwd=root) as render:
        try:
            subprocess.run(args,stdin=render.stdout,check=True)
        finally:
            render.stdout.close()
        if render.wait(): raise RuntimeError('Render failed')
    for key in version: film.check_video(stage/f'{key}{unit}.mp4',hi-lo)
def assemble(stage,key,dest,master):
    dest.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(dir=stage) as d:
        listing=['ffconcat version 1.0']
        for j in units:
            n=cuts[j+1]-cuts[j]
            film.check_video(stage/f'{key}{j}.mp4',n)
            listing += [f"file '../{key}{j}.mp4'",'duration '+film.fmt(Fraction(n,60))]
        cat=Path(d)/'print.ffconcat'
        cat.write_text('\n'.join(listing)+'\n')
        chapters=Path(d)/'index.ffmeta'
        marks=film.INDEX
        if key=='C':
            marks=[(b, 'Glass · '+(f'Beat {b}' if b is not None else 'Opening')) for b,_ in film.INDEX]
        chapters.write_text(film.chapter_table(0,film.TOTAL,index=marks))
        film.sound(['-f','concat','-safe','0','-i',cat],dest/names[key],0,film.TOTAL,1920,60,chapters,master,'LORELEI · '+Path(names[key]).stem)
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('version',choices=['A','B','C','AB','ABC'])
    p.add_argument('--stage',type=Path,default=root/'Render')
    p.add_argument('--out',type=Path,default=root.parent/'Rebuild')
    p.add_argument('--audio',type=Path,default=root.parent.parent/'Quiet opening'/'LORELEI.mp4')
    p.add_argument('--only',type=int,nargs='+',choices=units)
    p.add_argument('--join',action='store_true')
    p.add_argument('--exe',type=Path)
    args=p.parse_args()
    stage=args.stage.resolve()
    stage.mkdir(parents=True,exist_ok=True)
    if not args.join:
        with tempfile.TemporaryDirectory(dir=stage) as d:
            exe=args.exe.resolve() if args.exe else film.compile_renderer(Path(d))
            for v in (['AB','C'] if args.version=='ABC' else [args.version]):
                for j in (args.only or units): segment(exe,stage,v,j)
    if args.join or not args.only:
        for key in args.version: assemble(stage,key,args.out.resolve(),args.audio.resolve() if args.audio.exists() else None)
if __name__=='__main__': main()
