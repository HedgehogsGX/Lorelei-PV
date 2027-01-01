#pragma once
#include "Sanctuary.h"
namespace sanctuary {
// A view from the same bank at either end of the film. Moving along
// the optical axis keeps the horizon, focal length and perspective level.
inline void bankView(Shot &q,float distance) {
    V aim={0,7.36f,0}, eye={-3.83f,2.41f,32.39f};
    q.camera(eye+norm(aim-eye)*distance,aim,35.57f);
}
inline void firstCamera(Shot&q){
    float b=q.b;
    if(b<192){
        bankView(q,4.22f*motion::gate(172,190,b));
    }else if(b<208){
        q.camera({-2.07f,12.61f,5.37f},{.03f,14.29f,.1f},37.7f);
    }else{
        q.camera({6.51f,2.1f,16.71f},{-.31f,8.67f,.2f},44.61f);
    }
    q.s.edits.w=1.f-.92f*fade(188,193,b)*fade(211,207,b);
}
inline void detail(Shot&q){
    // Cut on the falling light from the face to the fingertips.
    bool portrait=q.b<240;
    V target=portrait ? V{.026f,10.11f,.46f} : V{-.16f,7.25f,2.14f};
    if(portrait){
        V eye={-1.61f,10.26f,3.19f};
        V centre={-.06f,10.087f,.27f};
        q.camera(eye+norm(centre-eye)*(.326f*motion::gate(226,238,q.b)),centre,34.6f);
    }else q.camera({.68f,7.54f,4.61f},{-.057f,7.21f,2.12f},33.73f);
    rack(q,target,17.1f,33);
    q.s.shadow=pack(target,2.77f);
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
    room(q,v,spin,13.43f+.327f*sinf(.7f*t),.27f*sq(v.bass),b>=224);
    float h=5.47f+8.23f*fade(167,187,b)-6.97f*fade(221,240,b);
    float width=1.01f-.58f*motion::arch(b,189,201,215);
    stream(q,v,h,4.87f*width,(b-160.f)*.463f,1.084f*width,.37f);
    if(b<224){
        shoal::thread(q,t*.381f,.41f+.27f*v.high);
        shoal::eddies(q,.63f*t,.846f+.639f*v.high);
        s.fx.y=.246f*pulse(b-160,3.37f)+.074f*peak(b,191.97f,.42f)+.178f*fade(223.17f,224,b);
        s.fx.x=.071f*pulse(b-160,1.111f)+.05f*peak(b,192,.41f);
    }else{
        s.aim.w*=.86f+.14f*fade(228,242,b);
        s.fx.y=.146f*pulse(b-224,3.1f);
        floatDust(q,476,3.1f,.019f,.81f,831,Y*(10.f-3.f*fade(230,238,b)));
    }
}
// The same print has been left on the river. Focus passes from the stone
// down to the varnish as it drifts across the empty skiff.
inline void drifting(Shot&q){
    auto&s=q.s;float b=q.b,u=(b-256)/32.f,x=fade(267,276,b);
    Sound v(q,false);air(q,v,.52f);
    V card={.62f-1.23f*u,.013f,12.21f-.84f*u};
    // The subject floats through the frame. Do not steer with the waves.
    if(b<272)q.camera({.86f,1.22f,17.52f},{.22f,1.89f,11.88f},48.68f);
    else q.camera({-.54f,1.903f,12.94f},{-.31f,.01f,11.55f},35.71f);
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
