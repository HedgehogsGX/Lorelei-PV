#pragma once
// First approach to the spire. Each plane rotates about its own centre.
// At beat 100 the red path is almost edge-on and the blue light swings
// round the near side. On the way out the axes open towards the rafters.
inline void doubleOrbit(Shot& q,float x,float yaw,bool high){
    Mesh& g=q.g;
    float t=x*BeatSeconds;
    for(int j=0;j<2;++j){
        float direction=j?1.f:-1.f;
        float turn=(x-4.f)*.312f;
        float phase=j?.917f+1.581f*(t-4*BeatSeconds):PI-1.452f*(t-4*BeatSeconds);
        float open=fade(9.4f,15.97f,x);
        float inclination=j?.251f*cosf(turn-.111f):-.444f*cosf(turn-.384f);
        float pitch=j?.386f+.143f*sinf(turn):.094f+.32f*sq(sinf(turn));
        float radius=j?4.377f:4.438f;
        float y=j?-.112f:.016f;
        inclination=lerp(inclination,j?-.237f:.448f,open);
        pitch=lerp(pitch,j?.02f:-.077f,open);
        if(high){
            float lift=fade(.53f,6.97f,x);
            y=j?.061f+.874f*lift:-.137f-.692f*lift;
            phase+=j?1.61f:2.91f;
            inclination=j?-.182f+.344f*lift:.264f-.338f*lift;
            pitch=j?.426f-.326f*lift:.21f+.483f*lift;
            radius=j?5.31f:4.37f;
        }
        auto path=[&](float a){
            return ry(rz(rx(circle(a)*radius,pitch),inclination)+Y*y,yaw);
        };
        V rgb=j?q.s.second.xyz:q.s.accent.xyz;
        Surface mat=j?ICE:FIRE;
        float draw=high?1.f:fade(j?.014f:.56f,j?1.13f:2.37f,x);
        float power=(1.041f+.043f*q.kick)*draw;
        float r=high?.0136f:.0127f;
        g.tube(416,6,[&](float u){return path(phase-direction*tau*u);},r,mat,vc(power));
        g.tube(192,6,[&](float u){return path(phase-direction*2.04f*u);},r*1.67f,mat,vc(power*.62f),0,.11f);
        V p=path(phase);
        g.sphere(p,.049f+.008f*q.impact,LAMP,(rgb+ONE*.163f)*9.33f,24,14);
        V glint=p-q.s.aim.xyz*.389f;
        q.speck(glint,.817f,rgb*(1.623f*draw),0);
        q.speck(glint,.313f,rgb*(3.23f*draw),1);
        q.speck(glint,.122f,vc(2.37f*draw),0);
        for(int i=0;i<53;++i){
            float d=fract(rnd(i+847)-t*.379f);
            V e=path(phase-d*direction*.638f)+ball(i*31+121)*(.093f*d);
            q.speck(e,.012f+.017f*rnd(i+49),rgb*(1-d)*power);
        }
    }
}
// The ribbons and the stair turn around the same stationary point.
// Use a scale cut for the silver detail, then return to the wider view.
inline void chamberTake(Shot&q){
    auto&s=q.s;
    float b=q.b;
    if(b>=106&&b<114){
        float slide=(b-110.f)*1.5f;
        q.b=118.f+slide;
        closeChamber(q,slide*BeatSeconds,true);
        q.b=b;
        return;
    }
    bool high=b>=114;
    float x=b-(high?114.f:96.f);
    float a=x-4.f;
    float rise=high?travel::step(114.16f,116.99f,118.8f,b):0, push=high?0:travel::step(100.34f,105.09f,106.71f,b);
    float yaw=high?-.211f:-.152f;
    float spin=high?.068f-.064f*x:-.221f-.038f*a;
    if(high) {
        q.camera(circle(yaw)*(13.68f+1.61f*rise)+Y*(.83f+3.31f*rise),Y*(.19f+6.94f*rise),30.6f);
    }else{
        q.camera(circle(yaw)* (18.94f-4.41f*push)+Y*.551f,Y*.018f,26.21f);
    }
    s.fog={.0031,.0038,.006,.0091};s.air={.313,.859,.011,.996};
    s.sun=pack(norm(V{-.273f,.898f,.237f}),1.174f);
    s.sunRGB={1,.934,.878,.68};s.center={0,0,0,.739};
    s.lens={17.3f,37,.149,.00278};
    s.shape.w=.694f+.139f*a;
    s.accent={1,.054f,.099f,1};
    s.second={.153f,.421f,1.f,1};
    s.look={.086,.0019f,1.004,0};
    s.aim.w=.779f+.027f*q.kick;s.world.x=1.827f;
    if(high){s.air.x+=.817f*rise;s.edits.y=.55f*rise;}
    q.instance("lanterns",trs(ZERO,1,yaw+.184f));
    q.instance("halls",trs(ZERO,1,yaw+.103f));
    stairs(q.g,spin,-1.5f,0,0,b);
    if(high){
        // Dark bells and suspended lights close to the lens give way
        // to the column above the star.
        for(int j=0;j<9;++j){
            float angle=.869f*j;
            V center=circle(angle)*(6.23f+2.14f*rnd(j+104))+Y*(8.42f+4.576f*rnd(j+21));
            organStop(q.g,center,.059f+.066f*rnd(j+5),1.142f+1.94f*rnd(j+783),2.37f,.171f,4);
        }
        organStop(q.g,V{5.078f,1.746f,7.21f},.136f,1.724f,2.764f,.262f,3);
        organStop(q.g,V{-5.844f,-1.97f,6.92f},.17f,1.89f,2.619f,-.16f,3);
    }
    float theta=high?-.314f+.158f*x:-.211f+.114f*a-.686f*push;
    float scale=high?.981f:.947f+.052f*push;
    s.world.y=high?.871f:1.04f;
    s.edits.w=high?.451f:.451f+.16f*push;
    reliquary(q,scale,theta,high?1.82f+.237f*x:1.04f+.169f*a,0,.014f*q.kick);
    doubleOrbit(q,x,yaw,high);
    floatDust(q,1330,12,.026f,1.61f);
    if(high){
        s.fx.x=.095f*peak(x,.32f,.76f);
        s.fx.y=.126f*pulse(x,4.86f)+.223f*peak(x,6.84f,.63f);
        s.lens.w+=.0071f*peak(x,.45f,.91f);
        s.look.x-=.207f*rise;
        s.aim.w+=.224f*rise;
        s.fx.z=1.-.869f*fade(3.51f,3.98f,x);
    }else{
        s.fx.x=.146f*peak(x,9.23f,.91f)+.131f*pulse(x,3.37f);
        s.fx.y=.591f*pulse(x,4.73f)+.123f*peak(x,16.f,.241f);
        s.lens.w+=.00423f*peak(x,15.91f,.572f);
        s.lens.x+=6.13f*push;
    }
}
inline void openingStair(Shot&q){
    chamberTake(q);
}
