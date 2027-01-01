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
    auto m=phrase::sample(motion::cadence(x,{{2,1.96,2.1,.61},{6,2.1,2.07,.69},
        {10,1.93,2.21,.57},{14,1.71,2.1,.63},{18,2.11,1.91,.58},{22,2.1,2.1,.56},{28,3.13,3.94,.44}}),{
        {0, {1.39,5.26,17.14,.516},{-.11,15.12,.21,34.4}},
        {4, {2.02,6.1,15.97,.31},{-.13,14.19,.13,38.51}},
        {8, {3.04,6.17,13.93,-.14},{-.01,13.62,-.053,39.41}},
        {12,{3.97,6.26,12.79,-.39},{.16,13.19,-.11,38.4}},
        {16,{5.27,5.67,11.68,-.57},{.11,12.27,-.24,43.1}},
        {20,{6.14,5.49,10.75,-.229},{-.016,10.94,.28,40.52}},
        {24,{6.77,5.73,9.18,.067},{-.08,9.72,.43,39.18}},
        {28,{6.41,5.18,9.06,.19},{-.036,9.74,.38,35.87}},
        {32,{5.88,3.32,9.94,.071},{-.04,10.04,.47,33.31}}
    });
    phrase::follow(q,m);
    room(q,v,.186f,14.31f-.843f*fade(0,17,x),.213f*v.high,x>=26);
    cascade(q,v,14.81f+1.47f*fade(11,26,x),1.221f-.991f*fade(16,27,x),x*.074f);
    float down=fade(6,24,x);
    stream(q,v,14.67f-6.36f*down,2.71f+.88f*down,.597f*x,1.07f,.19f);
    s.water.w=0;s.edits.w=.121f;
    s.fx.x=.078f+.163f*v.high;
    s.fx.y=.189f*pulse(x,3.28f)+.053f*v.high;
    s.lens.z=.119f+.062f*v.high;
    s.aim.w*=.731f+.156f*down;
    rack(q,m.aim.xyz,13.3f,34);
    s.shadow=pack(m.aim.xyz,5.16f-3.43f*fade(23,32,x));
}
inline void exchange(Shot&q){
    float b=q.b;auto&s=q.s;
    if(b<648){
        Sound v(q,false);air(q,v,.817f);
        float u=prelude::drift(640,648,b);
        V lid={.063f,10.126f,.482f};
        V eye=lid+circle(-.32f+.441f*u)*(1.89f-.741f*u)+Y*(.137f-.19f*u);
        q.camera(eye,lid-X*(.132f-.04f*u)-Y*.041f,31.47f-4.47f*u,.049f-.21f*u);
        rack(q,lid,14.136f,31.94f);
        q.instance("cast",trs(Y*10.18f,.583f,-.069f));
        q.instance("walls",Identity,unit4,false);
        s.shadow=pack(lid,1.1f);s.water={};
        s.aim.w=.771f;
        floatDust(q,413,.73f,.0048f,.701f,312,lid);
        s.fx.y=.211f*sq(fade(646.91f,648,b));
    }else{
        q.b=42.f+5.1f*prelude::drift(648,656,b);lookUp(q);q.b=b;
        float come=fade(652,656,b);
        s.aim.w=.76f-.214f*come;
        s.fx.y=.107f*pulse(b-648,3.47f);
        s.up.w+=.526f*come;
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
// A last unbroken turn. The small lights take the stone's outline with
// them and meet at the top of the spire. The camera stays over the water.
inline void farewellTurn(Shot&q){
    auto&s=q.s;float b=q.b,x=b-656,t=q.t;
    Sound v(q,false);float lift=fade(2,29,x),lit=fade(29,54,x);
    air(q,v,.53f*(1.f-lift));
    float y=motion::cadence(x,{{4,3.71,3.91,.42},{11.8,3.81,3.91,.58},{19.7,2.97,4.51,.44},
                      {28,3.9,4.07,.41},{35.93,3.1,4.31,.54},{44.1,3.61,3.8,.49},{56,4.7,4.1,.61}});
    auto m=phrase::sample(y,{
        {0, {-.21,30.71,.816,-.057},{.22,5.83,.18,36.13}},
        {4, {-.037,24.7,1.14,.147},{.26,6.21,.23,38.86}},
        {9, {.341,16.44,2.76,.314},{-.13,6.91,.34,41.73}},
        {14,{.76,12.89,4.36,.219},{-.413,8.39,.073,41.55}},
        {20,{1.14,9.36,7.23,-.064},{-.073,9.32,-.061,43.88}},
        {24,{1.73,7.06,9.01,-.31},{.09,10.33,-.21,41.53}},
        {30,{2.94,6.29,11.91,-.618},{.09,11.23,.13,38.41}},
        {36,{4.63,6.16,13.54,-.71},{.11,10.65,-.021,44.7}},
        {40,{5.58,5.7,12.69,-.37},{-.06,10.09,.17,46.2}},
        {44,{6.054,6.64,10.11,.138},{-.17,8.77,.41,43.8}},
        {48,{6.62,10.431,7.31,.219},{-.136,7.96,.293,41.7}},
        {53,{6.833,16.43,4.031,.073},{-.04,7.41,.119,39.71}},
        {58,{6.54,21.4,2.11,-.21},{.12,7.21,.074,41.17}},
        {62,{6.29,27.41,1.176,-.21},{.076,7.51,.288,39.17}},
        {64,{6.18,36.8,.493,-.031},{.016,7.71,.141,34.87}}
    });
    phrase::follow(q,m);
    s.air.x+=.19f*lit;
    s.sunRGB={1,.891f,.734f,.412f+.132f*lit};
    s.fog.w=.0183f;s.aim.w*=.906f;
    s.edits.w=.127f;
    float spin=.177f-.45f*lift+.341f*lit;
    room(q,v,spin,13.44f+.391f*lift,.84f*v.bass);
    if(x>15&&x<46)s.water.w=0;
    float dis=(x-43.51f)*.452f;
    if(dis>0)release(q,dis);
    float climb=fade(41,61,x);
    stream(q,v,4.19f+4.18f*lift+6.71f*climb,5.41f-2.351f*lift+1.61f*lit-3.67f*climb,.47f*x,1.281f-.341f*climb,.587f);
    shoal::eddies(q,t*.717f,(1.37f+1.13f*v.high)*(1.f-.94f*climb));
    shoal::thread(q,t*.19f,.571f+.313f*v.high);
    float radius=6.6f+.617f*v.open;
    petalTide(q,Y*(2.13f+11.73f*lit),radius,-t*.941f,2.47f,724,844,true);
    cascade(q,v,17.47f+1.071f*lit,.69f+.831f*lit,-x*.037f);
    s.fx.y=.219f*pulse(x,3.41f)+.061f*peak(x,31.95f,.531f)+.023f*v.high+.91f*sq(fade(62.16f,64,x));
    s.fx.x=.211f*pulse(x,2.21f)+.49f*fade(61,64,x);
    s.lens.z=.113f+.079f*v.high;
}
// A single petal on the print is the trace of everything between the two
// boat shots. Both are mounted on the same gunnel.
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
