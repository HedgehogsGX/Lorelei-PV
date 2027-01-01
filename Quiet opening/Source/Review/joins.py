"""Estimate one-sided camera velocities at the actual musical instant.
Optionally pass --original /path/to/previous/Source. The MP4 player
uses 60 Hz samples instead, so the two readings can differ at tight turns.
"""
import argparse, csv, subprocess, tempfile, io, math
from pathlib import Path
import numpy as np
here=Path(__file__).resolve().parent
bounds=[106,114,192,272,448,480,488,496,544,560,576,592,608,656,672,688,704,720]
def sample(path):
    with tempfile.TemporaryDirectory() as td:
        exe=Path(td)/'joins'
        subprocess.run(['clang++','-std=c++17','-ffast-math','-O2','-I',path,here/'joins.cpp','-o',exe],check=True)
        result=subprocess.check_output([exe,*map(str,bounds)],cwd=path,text=True)
    return np.loadtxt(io.StringIO(result)).reshape(len(bounds),2,6,10)
def probe(label,path):
    values=sample(path)
    rounded=lambda v:round(float(v),3)
    for mark,shots in zip(bounds,values):
        rows=[]
        for a in shots:
            roll=np.degrees(np.unwrap(np.radians(a[:,2])))
            p=np.polyfit(a[:,1],np.column_stack((roll,a[:,3])),3)
            pose=np.polyfit(a[:,1],a[:,4:10],3)
            ray=pose[-1,3:];ray/=np.linalg.norm(ray)
            right=np.cross(ray,[0.,1.,0.])
            if np.linalg.norm(right)<1e-6:right=np.cross(ray,[0.,0.,1.])
            right/=np.linalg.norm(right)
            pan,tilt=np.degrees(np.stack((right,np.cross(right,ray)))@pose[-2,3:])
            rows.append([*p[-1],*p[-2],np.linalg.norm(pose[-2,:3]),pan,tilt])
        l,r=rows
        yield [label,mark,math.ceil(92+mark*3600/215),*map(rounded,[l[0],r[0],(r[0]-l[0]+180)%360-180,l[2],r[2],l[1],r[1],l[3],r[3],l[4],r[4],l[5],r[5],l[6],r[6]])]
if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--original',type=Path)
    args=cli.parse_args()
    table=list(probe('Original',args.original.resolve())) if args.original else []
    table+=list(probe('Revision',here.parent))
    with (here/'Joins.csv').open('w') as output:
        w=csv.writer(output)
        w.writerow(['film','beat','frame','roll_before_deg','roll_after_deg','step_deg','speed_in_deg_per_beat','speed_out_deg_per_beat','vfov_in','vfov_out','vfov_speed_in','vfov_speed_out','travel_in','travel_out','pan_in_deg_per_beat','pan_out_deg_per_beat','tilt_in_deg_per_beat','tilt_out_deg_per_beat'])
        w.writerows(table)
