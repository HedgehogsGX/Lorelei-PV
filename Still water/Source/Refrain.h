#pragma once
namespace refrain {
// Under the boat, four short answers turn the same pendant. The camera
// chases its chain to the bottom of the frame, then looks up as it falls.
// The snare roll brings the two trails into one circle around the jewel.
inline void second(Shot&q){
    auto&s=q.s;
    float x=q.b-304.f,t=q.t;
    float u=drum::tempo(x,.721f);
    float tap=2.f*fract(.5f*x);
    float voice=fade(11.87f,13.29f,x);
    float spin=fade(7.76f,11.98f,x);
    float angle=.36f*sinf(1.127f*u+.37f)+1.38f*spin;
    float drop=.237f*u+.11f*u*u/(1.f+.364f*u);
    V p=V{.211f*sin(.663f*u),4.774f-drop,-.157f*cos(.57f*u)};
    auto m=phrase::rail(phrase::Pendant,u,x,{
        {0,  {-.98,2.86,-2.2,-.73}, {-.26,.36,.14,43.1}},
        {1.97,{ .26,2.37,-.51,.175}, {-.071,.15,.06,32.7}},
        {4, {1.33,1.53,.09,.561}, { .17,.24,.02,29.2}},
        {6.2,{2.43,2.54,-.27,-.227}, {-.13,.0,-.19,34.8}},
        {8, {3.64,3.23,-2.21,-.69}, { .0,.12,.0,37.1}},
        {10.3,{5.03,1.71,-3.36,.254}, { .05,.0,-.04,38.23}},
        {11.71,{6.09,1.13,-2.12,.741}, {.0,.0,.0,33.7}},
        {13, {6.72,1.06,-4.85,.13}, {0,0,0,46.2}},
        {16, {7.24,1.31,-7.33,-.17}, {0,0,0,43.8}}
    });
    m.aim.xyz+=p;
    phrase::follow(q,m,true,p);
    deepWater(q,.153f);
    s.sun=pack(norm(V{-.319f,.976f,.157f}),2.19f);
    s.sunRGB=pack(lerp(iceWhite,warmWhite,.496f+.287f*sin(u*1.583f)),.346f);
    s.shape.x=.94f;s.shape.y=1.67f;s.world.z=.93f;
    s.center=pack(p,.19f);
    s.shadow=pack(p,1.35f);
    s.lens={10.6f,34,.138f,.0036f};
    s.aim.w=.974f;
    s.air.w=.58f;
    s.fog.w=.183f;
    s.look.y=.00021f;
    q.instance("immersed",trs(V{.1f+.113f*x,6.34f,-1.08f},1.18f,1.31f+.018f*x,.041f,.058f));
    // The print continues drifting below the keel from the preceding view.
    V photo={.17f-.18f*x,1.934f-.13f*x,.293f+.21f*sinf(PI+x*.27f)};
    q.instance("card",trs(photo,3.89f,.243f+x*.213f,PI+.76f+.39f*sinf(t*2.17f),-.34f-sinf(t*2.13f)*.312f),V4{0,0,1.27f,1});
    V axis=norm(V{-.34f*cos(.867f*u),1,.323f*sin(1.11f*u)});
    V across=rotate3(norm(cross(axis,Z)),axis,angle);
    V front=cross(across,axis);
    float r=.617f;
    pearStone(q,p,axis,front,r,angle,iceWhite,true);
    V o=p+axis*(r*1.12f);
    // Alternate the orientation of successive links along the slack chain.
    for(int k=0;k<64;k++){
        float w=.113f*k;
        V dir=norm(lerp(axis,Y,fade(0,1.41f,w))+X*(.23f*sinf(2.f*w-.97f*u))+Z*(.18f*cosf(w-1.34f*u)));
        V a=rotate3(norm(cross(dir,front)),dir,k*PI*.5f+w*.41f);
        if(o.y<6.34f)q.g.ring(o,a*.037f,dir*.071f,.0097f,BRASS,gild,26,7);
        o+=dir*.108f;
    }
    airBells(q,V{0,.97f,0},5.17f,1169,1.04f,.87f);
    floatDust(q,1584,5.6f,.017f,.88f,613,V{0,1,0});
    for(int j=0;j<4;++j){
        float dt=x-2*j;
        if(dt<0||dt>4.27f)continue;
        V tint=j%2?V{.424,.699,1}:warmWhite;
        float lit=fade(.0f,.371f,dt)*fade(4.27f,1.13f,dt);
        float radius=.347f+1.181f*dt;
        V axis1=rotate3(X,Y,.671f*j+dt*.317f);
        V axis2=rotate3(Z,axis1,.294f*cosf(j+dt*.673f));
        V c=p+Y*(.09f+.413f*dt);
        q.g.ring(c,axis1*radius,axis2*radius,.0081f*lit,LAMP,tint*lit*1.93f,144,5);
        for(int i=0;i<106;i++){
            int k=i*347+j*9221;
            float a=(i+.14f*rnd(k))*tau/106;
            V pos=c+(axis1*cosf(a)+axis2*sinf(a))*(radius+.112f*signedR(k+7)*dt)+Y*dt*.314f*rnd(k+4);
            q.speck(pos,.012f+.041f*sq(rnd(k+3)),tint*(.56f+rnd(k+2))*lit,3);
        }
    }
    float R=1.14f+.326f*sinf(.919f*u)+.536f*spin;
    traces(q,p,R,1.17f*u+.91f*spin,.27f+.381f*sinf(u),.78f,.714f,.38f*u);
    if(x>=8){
        drum::splinters(q,p,X,Z,x-8,1.41f,489,1.27f,644,iceWhite,gild);
        corona(q,p+Y*.327f,X,Z,R*.891f,u*.411f,iceWhite,.774f*fade(8,8.78f,x),true,1);
    }
    float age=x<8?tap:x-8;
    drum::pressure(q,age,x<8?.791f:1.247f,x<4?1:-1,x<8?.471f:1.21f);
    s.fx.x+=.164f*pulse(age,3.62f)+.311f*peak(x,12.16f,.713f);
    s.fx.y=.344f*pulse(x,3.71f);
    s.edits.x=.319f*peak(x,5.56f,.197f)+.387f*peak(x,12.107f,.119f);
    s.print.y+=.647f*spin;
    s.aim.w*=1.f-.962f*voice;
    s.fx.z=1.f-.93f*fade(15.423f,15.969f,x);
    if(x>=12){
        float appear=fade(12.61f,13.27f,x);
        s.score={2,appear*fade(15.96f,15.411f,x),.569f-.269f*fade(12.86f,15.8f,x),.501f};
    }
}
// The halo fills with petals and successive ranks of enamel hour pins.
inline void third(Shot&q){
    State&s=q.s;
    float x=q.b-520,t=q.t;
    if(x<21){
        // A 21-beat phrase exits between the usual tempo anchors.
        float v=drum::tempo(x,.56f)-.56f*.152f*motion::gate(18.2f,21.f,x);
        auto m=phrase::rail(phrase::Silk,v,x,{
            {0,  {1.149,3.42,.06,.94},{0,0,0,33.7}},
            {2.51,{.461,8.78,1.23,.32},{.14,.07,.0,36.8}},
            {4.63,{-.037,10.91,2.16,-.087},{-.19,.27,0,36.2}},
            {7.16,{-.646,8.81,3.296,-.536},{-.126,.12,.17,33.81}},
            {8.47,{-.97,6.11,4.16,-.72},{-.442,-.081,.16,34.72}},
            {10.49,{-.414,4.81,2.893,.156},{-.61,.114,.351,40.3}},
            {12.1,{.17,7.41,.91,.641},{.236,.21,.37,39.4}},
            {14.1,{.916,10.137,-1.11,.243},{.78,-.171,.0,39.6}},
            {15.43,{1.237,6.37,.24,-.691},{.681,.291,.22,38.2}},
            {16.37,{1.05,4.59,1.316,-.876},{.217,.147,.4,39.71}},
            {18.24,{.038,11.61,.841,-.19},{0,.041,.0,35.8}},
            {21, {-.47,17.58,-.31,-.84},{0,0,0,36.99}}
        });
        phrase::follow(q,m);
        float silk=fade(6.846f,15.631f,v);
        float bloom=fade(13.681f,19.563f,v);
        float f=fade(0.f,8.3f,x);
        float press=0;
        for(int k=0;k<4;k++)press+=peak(x,8.11f+2*k,.236f);
        plainStudio(q,t*.73f,.346f-.2f*silk);
        s.fog=lerp(V4{.074,.032,.036,.097},V4{.004,.007,.021,.0131},silk);
        s.sun=pack(norm(lerp(V{-.58f,1,.27f},V{.976f,.817f,.613f},silk)),.964f+.453f*silk);
        s.sunRGB=lerp(V4{1,.679,.321,.31},V4{1,.797,.674,.764},silk);
        s.aim.w=.816f-.126f*silk+.16f*q.impact;
        s.lens={13,37,.143f,.0031f+.0011f*silk};
        s.air={.131f,.873f,.073f,.86f+.24f*silk};
        s.shadow=pack(ZERO,4.381f);
        s.center=pack(ZERO,.574f+.24f*silk);
        s.look={-.13f,.0008f,1.26f,0};
        float coil=fade(8.1f,14.17f,v)*(1.f-bloom);
        float aperture=.926f-.79f*f+.69f*silk-.23f*press;
        float r=1.61f+.446f*f-.943f*silk-.361f*bloom;
        float spin=.34f*t+.637f*fade(8,10,v)+.747f*fade(12,14,v);
        starDial(q,-Z*(.223f*silk),X,Y,r,spin,t*2.19f,aperture,13,1);
        corona(q,ZERO,X,Y,2.643f+1.227f*silk,t,lerp(ONE,gild,silk),.69f+.27f*press,true,1);
        if(x>6){
            // The flower begins to keep time, growing successive ranks
            // of tempered hour pins and a sapphire setting around its edge.
            float grow=fade(6,9.31f,v);
            auto music=score::read(q);
            float run=.097f*v+.216f*bloom+.051f*music.turn;
            float radius=2.117f+1.617f*silk;
            for(int j=0;j<48;j++){
                float rank=8.f+2*(j%4);
                float open=fade(rank-.196f,rank+1.36f,v);
                float a=tau*j/48+run;
                V d=upright(a),T=cross(Z,d);
                V axis=rotate3(d,T,.82f*coil+.53f*bloom);
                float length=grow*(.49f+.31f*open+.311f*(j%4==0)+.16f*music.bass);
                if(length<.017f)continue;
                V p=d*(radius-.213f)+Z*(.316f*cosf(4*a+t)-.716f*bloom);
                V o=p-axis*length;
                q.g.rod(p,o,.028f*grow,BRASS,gild,7,0,.631f);
                q.g.sphere(o,.061f*grow,PEARL,ONE,11,7);
                q.g.crystal(p,axis*(.227f*grow),T*(.137f*grow),cross(axis,T)*(.114f*grow),
                            j%4?SAPPHIRE:BRASS,j%4?ONE:gild,j,6);
            }
            q.g.ring(-Z*.361f,X*radius,Y*radius,.029f*grow,BRASS,gild,144,7);
            score::pins(q,-Z*.34f,X,Y,radius,run,gild,grow,48);
        }
        if(x>9)corona(q,-Z*.66f,X,Y,4.511f,-spin,pale,.446f*fade(9,15,x),false,0);
        float light=fade(13.7f,19.93f,x);
        seedLight(q,Z*(.911f-.18f*silk),.071f+.13f*sq(light),iceWhite,1.361f+3.417f*light);
        // The swirling petals continue behind the hour pins.
        petalTide(q,ZERO,2.79f+1.42f*f,t*2.391f,.49f+1.357f*f,1054,73,false);
        floatDust(q,891,6.34f,.029f,1.761f,183);
        s.fx.x=.17f*q.bar+.18f*sq(f)+.133f*press;
        s.fx.y=.048f*press;
        s.fx.w=.33f*sq(1-f);
        s.fx.z=fade(20.99f,20.277f,x);
        s.edits.x=.191f*q.impact+.47f*press+.529f*peak(x,13.62f,.256f);
        s.print.x=.261f*peak(x,1.16f,1.84f)-.476f*peak(x,12.13f,2.433f);
        s.print.y=.496f*press;
        float strength;
        float age=drum::lastStrike(x,{{0,1.18f},{.743f,.681f},{1.481f,.741f},{2.229f,.71f},
                  {2.99f,.901f},{3.49f,.633f},{4,1.114f},{4.74f,.743f},{5.471f,.785f},{6.238f,.743f},
                  {7,1.116f},{8,1.057f},{10,1.057f},{12,1.057f},{14,1.057f},{16,1.041f}},strength);
        drum::pressure(q,age,strength,sinf(x*.76f),.721f);
        drum::splinters(q,ZERO,X,Y,x,4.19f,536,1.236f,772,gild,ONE);
        drum::splinters(q,ZERO,X,Y,x-16,4.13f,533,1.42f,214,pale,gild);
    }else{
        float u=(x-21)/3;
        plainStudio(q,.51f,0);
        q.camera(Z*9.6f,ZERO,34.7f);
        s.world.w=14;
        s.air={0,0,0,0};
        s.look.y=0;
        float turn=powf(1.f-sat(1.89f*u),3.f);
        s.edits.w=turn;
        s.score={2,fade(.0f,.069f,u)*fade(.931f,.741f,u),.463f-.11f*u+.49f*turn,.503f};
        s.aim.w=.021f;
        s.fx.z=fade(.983f,.892f,u);
    }
}
}
