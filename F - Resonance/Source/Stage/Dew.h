#pragma once
namespace afterglow {
// A bead runs down the folded edge of the leaf. Light from it crosses the
// bud, then the five petals unfold in the following angle.
inline void dew(Shot&q,float x){
    auto&s=q.s;float t=q.t;
    exterior(q,.58f,2.82f,.676f);s.water={};
    s.sun=pack(norm(V{-.39f,.67f,-.31f}),2.64f);
    s.sunRGB={1,.823,.57,.571};
    float roll=travel::step(.49f,3.98f,7.94f,x);
    V O={-.612f,-.072f,.14f};
    float tilt=.041f*sinf(t*2.86f);
    auto surface=[&](float u,float v){
        float w=(u-.5f)*2;
        float f=powf(max(.00001f,sinf(PI*v)),.89f);
        float edge=1+.019f*sinf(167.f*v)+.043f*sinf(19.f*v+3*w);
        return O+V{.973f*v,.169f*sinf(3.12f*v+.4f)+f*(.071f*abs(w)+.051f*w*cosf(5.1f*v)+.006f*w*w*sinf(38.f*v))+v*tilt,.274f*f*w*edge-.087f*sinf(PI*v)};
    };
    auto&g=q.g;
    g.patch(29,188,surface,LEAF,V{.038,.123,.024});
    s.stock.w=-1;
    g.tube(79,6,[&](float v){return surface(.5f,v)+Y*.002f;},.0053f,STEM,V{.309,.492,.111},0,.156f);
    for(int j=1;j<=13;j++){
        for(float side:{-1.f,1.f}){
            g.tube(17,3,[&](float a){return surface(.5f+side*a*.47f,.052f*j+.171f*a+.049f*a*a)+Y*.002f;},
                   .00109f,STEM,V{.181,.334,.118},0,.27f);
        }
    }
    V tip=surface(.536f,.381f+.469f*roll);
    V p=tip+Y*.037f;
    g.ellipsoid(p,X*.055f,Y*.044f,Z*.053f,CLEARWATER,iceWhite,37,25);
    for(int j=0;j<48;j++){
        int k=67*j;
        V point=surface(.5f+.43f*signedR(k+2),.1f+.78f*rnd(k+4));
        float r=.0016f+.0091f*sq(rnd(k+7));
        g.sphere(point+Y*(.53f*r),r,CLEARWATER,iceWhite,9,6);
    }
    V aim=lerp(V{-.147f,.143f,.071f},V{.113f,.086f,.071f},roll);
    if(q.clockF>49.f && q.clockF<51.31f){
        float z=fract(((q.clockF-44.587f)/BeatSeconds-16.f)/4);
        float v=.23f*z+.77f*travel::step(-.07f,.411f,1.15f,z);
        bool close=q.clockF>50.16839f;
        V e=close?circle(.64f-.993f*v)*(.573f-.189f*v)+Y*(.418f-.221f*v):circle(-.681f+1.13f*v)*(1.33f-.546f*v)+Y*(.541f+.084f*v);
        q.camera(p+e,p,26.76f);
    }else q.camera(travel::arc(V{-.33f,.547f,1.052f},aim,roll,18,.171f,.029f),aim,25.23f);
    rack(q,p,61.47f,58);
    q.speck(p+Y*.039f-Z*.018f,.069f,warmWhite*(.461f+1.3f*peak(x,4,.671f)),1);
    s.shadow=pack(V{0,.01f,.05f},.93f);
    s.fx.w=.124f*fade(4.f,8.f,x);
    s.lens.z=.139f;s.look.z=1.24f;
    wildRose(q,V{.29f,.131f,-.93f},X,norm(V{0,.633f,-.87f}),.461f,.19f,.1f*t,421);
    q.instance("summer",trs(V{-.76f,-1.69f,-1.62f},.947f,.61f,.23f),unit4,false);
    q.instance("summer",trs(V{.07f,-1.41f,-1.83f},1.01f,1.79f,.24f),unit4,false);
    floatDust(q,379,1.56f,.006f,.784f,782);
}
// Brief second flash of sun through the seed heads. The travelling sparks
// are still visible when the court opens out on the far bank.
inline void summer(Shot&q,float x){
    set(q,30.51f,q.t);
    meadow(q,7.6f+1.37f*x);
    auto &s=q.s;
    s.stock.z=.71f*peak(x,.21f,1.16f)-.39f*peak(x,4.43f,1.27f);
    s.fx.y+=.37f*pulse(x,2.4f);
    s.fx.w=.11f+.138f*fade(1,5,x);
    s.sunRGB={1,.941,.764,.617};
    s.aim.w=.692f;
    for(int i=0;i<2;i++){
        auto line=[&](float u){
            float w=x-1.27f*u;
            return V{-.997f+.358f*w,.219f+(i?1:-1)*.131f*sinf(1.33f*w),.3f+.38f*cosf(1.07f*w+i*PI)};
        };
        rapids::wakeLight(q,i,line,.0181f,.996f);
    }
}
}
