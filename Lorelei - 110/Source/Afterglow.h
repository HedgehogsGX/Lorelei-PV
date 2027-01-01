#pragma once
namespace afterglow {
// The prelude has its own pickup, then a bell break outside the dance grid.
// Set time drives the surfaces. The audio always comes from clockF.
constexpr float piano=14.494f, quarter=60.f/215.f;
inline float pre(float b){return piano+b*quarter;}
inline void set(Shot& q,float beat,float seconds){
    q.t=q.s.frame.z=seconds;
    q.b=q.s.frame.w=beat;
    q.p=expf(-fract(beat)*5);q.bar=expf(-fract(beat/4)*11);
}
// Seed heads bend from a fixed root. Swing lags behind the gust at the tip.
inline void seedHeads(Shot&q,float x){
    Mesh &g=q.g;
    for(int j=0;j<145;j++){
        int k=j*57+15;
        V foot={1.93f*signedR(k),-1.28f,1.25f*signedR(k+4)-.3f};
        float h=1.06f+.76f*rnd(k+1),wind=.18f+.23f*rnd(k+3);
        V hue=lerp(V{.28,.069,.008},V{1,.76,.31},rnd(k+11));
        auto stalk=[&](float u){
            float breeze=.12f*sinf(x*.73f+foot.z*.851f+foot.x-1.21f*u)+.14f*fade(10,16,x);
            return foot+Y*(u*h-.067f*u*u)+X*(wind+breeze)*u*u+Z*(u*.18f*signedR(k+15));
        };
        g.tube(11,4,stalk,.0041f,STEM,hue*.68f,0,.33f);
        V side=norm(circle(tau*rnd(k+14)));
        for(int m=0;m<12;m++){
            float y=.868f+.011f*m;
            V p=stalk(y),v=stalk(y+.019f)-p;
            float w=.0051f+.0024f*sq(sinf(m*.32f));
            V d=side*((m%2?1:-1)*w*1.22f);
            g.ellipsoid(p+d,X*w,v*.71f+d,Z*w,LEAF,hue,5,4,1.3f);
            if(j%3==0)g.rod(p+d,p+v*1.88f+2.83f*d,.00086f,STEM,hue,4);
        }
    }
}
inline void meadow(Shot&q,float x){
    auto&s=q.s;
    exterior(q,.37f,3.25f,.781f);
    s.sun=pack(norm(V{-.27f,.29f,-1}),2.39f);
    s.sunRGB={1,.841,.659,.497};
    s.shadow={.17f,0,.11f,1.38f};
    s.water={};s.fog={.53,.34,.21,.065};
    float drift=travel::step(.41f,5.98f,12.1f,x);
    float gust=travel::step(11.2f,15.4f,16.91f,x);
    V eye=V{-.49f,-.014f,2.41f}+V{.374f,.123f,-.36f}*drift+V{.126f,.04f,-.34f}*gust;
    V aim={.117f,.147f+.094f*drift,.14f};
    q.camera(eye,aim,25.37f);
    q.instance("rhine",Identity,unit4,false);
    q.instance("blades",trs(V{0,-.296f,-1.27f},1.19f,.06f),unit4,false);
    q.instance("reeds",trs(V{-.29f,-.105f,-1.52f},1.04f,.14f),unit4,false);
    q.foreground("blades",trs(V{-.052f,-.106f,1.09f},.36f,.036f,-.01f,.131f));
    seedHeads(q,x);
    floatDust(q,481,1.88f,.007f,.641f,597,aim);
    s.look={.09,.002,.98,19.6f};
    s.lens.z=.14f;
    rack(q,V{0,.117f,-.28f+.91f*fade(3,12,x)},38,39);
    s.fx.w=.109f+.148f*fade(12,16,x);
    s.fx.y=.294f*pulse(x,2.17f);
}
inline void beginning(Shot&q,float take=-1.f){
    float t=q.clockF,view=take<0?t:take;
    float k=(t-piano)/quarter;
    auto&s=q.s;
    if(view<piano){
        set(q,lerp(-5.49f,15.98f,sat(t/13.61f)),t);
        q.t=t*.367f;
        waterline::surface(q,-5.49f,16,true);
        float gleam=motion::arch(t,1.63f,7.96f,12.93f);
        s.fx.z=fade(.32f,2.53f,t)*fade(13.34f,11.35f,t);
        s.aim.w*=.83f+.25f*gleam;
        s.up.w+=.11f*(1-travel::step(2.34f,6.59f,10.11f,t));
        s.fx.w=.051f*gleam;
    }else if(view<pre(16)){
        set(q,16+clamp(k,0.f,15.999f),t);
        q.t=.433f*t;
        exterior(q,.155f,3.02f,.81f);
        skiff(q,ZERO,0,true,true,.59f);
        M boat=hullTransform(q.t,ZERO,0,.59f);
        float drift=travel::step(2.5f,8.04f,14.92f,k);
        V target={.034f,.335f,.009f};
        V eye=target+circle(1.06f-.09f*drift)*(1.186f-.192f*drift)+Y*(.472f-.073f*drift);
        prelude::mounted(q,boat,eye,target,25.3f);
        rack(q,applyP(boat,target),23.f,41.f);
        s.shadow=pack(V{0,.3,0},.84f);
        s.look={.207f,.003f,.89f,0};s.lens.z=.119f;
        s.fx.w=.032f+.063f*drift;
        s.sunRGB={1,.829,.692,.716f};
        s.fx.z=fade(piano,piano+.64f,t);
    }else if(view<pre(24)){
        set(q,16+(k-16)*2,t);
        q.t=.433f*t;
        prelude::postcard(q);
        s.sunRGB={1,.83,.728,.61f};
        s.aim.w=.92f;
        s.fx.w=.084f;
    }else if(view<pre(32)){
        set(q,32+(k-24),t);
        q.t=.433f*t;
        waterline::card(q,true);
        s.fx.w+=.26f*fade(29,32,k);
        s.fx.y=.359f*sq(fade(30.6f,32,k));
    }else if(view<pre(48)){
        set(q,30.51f,t);
        meadow(q,k-32);
        s.stock.z=.66f*peak(k,34.08f,1.51f)+.38f*peak(k,38.23f,1.09f)
          -.394f*peak(k,41.47f,2.07f)+.51f*peak(k,45.8f,1.37f);
        s.fx.y+=.163f*peak(k,37.92f,1.27f)+.113f*peak(k,45.71f,1.41f);
    }else if(view<pre(64)){
        float x=clamp((k-48)*.5f,0.f,7.999f);
        set(q,40.f+x,t);
        lookUp(q);
        s.aim.w*=.798f;s.look.y=.008f;s.lens.z=.133f;s.accent.w=.57f;
        s.fx.w=.137f+.126f*peak(x,1,.875f);
        s.look.x=-.41f+.61f*fade(.3f,6.f,x);
        s.stock.z=-.784f*peak(k,49.56f,2.06f)+.81f*peak(k,54.38f,2.49f)
          -.312f*peak(k,57.92f,1.71f)+.48f*peak(k,63.61f,1.51f);
    }else if(view<pre(88)){
        set(q,48+clamp((k-64)*(2.f/3),0.f,15.999f),t);
        q.t=t*.49f;
        waterline::surface(q,48,64,false);
        s.stock.z=-.58f*peak(k,67.67f,1.14f)-.42f*peak(k,72.38f,1.24f)
          +.71f*peak(k,80.03f,1.79f)-.418f*peak(k,87.48f,1.438f);
    }else if(view<41.236f){
        float x=2*(k-88);
        set(q,80+x,t);
        exterior(q,.125f,3.27f,.847f);
        s.water.z=.29f;
        V sheet={.346f-.026f*x,.014f,.32f-.018f*x};
        V p=floatingSheet(q,3.31f,-.23f-.023f*x,0,sheet,true);
        float settle=travel::step(1.38f,7.98f,14.11f,x);
        V eye=V{-.32f,1.33f,1.776f}+V{.296f,.377f,-.81f}*settle;
        q.camera(eye,V{.064f,.01f,.13f}-.09f*Z*settle,39.6f);
        rack(q,p,18.3f,41);
        s.sunRGB={1,.814,.59,.415};
        s.shadow=pack(p,1.69f);
        s.fx.w=.12f+.126f*fade(12,16,x);
        s.lens.z=.17f;
        fallenLeaves(q,sheet,1.31f,.096f,49);
        s.stock.z=-.514f*peak(k,88.08f,.98f)+.96f*peak(k,89.89f,1.47f);
        s.fx.y=.317f*peak(k,88.28f,.74f);
    }else{
        float x=sat((t-41.236f)/(FirstDownbeat-41.236f));
        set(q,64+12*x,t);
        waterline::stone(q,0);
        // A fixed hand, one change of focus between two bells.
        s.stock.y=.108f;
        s.up.w+=.192f*fade(42.38f,41.59f,t);
        s.look.x=.14f-.36f*fade(41.86f,43.6f,t);
        s.fx.w=.079f+.192f*fade(43.43f,44.6f,t);
        s.fx.y=.831f*sq(fade(44.19f,FirstDownbeat,t));
        s.aim.w=.572f+.15f*x;
    }
}
}

