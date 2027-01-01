#pragma once
// Use the same stone and the same stairs on either side of the blackout.
// Before the name is called the wires form a cage. After the first drum
// the seams open from the base to the crown, out into the camera.
namespace threshold {
inline void armature(Shot&q,V o,float a,float time,float lift){
    auto& g=q.g;
    V warm={1,.853f,.657f};
    V cool={.577f,.711f,1.f};
    constexpr int N=7;
    auto post=[&](int j,int level){
        float v=float(level)/3;
        float r=(level==0?4.76f:level==3?2.83f:5.487f);
        float opening=fade(.057f,.54f,lift-v*.333f);
        float delta=opening*(.577f+1.211f*rnd(7*j+451));
        float th=tau*j/N+a+level*.418f+delta*.36f;
        V p=o+circle(th)*(r+delta*6.61f);
        return p+Y*((v-.5f)*14.33f+.567f*cosf(j*1.796f+level)+opening*(1+v)*2.43f);
    };
    for(int k=0;k<N;k++)for(int l=0;l<4;l++){
        V p=post(k,l);
        V tint=lerp(cool,warm,rnd(k*371+l+816));
        float glow=.457f+.636f*sq(sin(k*4.331f+time*3.1f+l));
        glow+=1.18f*peak(lift,.17f+l*.177f,.141f);
        auto draw=[&](V v,float size,float scale){
            g.rod(p,lerp(v,p,fade(.28f,.951f,lift)*.47f),size,LAMP,tint*(glow*scale),4);
        };
        draw(post((k+1)%N,l),.0116f,1.376f);
        if(l){
            draw(post(k,l-1),.0131f,1.132f);
            draw(post((k+1)%N,l-1),.0087f,1.11f);
        }else draw(o-Y*9.84f,.0076f,.648f);
        if(l==3)draw(o+Y*(10.6f+3.85f*lift),.0098f,1.13f);
        g.crystal(p,X*.058f,Y*.197f,Z*.052f,LAMP,tint*(glow*1.68f),0,5);
    }
    for(int j=0;j<3;j++){
        V v=norm(ry(V{1,.271f*j,.331},a+1.32f*j));
        V w=rotate3(norm(cross(v,Y)),v,1.109f+.588f*j+.419f*lift);
        float radius=8.36f+.86f*j+lift*(3.71f+1.51f*j);
        g.ring(o,v*radius,w*radius,.0169f,LAMP,lerp(warm,cool,j*.43f)*(.448f+.251f*lift),224,5);
    }
}
// Close inserts alternate between the cast, the cloth and the folded
// silver spine. A different part of the name is exposed on each return.
inline void type(Shot&q,float part,float u){
    State&s=q.s;
    float open=1.f-expf(-5.2f*u);
    float burn=peak(u,.118f,.205f)+.43f*peak(u,.817f,.114f);
    float width=(part==2?2.422f:3.34f)*(.938f+.217f*open-.134f*u);
    s.world.w=13;
    s.edits={.423f+.527f*burn,.163f,0,part};
    s.score={1,.981f,width,1.053f-.201f*open+.086f*u};
    s.lens.w=.0049f+.004f*burn;
    s.fx.w=-.178f*(1.f-u);
    s.fx.x+=.136f*sq(1-open);
    s.look.x=.919f;
    s.aim.w*=.722f;
}
inline void overture(Shot&q){
    State&s=q.s;
    float b=q.b;
    if(b<144){
        float u=(b-143.25f)/.75f;
        q.b=117.21f+2.489f*u;
        closeChamber(q,secAt(q.b)-secAt(118));
        q.b=b;
        s.world.w=6;
        s.accent.w=.013f;
        s.fx.x=.348f*(1-u)+.312f*u;
        s.edits.x=.657f*(1.f-u);
        s.eye.w*=.786f+.63f*u;
        return;
    }
    float x=b-144.f,t=x*BeatSeconds;
    plainStudio(q,.311f+t,.02f);
    s.fog={.004,.005,.009,.0174f};
    s.lens={17.3f,28.71f,.113f,.00261f};
    s.air.x=.091f;
    if(x<4){
        bool hand=x>=2;
        float u=(x-(hand?2.f:0.f))*.5f,v=.521f*u+.479f*easeOut(u);
        V focus;
        if(!hand){
            focus=V{-1.33f,-1.82f-.603f*v,.47f};
            V pos=focus+circle(-2.019f+1.209f*v)*(3.765f-1.028f*v)+Y*(.287f-.619f*v);
            q.camera(pos,focus,37.54f,-.31f+.433f*v);
            s.sun=pack(norm(V{-.416f,.193f,.864f}),1.418f);
            s.sunRGB={1,.913,.764,.521};
            q.instance("summer",trs(V{-1.29f,-1.246f,-.317f},.596f,.41f,.322f,.527f),unit4,false);
            s.aim.w=.479f;s.look.x=.117f;
            s.accent.w=.641f;
        }else{
            focus=V{-.236f+.367f*v,-5.311f+.312f*v,3.527f};
            q.camera(V{1.644f-2.128f*v,-4.26f-.317f*u,6.631f-.751f*v},focus,38.123f,.259f-.361f*v);
            s.sun=pack(norm(V{.618f,.461f,.866f}),2.544f);
            s.sunRGB={1,.817f,.521f,.472f};
            q.instance("summer",trs(V{-1.694f,-5.23f,3.497f},.536f,.79f,.573f,.417f),unit4,false);
            q.instance("summer",trs(V{1.611f,-4.763f,3.87f},.411f,.131f,.618f,.447f),unit4,false);
            s.aim.w=.532f;s.look.x=.386f;
            s.fx.w=-.132f*sq(1.f-v);
        }
        q.instance("cast");
        rack(q,focus,19.37f,31);
        s.shadow=pack(focus,2.78f);
        s.center=pack(focus,.147f);
        for(int i=0;i<533;i++){
            int k=i*89+69;
            float ph=i*.19f+1.76f*t;
            V p=focus+circle(ph)*(1.019f+.194f*sinf(ph*4.f+t)+.301f*signedR(k+1));
            p+=Y*(.523f*sinf(2.1f*ph+1.f)+.241f*signedR(k+6));
            p+=ball(k+9)*sq(rnd(k+7))*.38f;
            float sz=.0091f+.023f*sq(rnd(k+4));
            spray::splinter(q.g,p,norm(ball(k+3)),sz,t,k,.219f+1.041f*sq(rnd(k+5)),i%7==1);
        }
        s.fx.x=.281f*sq(1-v);
        if(x>=1&&x<2)type(q,0,x-1.f);
        if(x>=2)s.edits.x=.463f*peak(x,2.131f,.179f);
    }else if(x<6){
        float u=(x-4.f)*.5f;
        float a=-1.72f+.839f*u+.081f*easeOut(u);
        V origin=circle(a)*(7.851f-2.068f*u)+Y*(.38f+2.46f*u);
        V look=circle(a+.321f)*2.421f+Y*(.991f*u);
        q.camera(origin,look,38.01f+.71f*u,-.419f+.922f*u);
        rack(q,look,16.23f,28);
        s.aim.w=.613f;
        s.lens.z=.096f;
        shawl(q.g,ZERO,1.14f,1.131f*u,1.426f*tau,-4.07f,4.938f,2.82f,-.963f,1.22f,.769f);
        fallingPipes(q,ZERO,1.1f,u,2.49f,12,6.42f);
        s.fx.x=.179f*(1-u);
        if(x>=4.75f)type(q,1,(x-4.75f)*.8f);
    }else{
        float u=(x-6.f)*.5f;
        V view=circle(.671f-.961f*u)*(3.991f-1.431f*u)+Y*(.626f-.833f*u);
        q.camera(view,Y*.046f,39.17f,.14f-.381f*u);
        s.aim.w=.311f+.211f*sq(u);
        s.accent.w=.347f;
        s.lens.z=.0791f;
        nacre(q.g,ZERO,1.283f,t,.031f+.817f*u,.372f-.657f*u,-.371f,.069f,.476f);
        if(x>=6.75f)type(q,2,(x-6.75f)*.8f);
    }
    floatDust(q,571,5.1f,.019f,.531f);
}
inline void name(Shot&q,float x){
    auto& s=q.s;
    plainStudio(q,.131f,0);
    q.camera(Z*11.1f,ZERO,35.f);
    float squeeze=powf(1.f-sat((x-.317f)*.787f),4.013f);
    s.world.w=14;
    s.fog={0,0,0,0};
    s.air={0,0,0,0};
    s.edits.w=squeeze;
    s.look={0,0,1.36f,0};
    s.score={2,fade(.16f,.417f,x)*fade(3.683f,3.276f,x),.249f+1.132f*squeeze-.014f*x,.507f};
    s.fx.z=fade(.124f,.261f,x);
    s.aim.w=.006f;
}
}
