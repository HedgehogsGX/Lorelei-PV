#pragma once
// Print, river and stone. The first sixteenth-note figures appear in
// reflections only. The lens moves with the longer line.
namespace waterline {
inline void surface(Shot& q,float start,float stop,bool dawn) {
    auto& s=q.s;
    float u=prelude::drift(start,stop,q.b);
    exterior(q,.084f,3.24f,.60f);
    skiff(q,ZERO,.018f,false,false);
    V eye=V{.851f-.047f*u,.083f-.008f*u,1.026f-.526f*u};
    V aim=V{.490f-.004f*u,-.145f+.015f*u,-.983f-.506f*u};
    q.camera(eye,aim,16.5f-.6f*u,0,1.34f-.22f*u);
    s.world.w=8;
    s.sun=pack(norm(V{-.049f+.009f*u,.094f,-1.f}),1.12f);
    s.sunRGB={1,.86,.76,.345f};
    s.water.z=.32f;s.water.w=.942f;s.lens={35,49,.117f,.00081f};
    s.shape.y=3.38f+.026f*u;
    s.shadow=pack(V{.51f,0,.14f},1.971f);
    s.look={.22f,.002f,.98f,0};s.accent.w=.54f;
    if(dawn){
        s.fx.z=fade(.07f,1.61f,s.frame.z);
        s.up.w+=.17f*(1-fade(-3,6,q.b));
    }else{
        s.up.w-=.29f*fade(54,63,q.b);
        s.fx.w=-.069f*u;
    }
}
inline void card(Shot& q,bool detail){
    auto&s=q.s;
    float u=detail?prelude::drift(32,40,q.b):prelude::drift(16,32,q.b);
    exterior(q,.155f,3.02f,.91f);
    skiff(q,ZERO,.0f);
    M boat=hullTransform(q.t,ZERO,0);
    V pin={.034f,.333f,.008f};
    float angle=detail?.41f+.242f*u:1.14f-.27f*u;
    float tilt=detail?.59f+.178f*u:.209f+.247f*u;
    float radius=detail?.542f-.097f*u:1.251f-.387f*u;
    V target=pin+V{-.013f*(1-u),.002f,.012f-.014f*u};
    V eye=target+(circle(angle)*cosf(tilt)+Y*sinf(tilt))*radius;
    prelude::mounted(q,boat,eye,target,detail?28.6f:25.3f);
    rack(q,applyP(boat,pin+circle(.502f)*(.061f-.112f*u)),detail?25.f:38.f,46.f);
    if(!detail)s.up.w-=.157f*(1.f-fade(.05f,.45f,u));
    s.shadow=pack(V{0,.3,0},.84f);
    s.look={.207f,.003f,.89f,0};s.lens.z=.119f;
    s.fx.w=(detail?.099f:.032f)+u*(detail?.081f:.067f);
    s.sunRGB={1,.829,.692,.716f};
    s.aim.w=detail?.941f:.801f+.114f*u;
}
inline void stone(Shot&q,int setup){
    auto&s=q.s;
    float b=q.b;
    if(setup==0){
        prelude::hand(q);
        s.aim.w=.614f;s.look={.19f,.008f,.7f,0};
        s.sunRGB={1,.869,.793,.475f};
        s.fx.w=.109f*fade(70,76,b);
        return;
    }
    if(setup==1){
        float u=prelude::drift(76,84,b);
        q.b=76+20*u; prelude::hill(q);q.b=b;
        s.aim.w=.826f;s.fx.y=.31f*pulse(b-76,3.6f);s.look.w=16.f;
        return;
    }
    august(q,1.11f);q.instance("cast");
    s.aim.w=.859f;s.lens.z=.121f;s.look={.085f,.006f,.81f,0};
    s.sunRGB={1,.858f,.814f,.65f};
    if(setup==2){
        float u=prelude::drift(84,90,b);
        V eye=circle(-.84f+.183f*u)*(12.931f+.647f*u)-Y*(8.131f+.42f*u);
        V aim={-.315f-.122f*u,-2.16f+.135f*u,.73f};
        q.camera(eye,aim,28.79f,-.037f+.028f*u);
        rack(q,V{-.107f,-.23f,.627f},20.64f,41);
        q.foreground("aspen",trs(V{-6.38f,-8.51f,3.91f},1.09f,.47f,.21f,.25f));
        s.look.w=29.1f;s.shadow=pack(V{0,-2,.965f},5.18f);
        s.shape.y=1.33f;
    }else{
        float u=prelude::drift(90,96,b),rush=powf(fade(94.41f,96.16f,b),2.f);
        garden(q,Identity,0,true);
        V eye=V{1.67f-1.771f*u,-12.61f+.291f*u,31.47f+5.264f*u-16.f*rush};
        V aim=V{.196f-.153f*u,-6.621f+.156f*u+2.77f*rush,.76f};
        q.camera(eye,aim,35.08f-4.31f*rush,0);
        s.shadow=pack(V{.31f,-7.169f,1.1f},11.17f);
        s.fog.w=.0019f;s.fx.x=.93f*rush;s.fx.y=.61f*sq(rush);
        s.fx.w=.057f+.133f*rush;
    }
}
inline void opening(Shot&q,float view=-100.f){
    auto&s=q.s;
    float b=q.b,t=q.t;
    if(view< -50)view=b;
    q.t=.49f*t;
    if(view<16)surface(q,beatAt(0),16,true);
    else if(view<40)card(q,view>=32);
    else if(view<48){
        lookUp(q);
        s.aim.w*=.80f;s.look.y=.008f;s.lens.z=.145f;s.accent.w=.57f;
        s.fx.w=.131f+.126f*peak(b,41,.875f);
    }else if(view<64)surface(q,48,64,false);
    else stone(q,view<76?0:view<84?1:view<90?2:3);
    q.t=t;
    if(view<16)s.frame.w=min(15.9999f,b);
    else if(view<32)s.frame.w=clamp(b,16.f,31.999f);
    else if(view<48)s.frame.w=clamp(b,32.f,47.999f);
    else if(view<64)s.frame.w=clamp(b,48.f,63.999f);
    else s.frame.w=max(b,64.f);
}
}
