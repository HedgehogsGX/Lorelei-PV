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
        float rise=(.32f*travel::step(176.1f,178.49f,181.84f,b)+.68f*travel::step(181.93f,185.96f,190.86f,b));
        V eye={-3.83f,2.41f,32.39f};
        V aim={0,7.36f,0};
        eye+=norm(aim-eye)*(4.87f*enter);
        q.camera(lerp(eye,V{2.08f,9.66f,19.33f},rise),
                 lerp(aim,V{0,11.77f,0},rise),35.57f);
    }else if(b<208){
        float silver=travel::step(194.57f,198.48f,203.95f,b);
        V aim={.03f,14.29f,.1f};
        q.camera(travel::arc({-2.07f,12.61f,5.37f},aim,silver,23,.63f,.83f),aim,37.7f);
    }else{
        float speed=(.76f*travel::step(208.28f,213.98f,217.85f,b)+.24f*travel::step(218.34f,221.51f,224.11f,b));
        float lift=travel::step(212.7f,216.47f,220.1f,b);
        V eye=V{1.16f,4.94f,26.2f}+V{-2.41f,1.19f,-18.77f}*speed+Y*(3.27f*lift);
        q.camera(eye,lerp(V{.06f,7.97f,0},V{-.03f,9.96f,.31f},lift),42.8f);
    }
    q.s.edits.w=1.f-.92f*fade(188,193,b)*fade(211,207,b);
}
inline void detail(Shot&q){
    // Read the spiral from above before a single short view of her face.
    // The downstroke follows a falling light to the fingers.
    if(q.b<232){
        float descend=travel::step(223.86f,227.97f,231.74f,q.b);
        V aim={0,7.34f,.37f};
        V eye=travel::arc(V{5.311f,19.64f,8.27f},aim,descend,-34,3.18f,-1.33f);
        q.camera(eye,aim,47.8f);
        rack(q,aim+Y*2.06f,11.4f,39);
        q.s.shadow=pack(aim,6.51f);
        return;
    }
    float b=q.b;
    float cheek=travel::step(231.1f,233.56f,236.25f,b);
    float hand=travel::step(234.7f,238.99f,242.73f,b);
    float leave=travel::step(243.45f,246.42f,248.33f,b);
    V aim={-.06f,10.087f,.27f};
    V eye=travel::arc({-2.14f,10.27f,4.17f},aim,cheek,18,.12f);
    V target=lerp(V{.026f,10.11f,.46f},V{-.16f,7.25f,2.14f},hand);
    eye=lerp(eye,V{.68f,7.54f,4.61f},hand)+V{-.21f,-.23f,-.346f}*leave;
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
    room(q,v,spin,13.43f+.327f*sinf(.7f*t),.27f*sq(v.bass),b>=232);
    if(b>=208&&b<224)rapids::curtains(q,v);
    float h=5.47f+8.23f*fade(167,187,b)-6.97f*fade(221,240,b);
    float width=1.01f-.58f*motion::arch(b,189,201,215);
    stream(q,v,h,4.87f*width,(b-160.f)*.463f,1.084f*width,.37f);
    if(b<224){
        shoal::thread(q,t*.381f,.41f+.27f*v.high);
        shoal::eddies(q,.63f*t,.846f+.639f*v.high);
        s.fx.y=.246f*pulse(b-176,3.37f)+.074f*peak(b,191.97f,.42f)+.178f*fade(223.17f,224,b);
        s.fx.x=.071f*pulse(b-160,1.111f)+.05f*peak(b,192,.41f);
    }else{
        s.aim.w*=.86f+.14f*fade(228,242,b);
        s.fx.y=.146f*pulse(b-224,3.1f);
        floatDust(q,476,3.1f,.019f,.81f,831,Y*(10.f-3.f*fade(230,238,b)));
    }
}
// Out beyond the chamber, focus passes from the ruined bridge
// down to the varnish as it drifts across the empty skiff.
inline void drifting(Shot&q){
    auto&s=q.s;float b=q.b,u=(b-256)/32.f,x=fade(267,276,b);
    exterior(q,.21f,2.976f,.732f);
    s.water.z=.33f;
    s.sunRGB={1,.759f,.56f,.453f};
    s.fog={.392f,.246f,.179f,.025f};
    s.lens.z=.159f;
    V card={.62f-1.23f*u,.013f,12.21f-.84f*u};
    // Arrive a little behind the focus change. Leave space for the print
    // to travel independently of the lens.
    if(b<272){
        float down=travel::step(256.86f,262.48f,270.82f,b);
        q.camera(lerp(V{2.09f,2.49f,26.78f},V{.46f,.89f,16.08f},down),
                 lerp(V{-.26f,2.24f,9.13f},V{.067f,.78f,11.85f},down),48.68f);
    }else{
        float drift=travel::step(273.5f,280,286.68f,b);
        q.camera(lerp(V{-.59f,1.903f,12.94f},V{-.26f,1.931f,12.42f},drift),
                 lerp(V{-.16f,.01f,11.68f},V{-.49f,.01f,11.47f},drift),35.71f);
    }
    rapids::causeway(q);
    q.instance("hull",hullTransform(q.t,V{-3.29f-.647f*x,0,10.11f-.511f*x},1.146f));
    V p=floatingSheet(q,3.66f,-.223f-.073f*(b-256),0,card,true);
    rack(q,lerp(V{0,3.41f,-3.41f},p,fade(263.57f,270.8f,b)),5.63f+13.27f*x,37);
    s.shadow=pack(lerp(V{0,5.81f,0},card,fade(260,268,b)),7.46f-5.231f*fade(260,268,b));
    s.look.x=-.21f;s.aim.w*=1.f-.094f*x;
    s.fx.y=.391f*sq(fade(287,288,b));
    s.fx.w=-.069f*u;
}
}
