#pragma once
// Six continuous shots. The score stays on its original clock. Each
// move has one direction and a gentle ease at its two ends.
namespace prelude {
inline float drift(float start,float stop,float position){
    float u=(position-start)/(stop-start);
    return .64f*u+.36f*smooth(u); // allow moving handles under a dissolve
}
// Rigid camera mount in boat coordinates. Keep the screen horizontal
// in the boat's frame even when the river lifts one side of the hull.
inline void mounted(Shot&q,M boat,V pos,V target,float lens){
    V eye=applyP(boat,pos),aim=applyP(boat,target);
    q.camera(eye,aim,lens);
    q.s.right.xyz=norm(applyD(boat,norm(cross(target-pos,Y))));
    q.s.up.xyz=cross(q.s.right.xyz,q.s.aim.xyz);
}
inline void shore(Shot&q){
    auto&s=q.s;
    float u=drift(0,secAt(16),q.s.frame.z);
    exterior(q,.12f,2.91f,.842f);
    s.lens.x=4.3f;s.fog.w=.0114f;
    M tr=trs(V{3.1f,5.87f,-8.f},1,-.68f);
    skiff(q,ZERO,-.16f);
    q.instance("cliff",tr);
    M m=simd_mul(tr,trs(V{0,.377f,-.23f},.299f));
    q.instance("cast",m);garden(q,m,1,false);
    s.shadow=pack(V{3.f,3.11f,-7.3f},6.68f);
    // A low lateral move across the river. The foreground skiff and
    // distant hill separate by parallax while the horizon stays level.
    V eye=lerp(V{-3.79f,1.79f,8.64f},V{-2.52f,1.947f,7.64f},u);
    V aim=lerp(V{.776f,2.22f,-1.92f},V{1.013f,2.25f,-2.16f},u);
    q.camera(eye,aim,44.3f,0,13.84f-.87f*u);
    petals(q,V{.81f,2.69f,-1.67f},7.83f,99,1.04f,.89f,1.17f,1);
    s.fx.w=.042f+.033f*u;
    s.fx.z=fade(.013f,1.67f,q.s.frame.z);
}
inline void postcard(Shot&q){
    auto&s=q.s;
    float u=drift(16,32,q.b);
    exterior(q,.0f,3.04f,.865f);
    skiff(q,ZERO,0);
    M boat=hullTransform(q.t,ZERO,0);
    V aim={.034f+.029f*(1.f-u),.335f,.008f+.013f*(1.f-u)};
    float tilt=.878f+.172f*u,heading=.675f-.106f*u;
    V eye=aim+(circle(heading)*cosf(tilt)+Y*sinf(tilt))*(.937f-.102f*u);
    mounted(q,boat,eye,aim,27.637f);
    rack(q,applyP(boat,V{.034f,.336f,.008f}),27.f,39.f);
    s.shadow=pack(V{0,.3,0},.75f);
    s.fx.w=.079f+.047f*u;
    s.aim.w=1.03f+.142f*u;s.sunRGB.w=1.13f;s.lens.z=.087f;
}
inline void brass(Shot&q){
    auto&s=q.s;
    float u=drift(32,48,q.b);
    exterior(q,.031f,1.53f,.914f);
    skiff(q,ZERO,0);
    M boat=hullTransform(q.t,ZERO,0);
    V pin=hullPoint(.21f,1,1)+Y*.12f;
    V center=applyP(boat,pin);
    V offset={-.569f+.051f*u,-.075f+.029f*u,-.108f+.116f*u};
    V target=pin+V{0,-.006f+.002f*u,.015f-.012f*u};
    mounted(q,boat,pin+offset,target,20.1f);
    rack(q,center,32.63f,39.74f);
    s.up.w+=.014f*(1.f-u);s.lens.z=.166f;
    s.fog={.874f,.444f,.291f,.0234f};
    s.shadow=pack(center,.823f);
    s.sunRGB={1,.676f,.48f,.627f};
    s.fx.w=.088f+.042f*u;
    s.look={.13f,.0053f,1.24f,0};
    s.aim.w=.635f+.041f*u;
    s.water.z=.346f;
    // Moisture beads and two windings of twisted wire on the bronze pin.
    auto world=[&](V point){return applyP(boat,pin+point);};
    for(int i=0;i<38;i++){
        int k=i*37+129;
        float a=6.09f*rnd(k);
        V mid=V{-.0097f,.051f*sinf(a),.056f*cosf(a)};
        mid.y+=.004f*signedR(k+3);
        float size=.0005f+.00229f*sq(rnd(k+1));
        q.g.sphere(world(mid),size,CLEARWATER,V{.716f,.897f,1.f},11,7);
    }
    for(int j=0;j<2;j++)q.g.tube(167,6,[&](float v){
        float a=v*tau*6.36f+j*PI;
        return world(circle(a)*.01931f-Y*(.0618f+.0187f*v));
    },.00104f,BRASS,gild*.793f);
    for(int k=0;k<94;k++){
        V p=center+V{.47f+.811f*rnd(k+124),.246f*signedR(k+9),.566f*signedR(k+511)};
        p+=V{.026f*u,.042f*sinf(u*2.71f+k),.076f*u};
        q.speck(p,.00064f+.0024f*sq(rnd(k+1511)),V{1.f,.821f,.687f}*(.21f+1.781f*rnd(k+77)));
    }
}

inline void reflection(Shot&q){
    auto&s=q.s;
    float u=drift(48,64,q.b);
    exterior(q,.079f,3.316f,.519f);
    skiff(q,ZERO,.018f,false,false);
    V eye=V{.839f-.061f*u,.082f-.006f*u,.873f-.461f*u};
    V aim=V{.463f+.006f*u,-.151f+.013f*u,-1.081f-.395f*u};
    q.camera(eye,aim,16.19f,0,1.063f-.061f*u);
    s.world.w=8;
    s.sun=pack(norm(V{-.043f+.017f*u,.094f,-1.f}),1.152f);
    s.sunRGB={1,.81,.679,.327f};
    s.water.z=.317f;s.water.w=.951f;s.lens={41,51,.133f,.00084f};
    s.shape.y=3.34f+.014f*u;
    s.shadow=pack(V{.51f,0,.14f},1.971f);
    s.look={-.117,.004f,.819f,0};s.accent.w=.431f;
    s.fx.w=-.044f*u;
}
inline void hand(Shot&q){
    auto&s=q.s;
    float u=drift(64,76,q.b);
    august(q,1.09f);q.instance("cast");
    V pos=lerp(V{1.186f,-4.49f,6.69f},V{.909f,-4.683f,6.44f},u);
    q.camera(pos,V{.158f-.142f*u,-5.052f+.105f*u,3.597f},39.9f);
    rack(q,V{-.48f,-5.063f,3.79f},53,41);
    s.shadow=pack(V{-.374f,-5.01f,3.48f},1.81f);
    s.sun=pack(norm(V{.61f,.628f,.714f}),1.692f);
    s.sunRGB={1,.666f,.583f,.676f};s.world.w=0;
    s.aim.w=.795f;s.look.x=.496f;
    s.fx.w=.038f*u;
}
inline void hill(Shot&q){
    auto&s=q.s;
    float u=drift(76,96,q.b);
    august(q,1.09f);q.instance("cast");garden(q,Identity,0,false);
    V eye=circle(.871f-.196f*u)*(19.36f+2.48f*u)-Y*(9.28f+.37f*u);
    V aim={.424f-.211f*u,-3.26f-.481f*u,.597f};
    q.camera(eye,aim,33.13f);
    rack(q,V{.17f,-.38f,.683f},12.37f,29);
    s.shape.y=.18f;
    s.shadow=pack(V{.31f,-3.169f,1.1f},8.17f);
    s.sun=pack(norm(V{.831f,.441f,.413f}),1.536f);
    s.sunRGB={1,.875,.841,.786f};
    s.aim.w=.905f;s.lens.z=.103f;s.look.y=.007f;s.fog.w=.00149f;
    s.look.w=18.37f;
    q.foreground("aspen",trs(V{7.093f,-8.413f,1.873f},2.51f,-.69f,-.126f,.15f));
    q.foreground("aspen",trs(V{3.211f,-11.992f,7.48f},2.196f,2.43f,.062f,.23f));
    q.instance("aspen",trs(V{6.03f,-6.946f,-3.123f},3.73f,.67f,.03f,.18f),unit4,false);
    q.instance("aspen",trs(V{1.041f,-12.376f,-7.819f},6.16f,-.61f,.11f,.05f),unit4,false);
    q.instance("aspen",trs(V{1.264f,-11.53f,-8.9f},5.267f,1.18f,.13f,-.34f),unit4,false);

    // Only the window light changes during the pickup into the stair.
    float reveal=fade(27.38f,secAt(96)+.09f,q.s.frame.z);
    s.fx.w=.024f+.071f*reveal;
    s.fx.y=.623f*sq(reveal);
}
}
inline void inTheBeginning(Shot&q,float viewBeat=-100.f){
    // A neighbouring take may still be exposing under a dissolve.
    // Its camera keeps moving while its grade stays within that take.
    float view=viewBeat< -50.f?q.b:viewBeat;
    float seconds=q.t;
    // Slow the floating hull and the small leaves independently of the
    // camera. The camera and cuts are always timed against score beats.
    q.t=.42f*seconds;
    if(view<16)prelude::shore(q);
    else if(view<32)prelude::postcard(q);
    else if(view<48)prelude::brass(q);
    else if(view<64)prelude::reflection(q);
    else if(view<76)prelude::hand(q);
    else prelude::hill(q);
    q.t=seconds;
    if(viewBeat> -50.f){
        if(view>=32.f&&view<48.f)q.s.frame.w=clamp(q.b,32.f,47.999f);
        else if(view>=48.f&&view<64.f)q.s.frame.w=clamp(q.b,48.f,63.999f);
        else if(view>=64.f)q.s.frame.w=max(64.f,q.b);
    }
}
