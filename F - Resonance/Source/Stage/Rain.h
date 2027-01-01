#pragma once
// At 248 the edit cuts on the falling pearl. At 252 the wave overtakes
// the reflection. The same rise of light becomes the far bank at 256.
namespace afterglow {
inline void pearl(Shot&q,V p,float r,float stretch,float shimmer){
    if(r<.0001f)return;
    V glass={.681f,.851f,1.f};
    float w=r/sqrtf(stretch);
    q.g.ellipsoid(p,X*w,Y*(r*stretch),Z*w,CLEARWATER,glass,39,24);
    V light=p+norm(Y*.41f-q.s.aim.xyz-X*.51f)*r;
    q.speck(light,r*.44f,warmWhite*shimmer*2.31f,1);
    q.speck(light,r*1.89f,iceWhite*shimmer*.73f,0,.026f);
    q.speck(light,r*1.39f,iceWhite*shimmer*.39f);
}
inline void fingertips(Shot&q){
    float b=q.b;
    sanctuary::wake(q);
    if(b<240)return;
    float grow=fade(240,244.83f,b);
    float fall=sq(max(0.f,b-246.04f));
    V p={-.218f-.032f*grow,7.21f-.099f*grow-.139f*fall,2.314f+.084f*grow};
    float gleam=.48f+.64f*peak(b,244,.76f)+.924f*peak(b,246,.34f);
    pearl(q,p,.071f*grow,1.04f+.274f*peak(b,245.97f,.436f),gleam);
    q.s.up.w=lerp(q.s.up.w,dot(q.s.aim.xyz,p-q.s.eye.xyz),fade(243.4f,246.03f,b));
    q.s.lens.x+=16.f*fade(243.4f,246.03f,b);
}
inline void impact(Shot&q){
    auto &s=q.s;
    float b=q.b,x=b-248;
    float elapsed=(x-4)*BeatSeconds;
    float age=max(0.f,elapsed);
    float pull=travel::step(251.53f,253.98f,256.83f,b);
    float sink=travel::step(247.86f,250.93f,252.37f,b);
    exterior(q,.161f,3.19f,.78f);
    s.water.z=.138f;
    s.stock.w=age;
    s.sunRGB={1,.778f,.604f,.463f};
    s.sun=pack(norm(V{-.014f,.29f,-1}),2.017f);
    s.fog={.366f,.26f,.281f,.031f};
    s.lens.z=.146f;
    V eye=V{.153f,.192f,.714f}+V{-.124f,-.086f,-.117f}*sink+V{-.16f,.299f,.486f}*pull;
    V aim={0,.136f-.103f*sink,-.001f};
    q.camera(eye,aim,32.34f);
    V sky={.02f,.041f,-.11f};
    q.instance("rhine",Identity,unit4,false);
    q.instance("hull",hullTransform(q.t,V{-2.27f,0,-3.91f},1.04f),unit4,false);
    // The bridge is still only a pattern of reflections at this scale.
    for(int i=-1;i<=1;++i){
        q.instance("arch",trs(V{.51f+3.881f*i,-.44f,-6.41f},.382f,.142f),unit4,false);
    }
    auto y=[&](V p){return swell(p,q.t,s.water.z);};
    V center=Y*y(ZERO);
    if(elapsed<0){
        float a=-elapsed;
        V p=center+Y*(.016f+.216f*a+.064f*a*a);
        pearl(q,p,.023f,1.06f+.099f*cosf(x*3.01f),1.31f);
        rack(q,p,9.61f,47);
    }else{
        float life=fade(.52f,.171f,age);
        // Rise of a thin crown, then the rebound and the smaller spray.
        auto crown=[&](float u,float v){
            float a=tau*u,r=.021f+.176f*age+v*.031f;
            float tip=.018f*powf(.5f+.5f*cosf(11*a+2.f*sinf(a*3.f)),4.f);
            V p=circle(a)*r;
            float h=(.036f+tip)*life*fade(0,.092f,age);
            return p+Y*(y(p)-.003f+h*v*v);
        };
        if(life>.021f)q.g.patch(139,8,crown,CLEARWATER,iceWhite);
        float bounce=fade(.08f,.21f,age)*fade(.63f,.21f,age);
        if(bounce>.018f){
            auto jet=[&](float u,float v){
                return center+Y*(v*.069f*bounce-.003f)+circle(tau*u)*(.009f+.021f*sq(1-v))*bounce;
            };
            q.g.patch(36,21,jet,CLEARWATER,pale);
            pearl(q,center+Y*(.07f*bounce),.011f*bounce,1.21f,.71f);
        }
        for(int j=0;j<57;j++){
            int k=31*j+431;
            float a=age-.071f*rnd(k);
            float height=a*(.127f+.561f*rnd(k+1))-.816f*a*a;
            if(a<=0||height<=0)continue;
            V p=circle(j*2.39996f)*(.019f+(.064f+.28f*rnd(k+2))*a)+Y*height;
            float r=(.00081f+.0027f*sq(rnd(k+4)))*fade(0,.012f,height);
            q.g.sphere(p,r,CLEARWATER,iceWhite,9,6);
            q.speck(p,r*1.34f,gild*(.34f+1.37f*rnd(k+6)),1);
        }
        rack(q,center,11.81f,41);
    }
    fallenLeaves(q,ZERO,.73f,.029f,42,.114f);
    floatDust(q,211,1.34f,.003f,.733f,131,sky);
    s.fx.w=.047f+.12f*pull;
    s.stock.z=-.39f*peak(x,0.f,1.48f)+.318f*peak(x,4.14f,.62f);
    s.fx.y=.091f*peak(x,4.03f,.23f)+.277f*sq(fade(7.13f,8,x));
}
}
