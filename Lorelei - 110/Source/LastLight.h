#pragma once
namespace sanctuary {
// A different register of the spiral. The rods chime in pairs. Each has
// its own attack and a short after-image on the droplets beneath it.
inline void cascade(Shot&q,Sound& v,float height,float amp,float phase){
    for(int i=0;i<58;i++){
        int k=283*i+811;
        float a=tau*i/58.f+phase;
        float r=3.161f+1.691f*rnd(k+2);
        V d=circle(a),n=cross(Y,d);
        float h=v.rim[i%8],accent=powf(.5f+.5f*cosf(3.f*a-q.b*1.57f),9);
        float l=.39f+1.67f*sq(rnd(k+7))+.43f*h;
        V pos=d*r+Y*(height+1.49f*sinf(2*a+.481f*q.t)+.98f*signedR(k+81)+amp*accent*.59f);
        float w=.017f+.043f*sq(rnd(k+30));
        V tone=lerp(pale,gild,rnd(k+3));
        float power=(.61f+1.37f*accent+1.624f*h)*amp;
        q.g.rod(pos,pos+Y*l,w,PRISM,tone,6);
        q.g.rod(pos+n*w,pos+n*w+Y*l,.007f+.009f*h,LAMP,tone*power,5);
        for(int m=0;m<19;m++){
            float z=fract(rnd(k+114*m)+q.t*(.29f+.21f*rnd(k+7)));
            V p=pos+Y*(l*.04f-z*(1.4f+1.41f*rnd(k+4)))+n*.17f*sinf(z*4.23f);
            q.speck(p,.021f+.053f*rnd(k+m),tone*(power*(1.f-z)),m%9==0?1:0);
        }
    }
}
inline void refrain(Shot&q){
    auto&s=q.s;float b=q.b,t=q.t,x=b-608;
    Sound v(q,false);air(q,v,.11f+.74f*fade(4,29,x));
    V focus;
    if(b<624){
        focus={0,15.17f,.21f};
        float through=travel::step(607.14f,611.97f,616.18f,b);
        q.camera(travel::arc({-4.71f,13.61f,13.28f},focus,through,15,3.05f,-.97f),focus,39.93f);
    }else{
        // Skim the dark water, letting three columns pass in silhouette.
        // The subject stays above the reflection through the slow lift.
        float lift=travel::step(624.08f,631.94f,638.04f,b);
        focus=lerp(V{-.03f,4.41f,1.31f},V{0,7.51f,.46f},lift);
        V eye=lerp(V{8.43f,.58f,20.44f},V{1.07f,3.47f,15.82f},lift);
        q.camera(eye,focus,43.16f);
        for(int j=0;j<3;j++){
            V pos={7.01f-1.43f*j,9.37f,17.11f-1.79f*j};
            rapids::pendant(q,pos,6.57f-.56f*j,1.07f,j*1.7f,.631f+.41f*v.high);
        }
    }
    room(q,v,.186f,14.31f-.843f*fade(0,17,x),.213f*v.high,false);
    cascade(q,v,14.81f+1.47f*fade(11,26,x),1.221f-.991f*fade(16,27,x),x*.074f);
    float down=fade(6,24,x);
    stream(q,v,14.67f-6.36f*down,2.71f+.88f*down,.597f*x,1.07f,.19f);
    if(b<624)s.water.w=0;s.edits.w=.121f;
    s.fx.x=.052f*v.high;
    s.fx.y=.189f*pulse(x,3.28f)+.053f*v.high;
    s.lens.z=.119f+.062f*v.high;
    s.aim.w*=.731f+.156f*down;
    rack(q,focus,b<624?13.3f:8.41f,34);
    s.shadow=pack(focus,5.16f-3.43f*fade(23,32,x));
}
inline void exchange(Shot&q){
    float b=q.b;auto&s=q.s;
    if(b<648){
        // From a golden ring of light to the oarlock on the river.
        float t=q.t;
        q.t=.43f*t;q.b=32+2*(b-640);
        s.frame.w=418+2.08f*(b-640);
        prelude::brass(q);
        q.t=t;q.b=b;
        s.fx.y=.193f*pulse(b-640,2.83f)+.211f*sq(fade(646.91f,648,b));
        s.stock.z=.353f*peak(b,644,.761f);
    }else{
        q.b=42.f+5.1f*prelude::drift(648,656,b);lookUp(q);q.b=b;
        float come=fade(652,656,b);
        s.aim.w=.76f-.214f*come;
        s.fx.y=.107f*pulse(b-648,3.47f);
        s.up.w+=.091f*come;
        s.fx.z=1.-.94f*sq(fade(654.816f,656,b));
    }
}
inline void release(Shot&q,float f){
    M transform=trs(Y*10.18f,.583f,-.069f);
    for(auto& item:q.layout)if(item.tag=="stone"){
        item.inst.data={f,0,1,1};item.casts=f<1.91f;
    }
    for(auto& item:q.layout)if(item.tag=="summer"){
        auto& m=item.inst.transform;
        float z=m.columns[3].y;
        float travel=fade(1.461f+.41f*z,2.23f+.41f*z,f);
        float scale=1.f-travel*(.81f+.189f*fade(2.8f,4.3f,z));
        m.columns[0]*=scale;m.columns[1]*=scale;m.columns[2]*=scale;
        m.columns[3].y-=min(z,2.f)*travel*.662f;
    }
    if(f<0||f>10.36f)return;
    auto g=q.g.v.size(),d=q.dots.v.size();
    farewell::dissolve(q,f,V{0,6.42f,.27f});
    auto convert=[&](Mesh& mesh,size_t begin){
        for(size_t i=begin;i<mesh.v.size();i++){
            auto &v=mesh.v[i];v.p=applyP(transform,v.p);v.n=norm(applyD(transform,v.n));
        }
    };
    convert(q.g,g);convert(q.dots,d);
}
// Follow the first attack into the bank, sweep past the treads on the next
// phrase and open slowly with the flight of the last fragments.
inline void farewell(Shot&q){
    auto&s=q.s;float b=q.b,x=b-656,t=q.t;
    Sound v(q,false);float lift=fade(2,29,x),lit=fade(29,54,x);
    air(q,v,.53f*(1.f-lift));
    if(b<672){
        float home=.618f*travel::step(654.47f,657.72f,662.64f,b)+.382f*travel::step(661.33f,666.1f,672.73f,b);
        V target={0,7.01f+.641f*home,.09f};
        V eye=travel::arc(V{-10.76f,1.62f,34.99f},target,home,28.48f,17.77f,2.57f);
        q.camera(eye,target,36.41f);
    }else if(b<688){
        float look=.19f*travel::step(670.29f,673.21f,677.23f,b)
                   +.62f*travel::step(675.31f,679.21f,682.19f,b)
                   +.19f*travel::step(680.48f,684.27f,689.71f,b);
        V aim={-.116f,6.53f+.41f*look,.497f};
        V high=lerp(V{5.11f,23.29f,4.87f},V{8.43f,9.41f,11.74f},look);
        q.camera(travel::arc(high,aim,look,-44,1.42f,.62f),aim,49.28f);
        for(int j=0;j<7;j++){
            V pivot=circle(-.53f+.273f*j)*10.71f+Y*16.51f;
            float len=5.81f+1.93f*sinf(.95f*j);
            rapids::pendant(q,pivot,len,1.306f,j,.371f+v.high*.41f);
        }
    }else{
        V centre={0,7.71f,.27f},eye={3.24f,4.19f,15.94f};
        float pull=travel::step(686.45f,690.71f,696.64f,b);
        float lift=travel::step(696.14f,705.98f,716.3f,b);
        V at=centre+Y*(1.49f*lift);
        V camera=travel::arc(eye,centre,pull,-18.83f,-9.73f,1.34f);
        q.camera(travel::arc(camera,at,lift,-4.31f,-2.78f,2.39f),at,41.71f);
    }
    s.air.x+=.19f*lit;
    s.sunRGB={1,.891f,.734f,.412f+.132f*lit};
    s.fog.w=.0183f;s.aim.w*=.906f;
    s.edits.w=.127f;
    float spin=.177f-.45f*lift+.341f*lit;
    room(q,v,spin,13.44f+.391f*lift,.84f*v.bass);
    if(b>=672&&b<688)s.water.w=0;
    float dis=(x-43.51f)*.452f;
    if(dis>0)release(q,dis);
    float climb=fade(41,61,x);
    stream(q,v,4.19f+4.18f*lift+6.71f*climb,5.41f-2.351f*lift+1.61f*lit-3.67f*climb,.47f*x,1.281f-.341f*climb,.587f);
    shoal::eddies(q,t*.717f,(1.37f+1.13f*v.high)*(1.f-.94f*climb));
    shoal::thread(q,t*.19f,.571f+.313f*v.high);
    float radius=6.6f+.617f*v.open;
    petalTide(q,Y*(2.13f+11.73f*lit),radius,-t*.941f,2.47f,724,844,true);
    cascade(q,v,17.47f+1.071f*lit,.69f+.831f*lit,-x*.037f);
    s.fx.y=.373f*pulse(x,3.61f)+.127f*peak(x,31.95f,.591f)+.051f*v.high+.91f*sq(fade(62.16f,64,x));
    s.fx.x=.063f*pulse(x,2.21f)+.12f*fade(62,64,x);
    s.lens.z=.113f+.079f*v.high;
}
// A single petal on the print is the trace of everything between the two
// boat shots. Both see the same bench from the same fixed position.
inline void keepsake(Shot&q){
    float b=q.b,t=q.t;
    q.b=35.34f-3.17f*fade(720,734,b);
    q.t=t*.39f;
    waterline::card(q,true);
    auto tr=simd_mul(hullTransform(q.t,ZERO,0),trs(V{.034f,.332f,.008f},1,.502f));
    q.b=b;q.t=t;
    auto& s=q.s;
    float f=fade(720,731,b);
    auto petal=[&](float u,float v){
        float z=2*u-1;
        float w=.0141f*sqrtf(max(.0f,sinf(PI*v)));
        V p={.069f+.039f*v+w*z*.41f,.002f+.0041f*sq(z)+.003f*sq(v),.014f-.018f*v+z*w};
        p.y+=.0014f*sinf(t*3.17f)*sq(v);
        return applyP(tr,p);
    };
    q.g.patch(14,25,petal,BLOSSOM,V{1,.423,.367});
    s.aim.w=.704f-.237f*f;
    s.fx.y=.39f*pulse(b-720,1.861f);
    s.fx.z=1.f-fade(203.39f,206.31f,t);
}
}
