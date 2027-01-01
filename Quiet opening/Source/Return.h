#pragma once
// Reprise. Match the big wave displacement used by the shading pass so
// the painted sheet and the drifting petals ride the same swells.
inline float swell(V p,float clock,float gain){
    float t=clock*.68f,lambda=2.1f,sum=0;
    for(int j=0;j<9;j++){
        float a=j*2.399963f+.41f;
        float phi=(cosf(a)*p.x+sinf(a)*p.z)*lambda+sqrtf(9.81f*lambda)*t*(j%2?1.f:-1.f);
        sum+=(.047f+.026f*cosf(j*1.3f))/lambda*sinf(phi+.75f*sinf(1.2f*p.x+p.z*.19f+t*.85f));
        lambda*=1.78f;
    }
    return sum*gain;
}
inline void fallenLeaves(Shot&q,V around,float reach,float len,int count,float wind=1.f){
    for(int j=0;j<count;j++){
        int k=71*j+6914;
        float a=tau*rnd(k)+q.t*.032f*wind;
        float r=(.32f+.8f*sq(rnd(k+1)))*reach;
        V origin=around+circle(a)*r+V{.082f*wind*sinf(q.t+float(j)),0,.071f*cosf(q.t*.721f+k)};
        float spin=rnd(k+4)*tau+.21f*sinf(q.t*.67f+k);
        float width=len*(.171f+.71f*sq(rnd(k+7)));
        V along=circle(spin)*width,across=cross(along,Y);
        V tint=j%4?lerp(V{.796f,.23f,.009f},V{1,.83,.24},rnd(k+2)):lerp(V{1,.279,.318},ONE,rnd(k+3));
        float w=q.s.water.z;
        if(j%4==1){
            // A single blade, pinched at the tips and folded over its midrib.
            auto leaf=[&](float u,float v){
                float dx=2*u-1,curve=sinf(PI*v);
                float extent=curve*(.29f+.093f*cosf(v*3.1f)+.031f*cosf(v*43));
                V p=origin+along*(v-.5f)*1.41f+across*(extent*dx+.164f*curve);
                return p+Y*(swell(p,q.t,w)+.0021f+width*(.24f*sq(v-.31f)+.119f*abs(dx)*curve));
            };
            q.g.patch(6,19,leaf,LEAF,tint*.731f,true,0);
            q.g.tube(14,4,[&](float v){return leaf(.5f,v)+Y*.00048f;},width*.0083f,STEM,gild*.61f,0,.11f);
            continue;
        }
        q.g.patch(5,9,[&](float u,float v){
            V p=origin+along*(v-.5f)+across*(.367f*(2*u-1)*sqrtf(max(.001f,sinf(PI*v)))*(1.f-.59f*v)+.061f*sinf(PI*v));
            return p+Y*(.0017f+swell(p,q.t,w)+width*(.021f+.082f*sq(2*v-1)+.173f*sq(2*u-1)));
        },PETAL,tint*.617f);
    }
}
inline V floatingSheet(Shot&q,float size,float turn,float release,V center,bool dew){
    float t=q.t,gain=q.s.water.z;
    auto point=[&](float u,float v){
        float dx=u-.5f,dy=v-.5f;
        V pos={.196f*dx+.00097f*noise(v*45+u*131),0,.294f*dy+.00068f*noise(u*63+v*77)};
        float roll=.0038f*(.77f+.23f*sinf(t*3.04f));
        pos.y+=.0012f+roll*sq(2*dy)+.0014f*powf(2*dx,6)+.00174f*sinf(t+v*5+u*4);
        pos.y+=release*(.028f*cosf(v*PI*1.61f+t*3)+.012f*sinf(u*4+.42f*t));
        V P=ry(rx(rz(pos*size,release*.53f),release*1.317f),turn)+center;
        P.y+=swell(P,t,gain)*(1-release);
        return P;
    };
    q.g.patch(49,74,point,PRINT,vc(1.189f));
    if(dew){
        for(int j=0;j<98;j++){
            int i=j*71+683;
            float u=.03f+.94f*rnd(i),v=.03f+.94f*rnd(i+1);
            V p=point(u,v);
            float w=(.00038f+.00217f*powf(rnd(i+3),4.f))*size;
            q.g.ellipsoid(p+Y*(.091f*w),X*w,Y*.61f*w,Z*w*1.12f,CLEARWATER,vc(.63f),10,7);
        }
    }
    return point(.5,.5);
}
inline void homecoming(Shot&q){
    State&s=q.s;float b=q.b,x=b-384.f,u=x/32.f,t=q.t;
    if(x<24){
        // Hold the river for the entire quiet line. Transfer focus from
        // wet paper to the hull, then past the boat to the distant hill.
        float v=ramp(0,12,x),w=ramp(12,24,x);
        float turn=fade(7.5f,16.5f,x);
        exterior(q,.091f-.03f*turn,3.31f-.33f*v+.03f*turn,.921f+.117f*v-.268f*turn);
        s.water.z=.648f+.094f*turn;
        s.world.y=.218f*(1-turn);
        V sk={-.89f-.02f*turn-.74f*w,0,-3.64f-.38f*w};
        M bluff=trs(V{3.62f,6.97f,-14.61f},1.18f,-.69f);
        skiff(q,sk,.96f,false);
        q.instance("cliff",bluff);
        M hill=simd_mul(bluff,trs(V{0,.377f,-.23f},.299f));
        q.instance("cast",hill);garden(q,hill,2,false);
        V paper=floatingSheet(q,3.71f,-.44f+.48f*v+.34f*w,0,V{.014f,.0028f,-.084f*v-.09f*w},true);
        auto m=phrase::rail(phrase::Skiff,x,x,{
            {0, { .914,.237,1.312,.422},{ .04,-.036,.043,48.8}},
            {4, { .343,.861,1.053,.206},{-.037,-.031,-.003,43.51}},
            {8, {-.137,1.762,.571,-.043},{-.081,.004,-.047,34.83}},
            {11.6,{-.526,2.714,.277,-.147},{-.201,.096,-.23,29.46}},
            {14.2,{-.396,3.33,.225,-.083},{-.317,.62,-1.94,36.93}},
            {18,{ .048,4.997,.63,.018},{-.091,1.53,-4.79,36.4}},
            {21,{ .369,6.34,1.38,.103},{.041,2.22,-6.89,34.4}},
            {24,{ .767,7.84,1.692,.153},{ .23,2.46,-7.28,32.49}}
        });
        m.aim.y+=paper.y*(1.f-turn);
        phrase::follow(q,m);
        V near=lerp(paper-Z*.212f,paper+Z*.34f,v);
        V far=lerp(sk,V{2.46f,6.13f,-14.91f},fade(15.24f,24.f,x));
        rack(q,lerp(near,far,fade(10.16f,17.9f,x)),19.71f-3.98f*turn,41);
        s.shadow=lerp(pack(paper,1.31f),V4{1.5f,3.51f,-9.3f,11.88f},fade(10,18,x));
        s.sun=lerp(pack(norm(V{.276f-.54f*v,.394f-.14f*v,-1.f}),1.83f),s.sun,turn);
        s.sun.xyz=norm(s.sun.xyz);
        s.aim.w*=.847f+.153f*turn;
        s.look.x=-.26f;
        s.fx.y=1.12f*pulse(x,4.21f);
        s.fx.w=.137f*fade(1.44f,11.2f,x)*(1-turn)+.216f*peak(w,.38f,.31f);
        s.lens.z=.152f;s.fog.w=.0143f-.0049f*turn;
        s.edits.w=.286f*turn;
        fallenLeaves(q,ZERO,2.54f,.134f,106);
        petals(q,V{0,3,-5.31f},8.48f,521,.57f,1.27f,1.69f,1);
        floatDust(q,430,2.73f,.013f,1.461f,31);
    }else{
        float v=ramp(24,32,x),rise=powf(v,1.79f);
        exterior(q,.194f+.71f*v,3.19f-.74f*v,.741f);
        s.water.z=.781f;
        V place={.03f,.008f+rise*3.68f,-.157f+.32f*v};
        V img=floatingSheet(q,3.71f,.41f+1.27f*rise,fade(.08f,.753f,v),place,true);
        V pos=circle(1.029f-2.186f*drum::gather(v,.372f))*(3.041f-1.893f*rise)+Y*(.367f+1.951f*v);
        q.camera(pos,img+Y*.106f,33.91f+7.9f*v,.231f-.94f*sq(v)+motion::slope(x-32,2.16f,.10f)
                 +.107f*motion::reply(x,25.12f,4.44f,1.81f));
        s.shadow=pack(img,2.02f);
        q.instance("rhine",Identity,unit4,false);
        q.instance("hull",hullTransform(t,V{-1.65f,0,-4.03f},.96f));
        s.lens={19.4f,46,.157f,.002f};
        fallenLeaves(q,ZERO,1.81f,.106f,104,2.1f);
        petals(q,place,2.63f,531,-1.46f,1.31f,.76f,1);
        floatDust(q,760,3.04f,.029f,1.6f,964,place);
        s.fx.x=.42f*rise;s.fx.y=.69f*fade(30.8f,32,x);s.fx.w=.17f+.29f*v;
        s.edits.x=.21f*peak(v,.86f,.071f);
    }
}
