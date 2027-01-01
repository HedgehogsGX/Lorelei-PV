#pragma once
namespace sanctuary {
inline void current(Shot&q){
    auto&s=q.s;float b=q.b,x=b-288,u=x/32;
    Sound v(q,false);
    deepWater(q,.27f);s.water.y=12.6f;
    s.shape.x=.8f;s.shape.y=1.89f;s.world.z=.83f;
    s.sun=pack(norm(V{-.117f,.93f,-.243f}),2.131f);
    s.fog={.004,.034,.081,.108};
    V p={.963f*sinf(7.f*u+.31f),11.87f-8.64f*u+.21f*sinf(13.7f*u),-1.134f+1.06f*cosf(5.3f*u)};
    V anchor=p+Y*.022f;
    float dive=fade(0,9,u*32),pull=fade(19,32,x);
    float a=-.39f+2.3f*ease(u)+1.16f*pull;
    float r=1.36f+3.42f*dive+2.73f*pull;
    V offset=(circle(a)*cosf(.462f+.371f*dive)-Y*sinf(.462f+.371f*dive))*r;
    V aim=lerp(p,V{-.3f,12.34f,-1.1f},.36f*motion::arch(x,1,12,23));
    q.camera(p+offset,aim,43.7f+5.2f*dive,-.262f+.46f*dive-.48f*pull);
    rack(q,anchor,12.f,31);
    q.instance("immersed",trs(V{-1.86f+.61f*u,12.54f,-1.84f},1.37f,1.07f+.17f*u,.04f,.058f));
    q.instance("card",trs(p,4.02f,.23f+2.19f*u,PI-.741f+.521f*sinf(11.7f*u)+1.02f*u,-.37f*cosf(14.f*u)),V4{0,0,1.27f,1});
    s.aim.w=.968f-.37f*pull;
    s.center=pack(p,.39f);
    airBells(q,Y*4.67f,7.2f,1816,.54f,1.f);
    floatDust(q,1301,6.8f,.033f,.81f,436,p);
    for(int j=0;j<2;j++){
        float dir=j?-1:1;
        auto line=[&](float w){
            float a=1.91f+x*.424f-w*2.13f;
            return p+dir*circle(a)*(1.03f+.67f*pull+.043f*cosf(17.f*u))
                    +Y*(.37f*dir*sinf(a*1.27f)+1.32f*w);
        };
        float h=fade(.01f,4.63f,x)*(.44f+.231f*v.high);
        if(h>.001f){
            seedLight(q,line(0),.014f,j?s.second.xyz:s.accent.xyz,h*1.714f);
            q.g.tube(84,5,line,.006f,j?ICE:FIRE,vc(2.96f*h),0,.021f);
        }
    }
    s.fx.y=.183f*pulse(x,3.41f);
    s.fx.z=1.f-.78f*fade(318.89f,320,b);
}
}
namespace sanctuary {
// The lower room. Looking up, the window in the river takes the place
// of the opening in the roof. The daylight and the skiff stay overhead.
inline void drowned(Shot&q){
    auto& s=q.s;float b=q.b,t=q.t;
    Sound v(q,false);
    deepWater(q,.17f);
    float rise=fade(349,370,b),surface=fade(368,383.91f,b);
    s.water.y=23.6f;s.water.z=.63f+.21f*v.bass;
    s.fog={.002f,.013f,.047f,.078f-.037f*rise};
    s.shape.x=.83f;s.shape.y=2.461f;s.world.z=.78f;
    s.sun=pack(norm(V{-.309f+.29f*rise,.89f,-.293f}),1.391f+rise*.498f);
    s.sunRGB={.41f+.36f*rise,.71f,.99f,.147f};
    s.center={0,7.74f,.67f,.63f};
    s.shadow=pack(V{0,6,0},7.6f);
    s.accent={1,.104f,.158f,.89f};s.second={.071f,.429f,1,.61f};
    s.aim.w=.773f+.127f*v.light-.192f*rise;
    s.air.w=.73f+.23f*v.bass;
    float x=motion::cadence(b,{{323.9,3.8,3.9,.621},{336,5.89,5.37,.57},{350,4.22,5.4,.468},
            {363,5.19,4.6,.61},{378,3.4,3.1,.51}});
    auto m=phrase::sample(x,{
        {320, {-.08,23.76,3.03,-.031},{.16,7.16,.61,39.4}},
        {324, {.21,15.33,1.67,.096},{-.28,6.49,.83,46.51}},
        {331, {.681,10.31,3.44,.16},{-.03,7.34,1.63,40.46}},
        {336, {.21,6.15,8.28,-.37},{-.14,8.94,.62,41.51}},
        {340, {-.45,4.47,10.7,-.12},{-.013,10.13,.36,35.71}},
        {345, {-1.63,5.3,11.44,.13},{-.21,10.39,.17,37.1}},
        {351, {-3.62,6.37,13.01,.423},{-.013,9.77,.21,48.4}},
        {356, {-4.93,4.7,14.27,.23},{.24,12.96,.38,45.11}},
        {361, {-5.796,5.81,14.51,-.321},{.37,18.06,-.46,42.71}},
        {367, {-6.58,5.54,14.66,-.39},{.42,21.33,-.79,49.11}},
        {373, {-7.24,4.23,15.96,.112},{-.07,22.27,-.69,47.16}},
        {379, {-7.87,1.93,18.61,.283},{-.35,22.02,-.34,41.13}},
        {384, {-8.23,.53,22.71,.061},{-.17,23.51,-.17,39.11}}
    });
    phrase::follow(q,m);
    s.lens.x=9.8f+3.17f*surface;
    float floatUp=fade(330,358,b);
    island(q,.63f,false);
    float spiral=.11f+.48f*floatUp+.51f*rise;
    flight(q,v,spiral,1.67f,.96f);
    silk(q,.93f+4.23f*floatUp,1.17f-.049f*(b-320),-3.31f,9.31f,1.41f,t*.67f);
    shoal::thread(q,t*.323f,.532f);
    float radius=5.19f-2.83f*motion::arch(b,332,345,361);
    stream(q,v,4.16f+6.47f*floatUp+11.63f*rise,radius,.489f*(b-320),1.04f,.431f);
    // Two narrow spirals of air, crossing the optical axis on alternate bars.
    for(int j=0;j<1296;j++){
        int k=j*37+81;
        float f=fract(rnd(k)+t*(.063f+.017f*rnd(k+4)));
        float a=f*12.14f-.524f*t+(j%2)*PI;
        float r=3.71f+1.412f*sinf(14.61f*f+1.23f)+.409f*signedR(k+9);
        V p=circle(a)*r+Y*(.74f+22.43f*f)+ball(k+29)*(.067f+.623f*rnd(k+13));
        float w=.0131f+.049f*sq(rnd(k+3));
        V col=lerp(V{.061,.333,1.17},pale,rnd(k+7))*(.32f+.831f*v.rim[j%8]);
        q.speck(p,w*2.13f,col,3,.93f,sinf(a));
        if(j%7==0)q.g.sphere(p,w,CLEARWATER,pale,7,5);
    }
    airBells(q,V{0,12,0},10.73f,2065,.89f,.84f);
    V print={-.13f+.423f*(1-surface),21.31f+2.231f*surface,-.19f-.61f*(1-surface)};
    q.instance("card",trs(print,3.81f,-.432f-.73f*(1-surface),PI-.131f-.52f*(1-surface),.21f*cosf(1.39f*t)));
    q.instance("immersed",trs(V{1.52f+1.45f*surface,23.54f,-2.08f},1.26f,.817f,.019f,.07f));
    rack(q,lerp(m.aim.xyz,print,fade(369,378,b)),11.4f,31);
    s.fx.x=.227f*peak(b,335.7f,.83f)+.41f*peak(b,349.83f,.73f)+.31f*fade(382,384,b);
    s.fx.y=.139f*pulse(b-320,3.06f)+.844f*sq(fade(382.06f,384,b));
    s.lens.z=.129f+.069f*v.high;
    s.look.x=-.63f+.931f*surface;
}
}
