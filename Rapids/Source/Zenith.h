#pragma once
// A new route through the river observatory. The pendant breaks the
// surface, draws three meridians, and throws the hour across the water.
inline void meridian(Shot&q,float x){
    State&s=q.s;
    const auto music=score::read(q);
    bool second=x>=16;
    float y=second?x-16.f:x;
    float m=drum::tempo(y,second?.659f:.727f);
    float v=second?16.f+m:m;
    float open=fade(.41f,6.03f,v);
    float sky=fade(10.31f,23.16f,v);
    float release=fade(22.91f,31.61f,v);
    float wave=motion::reply(v,5.92f,4.24f,2.07f)-.77f*motion::reply(v,14.23f,3.61f,2.02f)
                +.82f*motion::reply(v,23.66f,4.93f,2.12f);
    float level=1.046f+2.78f*easeOut(v/7.43f)+.912f*sky+.247f*wave+.147f*sinf(v*.616f);
    V h=V{0,level,0};
    // The first pull is nearly axial. Cross the left bearing at a low
    // angle, float up to the crown and accelerate back towards the stone.
    auto p=second?phrase::rail(phrase::Zenith,m,y,{
        {0,  {-2.56,4.57,2.84,.418},{-.23,.13,.1,36.34}},
        {1.73,{-1.38,9.219,4.83,.881},{.13,.37,0,38.76}},
        {3.86,{3.37,10.52,7.96,.27},{.48,.087,-.21,39.94}},
        {6.13,{7.95,-.641,8.33,-.361},{.436,-.431,0,41.16}},
        {7.72,{4.19,-2.831,8.93,-.423},{.161,-.094,0,43.26}},
        {9.51,{-2.51,-3.387,12.51,.027},{-.53,.317,0,41.07}},
        {11.86,{-4.76,-1.273,14.746,.361},{-.49,.483,0,37.93}},
        {13.69,{-2.197,1.852,11.33,.753},{-.183,.171,0,35.71}},
        {16, {1.19,1.34,4.19,.367},{.064,-.129,.1,39.21}}
    }):phrase::rail(phrase::Meridian,m,y,{
        {0,  {-1.071,.439,3.84,-.805},{.01,-.13,.01,32.19}},
        {1.52,{-1.764,-.819,7.68,-.369},{-.211,-.24,0,37.57}},
        {3.95,{1.89,-2.51,12.72,.096},{.371,-.611,0,39.78}},
        {6.31,{5.263,-.947,11.37,.317},{.433,.39,-.16,38.67}},
        {7.86,{6.13,2.39,7.44,-.176},{.312,.671,.02,36.37}},
        {9.71,{2.51,4.57,6.94,-.691},{-.13,.461,.03,34.36}},
        {12.39,{-4.35,2.11,9.21,-.263},{-.74,-.241,0,36.58}},
        {14.53,{-6.61,-1.813,8.72,.019},{-.81,-.11,0,37.51}},
        {16, {-4.22,-1.56,4.39,.418},{-.207,.061,0,36.34}}
    });
    p.eye.xyz+=h;p.aim.xyz+=h;
    phrase::follow(q,p,false);
    aerialLight(q,.826f-.133f*release,.48f+.27f*release,.071f+.396f*release);
    s.world.z=.716f;s.shape.z=.129f+.871f*sky;
    s.shape.w=q.t*.37f;
    s.sun=pack(norm(lerp(V{-.61f,.651f,.57f},V{.63f,.823f,.417f},sky)),1.79f+.314f*sky);
    s.sunRGB=lerp(V4{.839,.836,1,.413},V4{1,.829,.627,.51},sky);
    s.fog=lerp(V4{.004,.017,.064,.037},V4{.217,.326,.52,.014},sky);
    s.air=lerp(V4{.417,.892,.25,.79},V4{.071,1,.29,.846},sky);
    s.lens={10.4f-4.17f*open+.76f*wave,31,.137f-.032f*sky,.0017f+.0014f*music.accent};
    s.center=pack(h,.921f-.523f*sky);
    s.world.x=2.61f-1.61f*sky;
    s.shadow=pack(h,8.314f);
    s.aim.w=.766f-.131f*sky+.034f*music.bass;
    s.print.w=.141f*sky;
    rotunda(q,19.76f,.262f,12,2);
    q.instance("rhine",Identity,unit4,false);
    // A suspended waterline with concentric brass settings. The contact
    // ring expands on the actual low attacks while the crystal floats up.
    for(int j=0;j<4;j++){
        float r=2.54f+j*.64f+.114f*sinf(.391f*v+j);
        float w=fade(3.24f,.37f,level-1.f);
        q.g.ring(Y*(.133f+.063f*sinf(.691f*v+j)),X*r,Z*r,.022f,j%2?BRASS:LAMP,
            j%2?gild:iceWhite*(.53f+.63f*music.beat+.83f*w),144,6);
    }
    if(v>10.f){
        // The camera discovers a whole compass under the water.
        // Its remote points keep the fast counterturn easy to follow.
        float lift=fade(10.13f,16.f,v);
        float r=lift*5.87f;
        V o=Y*.134f;
        if(r>.031f){
            float az=-.117f*v-.023f*music.turn;
            for(float k:{1.013f,1.07f,1.29f})
                q.g.ring(o,X*(k*r),Z*(k*r),.0161f*lift,LAMP,(k>1.1f?gild:iceWhite)*(.41f+.176f*music.air),176,5);
            for(int j=0;j<96;j++){
                float angle=az+tau*j/96;
                V d=circle(angle),e=cross(d,Y);
                bool major=j%12==0;
                float span=major?.281f:(j%3==0?.136f:.041f);
                q.g.rod(o+r*d*1.076f,o+r*d*(1.076f+span),r*(major?.0051f:.0031f),LAMP,
                        (major?gild:iceWhite)*(.69f+.213f*music.air),6,0,.24f);
                if(major){
                    V p=o+d*r*(j%24==0?1.669f:1.419f);
                    for(float s:{-1.f,1.f}){
                        V point=o+r*(d*.766f+e*(.141f*s));
                        q.g.rod(point,p,.019f*lift,LAMP,gild*.98f,6,0,.24f);
                        q.g.rod(point,o+.39f*r*d,.016f*lift,LAMP,gild*.74f,6,0,.14f);
                    }
                    seedLight(q,p,.051f*lift,iceWhite,1.486f+.794f*music.beat);
                }
            }
            score::pins(q,o,X,Z,1.29f*r,-az+PI*.5f,warmWhite,.97f*lift);
        }
    }
    float expansion=.653f+.347f*open;
    observatory::instrument(q,h,expansion,v+.147f*wave,.41f+.59f*open,1.25f);
    // A line of light curves up from the surface to the jewelled pivots.
    // Keep the centre clear. The stroke follows the upper register.
    float gain=.63f+.31f*music.air+.317f*music.accent;
    for(int j=0;j<2;j++){
        float a0=j*PI+.716f*v+.49f*wave+.053f*music.turn;
        auto line=[&](float u){
            float a=a0-6.72f*u;
            float height=level+.93f*sinf(.846f*v-.387f*j);
            float radius=3.8f+.516f*u+.36f*sinf(2.41f*a+.47f*v);
            return circle(a)*radius+Y*(height*(1.-u)+.041f);
        };
        V color=j==0?warmWhite:iceWhite;
        q.g.tube(181,5,line,.0136f,j?ICE:LAMP,color*gain*2.714f,0,.047f);
        seedLight(q,line(0),.041f+.028f*music.bright,color,4.71f*gain);
    }
    if(v<7.73f){
        burst(q,h,ramp(.04f,7.67f,v),7.31f,391,1.21f*fade(7.71f,5.67f,v),1.03f,36,1);
        drum::splinters(q,h,X,Y,x,4.163f,438,1.21f,460,gild,pale);
    }
    if(second){
        drum::splinters(q,h,X,Y,y,5.379f,369,1.267f,721,pale,gild);
        drum::splinters(q,h,X,Y,y-8.13f,5.873f,583,1.364f,394,gild,pale);
    }
    floatDust(q,1140,9.41f,.041f,1.26f+.41f*music.air,346,h);
    s.fx.x=.049f+.067f*music.bass+.183f*fade(14.51f,16.f,y);
    s.edits.y=.143f+.091f*music.accent;
    s.fx.y=.189f*pulse(x,8.17f)+.219f*fade(31.41f,32.f,x);
    s.print.x=-.19f*peak(x,2.16f,.43f)+.21f*music.bright;
    drum::pressure(q,music.age,music.gain,second?-1.f:1.f,.399f+.109f*release);
}
inline void passageOfTheSun(Shot&q,float x){
    // A cut on the highlight of the stone to its reflection. Skim the
    // gunwale, reveal the river horizon, then race towards the first bay.
    auto music=score::read(q);
    float m=drum::tempo(x,.497f),u=fade(2.16f,12.1f,m);
    float pull=fade(10.11f,16.f,m);
    State&s=q.s;
    V lock=applyP(hullTransform(q.t,ZERO,.013f),hullPoint(.21f,1,1)+Y*.12f);
    auto p=phrase::rail(phrase::Daylight,m,x,{
        {0,   {1.13,.647,.651,.367},{.699,.51,.501,28.76}},
        {1.71,{1.39,.98,2.73,.014},{.413,.347,.31,37.81}},
        {3.93,{-1.123,1.38,4.71,-.263},{.04,.71,-1.51,39.16}},
        {6.24,{-1.536,.51,6.91,-.147},{.39,1.367,-4.36,36.17}},
        {8.36,{2.236,.764,5.14,.261},{.49,2.357,-7.46,36.91}},
        {10.24,{3.69,2.14,2.61,.393},{.61,3.113,-9.37,39.67}},
        {12.83,{1.671,3.57,-2.19,.147},{-.11,4.21,-13.17,41.13}},
        {14.31,{-1.41,4.77,-6.67,.671},{-.23,4.137,-15.31,44.77}},
        {16, {-.316,5.14,-11.97,.436},{.12,4.174,-17.71,51.76}}
    });
    // The oarlock is only a few centimetres across. Stay on a short
    // circular arc until the lens clears it instead of interpolating two
    // world positions through the pivot and whipping the sightline.
    float arc=motion::gate(.18f,1.92f,x);
    V macro=lock+circle(1.201f-.573f*x)*(.47f+.341f*x+.449f*x*x)+Y*(.147f+.17f*x);
    p.eye.xyz=lerp(macro,p.eye.xyz,arc);
    p.aim.xyz=lerp(lock,p.aim.xyz,motion::gate(.12f,2.13f,x));
    phrase::follow(q,p,false);
    exterior(q,.074f+.139f*u,2.938f+.247f*u,.773f);
    s.sun=pack(norm(lerp(V{.471f,.546f,.812f},V{-.671f,.527f,.547f},u)),1.983f);
    s.sunRGB=lerp(V4{1,.653,.327,.474},V4{1,.843,.656,.439},u);
    s.lens={9.27f-4.62f*u,32,.137f,.00143f+.00067f*music.accent};
    s.air.x=.067f;s.air.w=.916f;
    s.fog.w=.0097f;s.water.z=.519f;
    s.aim.w=.801f-.149f*u+.041f*music.beat;
    s.print.w=.176f;
    skiff(q,ZERO,.013f,true,true);
    seedLight(q,lock+X*.011f,.016f,iceWhite,fade(1.576f,.007f,x)*4.117f);
    s.lens.x+=11.f*fade(2.313f,.291f,x);
    V h=V{.066f,4.24f+.241f*sinf(x*.621f),-17.71f};
    q.instance("arch",trs(V{0,-.31f,-19.63f},1.17f));
    for(float sign:{-1.f,1.f}){
        q.instance("arch",trs(V{sign*11.79f,-.31f,-17.932f},1.17f,sign*.29f));
        V end=V{sign*4.971f,6.796f,-18.971f};
        flag(q,end,X*1.21f,-4.31f*Y,q.t,sign>0?V{.279f,.024f,.019f}:V{.011,.083,.149},sign*.69f);
    }
    observatory::instrument(q,h,1.073f,32.f+m,.729f,1.036f);
    score::pins(q,h,X,Y,4.01f,0,gild,.921f);
    for(int k=0;k<2;k++){
        auto light=[&](float f){
            float j=.061f+u*.911f-.403f*f+.069f*music.turn;
            float a=3.176f*j+k*PI+1.97f*m-4.39f*f;
            float r=.861f+1.73f*u+.531f*sinf(f*4.7f);
            return V{r*cosf(a),.157f+u*1.963f+(.16f+.714f*u)*sinf(a),-1.416f-15.79f*u+6.11f*f};
        };
        if(x>1.74f){
            float g=fade(1.74f,4.26f,x);
            q.g.tube(83,5,light,.017f*g,k?ICE:LAMP,(k?iceWhite:warmWhite)*(2.17f+.74f*music.air),0,.073f);
            seedLight(q,light(0),.041f*g,k?iceWhite:warmWhite,3.31f+3.91f*music.accent);
        }
    }
    drum::splinters(q,h,X,Y,x-8,8.16f,346,1.231f,36,gild,iceWhite);
    floatDust(q,759,10.491f,.031f,1.314f,421,p.aim.xyz);
    s.fx.y=.197f*pulse(x,4.61f);
    s.fx.x=.036f*music.beat+.21f*sq(pull);
    s.edits.y=.171f;
    drum::pressure(q,music.age,music.gain,1.f,.229f+.2f*u);
}

