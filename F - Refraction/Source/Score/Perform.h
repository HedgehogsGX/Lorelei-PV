#pragma once
#include "Events.h"
// An instrument keeps moving between attacks. Evaluate at shutter time,
// never from a previous frame, so image sequences and stills agree.
namespace score {
struct Voice {
    float beat=0,bass=0,accent=0,bright=0,run=0,air=0;
    float turn=0,advance=0; // integrated escapement and bass strokes
    float age=12.f,gain=0;
    int index=0;
};
inline float ringDown(float frames,float fall){
    return fade(-1.09f,-.13f,frames)*expf(-max(0.f,frames-.16f)/fall)*fade(22.f,15.f,frames);
}
inline Voice read(const Shot &q){
    Voice v;
    float frame=q.t*60.f;
    float f=max(0.f,min(float(size(density)-2),(frame-start)*.25f));
    int l=int(f);v.air=lerp(density[l],density[l+1],f-l);
    for(auto& n:notes){
        float d=frame-float(n.frame);
        if(d< -1.65f)break;
        if(n.kind==1)v.advance+=n.gain*fade(-1.57f,5.71f,d);
        if(n.kind==2||n.kind==3){
            v.turn+=n.gain*fade(-1.18f,3.79f,d);
            if(d>=-.45f)v.index++;
        }
        if(d>23)continue;
        float hit=n.gain*ringDown(d,n.kind==1?4.73f:(n.kind==2?3.02f:1.86f));
        if(n.kind<=1)v.beat=max(v.beat,hit);
        if(n.kind==1)v.bass=max(v.bass,hit);
        if(n.kind==2)v.accent=max(v.accent,hit);
        if(n.kind==3)v.bright=max(v.bright,hit);
        if(n.kind==4)v.run=max(v.run,hit);
        if((n.kind==2||n.kind==1)&&d>=-.27f&&d<=v.age*3600.f/215.f+.1f){
            float old=fabsf(v.age*3600.f/215.f-d)<.1f?v.gain:0.f;
            v.age=max(0.f,d)*(215.f/3600.f);v.gain=max(n.gain,old);
        }
    }
    return v;
}
// Torsion about a fixed pin. One small preload, a fast release and
// a damped overshoot. Superpose close notes instead of resetting the
// spring every time. This drives the hand stops and the key, never the lens.
inline float torsion(const Shot&q){
    float deflection=0.f;
    for(auto &e:notes){
        if(e.kind!=2&&e.kind!=3)continue;
        float u=q.t*60-e.frame;
        if(u< -2.01f)break;
        if(u>20.f)continue;
        float j=e.kind==2?1.f:.41f;
        float start=fade(-2.f,-.93f,u);
        float ping=fade(-1.22f,.53f,u)*expf(-max(0.f,u-.53f)*.267f)*cosf(.51f*max(0.f,u-.53f));
        float prepare=.169f*start*fade(-.92f,0.f,u);
        deflection+=j*e.gain*(ping-prepare)*fade(20.f,16.f,u);
    }
    return deflection;
}
// The light moves across the instrument, not the screen. Each accent
// leaves a short tail on its own pin. Quieter grid strokes are separate.
inline void pins(Shot&q,V h,V a,V b,float r,float turn,V color,float gain=1.f,int count=24){
    V n=norm(cross(a,b));
    float frame=q.t*60;
    int index=0;
    for(auto& e:notes){
        float d=frame-e.frame;
        if(d< -1.13f)break;
        if(e.kind!=2&&e.kind!=3)continue;
        int j=(index++*5)%count;
        if(d>21.f)continue;
        float w=e.gain*gain*ringDown(d,e.kind==2?5.61f:3.44f);
        if(w<.016f)continue;
        float angle=turn+tau*j/count;
        V u=cosf(angle)*a+sinf(angle)*b;
        V t=cross(n,u),v=e.kind==2?color:iceWhite;
        V p=h+u*r;
        seedLight(q,p,r*(.007f+.0137f*w),v,9.21f*w);
        float span=(.11f+.14f*w)*r;
        q.g.rod(p,p-u*span,r*.0063f*w,LAMP,v*(1.27f+2.7f*w),7,0,.06f);
        q.g.rod(p,p+t*.069f*r,.0039f*r*w,LAMP,v*(1.f+1.64f*w),5,0,.07f);
    }
}
}

