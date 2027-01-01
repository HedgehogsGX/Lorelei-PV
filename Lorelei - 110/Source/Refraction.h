#pragma once
// The reference is a 30 fps print. The music envelope follows the reference at 240 Hz.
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
    V eye=V{.825f,.069f,.92f}+shift;
    V aim=V{.437f,-.198f,-1.08f}+shift+X*(flow*(reprise?.031f:.009f));
    q.camera(eye,aim,17.06f,0,1.39f-(reprise?.102f:.063f)*flow);
    s.lens={24,31,.092f,.00067f};s.fx.w=0;s.look.x=.027f;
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
    if(view==0){
        // One open side for the low lens. Mount the seat a little above
        // the gunwale so the print stays visible through the whole slide.
        q.instance("rhine",Identity,unit4,false);
        q.instance("hull",simd_mul(boat,trs(V{0,-.197f,0})));
        q.instance("card",simd_mul(boat,trs(V{.034f,.332f,.008f},.844f,.447f)));
        V across=applyD(boat,X),up=applyD(boat,Y),along=applyD(boat,Z);
        q.g.bevel(applyP(boat,V{0,.299f,0}),across*1.36f,up*.032f,along*.323f,.008f,WOOD,vc(.892),WOOD,vc(.63),.5f);
        for(float side:{-1.f,1.f}){
            V A=applyP(boat,V{side*.635f,.3f,0});
            q.g.bevel(A-up*.267f,across*.039f,up*.234f,along*.195f,.006f,WOOD,vc(.414),WOOD,vc(.32));
        }
    }
    else{
        q.g.bevel(V{0,.306f,0},X*.877f,Y*.025f,Z*.611f,.007f,WOOD,vc(.96f),WOOD,vc(.88f),.13f);
        q.instance("card",trs(V{.034f,.332f,.008f},view==2?1.12f:1.f,view==1?-.694f:-.502f));
        boat=Identity;
    }
    V pin={.034f,.335f,.008f};
    V eye,aim=pin;
    float lens,aperture;
    V focus=pin;
    if(view==0){
        float slide=travel::step(13.17f,16.82f,19.79f,t);
        eye=pin+circle(1.073f-.044f*slide)*(1.433f-.041f*slide)+Y*(.203f+.011f*slide);
        aim+=V{-.004f,-.007f,.004f};
        lens=26.47f;aperture=151.f;
    }else if(view==1){
        float slide=travel::step(18.23f,20.67f,22.48f,t);
        V dir=circle(-.419f-.051f*slide);
        eye=pin+dir*(.444f-.009f*slide)+Y*(.194f+.007f*slide);
        aim+=dir*(.054f-.007f*slide)+V{-.008f,.002f,.007f};
        focus+=dir*(.043f-.069f*slide);
        lens=27.72f;aperture=88.f;
    }else{
        float sweep=view==2?travel::step(21.88f,22.991f,23.7f,t):travel::step(38.12f,39.96f,41.6f,t);
        eye=pin+(circle(-.485f-.018f*sweep)*.172f+Y*.984f)*(1.f-.104f*sweep);
        lens=view==3?34.13f:32.37f;aperture=51.f;
        if(view==3)eye+=V{-.009f,0,.038f};
    }
    prelude::mounted(q,boat,eye,aim,lens);
    rack(q,applyP(boat,focus),aperture,47);
    if(view==1){
        auto d=s.aim.xyz;
        s.right.xyz=rotate3(s.right.xyz,d,.199f);
        s.up.xyz=cross(s.right.xyz,d);
    }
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
    q.camera(eye,aim,21.21f);
    q.instance("rhine",trs(V{0,-25.1f,0},.797f,.221f),unit4,false);
    q.instance("blades",trs(V{0,-.276f,-.94f},1.2f,.04f),unit4,false);
    q.instance("blades",trs(V{-.17f,-.161f,.14f},.826f,-.053f),unit4,false);
    q.foreground("blades",trs(V{-.241f,-.069f,.74f},.59f,.104f,-.072f,.19f));
    afterglow::seedHeads(q,x);
    s.look={.06,.002,.92,10.4f};
    s.lens.z=.092f;
    rack(q,V{.148f,.157f,-.54f+.77f*fade(2,12,x)},52,49);
    s.fx.w=.021f;
}
inline void iris(Shot&q){
    float t=q.clockF,x=(t-glance)/BeatSeconds;
    auto&s=q.s;
    set(q,40.f+.489f*x,t);
    lookUp(q);
    float u=.547f*travel::step(-.97f,3.53f,7.41f,x)+.453f*travel::step(6.6f,10.08f,16.66f,x);
    V pin=eyeProfile(.646f,.359f),aim=pin-X*.159f-Y*.035f;
    V eye=aim+V{-.19f,-.167f,2.71f}+V{.221f,.102f,-.71f}*u;
    q.camera(eye,aim+X*(u*.073f),14.96f,-.031f);
    rack(q,pin,158.f,44);
    s.up.w+=.111f*fade(4.37f,-.8f,x)+.072f*peak(x,5.59f,2.17f);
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
        V target={.331f,-5.072f,3.414f};
        V origin={.791f,-4.641f,6.391f};
        float drift=travel::step(-.21f,.267f,1.03f,x);
        q.camera(origin+V{-.159f,.028f,-.116f}*drift,target,35.71f);
        rack(q,V{-.48f,-5.063f,3.79f},34,41);
        s.stock.y=.2187f;
        s.up.w+=.129f*fade(.61f,.192f,x);
        s.look.x=.187f;
        s.aim.w=.69f;s.fx.w=.018f;
        s.fx.y=.163f*sq(fade(44.19f,tree,t));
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
    if(t>=70.166667f&&t<reflection){
        float u=(t-70.166667f)*3;
        set(q,290+u,secAt(290)+u*.2f);
        sanctuary::current(q);
        q.camera(V{-.616f,5.71f,4.72f-1.3f*u},V{-.16f,11.42f,-.26f},47.31f);
        q.s.aim.w=.3f;q.s.lens.x=24.f;q.s.up.w=5.4f;
        return;
    }
    if(t<tower)afterglow::hillside(q);
    else afterglow::ascent(q);
    if(t>=tree && t<profile){
        // Foreground leaves on the low side of the plinth.
        q.instance("aspen",trs(V{.74f,-12.83f,7.14f},2.924f,.91f,.093f,.121f),unit4,false);
        q.instance("aspen",trs(V{4.69f,-11.63f,4.17f},3.027f,1.87f,-.067f,-.011f),unit4,false);
        q.instance("aspen",trs(V{7.16f,-11.24f,2.01f},2.66f,-.67f,.071f,-.109f),unit4,false);
    }
    if(t>=profile&&t<broad){
        auto &s=q.s;
        float u=travel::step(profile-.14f,49.63f,broad+.24f,t);
        V eye=circle(-.869f+.237f*u)*(9.354f-.192f*u)-Y*(7.712f-.562f*u);
        V focus={-.641f,-2.323f+.234f*u,.528f};
        q.camera(eye,focus,25.67f);
        q.nearby.clear();
        q.foreground("aspen",trs(V{-5.479f,-8.693f,1.224f},1.597f,-.49f,.043f,-.32f));
        rack(q,V{-.161f,-.298f,.653f},18.91f,36);
        s.up.w-=3.51f*(1.f-fade(48.9667f,49.347f,t));
        s.sun=pack(norm(V{.873f,.24f,.39f}),1.73f);
        s.sunRGB={1,.933,.836,.72f};s.aim.w=.732f;
        s.look={.067f,.0017f,.966f,32.42f};
    }
    if(t>=broad&&t<tower){
        auto &s=q.s;
        float drift=travel::step(51.13f,52.22f,53.4f,t);
        float rush=travel::step(52.814f,53.321f,53.508f,t);
        V eye={-5.366f,-11.51f,44.94f};
        V point={-.07f,-6.756f,.031f};
        q.camera(eye+V{-.416f,.243f,-1.174f}*drift+V{3.6f,1.919f,-35.81f}*rush,point+Y*(.48f*rush),36.34f);
        s.sun=pack(norm(V{.047f,.726f,.71f}),2.03f);
        s.sunRGB={1,.978,.881,.74f};s.look.x=.042f;
        s.lens.z=.079f;s.aim.w=.758f;
    }
}
}
namespace filmF {
// The second visit keeps the same crossings, with a shorter approach.
// Offsets are on the picture clock. The reference mix drives the lights throughout.
constexpr int cuts[]={2465,2474,2533,2541,2549,2558,2574,2582,2591,2599,2608,
                      2736,2775,2809,2842,2875,2892,2908,2934,2952,3043,
                      3069,3077,3091,3100,3110,3135,3144,3177,3211};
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
        V focus={-.324f,-1.93f,.927f};
        float arc=travel::step(-.076f,.481f,1.073f,x);
        q.camera(circle(-.986f+.938f*arc)*(10.73f-1.96f*arc)-Y*(8.367f-1.688f*arc),focus,27.27f);
        rack(q,focus+Y*.611f,18.2f,36);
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
    else if(frame<3100){climb(3091,3100,497.11f,499.5f);s.score.y=0;}
    else if(frame<3110){
        // Hard cut to the two mirrored stops, before the tower returns.
        span(3100,3110,116,117);
        float u=q.b-116;
        plainStudio(q,u,.02f);
        q.camera(Z*(6.38f+.48f*u),ZERO,32.5f);
        s.fog={.008,.006,.007,.008f};s.aim.w=.329f;
        for(float side:{-1.f,1.f}){
            V p=Y*(1.38f*side);
            q.g.rod(p-Y*.96f,p+Y*.96f,.973f,TUBE,vc(.842f),48);
            q.g.rod(p-Y*.361f,p+Y*.361f,1.021f,LAMP,vc(.65f),48);
            q.g.rod(p-Y*1.1f,p+Y*1.1f,.19f,BLACKGLASS,vc(.73f),28);
            q.g.rod(X*(-4.1f)+Y*(side*.261f),X*4.1f+Y*(side*.261f),.017f,SILVER,pale);
            q.g.ring(p-side*Y*.937f,X*.913f,Z*.913f,.026f,SILVER,vc(1.16f),64,6);
        }
        q.g.crystal(ZERO,X*.101f,Y*.143f,Z*.117f,SILVER,vc(1.f),0,6);
        s.edits.x=.19f;s.look={.017f,.001f,.84f,0};
        s.lens.z=.034f;
    }
    else if(frame<3135)climb(3110,3135,552,556);
    else if(frame<3177)slit(3144,3177);
    else climb(3177,3211,536,540);
    if(t>=rapid)s.stock.z=0;
    if(frame>=3177&&frame<3211)s.edits.x=0;
    if(frame>=2608&&frame<2641)s.edits.x*=.23f;
    if((frame>=2934&&frame<2952)||(frame>=2465&&frame<2474)){
        float u=frame<2474?(t-2465.f/30.f)/.3f:(t-2934.f/30.f)/.6f;
        V aim={-.074f,.033f,.216f};
        q.camera(circle(-.127f+.279f*u)*(4.92f-.221f*u-2.09f*fade(.726f,1.034f,u))+Y*(.371f-.299f*u),aim,34.7f);
        rack(q,aim,13.f,39);
        float fly=fade(.738f,1.064f,u);
        s.fx.x+=.51f*fly;
        s.aim.w=.127f;s.sun.w=.62f;s.center.w=.024f;s.accent.w=.019f;
    }
}
}