inline void skyBridge(Shot&q,float x){
    float m=motion::cadence(drum::tempo(x,.764f),{{4,3.78,3.19,.22},{8.12,1.55,2.13,.17},{12.1,1.85,2.96,.193}});
    // One uninterrupted flight over the bay. Keep the velocities at both cuts.
    m+=.74f*(x-m)*motion::gate(0,2.6f,min(x,16.f-x));
    float u=ramp(0,16,m),t=q.t;
    State&s=q.s;
    float speed=fade(6.97f,15.43f,m),pull=fade(11.427f,16.f,x);
    // Start five bays farther out, then cross the same last dial.
    float z=38.03f-(4.079f*m+.073f*m*m)-6.146f*pull;
    float h=2.17f+2.241f*(.5f+.5f*sinf(m*.71f-1.63f))+2.063f*speed;
    V goal=V{0,6.379f,-56.64f};
    V eye=lerp(V{2.134f*sinf(.617f*m-.604f),h-.841f,z},V{0,goal.y,z},pull);
    V target=lerp(V{1.349f*sinf(.617f*m+.316f),h+.83f,z-8.141f},V{0,goal.y,z-8.141f},pull);
    float roll=.753f*cosf(m*.511f)-.317f+.217f*u+1.039f*speed;
    roll=lerp(roll,-.123f,pull)-.211f*peak(x,4.213f,1.541f)
        +motion::slope(x,2.24f,-.2575f)+motion::slope(x-16,2.81f,.241f)
        +.037f*motion::reply(x,8.23f,4.49f,1.46f);
    q.camera(eye,target,51.76f+8.41f*speed-4.31f*pull,roll);
    aerialLight(q,.29f+.39f*u,.78f,.61f);
    s.sun=pack(norm(V{.47f,.71f,.31f}),1.74f);
    s.world.z=.677f;
    s.fog.w=.0118f;s.lens={4.81f,27,.142f,.00233f};
    s.aim.w=.603f+.069f*q.kick;
    s.water.z=.64f;
    s.edits.w=.071f;
    for(int j=0;j<16;j++){
        float Z0=4.03f-(j-5)*5.96f;
        if(Z0>z+1.861f)continue;
        V p=V{0,0,Z0};
        q.instance("arch",trs(p));
        for(float side:{1.f,-1.f}){
            V o=p+X*(4.734f*side);
            V shade=side<0?V{.329,.016,.063}:V{.014,.127,.287};
            if(j%2==0)flag(q,o+Y*6.046f+Z*.62f,X*1.093f,-Y*(3.71f+.36f*rnd(j+1)),t,shade,j*3.13f+side);
            for(float y:{.81f,1.46f}){
                q.g.rod(o+Y*y,o+Y*y-Z*5.96f,.043f,BRASS,gild,7);
                q.g.rod(o+Y*(y+.14f),o+Y*(y+.14f)-Z*5.96f,.012f,LAMP,gild*1.72f,5);
            }
        }
        if(j%3==1)corona(q,p+Y*5.11f,X,Y,4.116f,t,pale,.97f,true);
    }
    // At the ascending run the orbits tighten on the escapement. Two
    // banks of reeds answer the individually measured notes.
    current(q,lerp(target-X*.14f,goal,pull),t*3.67f+pull*4.991f,1.44f,
            2.02f-.81f*speed-.89f*pull,14.47f,1.29f-.76f*speed-.39f*pull,1.31f-.741f*pull);
    starDial(q,goal,X,Y,5.61f,-t*.73f+1.73f*sq(pull),q.b*.27f,.67f+.2f*q.kick+.11f*pull,20,0);
    floatDust(q,1640,14.731,.041,1.47,643,target);
    if(x>10)burst(q,goal,ramp(10,16,x),8.141f,316,1.46f,1.061f,78,1);
    const auto music=score::read(q);
    constexpr int count=int(size(score::run));
    for(int j=0;j<count*2;j++){
        float d=(q.t*60.f-score::run[j/2]+.72f)*215.f/3600.f;
        if(d<0)continue;
        float light=fade(0,.093f,d),peakLight=peak(d,.091f,.217f);
        float a=tau*(j/2)/float(2*count)+(j%2)*PI-1.617f-t*.23f-1.12f*pull;
        V dir=upright(a),T=cross(Z,dir);
        V pos=goal+dir*(4.186f+.41f*light)+Z*(.42f+.467f*peakLight);
        float len=(.71f+1.013f*peakLight)*light;
        V c=j%2?s.accent.xyz:s.second.xyz;
        if(len<.002f)continue;
        q.g.crystal(pos,dir*len,T*.12f*light,Z*.109f*light,j%4?SILVER:BRASS,pale,1,6);
        q.g.rod(pos,pos-dir*len*1.661f,.014f*light,LAMP,c*4.13f,5,0,.08f);
        seedLight(q,pos-dir*len*1.667f,.061f*light,c,2.47f+7.31f*peakLight);
    }
    float power,hit=drum::lastStrike(x,{{0,1.172f},{1,.479f},{2,.536f},{3,.583f},
        {4,1.114f},{6,.54f},{8,1.061f},{9.417f,.593f},{10.333f,.654f},{11.667f,.614f},{12,.764f}},power);
    s.fx.x=.071f+.076f*q.kick+.257f*speed+.241f*sq(pull);
    s.fx.w=.141f*sq(1-u);
    s.fx.y=.14f*pulse(x,7.61f)+.246f*fade(15.74f,16,x);
    s.print.w=.176f+.02f*q.p;
    s.print.y=.69f*pull;
    s.edits.x=.257f*q.impact*speed*(1.f-pull);s.edits.y=.141f+.13f*q.impact;
    drum::pressure(q,hit,power,x<4?-1.f:1.f,x<4?.651f:.371f);
    if(x>12.f){
        s.aim.w*=1.f+.037f*music.run;
        s.lens.w+=.0013f*music.run;
    }
}
