"""Recreate the two garden shots, the opening flower and the camera curves in Blender 4.4."""
import os,sys,tempfile,subprocess
from pathlib import Path
from argparse import ArgumentParser
here=Path(__file__).resolve().parent
src=here.parent
def run(*cmd):
    subprocess.run([str(c) for c in cmd],cwd=src,check=True)
def bake(tmp):
    run('clang++','-std=c++17','-O2','-ffast-math',here/'export.cpp','-o',tmp/'garden')
    run(tmp/'garden',tmp)
    run('ffmpeg','-nostdin','-v','error','-y','-ss','135.500000','-t','4.466666667','-i','LORELEI.mp3',
        '-af','volume=-5dB','-ar','48000','-ac','2','-c:a','pcm_s16le',tmp/'Garden.wav')
def blend(tmp,dest):
    dest.parent.mkdir(exist_ok=True,parents=True)
    run(os.environ.get('BLENDER','/Applications/Blender.app/Contents/MacOS/Blender'),'--background','--factory-startup',
        '--python-exit-code','3','--python',here/'studio.py','--',tmp,dest)
if __name__=='__main__':
    cli=ArgumentParser()
    cli.add_argument('dest',nargs='?',type=Path,default=src.parent/'Blender'/'The garden.blend')
    cli.add_argument('--assets',type=Path)
    cli.add_argument('--from-assets',type=Path)
    args=cli.parse_args()
    if args.from_assets:blend(args.from_assets.resolve(),args.dest.resolve())
    elif args.assets:
        args.assets.mkdir(exist_ok=True,parents=True)
        bake(args.assets.resolve())
    else:
        with tempfile.TemporaryDirectory() as tmp:
            bake(Path(tmp))
            blend(Path(tmp),args.dest.resolve())

