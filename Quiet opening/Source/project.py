"""Offline renderer and assembler for LORELEI. Python 3.9+, no external packages."""
import argparse
from fractions import Fraction
import json
import math
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent
TRACK = ROOT / 'LORELEI.mp3'
FPS = 60
TOTAL = 12394
START = Fraction(92, 60)
QUARTER = Fraction(60, 215)
# Boundaries are the first frames after each cut. Each end is exclusive.
SECTIONS = [
    ('I_Rhine', 0, 1700),
    ('II_Chamber', 1700, 2772),
    ('III_Rose', 2772, 3843),
    ('IV_Tide', 3843, 5451),
    ('V_Eclipse', 5451, 6522),
    ('VI_Return', 6522, 7594),
    ('VII_Aria', 7594, 9201),
    ('VIII_Meridian', 9201, 10273),
    ('IX_Chase', 10273, 11077),
    ('X_Requiem', 11077, TOTAL),
]
# Musical boundaries are independent of the ten render jobs and the
# individual study frames. The player and both MP4s share these marks.
PHRASES = [
    (None, 'On the Rhine', 'The skiff rocks under the first piano notes.'),
    (32, 'Along the hull', 'A glint on the brass gives way to ripples alongside the hull.'),
    (64, 'The monument', 'From the carved hand, the view opens onto the figure among the trees.'),
    (96, 'A winding stair', 'Two lights circle the spire.'),
    (128, 'The rift', 'The sound tears open into a spray of silver.'),
    (144, 'The call', 'The name falls in three syllables.'),
    (160, 'Rose window', 'The first drop sweeps twice through the hall.'),
    (224, 'A river under glass', 'The bass rolls down the flooded stair.'),
    (288, 'Under the skiff', 'The pendant swings with the answering voice.'),
    (320, 'Eclipse', 'Three bass phrases darken the same pool.'),
    (384, 'The return', 'The piano brings the skiff back into view.'),
    (416, 'Pendulums', 'Each rising note lights another gold thread.'),
    (448, 'The ascent', 'The camera climbs with the new melody.'),
    (480, 'The garden', 'Sunlight crosses the carved eye and the rose unfolds.'),
    (512, 'The petal storm', 'The petals clear to reveal a circle of blue hour markers.'),
    (544, 'The river dial', 'A sapphire rises between the brass meridians over the Rhine.'),
    (608, 'Clockwork', 'The gears hesitate in the gaps between kicks.'),
    (640, 'One last call', 'The case shuts on the last syllable.'),
    (656, 'The last chime', 'The dial returns in miniature with its winding key.'),
    (720, 'On the boat', 'The watch rests as the last note fades.'),
]
INDEX = [(beat, title) for beat, title, _ in PHRASES]
# Reel titles, downbeats, pickup lengths and lengths from the downbeat.
DROPS = [
    ('Rose window', 160, 4, 64), ('Flooded columns', 224, 4, 64),
    ('Red eclipse', 320, 4, 64), ('The river dial', 544, 4, 64),
    ('The last chime', 656, 8, 64),
]

def run(*args):
    subprocess.run([str(s) for s in args], cwd=ROOT, check=True)

def seconds(cue):
    """Accept seconds, minutes:seconds, a b-prefixed beat, or an f-prefixed frame."""
    if cue == 'end':
        return Fraction(TOTAL, FPS)
    if cue.startswith('b'):
        return START + Fraction(cue[1:]) * QUARTER
    if cue.startswith('f'):
        return Fraction(cue[1:]) / FPS
    if ':' in cue:
        m, s = cue.split(':')
        return Fraction(m)*60 + Fraction(s)
    return Fraction(cue)

def fmt(t):
    return f'{float(t):.9f}'

def probe(path):
    return json.loads(subprocess.check_output([
        'ffprobe', '-v', 'error', '-show_streams', '-show_chapters', '-of', 'json', str(path)
    ]))

