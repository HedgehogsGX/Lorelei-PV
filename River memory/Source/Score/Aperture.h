#pragma once
#include "WindowNotes.h"
// The two flights of beats 160–224. Positions are evaluated at the
// current exposure time, including the turns ahead of an impact.
namespace aperture {
struct Reply {
    float bend[8]={},edge[8]={};
    float high=0,low=0,coil=0;
};
inline Reply hear(const Shot&q){
    Reply r;
    float frame=q.t*60.f;
    for(const auto &n:line){
        float d=frame-n.frame;
        if(d< -2.05f)break;
        if(d>16.f)continue;
        // A short upstroke, contact and a slower overshoot. The hinges on
        // either side trail the main pair. Previous strokes keep ringing.
        float attack=fade(-1.02f,-.094f,d);
        float fall=expf(-.315f*max(0.f,d-.13f))*fade(12,7,d);
        float accent=attack*fall*n.gain;
        float prepare=.186f*fade(-1.98f,-1.06f,d)*fade(-.94f,-.06f,d);
        float turn=(attack*expf(-.267f*max(0.f,d))*cosf(.501f*max(0.f,d))-
                    prepare)*n.gain*fade(15.f,10.f,d);
        r.high=max(r.high,accent*(n.bright?1.f:.52f));
        r.low=max(r.low,accent*(n.bright?.34f:1.f));
        r.coil+=turn*(n.bright?1.f:.48f);
        r.bend[n.pair]+=turn;
        r.edge[n.pair]+=accent;
        for(int j:{-1,1}){
            int k=(n.pair+8+j)%8;
            float trail=fade(-.53f,.72f,d)*expf(-.29f*max(0.f,d-.72f));
            r.bend[k]+=.36f*trail*n.gain*fade(14,9,d)*cosf(.471f*max(0.f,d-.72f));
            r.edge[k]+=.33f*trail*n.gain*fade(10,6,d);
        }
    }
    return r;
}
inline float at(const Shot &q,float start){
    float f=92.f+start*3600.f/215.f;
    for(auto &n:lead){
        if(n.b>start+.012f)break;
        if(abs(n.b-start)<.012f){f=n.frame;break;}
    }
    return (q.t*60.f-f+.464f)*215.f/3600.f;
}
// An onbeat can be as much as one frame before the mathematical grid.
// Use the forthcoming stroke if the analysis locates it there.
inline float mainTime(const Shot&q,float start,initializer_list<drum::Strike> run,float&force){
    float age=80.f;force=0;
    for(auto s:run){
        float d=at(q,start+s.at);
        if(d>=0&&d<age){age=d;force=s.power;}
    }
    return age;
}
inline float quarter(const Shot&q,float &force,float odd,float even,float bar){
    int k=int(floorf(q.b+.25f));
    for(int j=k;j>=k-1;j--){
        float age=at(q,float(j));
        if(age>=0){force=j%4==0?bar:(j%2==0?even:odd);return age;}
    }
    return 80.f;
}
}
