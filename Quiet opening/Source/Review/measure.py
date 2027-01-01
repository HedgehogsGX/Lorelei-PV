"""Export the camera curves for comparison. Does not require rendering images.
python3 Review/measure.py
python3 Review/measure.py --original /path/to/previous/Source
"""
from pathlib import Path
import numpy as np
import csv, argparse, subprocess as sp, tempfile
here=Path(__file__).resolve().parent
src=here.parent

def edges(root):
    return [float(a.strip().rstrip('f')) for a in (root/'Sequence.h').read_text().split('constexpr float edges[]={')[1].split('};')[0].split(',') if a.strip()]
def probe(project):
    with tempfile.TemporaryDirectory() as temp:
        work=Path(temp)
        sp.run(['clang++','-std=c++17','-O2','-ffast-math','-I',str(project),str(here/'lens.cpp'),'-o',work/'lens'],check=True)
        sp.run([work/'lens',work/'poses.f32'],cwd=project,check=True)
        return np.fromfile(work/'poses.f32','<f4').reshape(12394,27,4).astype(float)
def table(q,original=False,source=src):
    n=len(q)
    b=q[:,0,3]
    p=q[:,1,:3];forward=q[:,2,:3];right=q[:,3,:3];up=q[:,4,:3]
    focus=q[:,4,3];height=q[:,1,3]
    r=np.arctan2(-right[:,1],up[:,1])
    data=np.zeros((n,13))
    data[:,2]=np.degrees(np.arctan(height))*2
    data[:,5]=(54.*9./32.)/height  # 54 mm horizontal gate, square pixels
    data[:,6]=focus
    data[:,7:10]=p;data[:,10:13]=forward
    stops=[0]+[int(np.searchsorted(b,t)) for t in edges(source)]+[n]
    for i,j in zip(stops,stops[1:]):
        roll=np.degrees(np.unwrap(r[i:j]));data[i:j,0]=roll
        diff=lambda a:np.gradient(a,215./3600,axis=0,edge_order=2)
        data[i:j,1]=diff(roll)
        data[i:j,3]=np.linalg.norm(diff(p[i:j]),axis=1)
        data[i:j,4]=np.degrees(np.linalg.norm(diff(forward[i:j]),axis=1))
    assert np.isfinite(data).all()
    dest=here/('Original.csv' if original else 'Revision.csv')
    with dest.open('w') as out:
        w=csv.writer(out)
        w.writerow(['frame','beat','roll_deg','roll_deg_per_beat','vertical_fov','travel_per_beat',
                    'aim_deg_per_beat','lens_mm_54mm_gate','focus','eye_x','eye_y','eye_z','look_x','look_y','look_z'])
        for i,row in enumerate(data):
            w.writerow([i,round((i-92)*215/3600,6)]+[round(float(v),6) if np.isfinite(v) else '' for v in row])
    print(dest)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--original',type=Path)
    args=p.parse_args()
    if args.original:table(probe(args.original.resolve()),True,args.original.resolve())
    table(probe(src))
