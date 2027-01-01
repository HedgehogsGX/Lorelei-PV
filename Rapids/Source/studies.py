"""Cut the 60 fps studies at clean edit points, without re-encoding the frames."""
from pathlib import Path
from fractions import Fraction
import argparse
import tempfile
from project import ROOT, TOTAL, SECTIONS, FPS, check_video, fmt, join, run, sound

STUDIES = [
    ('Monument',1164,1700), ('Chamber',1700,2068),
    ('Through the rift',2068,2839), ('First drop',2236,5451),
    ('The garden',8130,8799), ('The river dial',9134,10340), ('The last chime',11077,TOTAL)
]

def extract(cache,output,first,last):
    inputs = [(cache/(n+'.mp4'),a,b) for n,a,b in SECTIONS if a<last and b>first]
    assert inputs[0][1]<=first<last<=inputs[-1][2]
    for path,a,b in inputs:
        check_video(path,b-a)
    with tempfile.TemporaryDirectory(dir=cache) as tmpdir:
        tmp=Path(tmpdir)
        begin=inputs[0][1]
        if len(inputs)>1:
            source=tmp/'span.mp4'
            playlist=tmp/'span.ffconcat'
            # FFmpeg resolves relative paths from the concat file.
            lines=['ffconcat version 1.0']
            for path,a,b in inputs:
                lines += [f"file '../{path.name}'", 'duration '+fmt(Fraction(b-a,FPS))]
            playlist.write_text('\n'.join(lines)+'\n')
            run('ffmpeg','-v','error','-nostdin','-f','concat','-safe','0','-i',playlist,
                '-map','0:v:0','-c:v','copy','-video_track_timescale','60000','-movie_timescale','60000',source)
        else:
            source=inputs[0][0]
        excerpt=tmp/'excerpt.mp4'
        run('ffmpeg','-nostdin','-v','error','-ss',fmt(Fraction(first-begin,FPS)),'-i',source,
            '-map','0:v:0','-c:v','copy','-frames:v',last-first,'-video_track_timescale','60000',
            '-movie_timescale','60000',excerpt)
        check_video(excerpt,last-first)
        sound(['-i',excerpt],output,first,last,1920,FPS)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--cache',type=Path,required=True)
    parser.add_argument('--output',type=Path,default=ROOT.parent)
    parser.add_argument('--group',choices=['all','opening','ending'],default='all')
    args=parser.parse_args()
    cache=args.cache.resolve()
    folder=args.output.resolve()
    if args.group!='ending':
        join(cache,folder/'Opening – 1080p60.mp4',1,3)
    for name,start,end in STUDIES:
        if args.group=='opening' and end>5451:continue
        if args.group=='ending' and end<=5451:continue
        extract(cache,folder/f'{name} – motion study.mp4',start,end)
