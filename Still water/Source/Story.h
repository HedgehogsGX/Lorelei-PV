#pragma once
// Cue positions are quarter notes at 215 BPM. One bar is four units.
const float BeatZero=1.533333333f,BeatSeconds=60.f/215;
inline float secAt(float beat){return BeatZero+beat*BeatSeconds;}
inline float beatAt(float time){return (time-BeatZero)/BeatSeconds;}
inline float pulse(float x,float falloff=4.f){return expf(-max(0.f,x)*falloff)*float(x>=0);}
inline float peak(float q,float center,float width){return expf(-sq((q-center)/width));}
inline float ease(float x){return .41f*sat(x)+.59f*smooth(x);}
inline float boost(float x,float start,float end){return .32f*sat(x)+.68f*powf(sat(x),lerp(start,end,sat(x)));}
inline float dice(float b,float rate=1){return signedR(int(floorf(b*rate))+361);}
inline void rack(Shot& q,V p,float strength,float maxBlur=41){
    q.s.up.w=dot(q.s.aim.xyz,p-q.s.eye.xyz);q.s.lens.x=strength;q.s.lens.y=maxBlur;
}
inline void slash(Shot& q,float amount,float timing){
    auto& s=q.s;
    s.fx.x+=amount*.44f;
    s.fx.y+=amount*.27f;
    s.lens.w+=amount*.008f;
    s.edits.x+=amount*timing;
}
inline void rotateLens(Shot&q,float a){
    auto& s=q.s;V u=rotate3(s.right.xyz,s.aim.xyz,a);
    s.right.xyz=u;s.up.xyz=cross(u,s.aim.xyz);
}
inline void corona(Shot&q,V center,V a,V b,float radius,float t,V color,float gain,bool ticks=true,int style=0){
    Mesh& g=q.g;
    V n=norm(cross(a,b));
    auto radial=[&](float u){return a*cosf(u)+b*sinf(u);};
    for(int j=0;j<(style==0?3:5);j++){
        float size=radius*(1+j*.025f+.097f*(j>1)+.42f*(j>3));
        g.ring(center,a*size,b*size,radius*(j==0?.00267f:.00091f),j==1?BRASS:LAMP,color*(j==0?.91f*gain:.68f*gain),224,5,t*j*.17f,tau*(j==2?.826f:1.f));
    }
    if(ticks){
        for(int j=0;j<144;j++){
            float a0=j*tau/144.f+t*.13f;
            V d=radial(a0);float h=j%12==0?.064f:(j%3==0?.032f:.013f);
            g.rod(center+d*radius*1.04,center+d*radius*(1.04f+h),radius*(j%12==0?.00172f:.00076f),LAMP,color*gain*.61f,4);
            if(j%24==0){
                V p=center+d*(radius*1.164f);
                V tangent=cross(n,d);
                g.crystal(p,tangent*(radius*.013f),d*(radius*.027f),n*(radius*.009f),BRASS,gild,0,4);
            }
        }
    }
}
inline void seedLight(Shot&q,V x,float radius,V col,float power){
    q.g.sphere(x,radius,LAMP,col*power*3.1f,16,10);
    q.speck(x,radius*6,col*power*.44f,1);
    q.speck(x,radius*12,col*power*.21f,0,.033f);
}
inline void plainStudio(Shot&q,float turn,float color=0){
    State&s=q.s;s.shape.w=turn;
    s.fog={.008,.012,.026,.023f};
    s.sun=pack(norm(V{-.58f,1,.27f}),.89f);s.sunRGB={.745,.852,1,.29f};
    s.air={.25f,1.f,color,.87f};s.world.x=1.1f;s.center.w=.48f;
    s.lens={11,23,.126,.0024};s.look={-.3f,.001f,1.29f,0};
    s.aim.w=.89f;
}
#include "Gaze.h"
#include "Prelude.h"
#include "Approach.h"
