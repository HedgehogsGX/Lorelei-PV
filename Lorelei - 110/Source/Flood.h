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
    float pull=fade(19,32,x);
    if(b<304){
        float start=travel::step(295.5f,300.18f,303.92f,b);
        q.camera(lerp(V{-.6f,4.67f,3.51f},V{-.29f,4.42f,2.83f},start),
                 lerp(V{.3f,8.97f,-.77f},V{.13f,8.04f,-1.55f},start),50.67f);
    }else{
        // Let the postcard cross the top of the frame, then follow it down.
        float sink=travel::step(305.87f,312,319.56f,b);
        float pitch=.669f-.343f*sink;
        V eye=V{.47f,2.57f,2.44f}+V{-.79f,-.18f,.01f}*sink;
        V look=norm(V{-.817f+1.14f*sink,0,-4.18f})*cosf(pitch)+Y*sinf(pitch);
        q.camera(eye,eye+look*4.2f,45.6f);
    }
    rack(q,anchor,12.f,31);
    rapids::crossing(q);
    q.instance("immersed",trs(V{-1.86f+.61f*u,12.54f,-1.84f},1.37f,1.07f+.17f*u,.04f,.058f));
    q.instance("card",trs(p,4.02f,.23f+2.19f*u,PI-.741f+.521f*sinf(11.7f*u)+1.02f*u+.46f*motion::gate(308,318,b),-.37f*cosf(14.f*u)),V4{0,0,3.58f,1});
    s.aim.w=1.033f-.18f*pull;
    s.sun.w*=1.13f+.24f*pull;
    s.fog.w-=.031f*fade(295,308,b);
    s.stock.z=-.41f*peak(x,15.9f,.89f);
    if(b>=304){
        float slide=travel::step(304.18f,310.49f,317.81f,b);
        float xshift=.91f*(1-slide);
        V eye=V{.47f,2.57f,2.44f}+V{-.79f,-.18f,.01f}*slide+X*xshift+Z*(.39f*slide);
        q.camera(eye,anchor+V{.14f,0,0},46.34f);
        rack(q,anchor,8.84f,31);
    }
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
    s.aim.w=.846f+.127f*v.light-.249f*rise;
    s.air.w=.73f+.23f*v.bass;
    V aim;
    if(b<368){
        // The red and blue arcs climb first. Follow only on the way up.
        float riseCam=travel::step(355.47f,361.47f,365.48f,b);
        float pitch=.161f+.919f*riseCam;
        V eye={2.73f,9.31f+1.32f*riseCam,6.01f};
        aim=eye+(norm(V{-2.73f,0,-6.01f})*cosf(pitch)+Y*sinf(pitch))*7.91f;
        q.camera(eye,aim,45.1f);
    }else{
        float lift=travel::step(373.25f,378.85f,383.87f,b);
        aim={.14f,22.32f+1.08f*lift,-.57f+.27f*lift};
        q.camera(V{-.87f,18.16f,1.87f}+V{.27f,2.08f,-.27f}*lift,aim,42.7f);
    }
    if(b<368){
        for(int j=0;j<32;j++){
            int k=j*271;
            float x=.93f*(b-361.47f)+4.81f*signedR(k+11);
            V p={x,17.69f+.43f*x+1.66f*signedR(k+3),-1.59f+1.94f*signedR(k+2)+.87f*sinf(x*.54f)};
            rapids::dace(q,p,V{1,.43f,.47f*cosf(x*.54f)},.39f+.51f*rnd(k+4),t*17.1f+k,.14f*sinf(x),1.36f);
        }
    }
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
    q.instance("card",trs(print,3.81f,-.432f-.73f*(1-surface),PI-.131f-.52f*(1-surface),.21f*cosf(1.39f*t)),V4{0,0,2.03f,1});
    q.instance("immersed",trs(V{1.52f+1.45f*surface,23.54f,-2.08f},1.26f,.817f,.019f,.07f));
    rack(q,lerp(aim,print,fade(369,378,b)),11.4f,31);
    s.fx.x=.13f*fade(382,384,b);
    s.fx.y=.139f*pulse(b-352,3.06f)+.844f*sq(fade(382.06f,384,b));
    s.lens.z=.129f+.069f*v.high;
    s.look.x=-.63f+.931f*surface;
}
}