def check_video(path, frames, width=1920, fps=FPS, audio=False):
    streams = probe(path)['streams']
    v = next(s for s in streams if s['codec_type'] == 'video')
    if (v['codec_name'] != 'h264' or int(v['nb_frames']) != frames or
        Fraction(v['avg_frame_rate']) != fps or v['pix_fmt'] != 'yuv420p' or
        (v['width'],v['height']) != (width, width*9//16) or
        abs(float(v['start_time'])) > .0001 or
        abs(float(v['duration']) - frames/fps) > .00051):
        raise ValueError(f'Unexpected geometry, frame count or timestamps in {path}')
    if audio:
        a = next(s for s in streams if s['codec_type'] == 'audio')
        if (a['codec_name'] != 'aac' or a['channels'] != 2 or int(a['sample_rate']) != 48000
            or abs(float(a['start_time'])) > .0001 or abs(float(a['duration']) - frames/fps) > 1/fps):
            raise ValueError(f'Unexpected audio in {path}')
    return v

def chapter_table(offset, last, grid=1):
    hits = [(grid*math.ceil((START+b*QUARTER)*FPS/grid) if b is not None else 0, name)
            for b, name in INDEX]
    rows = [';FFMETADATA1']
    for (a, name),(b, _) in zip(hits, hits[1:]+[(TOTAL,'')]):
        a, b = max(offset, a), min(last,b)
        if b > a:
            rows += ['[CHAPTER]', 'TIMEBASE=1/60000', f'START={(a-offset)*1000}',
                     f'END={(b-offset)*1000}', 'title='+name]
    return '\n'.join(rows)+'\n'

def sound(video_input, out, first, last, width, fps, chapters=None, audio_master=None):
    out = out.resolve()
    out.parent.mkdir(parents=True, exist_ok=True)
    # Mux at full song precision. The only lossy audio pass is the final AAC encode.
    # Fixed gain leaves headroom for the recording's +3.3 dBTP peaks.
    offset = ['-ss',fmt(Fraction(first,fps))] if first else []
    length = ['-t',fmt(Fraction(last-first,fps))]
    source = TRACK
    encode_audio = ['-af','volume=-5dB','-c:a','aac','-ar','48000','-b:a','320k']
    if audio_master:
        if first or last!=TOTAL or fps!=FPS:
            raise ValueError('Existing audio can be copied only for the complete master')
        source = audio_master.resolve()
        if out==source:
            raise ValueError('Choose a separate destination for the revised master')
        check_video(source,TOTAL,1920,FPS,audio=True)
        encode_audio = ['-c:a','copy']
        offset, length = [], []
    metadata = ['-f','ffmetadata','-i',chapters,'-map_chapters','2'] if chapters else []
    with tempfile.TemporaryDirectory(dir=out.parent) as tmpdir:
        tmp = Path(tmpdir) / 'picture.mp4'
        run('ffmpeg','-nostdin','-v','error','-y', *video_input, *offset, *length,'-i',source,
            *metadata, '-map','0:v:0','-map','1:a:0','-map_metadata:g','-1',
            '-metadata','title=LORELEI', '-metadata','artist=Camellia',
            '-metadata','comment=An original 3D music film. Music by Camellia.',
            '-c:v','copy','-bsf:v','h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1',
            '-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709',
            *encode_audio,'-movflags','+faststart+write_colr',
            '-video_track_timescale','60000','-movie_timescale','60000',tmp)
        check_video(tmp,last-first,width,fps,audio=True)
        if chapters and [entry.get('tags',{}).get('title') for entry in probe(tmp)['chapters']] != [
            line[6:] for line in chapters.read_text().splitlines() if line.startswith('title=')]:
            raise ValueError('Chapter markers were lost during assembly')
        tmp.replace(out)
    print(f'{out} • {last-first:,} frames • {(last-first)/fps:.3f} s',flush=True)

def join(cache, out, first_part=1, last_part=10, audio_master=None):
    if not 1 <= first_part <= last_part <= len(SECTIONS):
        raise ValueError('Parts are numbered 1 to 10')
    cuts = SECTIONS[first_part-1:last_part]
    listing = ['ffconcat version 1.0']
    for name, first, last in cuts:
        path = cache / (name+'.mp4')
        check_video(path,last-first)
        listing += [f"file '{path.name}'", 'duration '+fmt(Fraction(last-first,FPS))]
    # Relative filenames let FFmpeg's default safety checks stay enabled.
    with tempfile.TemporaryDirectory(dir=cache) as folder:
        meta = Path(folder)/'Index.ffmeta'
        meta.write_text(chapter_table(cuts[0][1],cuts[-1][2]))
        with tempfile.NamedTemporaryFile(mode='w', suffix='.ffconcat', dir=cache) as playlist:
            playlist.write('\n'.join(listing)+'\n')
            playlist.flush()
            sound(['-f','concat','-i',playlist.name],out,cuts[0][1],cuts[-1][2],1920,FPS,meta,audio_master)

def compile_renderer(directory):
    exe = directory / 'lorelei'
    run('bash', ROOT/'build.sh', exe)
    return exe

def silent(exe, out, first, last, width=1920, quality=2, samples=16, fps=60, crf=16):
    with tempfile.TemporaryDirectory(dir=out.parent) as temp:
        dest = Path(temp)/'clip.mp4'
        run('bash', ROOT/'encode.sh', exe, width, quality, samples, fps, '.44', first, last, dest, crf)
        check_video(dest,last-first,width,fps)
        dest.replace(out)

def master(cache,out,reuse,audio_master=None):
    cache.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory() as td:
        exe = compile_renderer(Path(td))
        for name, first, last in SECTIONS:
            dest = cache / (name+'.mp4')
            if reuse and dest.is_file():
                check_video(dest,last-first)
                print('Reusing',dest)
                continue
            print('Rendering',name,flush=True)
            silent(exe,dest,first,last)
        join(cache,out,audio_master=audio_master)

def proxy(master, out):
    """Downsample the approved master with one picture for every two source frames."""
    if master.resolve()==out.resolve():
        raise ValueError('Choose a separate file for the 720p version')
    check_video(master,TOTAL,1920,FPS,audio=True)
    out.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(dir=out.parent) as td:
        tmp=Path(td)
        silent=tmp/'Screen.mp4'
        meta=tmp/'Index.ffmeta'
        meta.write_text(chapter_table(0,TOTAL,2))
        run('ffmpeg','-nostdin','-hide_banner','-v','error','-xerror','-y','-threads','3','-i',master,
            '-map','0:v:0','-an','-map_metadata','-1','-map_chapters','-1',
            '-filter_threads','2','-vf',r'select=not(mod(n\,2)),setpts=N/(30*TB),scale=1280:720:flags=lanczos,format=yuv420p',
            '-r','30','-fps_mode','cfr','-c:v','libx264','-preset','fast','-crf','17',
            '-profile:v','high','-g','60','-threads','4','-pix_fmt','yuv420p',
            '-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709',
            '-color_range','tv','-video_track_timescale','60000','-movie_timescale','60000',silent)
        check_video(silent,TOTAL//2,1280,30)
        sound(['-i',silent],out,0,TOTAL//2,1280,30,meta)

def dimensions(p):
    p.add_argument('--width',type=int,default=1920,help='Width, a multiple of 16')
    p.add_argument('--quality',type=int,default=2,choices=[0,1,2])
    p.add_argument('--samples',type=int,default=16,choices=[1,2,3,4,5,6,7,8,16])

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    subs = parser.add_subparsers(dest='action',required=True)
    s = subs.add_parser('still',help='Individual PNGs, by beat or by time')
    s.add_argument('cues',nargs='+',help='e.g. b49, 15.2, 2:15.72, f7123 or 228 (study)')
    s.add_argument('-o','--out',type=Path,default=ROOT.parent/'Frames')
    dimensions(s)
    p = subs.add_parser('clip',help='Render a single range, including sound')
    p.add_argument('start')
    p.add_argument('stop')
    p.add_argument('-o','--out',type=Path,required=True)
    p.add_argument('--fps',type=int,default=60,choices=[24,30,60])
    dimensions(p)
    v = subs.add_parser('proxy',help='Make a 720p30 viewing copy of the full master')
    v.add_argument('--input',type=Path,default=ROOT.parent/'LORELEI.mp4')
    v.add_argument('-o','--out',type=Path,default=ROOT.parent/'LORELEI – 720p.mp4')
    for action in ('master','join'):
        sub=subs.add_parser(action,help='Render and assemble the full film' if action=='master' else 'Assemble existing sections')
        sub.add_argument('--cache',type=Path,required=True,help='Directory of ten silent intermediate movies')
        sub.add_argument('-o','--out',type=Path,default=ROOT.parent/'LORELEI.mp4')
        sub.add_argument('--audio-master',type=Path,help='Copy original AAC from the previous full MP4 without re-encoding')
        if action=='master':
            sub.add_argument('--reuse',action='store_true',help='Resume an unchanged build by skipping completed sections')
        else:
            sub.add_argument('--first-part',type=int,default=1)
            sub.add_argument('--last-part',type=int,default=10)
    args=parser.parse_args()
    out=args.out.resolve()
    if args.action != 'still' and out.suffix.lower() != '.mp4':
        parser.error('Output should be an .mp4 file')
    if hasattr(args,'width') and (args.width%16 or not 128<=args.width<=7680):
        parser.error('Width must be a multiple of 16 between 128 and 7680')
    if args.action=='master':
        master(args.cache.resolve(),out,args.reuse,args.audio_master)
    elif args.action=='proxy':
        proxy(args.input.resolve(),out)
    elif args.action=='join':
        join(args.cache.resolve(),out,args.first_part,args.last_part,args.audio_master)
    elif args.action=='still':
        out.mkdir(parents=True,exist_ok=True)
        names=[]
        for cue in args.cues:
            time=seconds(cue)
            if not (0 <= time < Fraction(TOTAL,FPS) or 220 <= time <= 235):
                parser.error('Still is outside the song or the 220–235 portrait studies')
            # A first subframe exactly at a cut belongs to the following shot.
            if cue.startswith('b'):
                names.append('b'+f'{float(Fraction(cue[1:])):.10g}')
            else:
                names.append(fmt(time).rstrip('0').rstrip('.') or '0')
        with tempfile.TemporaryDirectory() as td:
            exe=compile_renderer(Path(td))
            run(exe,args.width,args.quality,args.samples,FPS,'.44',out,*names)
    else:
        fps=args.fps
        first=math.ceil(seconds(args.start)*fps)
        last=math.ceil(seconds(args.stop)*fps)
        limit=math.ceil(Fraction(TOTAL,FPS)*fps)
        if not 0 <= first < last <= limit:
            parser.error('The range must be within the recording')
        with tempfile.TemporaryDirectory() as td:
            exe=compile_renderer(Path(td))
            silent_file=Path(td)/'silent.mp4'
            silent(exe,silent_file,first,last,args.width,args.quality,args.samples,fps)
            sound(['-i',silent_file],out,first,last,args.width,fps)

if __name__=='__main__':
    main()