namespace afterglow {
}
#include "Dew.h"
namespace afterglow {
// Let the first drop open the garden. The highlights on the flower give
// the two lights their colours before the race in the flooded gallery.
inline void bloom(Shot&q){
    float b=q.b,t=q.t;
    auto&s=q.s;
    if(b<112){
        set(q,448+b-96,t);
        sanctuary::grove(q);
        s.fx.y+=.51f*pulse(b-96,2.23f);
        s.stock.z=.42f*pulse(b-96,1.51f)-.19f*peak(b,107.98f,1.1f);
    }else if(b<120){
        dew(q,b-112);
        s.fx.w+=.13f*fade(117,120,b);
    }else if(b<128){
        set(q,488+b-120,t);
        blossoming(q,b-120);
    }else if(b<136){
        set(q,496+b-128,t);
        wreath(q,b-128);
        s.stock.z=.22f*pulse(b-128,1.06f);
    }else if(b<144){
        set(q,512+b-136,t);
        gust(q,b-136);
        s.fx.z=1;
        s.fx.y+=.249f*sq(fade(142.67f,144,b));
    }else{
        set(q,520+1.5f*(b-144),t);
        sanctuary::driftwood(q);
        s.fx.z=1;
        s.fx.y+=.24f*pulse(b-144,1.41f);
        s.stock.z=-.27f*peak(b,152.14f,1.f)+.29f*peak(b,159.9f,.71f);
    }
}
// In the opening the near tree moves across the cast as the lens lifts.
// Follow the oblique profile with a wide, then push through the leaves.
inline void hillside(Shot&q) {
    float b=q.b,x=b-384,t=q.t;
    auto &s=q.s;
    if(b<400){
        float u=.59f*travel::step(-.4f,3.33f,7.9f,x)+.41f*travel::step(5.12f,10.4f,17.91f,x);
        set(q,76+8*u,t);
        prelude::hill(q);q.nearby.clear();
        V focus={.26f-.39f*u,-3.29f-.22f*u,.52f};
        V eye=circle(.922f-.153f*u)*(17.84f+1.01f*u)-Y*(10.98f-.83f*u);
        q.camera(eye,focus,27.97f);
        q.instance("aspen",trs(V{7.08f,-12.83f,-.45f},3.39f,-.68f,.15f,.05f),unit4,false);
        q.instance("aspen",trs(V{6.71f,-12.1f,.75f},3.37f,-.58f,.17f,-.22f),unit4,false);
        rack(q,V{.17f,-.38f,.683f},3.17f,21);
        s.aim.w=.782f;s.look.w=22.f;
        s.fx.y=.688f*fade(5.01f,-.361f,x);
        s.fx.w=.086f*fade(5,13,x);
        s.sunRGB={1,.919,.86,.85f};s.sun=pack(norm(V{.71f,.629f,.368f}),2.01f);
        s.shadow=pack(V{.31f,-3.17f,1.1f},8.17f);
        s.shape.x=.782f;
        floatDust(q,627,7.16f,.04f,.937f,822,V{1.3f,-3.27f,.4f});
    }else if(b<408){
        set(q,84+6*(b-400)/8,t);
        waterline::stone(q,2);
        s.shape.x=.751f;s.sun=pack(norm(V{.22f,.487f,.844f}),1.39f);
        float reveal=travel::step(399.38f,402.16f,409.27f,b);
        V eye=circle(-.845f)*10.61f-Y*8.89f;
        V focus={-.286f,-1.821f,.68f};
        q.camera(travel::arc(eye,focus,reveal,9.93f,-.493f,.34f),focus,26.07f);
        q.nearby.clear();
        q.foreground("aspen",trs(V{-5.5f,-9.67f,2.24f},1.59f,-.44f,.04f,-.28f));
        rack(q,V{-.107f,-.23f,.627f},21.76f,35);
        s.fx.w=.129f*peak(b,406.87f,.65f);
    }else{
        set(q,90+.75f*(b-408),t);
        waterline::stone(q,3);
        q.instance("summit");
        q.instance("verge");q.instance("aspen",trs(V{-7.73f,-15.79f,2.93f},4.76f,1.69f,.04f,-.11f),unit4,false);
        float coast=travel::step(406.2f,411.83f,415.28f,b);
        float rush=travel::step(413.22f,415.09f,416.48f,b);
        V eye={-2.67f,-10.535f,39.37f},aim={.119f,-6.077f,.76f};
        q.camera(eye+V{-.67f,.26f,-1.12f}*coast+V{3.03f,2.67f,-31.28f}*rush,aim+Y*(1.61f*rush),37.24f);
        s.shape.x=.768f;s.sun=pack(norm(V{-.615f,.71f,.309f}),1.57f);
        s.fx.x=.219f*sq(rush);s.fx.y=.141f*sq(rush);
        s.lens.w=.001f+.006f*sq(rush);
        s.fx.w=.039f+.107f*rush;
        petals(q,V{0,-7,1.8f},9.2f,297,1.12f,.93f,1.74f,0);
    }
}
}

