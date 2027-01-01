"""Lay two camera passes out side by side. The input frames share one song clock."""
import argparse
from pathlib import Path
import subprocess
import tempfile

from PIL import Image, ImageDraw, ImageFont
from fractions import Fraction
from project import FPS, fmt, probe

HERE = Path(__file__).resolve().parent.parent
AMBER = 'A - Amber.mp4'
FIRST, LAST = 2772, 4379
SEGMENT_START = 2772

def captions(path, font):
    labels = Image.new('RGB', (1920,80), (15,15,21))
    marker = ImageDraw.Draw(labels)
    face = ImageFont.truetype(str(font), 32)
    for i, (title, colour) in enumerate([('Previous camera', '#d0cdd3'), ('Revised camera', '#ffdcab')]):
        x = 480 + 960*i
        marker.text((x,38), title, font=face, fill=colour, anchor='mm')
        for side in (1,-1):
            marker.line((x+side*163,40,x+side*236,40), fill='#50474a', width=1)
    labels.save(path)

def build(args):
    start = fmt(Fraction(FIRST,FPS))
    length = fmt(Fraction(LAST-FIRST,FPS))
    with tempfile.TemporaryDirectory(dir=args.out.parent) as folder:
        label = Path(folder)/'captions.png'
        captions(label,args.font)
        revised = ['-ss',start,'-i',args.revised]
        if args.stage:
            # The first two segments of the chamber begin at the same
            # master frame as the comparison. End before the postcard cut.
            listing = Path(folder)/'comparison.ffconcat'
            lines=['ffconcat version 1.0']
            for j in (2,3):
                src=(args.stage / f'A{j}.mp4').resolve()
                if "'" in str(src): raise ValueError('Use a staging path without apostrophes')
                lines.append("file '"+str(src)+"'")
            listing.write_text('\n'.join(lines)+'\n')
            revised = ['-f','concat','-safe','0','-i',listing]
        out = Path(folder)/'comparison.mp4'
        graph = (
            '[0:v:0]scale=960:540:flags=lanczos,setsar=1,setpts=PTS-STARTPTS[l];'
            '[1:v:0]scale=960:540:flags=lanczos,setsar=1,setpts=PTS-STARTPTS[r];'
            '[l][r]hstack=inputs=2:shortest=1,pad=1920:620:0:80[panels];'
            '[panels][2:v]overlay=0:0:eof_action=repeat,format=yuv420p[v]')
        cmd=['ffmpeg','-nostdin','-v','error','-ss',start,'-i',args.previous,*revised,
             '-i',label,'-filter_complex_threads','3','-filter_complex',graph,
             '-map','[v]','-map','0:a:0','-map_chapters','-1','-map_metadata','-1',
             '-t',length,'-af',f'afade=t=in:d=0.028,afade=t=out:st={float(length)-.16}:d=0.16',
             '-c:a','aac','-b:a','256k','-c:v','libx264','-preset','fast','-threads','4',
             '-crf','16','-g','90','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709',
             '-video_track_timescale','60000','-movflags','+faststart',
             '-metadata','title=LORELEI · Camera comparison · 0:46–1:13','-metadata','artist=Camellia',out]
        subprocess.run(cmd,check=True)
        video = probe(out)['streams'][0]
        assert int(video['nb_frames'])==LAST-FIRST and Fraction(video['avg_frame_rate'])==FPS
        out.replace(args.out)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--previous',type=Path,default=HERE.parent/'River memory'/AMBER)
    parser.add_argument('--revised',type=Path,default=HERE/AMBER)
    parser.add_argument('--stage',type=Path,help='Optional folder containing rendered A2 and A3')
    parser.add_argument('--font',type=Path,default=Path('/System/Library/Fonts/Supplemental/Georgia.ttf'))
    parser.add_argument('--out',type=Path,default=HERE/'Camera comparison.mp4')
    build(parser.parse_args())
