#pragma once
#include "Sanctuary.h"
namespace sanctuary {
// One camera move through the whole first drop. At the change of bass
// it is halfway round the prism, still travelling on the same rail.
inline void firstCamera(Shot&q){
    float x=motion::cadence(q.b,{{163.83,3.8,4.1,.51},{175.86,4.2,4.8,.45},
        {192,5.73,5.2,.47},{205,3.1,4.2,.68},{217,3.2,4.52,.57}});
    auto m=phrase::sample(x,{
        {160, {-.23,39.5,1.68,-.056},{.32,6.71,.02,34.7}},
        {164, {-.11,33.45,2.13,.007},{.08,6.84,.18,35.47}},
        {170, { .21,29.3,3.02,.105},{-.36,7.37,.12,35.24}},
        {176, { .76,18.7,7.7,.279},{-.51,9.13,-.27,37.7}},
        {181, {1.41,14.7,12.2,.128},{-.34,11.93,-.03,38.5}},
        {187, {2.76,10.16,16.71,-.39},{.31,12.7,.07,41.9}},
        {190, {3.49,7.28,18.19,-.49},{.24,13.11,.16,44.57}},
        {192, {4.08,6.82,18.73,-.54},{.14,13.13,.34,43.72}},
        {196, {5.06,6.1,14.46,-.12},{.11,13.46,.19,39.7}},
        {202, {5.86,4.21,12.6,.26},{-.11,13.34,.21,34.9}},
        {208, {6.65,5.93,11.93,.12},{.07,13.31,.39,36.7}},
        {212, {7.23,6.9,12.51,-.13},{.26,12.73,.24,41.1}},
        {218, {7.91,6.4,16.97,-.63},{.13,10.96,.074,46.12}},
        {222, {9.21,5.04,19.74,-1.11},{0,8.44,.113,51.9}},
        {224, {9.84,3.91,16.33,-1.36},{-.04,8.64,-.04,49.7}}
    });
    // Clear the inside of the stair before it crosses the optical axis.
    // Hold a small highlight on the water as the sun passes behind us.
    q.s.edits.w=1.f-.968f*fade(182,187,x)*fade(199,194,x);
    m.aim.y+=.864f*fade(168,182,x)*fade(222,212,x);
    m.eye.z+=.761f*fade(168,182,x)*fade(222,212,x);
    phrase::follow(q,m);
}
inline void detail(Shot&q){
    float u=motion::cadence(q.b,{{229,3.49,3.33,.33},{238.34,3.4,5.3,.34},{250,4.1,5.5,.66}});
    auto m=phrase::sample(u,{
        {224, {-.771,3.25,10.39,-.23},{-.079,10.08,.14,32.9}},
        {228, {-.393,3.02,10.02,-.09},{-.026,10.01,.19,34.1}},
        {232, {.175,3.71,9.61,.116},{-.218,9.566,.25,34.47}},
        {236, {.794,4.63,8.03,.271},{-.13,8.05,1.27,36.7}},
        {240, {.296,4.14,7.41,.06},{-.16,7.29,2.1,32.1}},
        {244, {-.212,5.47,7.13,-.117},{.033,7.19,2.07,33.65}},
        {249, {-.676,10.5,4.91,-.21},{.077,6.73,.89,39.97}},
        {253, {-.32,16.7,1.38,-.044},{.11,5.5,.16,41.73}},
        {256, {.08,21.3,.39,.036},{.08,3.17,.21,37.17}}
    });
    phrase::follow(q,m);
    auto& s=q.s;
    float u2=fade(231,239,u);
    V subject=lerp(V{.026f,10.11f,.46f},V{-.16f,7.25f,2.14f},u2);
    rack(q,lerp(subject,m.aim.xyz,fade(246,254,u)),18.3f-11.1f*fade(235,252,u),35);
    s.shadow=pack(lerp(subject,V{0,5,0},fade(244,251,u)),2.63f+5.72f*fade(244,251,u));
}
inline void room(Shot&q,Sound &v,float spin,float base,float lift,bool macro=false,bool still=false){
    float t=q.t;
    auto& s=q.s;
    q.instance("walls",Identity,unit4,false);
    island(q,.964f,macro);
    flight(q,v,spin,still?.22f:1.f,.47f);
    lamps(q,v,lift);
    float sway=t*(still?.19f:.53f);
    float opening=v.open*(still?.1f:.279f);
    floodedColumn(q,base+1.42f,.682f,-.37f+sway*.58f,sway,opening,.22f+.113f*v.light,.831f+.141f*v.high);
    if(still||q.b<224||q.b>=512)
        silk(q,.237f,.784f+.171f*sinf(sway*.29f),-3.914f,12.53f,.966f+.193f*v.drive,sway);
    floatDust(q,1392,18.7f,.041f,1.951f,681,V{0,8,0});
    if(!still) {
        float rain=.3f+.46f*v.drive;
        glassRain(q,Y*9,14,629,rain,.647f,.714f);
    }
    if(s.aim.y>s.eye.w+.081f&&s.eye.y>3.81f)s.water.w=0;
}
inline void wake(Shot&q){
    Sound v(q,false);
    auto&s=q.s;float b=q.b,t=q.t;
    air(q,v,.37f*fade(209,244,b));
    if(b<224)firstCamera(q);else detail(q);
    float g=fade(160,196,b);
    float spin=.17f-.411f*g+.184f*sinf((b-160)*.137f);
    room(q,v,spin,13.43f+.327f*sinf(.7f*t),.27f*sq(v.bass),b>=224&&b<246);
    float h=5.47f+8.23f*fade(167,187,b)-6.97f*fade(221,240,b);
    float width=1.01f-.58f*motion::arch(b,189,201,215);
    stream(q,v,h,4.87f*width,(b-160.f)*.463f,1.084f*width,.37f);
    if(b<224){
        shoal::thread(q,t*.381f,.41f+.27f*v.high);
        shoal::eddies(q,.63f*t,.846f+.639f*v.high);
        s.fx.y=.246f*pulse(b-160,3.37f)+.074f*peak(b,191.97f,.42f)+.178f*fade(223.17f,224,b);
        s.fx.x=.32f*pulse(b-160,1.111f)+.237f*peak(b,192,.64f)+.26f*fade(221,224,b);
    }else{
        s.aim.w*=.86f+.14f*fade(228,242,b);
        s.fx.y=.146f*pulse(b-224,3.1f);
        floatDust(q,476,3.1f,.019f,.81f,831,Y*(10.f-3.f*fade(230,238,b)));
    }
}
// The same print has been left on the river. Focus passes from the stone
// down to the varnish as the camera passes the empty skiff.
inline void drifting(Shot&q){
    auto&s=q.s;float b=q.b,u=(b-256)/32.f,x=fade(267,276,b);
    Sound v(q,false);air(q,v,.52f);
    V card={.62f-1.23f*u,.013f,12.21f-.84f*u};
    auto m=phrase::sample(b,{
        {256, {1.91,.35,23.12,.024},{.17,3.91,1.93,37.54}},
        {261, {2.29,.63,21.01,.074},{.36,2.77,4.71,39.24}},
        {266, {2.11,1.157,18.19,.016},{.389,.86,10.59,33.96}},
        {272, {.42,.82,14.77,-.092},{.026,.088,11.81,31.88}},
        {277, {-.64,1.47,13.54,-.129},{-.19,.013,11.59,34.32}},
        {283, {-1.02,1.73,12.19,.02},{-.353,0,11.42,34.15}},
        {288, {-.751,.69,11.72,.27},{-.566,-.037,11.46,38.5}}
    });
    phrase::follow(q,m,false);
    {
        room(q,v,-.212f,13.53f,0);
        stream(q,v,5.86f,4.721f,(b-160)*.463f,1.02f);
    }
    q.instance("hull",hullTransform(q.t,V{-3.29f-.647f*x,0,10.11f-.511f*x},1.146f));
    V p=floatingSheet(q,3.66f,-.223f-.073f*(b-256),0,card,true);
    rack(q,lerp(V{0,5.96f,.57f},p,fade(259,268,b)),13.441f+5.49f*x,37);
    s.shadow=pack(lerp(V{0,5.81f,0},card,fade(260,268,b)),7.46f-5.231f*fade(260,268,b));
    s.water.z=.33f;s.look.x=-.29f;s.aim.w*=1.f+.211f*x;
    s.fx.y=.391f*sq(fade(287,288,b));
    s.fx.w=-.069f*u;
}
}
