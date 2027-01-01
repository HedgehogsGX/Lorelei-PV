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
    // The recurring 16-count figure has a travelling first half and a
    // chopped, answering second half. The second entrance starts above.
    auto travelAt=[&](float n,float len){
        float k=(x-n)/len;
        return .19f*sat(k)+.554f*travel::step(-.092f,.213f,.63f,k)
               +.256f*travel::step(.498f,.824f,1.088f,k);
    };
    V target={0,7.12f,.18f};
    if(x<8){
        float u=travelAt(0,8);
        V eye=travel::arc({-12.56f,1.61f,34.71f},target,u,33.86f,20.87f,2.01f);
        q.camera(eye,target,40.03f);
    }else if(x<12){
        float u=travelAt(8,4);
        V aim={.093f,14.86f,.21f};
        q.camera(travel::arc({3.81f,11.17f,4.76f},aim,u,-59.f,1.48f,4.31f),aim,41.77f);
    }else if(x<16){
        float u=travelAt(12,4);
        q.camera(travel::arc({-3.01f,2.19f,16.44f},target,u,-16,-9.9f,3.02f),target,38.97f);
    }else if(x<24){
        float u=.26f*travelAt(16,8)+.74f*travel::step(16.14f,19.2f,22.23f,x);
        V eye=lerp(V{4.08f,24.61f,5.97f},V{8.36f,9.28f,12.01f},u);
        q.camera(travel::arc(eye,target,u,-51.f,1.77f,.11f),target,52.91f);
    }else if(x<28){
        float u=travelAt(24,4);
        V aim={-.17f,8.944f,.817f};
        q.camera(travel::arc({-8.73f,6.43f,13.81f},aim,u,43.f,4.39f,2.27f),aim,36.67f);
    }else if(x<32){
        float u=travelAt(28,4);
        q.camera(travel::arc({.88f,23.71f,6.36f},target,u,61.f,3.19f,0),target,55.4f);
    }else if(x<40){
        float u=travelAt(32,8);
        V aim=target+Y*(1.01f*u);
        q.camera(travel::arc({7.98f,2.14f,15.78f},aim,u,-51,-10.71f,6.31f),aim,41.14f);
    }else if(x<44){
        float u=travelAt(40,4);
        V aim={.062f,14.46f,.711f};
        q.camera(travel::arc({-3.16f,13.29f,6.17f},aim,u,53.f,2.48f,1.91f),aim,46.71f);
    }else if(x<48){
        float u=travelAt(44,4);
        V aim=target+Y*.78f;
        q.camera(travel::arc({-3.61f,11.63f,16.84f},aim,u,14,1.78f,-2.63f),aim,40.33f);
    }else{
        float u=travelAt(48,8);
        float coast=travel::step(55.46f,61.52f,64.33f,x);
        V aim=target+Y*(.681f+4.53f*coast);
        V eye=travel::arc({4.89f,5.41f,17.71f},aim,u,-22.41f,-10.71f,1.59f);
        q.camera(travel::arc(eye,aim,coast,-22.67f,13.41f,4.88f),aim,42.18f);
    }
    if(x>=24&&x<32){
        for(int j=0;j<7;j++){
            V pivot=circle(-.53f+.273f*j)*10.71f+Y*16.51f;
            float len=5.81f+1.93f*sinf(.95f*j);
            rapids::pendant(q,pivot,len,1.306f,j,.371f+v.high*.41f);
        }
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
    s.fx.y=.211f*pulse(x,4.8f)+.18f*peak(x,16.f,.312f)+.147f*peak(x,32.f,.321f)+.106f*peak(x,48.f,.43f)+.03f*v.high+.91f*sq(fade(62.16f,64,x));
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
