"""Lay two camera passes out side by side. The input frames share one song clock."""
import argparse
from pathlib import Path
import subprocess
import tempfile

from PIL import Image, ImageDraw, ImageFont
from fractions import Fraction
from project import FPS, fmt, probe

HERE = Path(__file__).resolve().parent.parent
# Each excerpt starts on a real frame of the full edit. Use the same
# frame ranges when reading the silent work reels before the final mux.
RANGES = {
    "water": ("A - Amber.mp4", 3600, 6522, "Camera comparison.mp4", "1:00–1:49"),
    "stairs": ("B - Daylight.mp4", 9201, 10273, "Stair comparison.mp4", "2:33–2:51"),
}

def captions(path, font):
    labels = Image.new('RGB', (1920,80), (15,15,21))
    marker = ImageDraw.Draw(labels)
    face = ImageFont.truetype(str(font), 32)
    for i, (title, colour) in enumerate([('Still water', '#d0cdd3'), ('Undercurrent', '#ffdcab')]):
        x = 480 + 960*i
        marker.text((x,38), title, font=face, fill=colour, anchor='mm')
        for side in (1,-1):
            marker.line((x+side*163,40,x+side*236,40), fill='#50474a', width=1)
    labels.save(path)

def build(args):
    movie,first,last,filename,title = RANGES[args.clip]
    args.previous = args.previous or HERE.parent / 'Still water' / movie
    args.revised = args.revised or HERE / movie
    args.out = args.out or HERE / filename
    start = fmt(Fraction(first,FPS))
    length = fmt(Fraction(last-first,FPS))
    with tempfile.TemporaryDirectory(dir=args.out.parent) as folder:
        label = Path(folder)/'captions.png'
        captions(label,args.font)
        revised = ['-ss',start,'-i',args.revised]
        cut=''
        if args.stage:
            from editions import cuts
            listing = Path(folder)/'comparison.ffconcat'
            lines=['ffconcat version 1.0']
            begin = None
            for j,(lo,hi) in enumerate(zip(cuts,cuts[1:])):
                if lo>=last or hi<=first: continue
                if begin is None: begin = lo
                src=(args.stage / f'{movie[0]}{j}.mp4').resolve()
                if "'" in str(src): raise ValueError('Use a staging path without apostrophes')
                lines.append("file '"+str(src)+"'")
                lines.append("duration "+fmt(Fraction(hi-lo,FPS)))
            listing.write_text('\n'.join(lines)+'\n')
            # Seeking to 0 in the concat demuxer can skip the first GOP
            # when the opening B-frames have negative decode timestamps.
            # Count decoded frames from the beginning of the first reel.
            revised = ['-f','concat','-safe','0','-i',listing]
            cut=f'trim=start_frame={first-begin}:end_frame={last-begin},'
        out = Path(folder)/'comparison.mp4'
        graph = (
            '[0:v:0]scale=960:540:flags=lanczos,setsar=1,setpts=PTS-STARTPTS[l];'
            f'[1:v:0]{cut}scale=960:540:flags=lanczos,setsar=1,setpts=PTS-STARTPTS[r];'
            '[l][r]hstack=inputs=2:shortest=1,pad=1920:620:0:80[panels];'
            '[panels][2:v]overlay=0:0:eof_action=repeat,format=yuv420p[v]')
        cmd=['ffmpeg','-nostdin','-v','error','-ss',start,'-i',args.previous,*revised,
             '-i',label,'-filter_complex_threads','3','-filter_complex',graph,
             '-map','[v]','-map','0:a:0','-map_chapters','-1','-map_metadata','-1',
             '-t',length,'-af',f'afade=t=in:d=0.028,afade=t=out:st={float(length)-.16}:d=0.16',
             '-c:a','aac','-b:a','256k','-c:v','libx264','-preset','fast','-threads','4',
             '-crf','16','-g','90','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709',
             '-video_track_timescale','60000','-movflags','+faststart',
             '-metadata',f'title=LORELEI · Camera comparison · {title}','-metadata','artist=Camellia',out]
        subprocess.run(cmd,check=True)
        video = probe(out)['streams'][0]
        actual=(int(video['nb_frames']),Fraction(video['avg_frame_rate']))
        if actual!=(last-first,FPS):
            raise RuntimeError(f'Expected {last-first} frames at {FPS} fps. Got {actual}.')
        out.replace(args.out)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clip',choices=list(RANGES),default='water')
    parser.add_argument('--previous',type=Path)
    parser.add_argument('--revised',type=Path)
    parser.add_argument('--stage',type=Path,help='Optional directory of silent work reels')
    parser.add_argument('--font',type=Path,default=Path('/System/Library/Fonts/Supplemental/Georgia.ttf'))
    parser.add_argument('--out',type=Path)
    build(parser.parse_args())
