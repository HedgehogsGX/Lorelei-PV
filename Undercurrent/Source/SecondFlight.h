#pragma once
namespace sanctuary {
// This rose floats where the print fell through. Seen in silhouette
// first, then from above as the paired lights catch up with it.
inline void driftwood(Shot&q){
    Sound v(q,false);air(q,v,.31f);
    auto&s=q.s;
    float b=q.b,t=q.t,x=b-520;
    V p={.31f*sinf(.184f*x),.082f+.021f*cosf(1.37f*x),10.97f-.11f*x};
    if(b<532){
        float follow=travel::step(523.9f,527.96f,531.99f,b);
        q.camera(V{-.56f,.37f,12.86f}+V{.46f,.19f,-1.07f}*follow,
                 V{.16f,.176f,10.51f}-Z*(.82f*follow),32.17f);
    }else{
        float away=travel::step(534.25f,540.31f,544,b);
        V aim={-.027f,.083f,9.169f};
        q.camera(travel::arc({.18f,3.85f,9.98f},aim,away,19,-1.35f),aim,40.6f);
    }
    float clear=fade(16,24,x);
    room(q,v,.22f,13.74f,0);
    V N=norm(V{.19f*sinf(.83f*x),1,.271f+.143f*cosf(.673f*x)});
    wildRose(q,p,X,cross(N,X),.631f,.929f,.273f*x,530,true);
    for(int i=0;i<2;i++){
        float k=i?1:-1;
        auto path=[&](float u){
            float phase=.567f*x-.16f-u*2.4f;
            float h=fade(15,23,x-3*u);
            return p+k*circle(phase)*(.827f+.83f*u+1.38f*h)+Y*(.184f+.133f*cosf(phase)*k+3.87f*h)-Z*3.f*h;
        };
        float energy=fade(1,9,x)*(.63f+.54f*v.high);
        if(energy>.001f){
            V tint=i?s.second.xyz:s.accent.xyz;
            seedLight(q,path(0),.032f,tint,energy*1.31f);
            q.g.tube(98,5,path,energy*.0071f,LAMP,tint*energy*3.67f,0,.029f);
        }
    }
    petalTide(q,p,.89f,.71f*t,.911f,214,631,false);
    floatDust(q,612,2.3f,.012f,.651f,451,p);
    s.water.z=.166f+.061f*q.kick;
    s.aim.w=.49f+.123f*v.light;
    s.shadow=pack(p,1.6f);
    s.fx.z=fade(0,.77f,x);
    rack(q,p+Y*.094f,21.13f-12*clear,41);
    s.fx.x=.052f*sq(clear);
    s.fx.y=.29f*sq(sq(clear));
}
// The climbing lights carry the fast notes along the inner rim.
inline void procession(Shot&q,Sound &v,float spin,float j,float gain){
    for(int i=0;i<2;i++){
        float d=i?1.f:-1.f;
        auto path=[&](float a){
            float z=j-11.6f*a;
            V p=stairPoint(z,0,spin);
            float phase=z*.73f+q.t*.51f;
            V normal=norm(V{p.x,0,p.z});
            return p+normal*(d*.971f*cosf(phase)+v.open*.8f)+Y*(1.076f+d*.641f*sinf(phase));
        };
        V hue=i?q.s.accent.xyz:q.s.second.xyz;
        q.g.tube(136,5,path,.023f,LAMP,hue*(2.34f+.74f*v.high)*gain,0,.023f);
        seedLight(q,path(0),.092f,hue,gain*1.72f);
        for(int l=0;l<612;l++){
            int k=l*79+i*937;
            float z=fract(rnd(k+1)-q.t*.36f);
            V pos=path(z)+ball(k+7)*(.03f+.51f*z);
            q.speck(pos,.018f+.057f*rnd(k+4),hue*(1.67f+.71f*v.high)*(1.f-z)*gain);
        }
    }
}
inline void climb(Shot&q){
    auto&s=q.s;float b=q.b,t=q.t;
    Sound v(q,false);
    float x=motion::cadence(b,{{548,3.9,3.19,.54},{556,3.51,4.13,.36},
           {568,4.1,4.37,.51},{576,3.1,3.83,.38},{587.89,3.44,4.73,.31},
           {596,3.12,4.4,.41},{604,3.11,3.87,.46}})-544.f;
    float reveal=fade(21,37,x),sun=fade(24,55,x);
    air(q,v,.41f*(1.f-sun));
    float turn=.186f;
    float j=-6.14f+1.21f*x+.0043f*x*x;
    // Stay inside the curve of the lower steps while the lights overtake
    // us. Their path continues through the cut to the outside of the stair.
    if(b<560){
        float run=travel::step(545.25f,553.48f,560,b);
        V eye=lerp(V{-.78f,1.87f,11.2f},V{-6.78f,3.83f,2.27f},run);
        V aim=lerp(V{-8.31f,2.46f,2.19f},V{-7.18f,4.99f,-6.77f},run);
        q.camera(eye,aim,46.71f);
    }else if(b<576){
        // The first lift and the answering accent overlap.
        float lift=travel::step(560,564.49f,574,b);
        float clear=travel::step(567,571.97f,575.81f,b);
        float climb=.623f*lift+.377f*clear;
        V eye=V{-2.83f,4.09f,17.38f}+V{-4.41f,10.46f,-2.83f}*climb;
        q.camera(eye,V{-.19f,7.51f,.44f}+Y*(9.76f*climb),42.11f);
    }else if(b<592){
        float flash=travel::step(576,580.14f,585.47f,b);
        V aim={.03f,14.73f,.03f};
        q.camera(travel::arc({3.57f,11.21f,6.58f},aim,flash,-26,1.1f,1.27f),aim,39.36f);
    }else{
        // Brief top view, then the silver point grows in the last two bars.
        float turnIn=travel::step(592.21f,595.97f,604,b);
        float dive=travel::step(598.92f,606.3f,608,b);
        V pivot={-.13f,11.39f,.23f};
        V eye=travel::arc({-4.81f,25.08f,9.87f},pivot,turnIn,36,1.07f);
        eye+=norm(pivot-eye)*(6.47f*dive);
        q.camera(eye,pivot+Y*(2.32f*dive),51.79f);
    }
    s.sun=pack(norm(V{.218f,.921f,.326f}),2.51f+.38f*v.bass+.512f*sun);
    s.sunRGB={1,.847f,.738f,.39f+.17f*sun};
    s.shape.z=.042f+.128f*sun;
    s.fog=pack(lerp(V{.006,.006,.016},V{.126,.103,.079},sun),.0176f);
    room(q,v,turn,13.35f+.96f*sun,.471f*v.high);
    procession(q,v,turn,j+5.6f,1);
    shoal::eddies(q,t*.717f,.92f+.69f*v.high);
    petalTide(q,Y*(1.71f+17.64f*sq(reveal)),6.49f,t*1.61f,2.7f,446,102,true);
    s.aim.w*=.91f;
    s.fx.y=.171f*pulse(x,3.51f)+.127f*peak(x,32,.67f)+.51f*sq(fade(62.1f,64,x));
    s.fx.x=.079f*pulse(x,.911f);
    s.lens.z=.146f+.082f*v.high;
    s.look.z=1.128f;
    if(b>=560)s.water.w=0;
    s.edits.w=1.f-.943f*fade(38,46,x);
}
}
