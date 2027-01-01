#pragma once
namespace sanctuary {
// This rose floats where the print fell through. Seen in silhouette
// first, then from above as the paired lights catch up with it.
inline void driftwood(Shot&q){
    Sound v(q,false);air(q,v,.31f);
    auto&s=q.s;
    float b=q.b,t=q.t,x=b-520;
    auto m=phrase::sample(motion::cadence(x,{{3.78,2.7,2.34,.37},{11.82,3.1,2.91,.48},{18.16,2.79,2.97,.32}}),{
        {0,{-.74,1.61,.23,-.18},{0,.034,.04,31.92}},
        {4,{-.26,2.21,.38,.113},{.047,.111,-.136,36.11}},
        {9,{.38,1.81,1.37,.417},{.04,.041,.01,36.1}},
        {14,{1.37,1.59,1.86,-.213},{-.033,.037,.074,33.21}},
        {18,{1.04,2.18,.831,-.28},{.02,.061,.03,32.87}},
        {21,{.21,2.91,.321,-.15},{-.03,.24,.01,35.87}},
        {24,{-.094,7.76,.476,.027},{.07,2.76,-.46,43.17}}
    });
    V p={.31f*sinf(.184f*x),.082f+.021f*cosf(1.37f*x),10.97f-.11f*x};
    q.camera(phrase::orbital(m,p),p+m.aim.xyz,m.aim.w,m.eye.w);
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
    rack(q,lerp(p+Y*.094f,V{0,5,.73f},sq(clear)),23.19f-12*clear,41);
    s.fx.x=.26f*sq(clear);
    s.fx.y=.29f*sq(sq(clear));
}
// Use the same staircase twice. This pass follows its inner edge.
// The rim carries the fast notes, the lens follows the longer line.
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
    float chase=fade(0,9,x),reveal=fade(21,37,x),sun=fade(24,55,x);
    air(q,v,.41f*(1.f-sun));
    float turn=.186f;
    float j=-6.14f+1.21f*x+.0043f*x*x;
    V stair=stairPoint(j,0,turn);
    V along=stairPoint(j+7.81f,0,turn);
    V outside=norm(stair-Y*stair.y);
    V eye=stair-outside*(1.863f-.467f*chase+.69f*fade(16,32,x))
              +Y*(1.941f+.384f*cosf(x*.291f)+.611f*(1-chase));
    V aim=along+Y*1.06f;
    auto rail=phrase::sample(x,{
        {21, {-2.936,6.83,7.17,.391},{-.37,8.733,-1.65,47.17}},
        {30, {-4.163,5.17,11.6,.716},{.36,12.75,.11,42.68}},
        {36, {-5.151,5.53,14.05,.231},{.29,14.18,-.19,39.37}},
        {42, {-5.92,6.18,15.86,-.217},{-.09,16.31,-.31,39.43}},
        {48, {-6.91,6.86,21.9,-.316},{-.12,14.71,.24,44.3}},
        {54, {-8.37,6.31,25.47,.29},{-.06,11.56,.23,52.6}},
        {59, {-9.92,3.94,26.31,1.107},{.023,10.43,.29,54.4}},
        {64, {-11.28,2.31,22.41,1.551},{.14,10.11,.23,46.7}}
    });
    float cast=fade(21,32,x);
    q.camera(lerp(eye,phrase::orbital(rail),cast),lerp(aim,rail.aim.xyz,cast),
      lerp(42.7f+6.43f*chase,rail.aim.w,cast),lerp(-.21f+.76f*chase+.187f*cosf(.301f*x),rail.eye.w,cast));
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
    s.fx.x=.314f*pulse(x,.911f)+.13f*fade(54,64,x);
    s.lens.z=.146f+.082f*v.high;
    s.look.z=1.128f;
    if(x>11)s.water.w=0;
    s.edits.w=1.f-.943f*fade(38,46,x);
}
}
