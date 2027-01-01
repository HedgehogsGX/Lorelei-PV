#pragma once
#include "Sanctuary.h"
namespace rapids {
using sanctuary::Sound;
// A pair of leading sparks. Their wakes share the three-dimensional
// route, but each colour arrives at the turning point on a different note.
template<class Path>
inline void wakeLight(Shot&q,int side,Path at,float size,float glow){
    V hue=side==0?q.s.accent.xyz:q.s.second.xyz;
    auto p=at(0);
    q.g.tube(92,6,at,.157f*size,LAMP,hue*glow*3.68f,0,.023f);
    q.g.tube(63,5,at,.079f*size,LAMP,ONE*glow*4.5f,0,.014f);
    seedLight(q,p,size,hue,glow*2.51f);
    q.speck(p,size*2.5f,ONE*glow*2.f,1);
    for(int j=0;j<186;++j){
        int k=j*67+side*173;
        float t=fract(rnd(k)-q.t*.91f);
        V d=at(t)+ball(k+3)*size*(.24f+3.7f*t);
        q.speck(d,size*(.083f+.34f*rnd(k+5)),lerp(hue,ONE,.21f)*(1-t)*glow*2.4f);
    }
}
// Suspended glass drops over the water. Only the span between two
// anchor points moves. A thin brass wire remains visible in silhouette.
inline void pendant(Shot&q,V top,float height,float scale,float phase,float gain){
    Mesh&g=q.g;
    float a=.045f*sinf(q.t*1.41f+phase);
    V p=top+V{sinf(a),-cosf(a),.024f*sinf(.74f*q.t+phase)}*height;
    g.rod(top,p,.009f*scale,BRASS,gild*.66f,5);
    g.crystal(p,X*.093f*scale,Y*.704f*scale,Z*.093f*scale,PRISM,pale,phase,6);
    g.ring(p,X*.121f*scale,Z*.121f*scale,.019f*scale,BRASS,gild,16);
    g.rod(p-Y*.57f*scale,p+Y*.56f*scale,.024f*scale,LAMP,warmWhite*gain*2.3f,7);
    seedLight(q,p-Y*.76f*scale,.036f*scale,warmWhite,gain);
}
// The gallery ends at a pierced rose. The centre gets larger as the
// columns pass on both sides. The last pair of lights meet at the cut.
inline void gallery(Shot&q){
    auto&s=q.s; float b=q.b,x=b-160;
    Sound v(q,false);sanctuary::air(q,v,.24f);
    float u=.184f*x/16.f+.816f*travel::step(160.45f,170.48f,176.35f,b);
    float up=travel::step(165.8f,173.48f,176.68f,b);
    V eye={-1.05f+1.42f*u,1.04f+3.17f*up,57.83f-48.11f*u};
    V centre={0,5.04f,0};
    V aim=V{0,4.58f,0}+Y*(.46f*up);
    q.camera(eye,aim,51.4f,0,lerp(12.f,8.49f,up));
    s.fog={.017,.024,.069,.021};
    s.shape={.78f,2.92f,.042f,.17f};
    s.air.x=.076f;s.aim.w=.731f+.076f*v.light;
    s.world.z=.67f;s.center=pack(centre,.61f);
    s.sun=pack(norm(V{-.47f,.8f,-.82f}),1.61f);
    s.lens={6.17,22,.128,.0011};s.shadow.w=0;
    for(int j=0;j<10;j++){
        float z=4.08f+5.713f*j;
        if(z>eye.z+1)continue;
        q.instance("rib",trs(Z*z,.85f),unit4,false);
        q.instance("aisle",trs(Z*z,.85f),unit4,false);
        for(float sign:{-1.f,1.f}){
            V p=V{sign*3.36f,11.36f,z+1.14f};
            pendant(q,p,7.68f+.89f*sinf(j*1.37f),1.28f,j+sign,.54f+v.high);
            for(int k=0;k<4;k++){
                V base={sign*2.39f,.08f,z+k*1.428f};
                float h=.23f+(.11f+.43f*(k==0))*v.rim[(j*4+k)%8];
                q.g.rod(base-Y*.21f,base+Y*h,.041f,BRASS,gild*.74f);
                q.g.rod(base+Y*h,base+Y*(h+.12f),.034f,LAMP,lerp(gild,pale,.45f)*3.01f);
            }
        }
    }
    for(int i=0;i<2;i++){
        float sign=i?1:-1;
        auto at=[&](float w){
            float k=clamp((x-1.31f*w)/16.f,0.f,1.f);
            float dist=6.1f-3.2f*w+1.38f*up;
            float angle=(k*1.76f-.04f)*tau;
            float r=(1.67f+.076f*sinf(13.f*k))*(1-.82f*up);
            return V{eye.x*.62f+sign*cosf(angle)*r,
                1.21f+.76f*k+3.02f*up+sign*.556f*r*sinf(angle),
                eye.z-dist+.31f*sign*sinf(angle)};
        };
        wakeLight(q,i,at,.071f,1.14f);
    }
    starDial(q,centre,X,Y,4.51f,.027f*x,x*.179f,.46f+.46f*up,18,1);
    q.g.ring(centre-Z*.14f,X*4.24f,Y*4.24f,.041f,LAMP,warmWhite*2.21f,192);
    floatDust(q,1467,11.81f,.026f,.92f,683,V{0,4,eye.z-8.71f});
    s.fx.y=.19f*pulse(x,2.36f)+.37f*sq(fade(174.91f,176,b));
    s.fx.x=.042f*peak(x,10.44f,2.02f);
}
// The camera ducks below the row of hanging glass, through the opening
// between the drops. Its target comes up to eye level after the main run.
inline void curtains(Shot&q,Sound&v){
    for(int k=0;k<6;k++){
        float z=6.83f+k*3.47f;
        for(float d:{-1.f,1.f}){
            V top={d*3.8f,17.6f,z};
            q.g.rod(top-X*2.28f,top+X*2.28f,.051f,BRASS,gild*.37f);
            for(int i=0;i<6;i++){
                float f=i*.674f;
                pendant(q,top+X*d*(f-1.45f),7.52f+f*.94f+1.45f*sinf(k*1.172f+i*.617f+d),1.01f+.23f*f,1.7f*k+.8f*i+d,.66f+.47f*v.rim[(k+i)%8]);
            }
        }
    }
}
}
