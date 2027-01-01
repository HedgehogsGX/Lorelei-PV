#pragma once
namespace sanctuary {
// The piano returns. Let the image of the boat linger. On the high notes
// droplets rise past the brass as the hull rocks in frame.
inline void line(Shot&q){
    float b=q.b,t=q.t;
    auto& s=q.s;
    if(b<408){
        homecoming(q);
        for(auto& d:q.layout)if(d.tag=="cast")d.tag="stone";
        s.fx.y*=.49f;
        return;
    }
    if(b<416){
        float u=prelude::drift(408,416,b);
        exterior(q,.163f,3.021f,.803f);
        V at={.073f,.023f,-.35f};
        skiff(q,V{-1.29f,0,-3.77f},.96f,false);
        V print=floatingSheet(q,3.71f,.381f+.198f*u,0,at,true);
        q.camera({.91f,.236f,1.46f},at+Y*.136f,33.6f);
        rack(q,print,32.4f,42);
        s.lens.z=.16f;
        s.water.z=.416f;
        s.shadow=pack(at,2.56f);fallenLeaves(q,at,1.74f,.085f,63);
        return;
    }
    if(b<436){
        float u=prelude::drift(416,436,b);
        q.b=32.f+16.f*u;q.t=t*.49f;
        prelude::brass(q);
        q.b=b;q.t=t;
        M boat=hullTransform(t*.49f,ZERO,0,.46f);
        V center=applyP(boat,hullPoint(.21f,1,1)+Y*.12f);
        for(int j=0;j<141;j++){
            int k=j*131+683;
            float v=fract(rnd(k+7)+u*(.633f+.57f*rnd(k+12)));
            float a=4.9f*rnd(k+1)+v*3.142f;
            V p=center+circle(a)*(.052f+.114f*rnd(k+16))+Y*(.339f*(v-.341f));
            float r=(.00017f+.0021f*sq(rnd(k+4)))*fade(0,.09f,v)*fade(1,.817f,v);
            if(r<.00001f)continue;
            q.g.sphere(p,r,CLEARWATER,pale,7,5);
            float glint=.16f+.49f*powf(.5f+.5f*cosf(2*PI*b*.5f+3.63f*j),7.f);
            q.speck(p,r*3.61f,gild*(glint+.19f*q.impact),1);
        }
        s.fx.w=.118f+.146f*u;s.aim.w*=.826f;
        s.fx.y=.061f*pulse(b-416,2.7f);
    }else{
        float u=prelude::drift(436,448,b);
        q.b=40+8*u;lookUp(q);q.b=b;
        s.up.w+=.029f*sq(u);
        s.fx.w=.261f*u;
        s.aim.w*=.78f;
        s.fx.y=.414f*sq(fade(446,448,b));
    }
}
// The two notes from the dark room find their way into a daylight grove.
inline void grove(Shot&q){
    float b=q.b,x=b-448,t=q.t;
    auto&s=q.s;
    august(q,.93f+.781f*fade(5,31,x));
    if(b<464){
        // Sweep past the near branches. Keep the clearing in the middle.
        float drift=.43f*travel::step(447.08f,449.98f,453.68f,b)+.57f*travel::step(454.07f,458.f,463.86f,b);
        V aim={.119f,-5.76f,.76f},eye={-7.4f,-10.72f,35.11f};
        q.camera(eye+V{10.53f,3.25f,-13.73f}*drift,aim+Y*(2.19f*drift),35.08f);
        q.foreground("aspen",trs(V{-7.41f,-11.91f,24.08f},1.79f,-.96f,.091f,.071f));
        q.foreground("aspen",trs(V{6.89f,-9.31f,15.14f},1.26f,-.67f,.21f,-.39f));
        s.look.w=29;
    }else{
        float turn=travel::step(464,470.98f,475,b);
        V aim={-.15f,-1.46f+.229f*turn,.36f};
        q.camera(travel::arc({-5.31f,-2.77f,8.34f},aim,turn,21,1.01f,.59f),aim,33.7f);
        rack(q,V{.146f,-.094f,.818f},13.41f,29);
    }
    q.instance(b<464?"stone":"cast");
    garden(q,Identity,0,false);
    q.instance("summit");
    q.instance("verge");
    q.instance("aspen",trs(V{-13.82f,-14.61f,4.81f},3.87f,-1.13f,-.19f,.09f),unit4,false);
    q.instance("aspen",trs(V{12.31f,-14.16f,6.02f},3.11f,1.16f,.061f,.02f),unit4,false);
    q.movingShadows=false;
    float rise=fade(1,28,x);
    s.shape.x=.59f+.322f*rise;
    s.sun=pack(norm(V{.78f,.45f,.173f}),1.551f+.431f*rise);
    s.sunRGB={1,.797,.642,.412};
    s.fog.w=.0021f;
    s.shadow=pack(lerp(V{0,-5.31f,0},V{.16f,-.13f,.63f},rise),10.17f-8.23f*rise);
    s.aim.w=.721f+.047f*q.kick;s.look.y=.003f;s.lens.z=.134f;
    s.fx.y=.261f*pulse(x,2.73f);s.fx.w=.031f+.074f*rise;
    petals(q,V{0,-3.91f,1.31f},7.44f,543,.713f,1.27f,1.131f);
    floatDust(q,1067,7.86f,.034f,.781f,628,V{0,-2.63f,.48f});
    for(int j=0;j<2;++j){
        auto path=[&](float a){
            float y=x-6.4f*a;
            float theta=y*.301f+j*PI;
            float r=6.81f-5.43f*fade(12,31,y);
            return circle(theta)*r+Y*(-8.6f+.316f*y+.783f*sinf(theta*.81f));
        };
        float gain=fade(0,3.7f,x)*fade(31,24,x);
        if(gain>.001f){
            V tint=j?V{.63f,.79f,1}:gild;
            q.g.tube(113,5,path,.024f,LAMP,tint*gain*2.6f,0,.04f);
            seedLight(q,path(0),.078f,tint,1.69f*gain);
        }
    }
}
}
