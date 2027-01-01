#pragma once
// The reference is a 30 fps print. The music envelope stays on F at 240 Hz.
// Place cuts on actual reference frames. Let the camera run between them.
namespace filmF {
using afterglow::set;
constexpr float bench=432.f/30, detail=566.f/30, top=657.f/30,
 grass=700.f/30, glance=836.f/30, again=969.f/30, hand=1234.f/30,
 tree=1335.f/30, profile=1469.f/30, broad=1536.f/30, tower=1604.f/30,
 lamp=1871.f/30, back=2004.f/30, reflection=2115.f/30, ivory=2139.f/30,
 turn=2274.f/30, line=2407.f/30, name=2641.f/30, rapid=2677.f/30;
inline float passage(float t,float a,float b,float duration){return duration*clamp((t-a)/(b-a),0.f,.99999f);}
inline void river(Shot&q,bool reprise){
    auto &s=q.s;
    float t=q.clockF,k=t-again;
    set(q,reprise?49.f+13*sat(k/8.7f):-4.f+18*sat(t/13.2f),t);
    q.t=t*(reprise?.62f:.32f);
    waterline::surface(q,reprise?48:-5,reprise?64:16,!reprise);
    float flow=reprise?.46f*travel::step(-.3f,1.53f,3.88f,k)+.54f*travel::step(3.22f,5.41f,8.78f,k):
        travel::step(-.31f,7.62f,14.6f,t);
    V shift=V{-.023f,.002f,-.294f}*flow*(reprise?1.f:.188f);
    V eye=V{.817f,.074f,.913f}+shift;
    V aim=V{.471f,-.103f,-1.08f}+shift+X*(flow*(reprise?.031f:.009f));
    q.camera(eye,aim,16.84f,0,1.23f-(reprise?.129f:.034f)*flow);
    s.lens={21,28,.06f,.00067f};s.fx.w=0;s.look.x=.027f;
    s.fx.z=reprise?1:fade(.98f,2.72f,t)*fade(13.04f,10.83f,t);
    s.aim.w=.546f;s.water.z=.32f;s.accent.w=.42f;
}
inline void paper(Shot&q,int view){
    auto &s=q.s;
    float t=q.clockF;
    set(q,18+(t-bench)*.67f,t);
    q.t=.357f*t;
    exterior(q,.161f,2.99f,.768f);
    M boat=hullTransform(q.t,ZERO,0,.43f);
    if(view<2)skiff(q,ZERO,0,true,true,.43f);
    else{
        q.g.bevel(V{0,.306f,0},X*.877f,Y*.025f,Z*.611f,.007f,WOOD,vc(.96f),WOOD,vc(.88f),.13f);
        q.instance("card",trs(V{.034f,.332f,.008f},1,-.502f));
        boat=Identity;
    }
    V pin={.034f,.335f,.008f};
    V eye,aim=pin;
    float lens,aperture;
    V focus=pin;
    if(view==0){
        float slide=travel::step(13.17f,16.82f,19.79f,t);
        eye=pin+circle(.592f-.061f*slide)*(1.139f-.071f*slide)+Y*(.271f+.019f*slide);
        aim+=V{.019f,-.019f,-.011f};
        lens=26.11f;aperture=82.f;
    }else if(view==1){
        float slide=travel::step(18.23f,20.67f,22.48f,t);
        V dir=circle(.729f-.057f*slide);
        eye=pin+dir*(.468f-.029f*slide)+Y*(.257f+.019f*slide);
        aim+=dir*(.021f-.037f*slide);
        focus+=dir*(.041f-.093f*slide);
        lens=27.91f;aperture=52.f;
    }else{
        float sweep=view==2?travel::step(21.88f,22.991f,23.7f,t):travel::step(38.12f,39.96f,41.6f,t);
        eye=pin+(circle(-.485f-.018f*sweep)*.172f+Y*.984f)*(1.f-.104f*sweep);
        lens=34.13f;aperture=32.f;
        if(view==3)eye+=V{-.009f,0,.038f};
    }
    prelude::mounted(q,boat,eye,aim,lens);
    rack(q,applyP(boat,focus),aperture,47);
    s.world.w=21;
    s.shadow=pack(V{0,.3,0},.841f);
    s.look={.057f,.003f,.85f,0};s.lens.z=.074f;
    s.sunRGB={1,.859f,.716f,.87f};
    s.fx.w=.012f;
}
inline void wind(Shot&q){
    auto &s=q.s;
    float t=q.clockF,x=(t-grass)/BeatSeconds;
    set(q,30.51f,t);
    exterior(q,.411f,3.029f,.696f);
    s.sun=pack(norm(V{-.121f,.294f,-1.f}),2.36f);
    s.sunRGB={1,.85f,.69f,.53f};s.shadow={.17f,0,.11f,1.38f};
    s.water={};s.fog={.136f,.146f,.078f,.019f};
    s.world.w=22;
    float u=.123f*sat(x/16)+.596f*travel::step(-.47f,4.53f,9.78f,x)+.281f*travel::step(9.04f,13.93f,17.41f,x);
    V eye=V{-.592f,-.082f,2.458f}+V{.818f,.113f,-.56f}*u;
    V aim=V{-.066f,-.036f,.14f}+V{.296f,.077f,0}*u;
    q.camera(eye,aim,24.98f);
    q.instance("rhine",trs(V{0,-25.1f,0},.797f,.221f),unit4,false);
    q.instance("blades",trs(V{0,-.276f,-.94f},1.2f,.04f),unit4,false);
    q.instance("blades",trs(V{-.17f,-.161f,.14f},.826f,-.053f),unit4,false);
    q.foreground("blades",trs(V{-.241f,-.069f,.74f},.59f,.104f,-.072f,.19f));
    afterglow::seedHeads(q,x);
    s.look={.06,.002,.92,10.4f};
    s.lens.z=.092f;
    rack(q,V{.148f,.157f,-.49f+.979f*fade(2,12,x)},29,36);
    s.fx.w=.021f;
}
inline void iris(Shot&q){
    float t=q.clockF,x=(t-glance)/BeatSeconds;
    auto&s=q.s;
    set(q,40.f+.489f*x,t);
    lookUp(q);
    float u=.547f*travel::step(-.97f,3.53f,7.41f,x)+.453f*travel::step(6.6f,10.08f,16.66f,x);
    V pin=eyeProfile(.646f,.359f),aim=pin-X*.177f-Y*.079f;
    V eye=aim+V{-.113f,-.144f,2.73f}+V{.164f,.108f,-.478f}*u;
    q.camera(eye,aim+X*(u*.049f),15.31f);
    rack(q,pin,158.f,44);
    s.up.w+=.176f*fade(2.87f,-.8f,x)+.095f*peak(x,5.59f,2.17f);
    s.aim.w=.588f;s.look={.076f,.009f,.78f,0};
    s.lens.z=.093f;s.accent.w=.629f;s.fx.w=.017f;
}
inline void preludeShot(Shot&q,float take=-1){
    float t=q.clockF,v=take<0?t:take;
    auto&s=q.s;
    if(v<bench)river(q,false);
    else if(v<detail)paper(q,0);
    else if(v<top)paper(q,1);
    else if(v<grass)paper(q,2);
    else if(v<glance)wind(q);
    else if(v<again)iris(q);
    else if(v<hand){
        if(v>=41.116f)paper(q,3);
        else river(q,true);
    }else{
        float x=sat((t-hand)/(tree-hand));
        set(q,64+12*x,t);
        waterline::stone(q,0);
        V target={.216f,-5.01f,3.61f};
        V origin={1.034f,-4.579f,6.87f};
        float drift=travel::step(-.21f,.267f,1.03f,x);
        q.camera(origin+V{.118f,.009f,-.218f}*drift,target,40.24f);
        rack(q,V{-.48f,-5.063f,3.79f},34,41);
        s.stock.y=.2187f;
        s.up.w+=.129f*fade(.61f,.192f,x);
        s.look.x=.187f;
        s.aim.w=.69f;s.fx.w=.018f;
        s.fx.y=.79f*sq(fade(44.04f,tree,t));
    }
}
}

