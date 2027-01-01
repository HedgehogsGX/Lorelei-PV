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
        // Through the threshold, rest on the figure, then lift with the lights.
        float enter=travel::step(160,162.75f,167.5f,b);
        float rise=travel::step(173.75f,183.5f,191.87f,b);
        V eye={-3.83f,2.41f,32.39f};
        V aim={0,7.36f,0};
        eye+=norm(aim-eye)*(4.87f*enter);
        q.camera(lerp(eye,V{2.08f,9.66f,19.33f},rise),
                 lerp(aim,V{0,11.77f,0},rise),35.57f);
    }else if(b<208){
        float silver=travel::step(194.75f,198.5f,205.5f,b);
        V aim={.03f,14.29f,.1f};
        q.camera(travel::arc({-2.07f,12.61f,5.37f},aim,silver,23,.63f,.83f),aim,37.7f);
    }else{
        float fall=travel::step(208,214.5f,221.18f,b);
        V eye=lerp(V{6.45f,9.77f,16.67f},V{-.52f,3.89f,14.95f},fall);
        q.camera(eye,lerp(V{0,10.77f,0},V{-.27f,8.33f,.2f},fall),44.61f);
    }
    q.s.edits.w=1.f-.92f*fade(188,193,b)*fade(211,207,b);
}
inline void detail(Shot&q){
    // A single close take. Pass the cheek, wait for the pickup, then
    // follow the fall of the light down to the hand, carrying focus with it.
    float b=q.b;
    float cheek=travel::step(224.4f,228.18f,232,b);
    float hand=travel::step(235.19f,239.5f,244.1f,b);
    float leave=travel::step(250.5f,253,255.97f,b);
    V aim={-.06f,10.087f,.27f};
    V eye=travel::arc({-1.61f,10.26f,3.19f},aim,cheek,18,.12f);
    V target=lerp(V{.026f,10.11f,.46f},V{-.16f,7.25f,2.14f},hand);
    eye=lerp(eye,V{.68f,7.54f,4.61f},hand)+V{.13f,.16f,.71f}*leave;
    aim=lerp(aim,V{-.057f,7.21f,2.12f},hand);
    q.camera(eye,aim,34.6f);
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
    // Arrive a little behind the focus change. Leave space for the print
    // to travel independently of the lens.
    if(b<272){
        float down=travel::step(260.5f,265.9f,270.8f,b);
        q.camera(lerp(V{1.38f,1.73f,18.31f},V{.46f,.87f,16.08f},down),
                 lerp(V{.22f,2.18f,11.88f},V{.067f,.78f,11.85f},down),48.68f);
    }else{
        float drift=travel::step(273.5f,280,286.68f,b);
        q.camera(lerp(V{-.59f,1.903f,12.94f},V{-.26f,1.931f,12.42f},drift),
                 lerp(V{-.16f,.01f,11.68f},V{-.49f,.01f,11.47f},drift),35.71f);
    }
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
