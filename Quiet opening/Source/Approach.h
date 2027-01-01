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
// The rotating stair runs up one side as the camera climbs. Store the
// same two angles for the independent Blender track.
inline float chamberSpin(float b){
    if(b<112){
        float d=b-100;
        return -.221f-.054f*d-.711f*fade(104,111,b);
    }
    return .068f-.113f*(b-124)-.671f*fade(124,129,b);
}
// The first four counts still land on the wide view. The camera then
// accelerates across the foreground treads and through the hanging lamps.
inline float chamberPhase(float b){
    if(b<106) return b+6.f*sq(ramp(100,106,b));
    if(b<114) return 112.f+1.5f*(b-106.f);
    return 124.f+2.f*(b-114.f);
}
inline void chamberTake(Shot&q){
    State&s=q.s;float b=q.b,t=q.t;
    if(b>=112&&b<124){
        closeChamber(q,t-secAt(118),true);
        return;
    }
    bool high=b>=124;
    float x=b-(high?124.f:96.f);
    float push=fade(13.44f,16.18f,x);
    float rise=high?fade(3.76f,7.874f,x):0;
    float spin=chamberSpin(b);
    float a=x-4.f;
    float yaw=-.152f+.088f*a-.279f*fade(6.02f,11.96f,x)-.269f*push;
    float radius=18.776f-.341f*a+.249f*sq(min(0.f,a))-4.91f*push;
    float h=.551f-.139f*a+1.373f*push;
    // Keep the wide stair study at beat 100. Lead the turn with
    // the truck and bring the height through after the brass lights.
    float arc=motion::reply(x,4.43f,7.68f,2.53f);
    yaw+=.086f*arc;
    radius+=.887f*motion::reply(x,5.11f,7.92f,2.37f);
    h+=.573f*motion::reply(x,5.31f,7.41f,2.49f);
    float pitch=26.21f+3.11f*push;
    if(high){
        float drift=fade(0,3.286f,x);
        yaw=-.363f+.181f*x-.427f*rise;
        h=-.861f+1.099f*drift+5.14f*rise;
        radius=8.69f+6.771f*(1.-powf(1.f-drift,1.41f))+1.6f*rise;
        V point={.016f,.09f+.336f*drift+9.677f*rise,.183f};
        q.camera(circle(yaw)*radius+Y*h,point,30.18f+.631f*drift+.87f*rise,.107f-.198f*drift+.29f*rise+.131f*motion::reply(x,.17f,5.71f,1.964f));
    }else{
        q.camera(circle(yaw)*radius+Y*h,Y*(.018f-.05f*push),pitch,-.003f-.076f*sq(min(a*.25f,0.f))+.132f*fade(5.1f,12.f,x)-.223f*push-.104f*arc);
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
    q.instance("lanterns",trs(ZERO,1,yaw+.184f+.016f*a-.129f*rise));
    q.instance("halls",trs(ZERO,1,yaw+.103f+.022f*a));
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
        s.fx.x=.539f*peak(x,.32f,.76f)+.291f*peak(x,5.84f,.95f);
        s.fx.y=.126f*pulse(x,4.86f)+.223f*peak(x,6.84f,.63f);
        s.lens.w+=.0071f*peak(x,.45f,.91f);
        s.look.x-=.207f*rise;
        s.aim.w+=.224f*rise;
        s.fx.z=1.-.869f*fade(7.35f,7.96f,x);
    }else{
        s.fx.x=.483f*peak(x,15.05f,1.089f)+.131f*pulse(x,3.37f);
        s.fx.y=.591f*pulse(x,4.73f)+.123f*peak(x,16.f,.241f);
        s.lens.w+=.00423f*peak(x,15.91f,.572f);
        s.lens.x+=6.13f*push;
    }
}
inline void openingStair(Shot&q){
    float b=q.b, t=q.t;
    q.b=chamberPhase(b);
    q.t=secAt(q.b);
    chamberTake(q);
    q.b=b;
    q.t=t;
}