namespace filmF {
inline void firstDrop(Shot&q){
    float t=q.clockF;
    float b=t<profile?384+passage(t,tree,profile,16):
            t<broad?400+passage(t,profile,broad,8):
            t<tower?408+passage(t,broad,tower,8):
            t<lamp?416+passage(t,tower,lamp,32):
            t<back?448+passage(t,lamp,back,16):
            t<reflection?464+passage(t,back,reflection,12):
            476+passage(t,reflection,ivory,2.83f);
    set(q,b,secAt(b));
    if(t<tower)afterglow::hillside(q);
    else afterglow::ascent(q);
}
}
namespace filmF {
// The second visit keeps the same crossings, with a shorter approach.
// Offsets are on the picture clock. The F music drives the lights throughout.
constexpr int cuts[]={2465,2474,2533,2541,2549,2558,2574,2582,2591,2599,2608,
                      2736,2775,2809,2842,2875,2892,2908,2934,2952,3043,
                      3069,3077,3091,3104,3110,3135,3144,3177,3211};
inline void reprise(Shot&q,float take=-1){
    auto &s=q.s;
    float t=q.clockF,v=take<0?t:take;
    int frame=int(floorf(v*30+.0002f));
    auto span=[&](float start,float stop,float a,float b){
        float n=a+passage(t,start/30,stop/30,b-a);
        set(q,n,secAt(n));
    };
    auto climb=[&](int start,int stop,float a,float b){
        span(start,stop,a,b);
        afterglow::ascent(q);
    };
    auto shard=[&](int start,int stop,float a,float b){
        span(start,stop,a,b);
        threshold::overture(q);
    };
    auto slit=[&](int start,int stop){
        span(start,stop,128.f,136.f);
        rift(q,q.b-128);
    };
    auto spark=[&](int start,int stop){
        span(start,stop,136.f,143.25f);
        spray::passage(q,q.b-136.f);
    };
    if(frame<2274)climb(2139,2274,480,496);
    else if(frame<2407)climb(2274,2407,496,512);
    else if(frame<2465)slit(2407,2465);
    else if(frame<2474)shard(2465,2474,150.03f,150.7f);
    else if(frame<2533)spark(2474,2533);
    else if(frame<2541)shard(2533,2541,143.25f,144);
    else if(frame<2558)shard(2541,2558,144,146);
    else if(frame<2574)shard(2558,2574,146,148);
    else if(frame<2591)shard(2574,2591,148,150);
    else if(frame<2608)shard(2591,2608,150,152);
    else if(frame<2641)climb(2608,2641,536,540);
    else if(frame<2677)climb(2641,2677,540,544);
    else if(frame<2736)climb(2677,2736,544,552);
    else if(frame<2775)climb(2736,2775,552,556);
    else if(frame<2809)climb(2775,2809,556,560);
    else if(frame<2842){
        climb(2809,2842,480,486);
        s.score.y=0;
    }else if(frame<2875){
        climb(2842,2875,486,495.71f);
        s.score.y=0;
    }else if(frame<2892)shard(2875,2892,144.1f,144.97f);
    else if(frame<2908)shard(2892,2908,146,148);
    else if(frame<2934)spark(2908,2934);
    else if(frame<2952)shard(2934,2952,150.07f,150.748f);
    else if(frame<3043){
        span(2952,3043,400,408);
        float x=(q.b-400)*.125f;
        afterglow::hillside(q);
        // Echo the silver particles and orbit from the hand on the reverse.
        V base={-.25f,-2.58f,1.12f};
        for(int i=0;i<1328;i++){
            int k=21*i+73;
            V p=base+circle(.74f+2.712f*x+.891f*signedR(k))*2.81f
                +ball(k+31)*(.178f+1.76f*rnd(k+409))+Y*(4.68f*signedR(k+2)+2.97f*x);
            spray::splinter(q.g,p,norm(ball(k+73)),.027f+.066f*rnd(k+34),x*3.f,k,.344f+1.714f*rnd(k+97),i%9==1);
        }
        for(int k=0;k<3;k++){
            V axis=norm(V{.4f-k*.47f,.581f,.927f});
            V L=norm(cross(axis,Y)),U=norm(cross(L,axis));
            q.g.ring(base,L*(3.65f+k*.38f+x),U*(3.65f+k*.38f+x),.0063f,LAMP,pale*2.13f,149,4);
        }
    }else if(frame<3069){
        span(3043,3069,411.5f,416);
        afterglow::hillside(q);
    }else if(frame<3077 || (frame>=3135&&frame<3144)){
        q.camera(Z*3,ZERO,35);s.fx.z=0;
    }else if(frame<3091){climb(3077,3091,484,495.81f);s.score.y=0;}
    else if(frame<3104){climb(3091,3104,497,503);s.score.y=0;}
    else if(frame<3110)shard(3104,3110,143.25f,144.f);
    else if(frame<3135)climb(3110,3135,552,556);
    else if(frame<3177)slit(3144,3177);
    else climb(3177,3211,536,540);
    if(t>=rapid)s.stock.z=0;
}
}
