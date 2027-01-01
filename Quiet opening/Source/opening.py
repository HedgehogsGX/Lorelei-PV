"""Render the opening, then stream-copy the current master from the stair."""
import argparse
import tempfile
from fractions import Fraction
from pathlib import Path
from project import (ROOT, TOTAL, FPS, SECTIONS, check_video, fmt, sound, run,
                     compile_renderer, silent, chapter_table)
JOIN = SECTIONS[0][2]  # frame 1700, the first frame of the stair
END_REVIEW = 1867      # the next camera setup, at beat 106

def assemble(base, intro, destination, preview):
    base, intro, destination, preview = [p.resolve() for p in (base, intro, destination, preview)]
    if len(set([base,intro,destination,preview])) != 4:
        raise ValueError('Keep each input and output path distinct')
    check_video(base, TOTAL, audio=True)
    check_video(intro, JOIN)
    ff = ['ffmpeg','-nostdin','-v','error','-xerror','-y']
    timescale = ['-video_track_timescale',60000,'-movie_timescale',60000]
    with tempfile.TemporaryDirectory() as td:
        work = Path(td)
        tail = work/'tail.mp4'
        run(*ff,'-ss',fmt(Fraction(JOIN,FPS)),'-i',base,'-map','0:v:0',
            '-map_chapters',-1,'-map_metadata',-1,'-an','-c:v','copy',*timescale,tail)
        check_video(tail, TOTAL-JOIN)
        (work/'head.mp4').symlink_to(intro)
        playlist = work/'cuts.ffconcat'
        playlist.write_text('ffconcat version 1.0\nfile head.mp4\nduration ' +
                            fmt(Fraction(JOIN,FPS)) + '\nfile tail.mp4\n')
        chapters = work/'Index.ffmeta'
        chapters.write_text(chapter_table(0,TOTAL))
        sound(['-f','concat','-i',playlist],destination,0,TOTAL,1920,FPS,chapters,base)
        snippet = work/'snippet.mp4'
        run(*ff,'-i',destination,'-map','0:v:0','-map_chapters',-1,'-map_metadata',-1,
            '-frames:v',END_REVIEW,'-c:v','copy',*timescale,snippet)
        check_video(snippet, END_REVIEW)
        samples = END_REVIEW * (48000//FPS)
        preview.parent.mkdir(exist_ok=True,parents=True)
        run(*ff,'-i',snippet,'-i',base,'-map','0:v:0','-map','1:a:0','-map_chapters',-1,
            '-map_metadata',-1,'-metadata','title=LORELEI · Quiet opening','-metadata','artist=Camellia',
            '-af',f'atrim=end_sample={samples},afade=t=out:ss={samples-12480}:ns=12480',
            '-c:a','aac','-b:a','320k','-c:v','copy',*timescale,'-movflags','+faststart',preview)
        check_video(preview, END_REVIEW, audio=True)

if __name__ == '__main__':
    args=argparse.ArgumentParser(description=__doc__)
    args.add_argument('--base',type=Path,default=ROOT.parent/'LORELEI.mp4')
    args.add_argument('--intro',type=Path,help='Existing silent first section, if already rendered')
    args.add_argument('--out',type=Path,default=ROOT.parent/'Rebuild.mp4')
    args.add_argument('--preview',type=Path,default=ROOT.parent/'Rebuild-opening.mp4')
    opt=args.parse_args()
    with tempfile.TemporaryDirectory() as td:
        work=Path(td)
        head=opt.intro
        if not head:
            head=work/'intro.mp4'
            silent(compile_renderer(work),head,0,JOIN,crf=15)
        assemble(opt.base,head,opt.out,opt.preview)
