#pragma once
// A pair of rising melodic runs passes back into the stair hall. The
// camera climbs at the pitch of the stair and the treads open below it.
inline void ivoryStair(Shot&q,float theta,float lift,float volume,float twirl,float opening,bool solar=false){
    Mesh&g=q.g;
    for(int j=-68;j<153;j++){
        float phi=(j+lift)*tau/78.f;
        float a=phi+theta;
        V d=circle(a),T=cross(Y,d);
        float y=phi*8.81f/tau;
        float r=5.02f+opening*(.37f+.43f*sinf(a*4.f+q.t*.3f));
        float cl=powf(.5f+.5f*cosf(PI*.25f*q.b-3.3f*phi),7);
        float f=volume*cl;
        V pos=d*r+Y*(y+f*.043f+.34f*opening*signedR(350+j));
        float twist=twirl*(.36f+.36f*sinf(phi*3+.11f*q.b))+.56f*opening*signedR(j+371);
        V A=rotate3(T,d,twist),B=cross(d,A);
        V D=rotate3(d,A,opening*.78f*signedR(j+6162));
        B=cross(D,A);
        V core=solar?bone:lerp(gild,pale,.316f);
        float scale=1+.071f*sinf(q.b*.42f+phi*2.41f);
        V w=A*.153f,h=B*.038f,l=D*(.713f*scale);
        g.bevel(pos,w,h,l,.018f,solar?IVORY:ENAMEL,core*(.547f+.29f*f),BRASS,gild*.46f);
        g.box(pos-h*1.14f,A*.141f,B*.0081f,l*.967f,VOIDMETAL,vc(.651f));
        for(float side:{1.f,-1.f}){
            V p=pos+l*side;
            g.box(p-D*(.089f*side)+h*1.062f,A*.13f,B*.0031f,D*.0121f,BRASS,gild*.61f);
            g.box(p+D*.0014f*side,A*.112f,B*.0071f,D*.0026f,LAMP,gild*(.31f+3.72f*f));
            if(j%7==0){
                V o=pos+l*side*.689f;
                float len=.38f+.47f*rnd(j+18);
                g.rod(o,o-Y*len,.0031f,BRASS,gild,5);
                g.crystal(o-Y*len,T*.036f,Y*.081f,d*.036f,PRISM,iceWhite,j,6);
                if(f>.21f)q.speck(o-Y*len,.169f,gild*1.4f*f,1);
            }
        }
    }
}
inline void helices(Shot&q,float yaw,float t,float strength){
    auto&g=q.g;
    for(int j=0;j<2;j++){
        float dir=j?1:-1;
        auto path=[&](float v){
            float u=t*1.064f+.81f*j-.73f*v;
            float phase=yaw+.94f-.82f*v+.176f*sinf(5.2f*u)*dir;
            V center=circle(phase)*4.982f+Y*(phase*8.81f/tau+1.02f);
            return center+circle(phase)*(cosf(u*5.2f)*dir*.41f)+Y*.43f*sinf(u*5.2f)*dir;
        };
        V col=j?q.s.second.xyz:q.s.accent.xyz;
        seedLight(q,path(0),.041f,col,6.67f*strength);
        g.tube(129,7,path,.014f,j?ICE:FIRE,vc(3.71f*strength),0,.03f);
        for(int k=0;k<6;k++)g.tube(78,5,[&](float v){
            V p=path(v);
            return p+circle(yaw)*(.106f*v*sinf(v*4+t*5+k))+.11f*v*Y*cosf(v*5.7f-t*6+k);
        },.00361f,j?ICE:FIRE,vc(1.69f*strength),0,.04f);
        for(int i=0;i<154;i++){
            int k=i*47+64;
            float u=fract(rnd(k)+t*.47f);
            V p=path(u)+ball(k+1)*(.02f+.31f*u);
            q.speck(p,.029f*(1-u),col*strength*(1.513f-.986f*u));
        }
    }
}
inline void modulate(Shot&q,float x){
    State&s=q.s;
    float t=q.t,b=q.b,u=ramp(0,32,x);
    // Parameterise the camera by the actual pitch of the stair. The
    // second line dips outside the handrail and climbs back over it.
    // Both lights and lens follow the same helix for all 32 beats.
    float v=drum::tempo(x,.487f);
    auto m=phrase::rail(phrase::Stair,v,x,{
        // azimuth, radius, clearance, bank / lead, look radius, height, field
        { 0, {-3.08,19.61, .71,-.65},{1.03,.02,4.32,34.3}},
        { 3, {-1.86,13.41,1.83,-.16},{.91,.11,2.89,36.3}},
        { 5.6,{-1.33,9.42,2.51,.449},{.94,1.39,2.19,43.7}},
        { 8, {-.82,5.19,1.19,.257},{.994,4.71,2.17,57.6}},
        {11.2,{.54,4.63,.87,-.087},{.96,4.31,2.16,59.5}},
        {14.4,{2.22,5.41,1.28,.556},{1.03,4.64,2.31,57.1}},
        {16.9,{3.61,7.96,-.79,.071},{.81,4.12,1.51,44.3}},
        {18.4,{4.28,7.06,.77,-.531},{1.04,4.38,2.17,46.8}},
        {20.1,{5.11,4.81,1.31,-.349},{1.09,4.26,2.28,58.9}},
        {22.7,{6.56,4.94,.871,.116},{1.03,4.61,2.24,60.1}},
        {24, {7.23,5.81,1.81,.061},{.84,3.67,1.79,51.24}},
        {26.7,{8.19,9.54,2.61,-.694},{.51,.61,-2.67,35.86}},
        // Through the white dissolve, land on the opening angle of the eye.
        {29, {9.03,6.78,-1.08,.038},{.27,.13,-3.93,37.6}},
        {32, {10.39,2.247,-6.069,.263f/.63f},{.11,.03,-5.96,41.16}}
    });
    float rise=m.eye.x,h=rise*8.81f/tau;
    V eye=circle(rise)*m.eye.y+Y*(h+m.eye.z);
    V aim=circle(rise+m.aim.x)*m.aim.y+Y*(h+m.aim.z);
    q.camera(eye,aim,m.aim.w,m.eye.w);
    float chase=fade(4.21f,8.71f,v)*fade(26.39f,23.33f,v);
    float shatter=fade(25.11f,31.94f,v);
    float bridge=8.61f*fade(7.29f,24.71f,v);
    float split=1.37f*fade(23.31f,32.f,v);
    float height=.484f-.311f*chase+1.84f*shatter;
    V O=Y*bridge;
    plainStudio(q,t*.71f,.214f);
    s.lens={8.6f,24,.147f,.0021f+.0021f*q.kick};
    s.fog={.031,.019,.016,.036};
    s.world.x=2.1f;
    s.sun=pack(norm(V{-.37f,.56f,.61f}),1.114f+.429f*q.kick);
    s.sunRGB={1,.731,.39,.47f};
    s.air={.461f,1,.14f,.81f+.14f*q.kick};s.center=pack(O,.471f);
    s.aim.w=.786f+.164f*q.kick;
    s.accent={1,.041,.042,1.061f};s.second={.121,.541,1,1};
    q.instance("lanterns",trs(Y*3.4f,1.08f,.163f));
    q.instance("halls",trs(Y*3.71f,1.09f,.14f));
    ivoryStair(q,0,0,.87f+.126f*q.impact,height,split);
    float spin=.416f-.14f*v+1.179f*fade(6.39f,24.f,v)*(rise+1.37f)-4.41f*shatter;
    float intrusion=peak(v,7.69f,1.24f)+shatter;
    float gain=.762f-.381f*shatter-.376f*chase;
    floodedColumn(q,bridge,1.147f-.273f*shatter,spin,t*.291f,
                  .037f+.261f*intrusion+1.314f*shatter,.061f+.311f*intrusion+.867f*shatter,gain);
    s.center=pack(O,.641f);
    s.lens.z=.109f+.038f*chase;
    s.fog=lerp(V4{.013f,.011f,.02f,.014f},s.fog,chase);
    s.aim.w=(.752f+.113f*q.kick)+(.034f+.051f*q.kick)*chase;
    s.print.x=.107f*(1.f-chase);
    for(int j=0;j<3;j++){
        V p=Y*(bridge+(j-1)*3.94f);
        V r=ry(X,spin+.366f*j);
        corona(q,p,r,cross(r,Y),2.64f+.471f*j,.389f*t+j,gild,(.43f+shatter*.344f)*(1.f-.76f*chase),false);
    }
    helices(q,rise,t,.05f+.95f*chase);
    s.lens.x=8.6f-3.91f*chase;
    traces(q,O,3.43f-.75f*split,t*2.51f,.41f+.19f*sinf(t),1.27f-1.176f*chase,.84f,t*.63f);
    s.fx.x=.147f*chase+(.29f-.204f*chase)*q.bar+.55f*fade(29.7f,31.97f,x);
    floatDust(q,1670,9.67f,.038f,1.47f,571,O);
    s.edits.y=.21f+.323f*q.kick;
    s.fx.y=.341f*pulse(x,12.36f)+1.14f*fade(31.314f,31.993f,x);
    s.fx.w=.23f*fade(21.54f,32,x);
    s.edits.x=.23f*q.impact*fade(24,32,x);
    if(x>=24){
        burst(q,O,(x-24)*.125f,5.371f,384,.61f,1.421f,35,1);
        drum::splinters(q,O,X,Y,x-27.91f,4.817f,633,1.471f,68,gild,iceWhite);
        s.print.y=.861f*sq(shatter);
    }
    if(x<4)drum::splinters(q,O,X,Y,x,6.17f,736,1.413f,673,gild,iceWhite);
    float d=fmodf(x,16.f);
    float strength;
    float age=drum::lastStrike(d,{{0,1.093f},{1,.486f},{2,.63f},{3,.471f},
        {4.13f,.791f},{4.711f,.486f},{5.28f,.57f},{5.77f,.58f},{6.19f,.61f},
        {6.74f,.583f},{7.19f,.783f},{7.64f,.543f},{8,1.139f},{9,.636f},{10,.816f},
        {11,.517f},{12,.976f},{13,.793f},{14,.89f},{15,.89f}},strength);
    strength*=1.f-.227f*chase;
    drum::pressure(q,age,strength,x<16?1:-1,strength>.89f?.817f:.23f);
    if(x<24)drum::pickup(q,8.f-fmodf(x,8.f),.341f);
}