namespace afterglow {
// The second pass loses the pauses at either end of the lamp crossing.
// Keep the near lamp, focal length and pivot common to the two passes.
inline void lamp(Shot&q,float count,bool reprise){
    float elapsed=count*BeatSeconds-(reprise?.045f:.536f);
    float swing=travel::step(-.086f,.491f,1.096f,elapsed);
    float coast=reprise?0:travel::step(1.36f,2.76f,3.69f,elapsed);
    float phase=reprise?-5.4f+2.41f*count:-6.f+.75f*count;
    set(q,118+phase,secAt(118)+elapsed-.5f);
    q.s.frame.w=110.f+phase*.41f;
    closeChamber(q,elapsed-.46f,true,swing,coast);
    auto&s=q.s;
    s.fx.y=.083f*pulse(count,2.1f);
    s.fx.x=.028f*pulse(count,2.1f);
    s.stock.z=reprise?-.79f*peak(count,1.24f,1.18f)+.89f*peak(count,3.88f,.67f):0;
}
inline void tower(Shot&q,float x,bool reprise){
    auto&s=q.s;
    float count=reprise?x+.84f:x*.5f;
    float push=reprise?.09f*count:.08f*travel::step(0,1.51f,5.34f,x)+
        .31f*travel::step(3.67f,10.98f,17.12f,x)+.51f*travel::step(18.f,25.91f,31.71f,x)+
        .10f*travel::step(31.32f,31.93f,32.42f,x);
    float yaw=-.109f+.121f*push;
    set(q,96+count*.614f,secAt(96)+x*BeatSeconds);
    float lunge=travel::step(30.86f,31.81f,32.17f,x);
    float d=reprise?24.73f-6.78f*push:25.3f-4.94f*push-10.12f*lunge;
    float height=reprise?2.77f-3.58f*push:.68f-.68f*push;
    q.camera(circle(yaw)*d+Y*height,Y*.02f,reprise?29.71f:29.64f);
    s.fog={.0031,.0041,.008,.0089};s.air={.29,.82,.01,1};
    s.sun=pack(norm(V{-.273f,.898f,.237f}),1.184f);
    s.sunRGB={1,.946,.891,.68};s.center={0,0,0,.77};
    s.lens={17.3f,37,.143,.00278};
    s.shape.w=.19f+.113f*count;
    s.accent={1,.069f,.137f,1};s.second={.349f,.53f,1,1};
    s.look={.073,.0019f,.97,0};
    s.aim.w=.749f+.031f*q.kick;s.world.x=1.83f;s.world.y=1.04f;
    echo::hanging(q,.953f);
    echo::spiralFlight(q,-.473f-.0183f*count,7.44f,10.71f,.221f);
    s.edits.w=.697f+.19f*push;
    size_t crystal=q.g.v.size();
    reliquary(q,.654f+.041f*push,-.597f+.116f*count-.42f*push,.961f+.264f*count,0,.016f*q.kick);
    for(size_t i=crystal;i<q.g.v.size();i++)q.g.v[i].p.y*=.846f;
    echo::rings(q,x,-.081f,false);
    floatDust(q,1161,12,.024f,1.317f);
    s.fx.x=.084f*pulse(x,2.71f)+.117f*peak(x,reprise?7.982f:31.98f,.32f);
    s.fx.y=(reprise?.31f:.344f)*pulse(x,3.04f);
    s.stock.z=reprise?.7f*pulse(x,1.14f)+.81f*peak(x,3.84f,1.51f)-.48f*peak(x,7.54f,.79f):0.f;
}
inline void pull(Shot&q,float x,bool reprise){
    float rise=reprise?.059f*travel::step(1.44f,3.61f,4.78f,x):travel::step(5.24f,9.54f,11.06f,x);
    float back=reprise?travel::step(-.7f,.77f,3.83f,x):travel::step(-.26f,1.07f,4.36f,x);
    float count=reprise?x:x*.39f;
    set(q,114+min(3.98f,count),secAt(114)+x*BeatSeconds);
    auto&s=q.s;
    float yaw=-.24f+.153f*back+.051f*rise;
    V eye=circle(yaw)*(13.48f+4.05f*back+.841f*rise)+Y*(-2.73f+3.36f*back+8.4f*rise);
    q.camera(eye,Y*(-2.01f+2.29f*back+11.03f*rise),30.47f);
    s.fog={.0031,.0038,.006,.0091};s.air={.313f+.87f*rise,.859f,.011f,.996f};
    s.sun=pack(norm(V{-.273f,.898f,.237f}),1.174f);
    s.sunRGB={1,.934,.878,.68};s.center={0,0,0,.739};
    s.lens={17.3f,37,.143,.00271};
    s.shape.w=.687f+.113f*count;
    s.accent={1,.052f,.092f,1};s.second={.142f,.41f,1,1};
    s.look={.086f-.177f*rise,.0019f,1.004f,0};
    s.aim.w=.78f+.027f*q.kick+.154f*rise;s.world.x=1.827f;
    s.world.y=.885f;s.edits.w=.45f;
    echo::hanging(q,.85f);
    echo::spiralFlight(q,-.352f-1.56f*back+.24f*rise,6.87f,10.84f,.351f);
    for(int j=0;j<9;j++){
        V p=circle(.869f*j)*(6.23f+2.14f*rnd(j+104))+Y*(8.42f+4.576f*rnd(j+21));
        organStop(q.g,p,.059f+.066f*rnd(j+5),1.142f+1.94f*rnd(j+783),2.37f,.171f,4);
    }
    // The leading edge of a second flight crosses below the crystal.
    for(int j=-6;j<10;j++){
        float a=.198f*j-1.91f*back+1.31f*rise;
        V p=V{-2.7f*back,-3.4f-.42f*back,8.47f}+circle(a)*3.57f+Y*(-.212f*j+1.26f*rise);
        V radius=circle(a);
        ivoryStep(q.g,p,radius,cross(Y,radius),1.076f,.833f);
    }
    reliquary(q,.693f,-.314f+.148f*count,1.82f+.263f*count,0,.014f*q.kick);
    echo::rings(q,x,-.141f,true);
    floatDust(q,1171,12,.027f,1.43f);
    s.fx.x=.073f*pulse(x,1.33f);s.fx.y=.126f*pulse(x,4.86f);
    s.stock.z=reprise?.73f*peak(x,1.65f,.94f):0.f;
    if(!reprise)s.fx.z=fade(11.347f,9.56f,x);
    if(!reprise&&x>8.51f){
        V p=s.eye.xyz+s.aim.xyz*4.f+s.right.xyz*((x-10.51f)*2.21f);
        q.g.rod(p-Y*4,p+Y*4,.591f,VOIDMETAL,vc(.084f),36);
    }
}
}

