"""Generate the two-shot Blender study directly from the current camera rig.
Run from any directory with python3 path/to/Rose/build.py and an optional output.
"""
import sys, os, tempfile, subprocess
from pathlib import Path
from argparse import ArgumentParser
here=Path(__file__).resolve().parent
src=here.parent
def run(*cmd):
    subprocess.run([str(c) for c in cmd],cwd=src,check=True)
def bake(tmp):
    data=(src/'Cadenza.h').read_text()
    for a,b in (('namespace volley','namespace recording'),('starDial(q,','collectDial(q,'),('traces(q,','collectTrails(q,'),('current(q,','collectWake(q,')):
        if not a in data:raise RuntimeError(f'Missing export site {a}')
        data=data.replace(a,b)
    (tmp/'Excerpt.h').write_text(data)
    run('clang++','-std=c++17','-O2','-ffast-math','-I',tmp,here/'export.cpp','-o',tmp/'rose')
    run(tmp/'rose',tmp)
    run('ffmpeg','-nostdin','-v','error','-y','-ss','46.2','-t','17.85','-i','LORELEI.mp3',
        '-af','volume=-5dB','-ar','48000','-ac','2','-c:a','pcm_s16le',tmp/'The rose.wav')
def blend(tmp,dest):
    dest.parent.mkdir(exist_ok=True,parents=True)
    run(os.environ.get('BLENDER','/Applications/Blender.app/Contents/MacOS/Blender'),'--background','--factory-startup',
        '--python-exit-code','3','--python',here/'studio.py','--',tmp,dest)
if __name__=='__main__':
    cli=ArgumentParser()
    cli.add_argument('dest',nargs='?',type=Path,default=src.parent/'Blender'/'Rose and aisle.blend')
    cli.add_argument('--assets',type=Path,help='Keep a local edit cache of the mesh samples')
    cli.add_argument('--from-assets',type=Path,help='Rebuild a saved set of samples')
    args=cli.parse_args()
    if args.from_assets:blend(args.from_assets.resolve(),args.dest.resolve())
    elif args.assets:
        args.assets.mkdir(exist_ok=True,parents=True)
        bake(args.assets.resolve())
    else:
        with tempfile.TemporaryDirectory() as tmp:
            bake(Path(tmp))
            blend(Path(tmp),args.dest.resolve())

