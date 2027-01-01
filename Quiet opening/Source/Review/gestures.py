"""Sample the object animation as it is evaluated in the renderer.
Run after changing the score or any of the three animated sets. The
instrumented headers stay in a temporary directory. No GPU is needed.
"""
import csv
import math
from pathlib import Path
import subprocess
import tempfile

here=Path(__file__).resolve().parent
src=here.parent

# Each extra line observes an existing local value. The flower's closing
# shape uses the final smoothed opening of its own whorl. The rim and
# trail curves isolate the reply from continuous rotation.
targets={
    'Cadenza.h':('    unfold+=.172f*response(x-.19f);',
                 '    recorder::capture(response(x)/rad,.913f*response(x-.361f)/rad);'),
    'Blossom.h':('        float open=fade(layer*.113f,.737f+layer*.131f,bloom);',
                 '        if(seed==421 && j%5==0)recorder::whorl[layer]=100.f*open;'),
    'Meridian.h':('    float passage=opening*(.761f+1.147f*sinf(.516f*time))-.37f;',
                  '    recorder::capture(obliquity/rad,passage/rad);')
}
studies=[
    ('Rose',160,192,'metal_deg','trail_deg'),
    ('Garden',488,496,'outer_percent','inner_percent'),
    ('Rings',544,576,'horizon_deg','equator_deg'),
    ('Spring',656,672,'impulse','recoil'),
    ('Hinge',160,224,'stroke','return')
]
def tick(b):return math.ceil(92+3600*b/215)
def export():
    with tempfile.TemporaryDirectory() as name:
        root=Path(name)
        (root/'Sequence.h').write_bytes((src/'Sequence.h').read_bytes())
        for path,(marker,extra) in targets.items():
            header=(src/path).read_text()
            if header.count(marker)!=1:raise ValueError('Update the observation point in '+path)
            (root/path).write_text(header.replace(marker,marker+'\n'+extra))
        subprocess.run(['clang++','-std=c++17','-O2','-ffast-math','-I',root,'-I',src,
                        here/'gestures.cpp','-o',root/'probe'],cwd=src,check=True)
        rows=[]
        for idx,(tag,b0,b1,label1,label2) in enumerate(studies):
            lo,hi=tick(b0),tick(b1)
            raw=subprocess.check_output([root/'probe',str(idx),str(lo),str(hi)],cwd=src,text=True)
            values=[tuple(map(float,r.split())) for r in raw.splitlines()]
            if len(values)!=hi-lo or not all(math.isfinite(x) for r in values for x in r):
                raise ValueError(tag)
            for f,(a,b) in enumerate(values,lo):
                rows.append([f,round((f-92)*215/3600,6),tag,label1,round(a,5),label2,round(b,5)])
            print(tag,len(values),'frames')
        with (here/'Gestures.csv').open('w') as out:
            w=csv.writer(out)
            w.writerow(['frame','beat','passage','first_channel','first_value','second_channel','second_value'])
            w.writerows(rows)
if __name__=='__main__':export()