namespace afterglow {
// Keep the near steps in motion below a level inscription. Contract the
// iris over the closing arpeggio. Use the rose window for the reverse.
inline void ascent(Shot&q){
    float b=q.b,t=q.t;
    auto&s=q.s;
    if(b<448){tower(q,b-416,false);return;}
    if(b<464){lamp(q,b-448,false);return;}
    if(b<476){pull(q,b-464,false);return;}
    if(b<480){
        set(q,152+b-476,secAt(152+b-476));
        shoal::pool(q,.86f+.68f*(b-476));
        s.fx.z=fade(476.09f,476.31f,b);s.edits.x=0;s.fx.x*=.14f;s.fx.y*=.08f;
        s.stock.z=.68f*peak(b,479.16f,.76f);
        return;
    }
    if(b<512){
        float beat=b<496?118+.25f*(b-480):122+.375f*(b-496);
        set(q,beat,secAt(beat));
        spiral(q);
        if(b<496)s.fx.z=1;
        s.stock.z=.851f*peak(b,495.92f,.47f);
        return;
    }
    if(b<544){
        float local=b-384;
        set(q,local,secAt(local));
        if(local<136)rift(q,local-128);
        else if(local<143.25f)spray::passage(q,local-136);
        else if(local<152)threshold::overture(q);
        else if(local<156)shoal::pool(q,local-152);
        else threshold::name(q,local-156);
        return;
    }
    if(b<560){
        // F's return runs through the same three sets with a longer arc.
        // The close pass changes direction on the snare, then releases.
        bool finale=q.clockF>160;
        if(b<552){
            tower(q,b-544,true);
            if(finale){
                float ride=.43f*travel::step(542.97f,545.66f,549.18f,b)+.57f*travel::step(548.07f,551.39f,552.93f,b);
                float coast=travel::step(543.11f,546.6f,552.84f,b);
                q.camera(circle(-.51f+.55f*coast)*(28.13f-19.13f*ride)+Y*(8.17f-8.331f*coast),Y*(1.34f-1.34f*coast),31.68f);
                s.fx.y=.46f*pulse(b-544,2.68f);
                s.stock.z=.642f*pulse(b-544,2.37f)-.413f*peak(b,547.94f,1.03f);
            }
        }else if(b<556){
            lamp(q,b-552,true);
            if(finale){
                float sweep=travel::step(551.41f,553.74f,556.41f,b);
                q.camera(circle(.082f-.843f*sweep)*(8.23f+.933f*sweep)+Y*(1.16f-2.34f*sweep),Y*.026f,31.6f);
            }
        }else{
            pull(q,b-556,true);
            if(finale){
                float breakout=travel::step(555.38f,557.19f,560.13f,b);
                q.camera(circle(-.393f+.271f*breakout)*(10.44f+12.42f*breakout)+Y*(-2.17f+6.37f*breakout),Y*(-.12f+1.71f*breakout),34.26f);
            }
        }
        return;
    }
    if(b<568){
        set(q,544+1.957f*(b-560),t);
        sanctuary::climb(q);
        s.stock.z=-.39f*peak(b,563.91f,.79f)+.61f*peak(b,567.74f,.72f);
        return;
    }
    if(b<570){
        set(q,147.9f-(570-b)*.86f,secAt(147.9f-(570-b)*.86f));
        threshold::overture(q);
        s.stock.z=.42f*pulse(b-568,2.61f);
    }else if(b<572){
        set(q,136+2.71f*(b-570),t);
        spray::passage(q,q.b-136);
    }else if(b<574){
        set(q,129+3*(b-572),secAt(129+3*(b-572)));
        rift(q,q.b-128);s.stock.z=-.41f*peak(b,573,.67f);
    }else if(b<580){
        summer(q,b-574);
    }else if(b<584){
        set(q,512+1.83f*(b-580),t);
        gust(q,q.b-512);
        s.fx.x+=.19f*fade(582,584,b);
        s.fx.y+=.52f*sq(fade(582,584,b));
    }else{
        rapids::sky(q);
        s.stock.z=-.41f*peak(b,584.5f,.886f)+.374f*peak(b,600.43f,.78f)+.71f*peak(b,607.62f,.861f);
    }
}
}
