#pragma once
// Local count begins at the first F downbeat after the hand and bells.
// The two cameras use the actual sound clock and move over the existing sets.
namespace resonance {
using afterglow::set;
constexpr float drop=44.587f, beat=60.f/215;
inline float count(float t){return (t-drop)/beat;}
inline int lens(float b){
    constexpr float marks[]={0,4,8,16,20,24,30,32,39,40,44,48,144,152,156,160,168,176,184,192,560,568,572,576,584,588,592,600,604,608,616,624};
    return upper_bound(begin(marks),end(marks),b)-begin(marks);
}
// Carry some speed through each bend. Let each new view hit a moving foreground.
inline float ride(float x,float a=.18f,float z=.84f){
    float u=sat(x);
    return .15f*u+.515f*travel::step(-.114f,a,.541f,u)+.335f*travel::step(.44f,z,1.117f,u);
}
inline void petalsInFlight(Shot&q,float b){
    auto&s=q.s; float t=q.t;
    if(b<8){
        float p=ride(b/8),m=ride(fract(.25f*b));
        float x=7.971f*(.28f*b/8+.72f*p);
        set(q,496+x,t); wreath(q,x);
        V o={-.087f,-4.87f,3.797f};
        if(b<4){
            V e=travel::arc({1.491f,-4.28f,5.716f},o,m,-24.f,-1.46f,.172f);
            q.camera(e,o,36.4f);
        }else{
            V e=travel::arc({-.83f,-4.412f,7.42f},o,m,27.f,1.467f,.715f);
            q.camera(e,o,32.02f);
        }
        rack(q,V{-.18f,-4.782f,3.91f},16.7f,37);
        s.fx.y=.206f*pulse(b,2.2f);
    }else if(b<16){
        float p=ride((b-8)/8,.114f,.884f);
        set(q,504+7.995f*p,t);
        wreath(q,8+7.995f*p);
        V aim={.07f,-4.934f-.281f*p,1.84f};
        q.camera(travel::arc({5.12f,-1.93f,12.6f},aim,p,-46,-14.38f,-5.41f),aim,37.61f);
        rack(q,V{0,-3.8f,2.17f},12.4f,33);
    }else if(b<24){
        float p=ride((b-16)/8,.294f,.724f);
        set(q,112+7.978f*p,t);afterglow::dew(q,7.978f*p);
    }else if(b<32){
        float u=(b-24)/8,p=ride(u,.263f,.797f);
        set(q,488+7.98f*p,t);blossoming(q,p*7.98f);
        V aim={0,.168f,.197f};
        float d=1.63f+.37f*travel::step(-.84f,1.17f,4.16f,b-24)-1.046f*travel::step(3.13f,6.41f,8.33f,b-24);
        float a=-.81f+1.39f*p;
        q.camera(aim+circle(a)*d+Y*(.43f+1.12f*p-.56f*sq(p)),aim,35.16f);
        rack(q,V{0,.211f,.246f},18.7f,36);
    }else if(b<40){
        float p=ride((b-32)/8,.16f,.733f);
        set(q,512+7.96f*p,t);gust(q,7.96f*p);
        V aim={0,-4.077f+.47f*p,1.021f};
        q.camera(travel::arc({-10.28f,-7.27f,21.71f},aim,p,46.3f,11.71f,4.53f),aim,42.64f);
        rack(q,V{.016f,-4.07f,2.09f},8.17f,39);
        s.fx.z=1;s.fx.y+=.34f*sq(fade(38.53f,40,b));
    }else{
        float p=ride(fract((b-40)/4),.211f,.693f);
        float x=11.978f*p+(b<44?0:12);
        set(q,520+x,t);sanctuary::driftwood(q);
        V rose={.31f*sinf(.184f*x),.082f+.021f*cosf(1.37f*x),10.97f-.11f*x};
        V eye=b<44?rose+circle(-.712f+1.14f*p)*(2.973f-1.371f*p)+Y*(.286f+.79f*p):
          rose+circle(.263f+.814f*p)*(1.68f-1.11f*p)+Y*(1.89f+3.42f*p);
        q.camera(eye,rose+Y*.084f,35.91f);
        rack(q,rose+Y*.134f,16.f,38);s.fx.z=1;s.fx.y*=.36f;
    }
    s.aim.w*=1.04f;
}
}
namespace resonance {
// A single downward gesture goes from the fingers to the surface. The same
// energy carries horizontally across the arches before the filter closes.
inline void runToWater(Shot&q,float b){
    auto&s=q.s;
    auto at=[&](float first,float n=8.f){return ride((b-first)/n,.181f,.821f);};
    if(b<152){
        afterglow::fingertips(q);
        float p=at(144),grow=fade(144,148.83f,b),fall=sq(max(0.f,b-150.04f));
        V tip={-.218f-.032f*grow,7.21f-.099f*grow-.139f*fall,2.314f+.084f*grow};
        V aim=lerp(V{-.148f,7.48f,2.193f},tip,fade(144,149,b));
        V eye=lerp(V{1.73f,8.03f,5.42f},V{-.29f,7.24f,3.73f},p);
        eye.y-=.077f*fall;
        q.camera(eye,aim,33.63f);
        rack(q,lerp(aim,tip,fade(146,149,b)),17.67f,36);
        s.fx.y+=.181f*pulse(b-144,2.87f);
    }else if(b<160){
        afterglow::impact(q);
        float a=max(0.f,(156-b)*BeatSeconds);
        V center=Y*swell(ZERO,q.t,s.water.z);
        V aim=center+Y*(.012f+.216f*a+.064f*a*a);
        float p=at(152,4),u=at(156,4);
        V eye=lerp(V{-.294f,.35f,.857f},V{.054f,.112f,.421f},p);
        eye=lerp(eye,V{.595f,.571f,1.215f},u);
        q.camera(eye,aim,32.91f);
        rack(q,aim,10.7f,42);
        s.fx.y+=.113f*pulse(b-156,2.45f);
    }else{
        sanctuary::drifting(q);
        float u=(b-160)/32;
        V card={.62f-1.23f*u,.015f,12.21f-.84f*u};
        card.y+=swell(card,q.t,s.water.z);
        if(b<168){
            float p=at(160);
            V eye=lerp(V{3.46f,.64f,30.74f},V{-1.73f,3.69f,18.61f},p);
            V aim=lerp(V{-.061f,2.58f,7.41f},V{-.94f,1.41f,8.311f},p);
            q.camera(eye,aim,44.82f);
            rack(q,aim,6.69f,34);
        }else if(b<176){
            float p=at(168);
            V eye=lerp(V{2.167f,1.816f,17.36f},V{-.253f,.587f,13.16f},p);
            V aim=lerp(V{-.94f,.59f,10.36f},card,fade(168,173.83f,b));
            q.camera(eye,aim,39.12f);
            rack(q,aim,11.71f,35);
        }else{
            float x=at(176),z=at(184);
            float a=-.71f+1.36f*x+.84f*z;
            float d=2.61f-1.81f*x+.29f*z;
            V eye=card+circle(a)*d+Y*(1.23f+.54f*x+.26f*z);
            q.camera(eye,card,36.67f-.83f*x+4.19f*z);
            rack(q,card,15.33f,41);
        }
        s.fx.y+=.174f*(pulse(b-160,2.15f)+pulse(b-168,3.1f)+pulse(b-176,3.1f));
    }
}
}
