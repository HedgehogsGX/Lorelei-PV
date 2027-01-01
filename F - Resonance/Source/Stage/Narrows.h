#pragma once
namespace rapids {
// Sand over the remains of the piers. Pieces of the same ivory arch
// as on the riverbank stand at staggered depths along the channel.
inline void reef(Mesh&g){
    for(int j=0;j<47;j++){
        int k=173*j+472;
        float z=36.f*rnd(k)-5.14f;
        float d=(j%2?1.f:-1.f);
        float s=.68f+2.54f*rnd(k+3);
        V p={d*(4.21f+.62f*s+2.46f*rnd(k+5)),.07f,z};
        rockface(g,k,p,V{s,1.24f*s,s*.83f},11,7,.31f*d,DARKROCK,V{.372,.596,.713});
    }
    for(int i=0;i<282;i++){
        int k=i*265+193;
        V p={signedR(k)*6.f,-.39f,rnd(k+1)*43.f-9.f};
        float size=.051f+.34f*sq(rnd(k+2));
        g.ellipsoid(p,X*size,Y*size*.67f,Z*size*.7f,IVORY,pale*.52f,7,4);
    }
    g.patch(96,171,[=](float a,float b){
        float x=(.5f-a)*30.f,z=46.f*b-10.f;
        return V{x,-.461f+.063f*sinf(x*1.97f+z*3.28f)+.28f*noise2(x*.83f,z*.84f),z};
    },IVORY,V{.281,.478,.491});
}
// The reeds bend more at the tips, leaving a clear route for the fish.
inline void eelgrass(Shot&q){
    for(int i=0;i<312;i++){
        int k=17*i+673;
        float z=34.f*rnd(k)-5.f;
        if(z>q.s.eye.z+1.f)continue;
        float x=(i%2?-1.f:1.f)*(2.27f+2.79f*rnd(k+1)+.48f*sinf(z));
        float len=1.18f+3.97f*sq(rnd(k+2));
        float width=.073f+.1f*rnd(k+3);
        float t=q.t*1.69f+z*.57f;
        V root={x,-.71f,z};
        auto ribbon=[&](float w,float y){
            float a=t-4.2f*y;
            V p=root+V{.64f*y*y*sinf(a),y*len,y*(.93f+.34f*cosf(a))};
            return p+circle(a+.38f*y)*width*((w-.5f)*2*(1-y*y));
        };
        q.g.patch(2,13,ribbon,SILK,lerp(V{.031,.171,.163},V{.124,.317,.406},rnd(k+4)));
    }
}
inline void scattered(Shot&q){
    q.instance("reef",Identity,unit4,false);
    q.instance("broken",trs(V{0,-2.4f,-30.4f},.78f,.59f),unit4,false);
    for(int j=-2;j<=2;j++){
        q.instance("schist",trs(V{5.72f*j,-1.74f,-15.62f+1.42f*sinf(3.73f*j)},1.1f+.42f*abs(j),.84f*j),unit4,false);
    }
    q.instance("arch",trs(V{.3f,-1.36f,23.3f},.79f,-.18f,0,.114f),unit4,false);
    q.instance("arch",trs(V{-.47f,-1.13f,10.59f},.94f,.361f,0,-.237f),unit4,false);
    q.instance("arch",trs(V{-7.9f,-2.4f,-4.f},1.214f,.51f,.12f,.37f),unit4,false);
    for(int i=0;i<16;i++){
        int k=i*81;
        float h=2.04f+10.5f*rnd(k+1);
        V p={i%2?-4.86f:5.14f,-1.f,2.66f*i-8.4f};
        V y=norm(V{.33f*signedR(k+2),1,.21f*signedR(k+3)});
        q.g.rod(p,p+y*h,.37f,IVORY,bone,17);
        for(int a=0;a<3;a++)
            q.g.rod(p+y*(h-.21f*a),p+y*(h+.13f-.21f*a),.469f,BRASS,gild*.61f,17);
    }
    eelgrass(q);
}
// A procession threading between the piers, then seen in profile
// against the broken window. Motion is in world space, including the
// tail beat. The school is deepest at its head and thins at the tail.
inline void riverSchool(Shot&q,bool window,V centre,V up,V normal){
    float t=q.t,x=q.b-320;
    for(int j=0;j<(window?82:74);j++){
        int k=71*j+1141;
        float y=rnd(k+2);
        float scale=.35f+.52f*sq(rnd(k+17));
        V p,dir;
        if(!window){
            float z=24.6f-1.72f*x+8.6f*signedR(k+4);
            float w=.384f*z;
            float a=x*.36f+1.42f*signedR(k+3);
            p=V{1.75f*sinf(w)+1.19f*signedR(k+7),
                3.48f+.76f*cosf(w)+.86f*signedR(k+5)+.3f*sinf(a),z};
            dir=V{-.71f*cosf(w),.27f*sinf(w)+.14f*cosf(a),-1.f};
            if(p.z>q.s.eye.z-1.03f)continue;
            scale*=fade(1.12f,2.62f,q.s.eye.z-p.z);
        }else{
            float a=.29f*(x-16.f)-.61f-2.86f*y+.34f*signedR(k+1);
            V d=X*cosf(a)+up*sinf(a);
            V tangent=up*cosf(a)-X*sinf(a);
            float r=2.37f+.66f*signedR(k+3)+.47f*sinf(2.1f*a);
            p=centre+d*r+normal*(2.01f+1.16f*signedR(k+5)+.53f*sinf(1.46f*a));
            dir=tangent+d*(.356f*cosf(2.1f*a))+normal*(.24f*cosf(a));
            scale*=1.1f;
        }
        if(scale<.014f)continue;
        dace(q,p,dir,scale,t*16.8f+k,.53f*sinf(k+t*2.f),1.9f);
    }
}
inline void narrows(Shot&q){
    float b=q.b,t=q.t,x=b-320;
    Sound v(q,false);auto&s=q.s;
    deepWater(q,.08f);s.water.y=16.1f;s.water.z=.78f;
    s.fog={.003,.031,.079,.073};
    s.sunRGB={.51,.864,1,.263};s.sun=pack(norm(V{-.26f,.79f,-.67f}),1.96f);
    s.shape={.81f,2.77f,0,t*.09f};
    s.look.x=-.52f;s.lens={5.66f,21,.133f,.0011f};s.aim.w=1.06f;
    V centre={0,7.86f,-4.18f},up=rx(Y,.789f),N=rx(Z,.789f);
    bool window=b>=336;
    float run=.28f*x/16.f+.72f*travel::step(320,329.98f,336.3f,b);
    if(!window){
        float rise=travel::step(328,333.47f,336.4f,b);
        V eye={-1.37f+2.6f*run+.75f*sinf(PI*run),2.06f+.57f*run+1.38f*rise,32.12f-27.58f*run};
        V aim={.91f-.67f*run,4.24f+3.16f*rise,eye.z-10.47f};
        q.camera(eye,aim,53.31f,0,7.9f);
    }else{
        // First let the school cross. Clear the aperture on the pickup.
        float pan=travel::step(336,339.48f,344.59f,b);
        float fly=travel::step(343.88f,350.04f,353.71f,b);
        V eye=centre+N*(8.47f-8.16f*fly)+X*(2.71f-2.86f*pan);
        q.camera(eye,centre-N*4.f,54.5f,0,7.9f-4.21f*fly);
    }
    scattered(q);
    // A tilted rose window catches the caustics. The opening is real.
    q.instance("rose",matrix4(X*5.1f,up*5.1f,N*5.1f,centre),unit4,false);
    for(int j=0;j<3;j++){
        float r=4.12f+.601f*j;
        q.g.ring(centre-N*.14f,X*r,up*r,.098f,IVORY,pale,164);
        q.g.ring(centre+N*.083f,X*r,up*r,.017f,LAMP,iceWhite*(.431f+.48f*v.high),164);
    }
    for(int j=0;j<2;j++){
        float sign=j?1:-1;
        auto at=[&](float w){
            if(!window){
                float z=q.s.eye.z-6.91f+4.86f*w;
                float a=z*.47f+.61f*x;
                return V{1.35f*sinf(.384f*z)+sign*1.42f*cosf(a),3.98f+.76f*cosf(.384f*z)+sign*.79f*sinf(a),z};
            }
            float a=.411f*(x-16)-1.21f*w+j*PI;
            float radius=2.83f*(1-travel::step(342,346,351,b-3*w))+.34f;
            return centre+(X*cosf(a)+up*sinf(a))*radius+N*(1.26f+1.24f*w-3.37f*fade(346,351,b-w));
        };
        wakeLight(q,j,at,.079f,1.33f);
    }
    riverSchool(q,window,centre,up,N);
    airBells(q,V{0,6,11},19.f,2840,.84f,1.52f);
    floatDust(q,1218,11.f,.024f,1.32f,772,V{0,6,q.s.eye.z-7.f});
    s.fx.y=.157f*pulse(x,3.1f)+.291f*sq(fade(350.15f,352,b));
}
}
