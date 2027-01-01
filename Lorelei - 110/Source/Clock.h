#pragma once
// A mechanical coda. Pitch radii, gear ratios and tooth counts correspond;
// the timbre of the synth becomes a predominantly dry, ticking sound.
inline void washer(Mesh&g,V center,V A,V B,float low,float high,float depth,Surface mat,V tint,int segments=128){
    V F=norm(cross(A,B));V z=F*depth;V p=center;
    for(int j=0;j<segments;j++){
        float a=j*tau/segments,b=(j+1)*tau/segments;
        V d=A*cosf(a)+B*sinf(a),e=A*cosf(b)+B*sinf(b);
        V i=p+low*d,k=p+low*e,o=p+high*d,h=p+high*e;
        g.face(i+z,o+z,h+z,k+z,F,mat,tint);
        g.face(k-z,h-z,o-z,i-z,-F,mat,tint);
        g.face(i-z,i+z,k+z,k-z,-norm(d+e),mat,tint*.716f);
        g.face(o-z,h-z,h+z,o+z,norm(d+e),mat,tint*.851f);
    }
}
inline void wheel(Mesh&g,int teeth,int spokes,Surface metal){
    float pitch=tau/teeth,tooth=pitch*.294f;
    V tint=metal==BRASS?gild:iceWhite;
    float h=.041f;
    washer(g,ZERO,X,Y,.814f,1.f-tooth*.54f,h,metal,tint,teeth*2);
    for(int j=0;j<teeth;j++){
        float a=pitch*j;
        V d=upright(a),t=cross(Z,d);
        V size=d*tooth;
        g.bevel(d*1.002f,t*pitch*.221f,size,Z*h,.0084f,metal,tint,metal,tint);
    }
    washer(g,ZERO,X,Y,.066f,.221f,h+.016f,metal,tint,spokes*6);
    g.ring(Z*h,X*.852f,Y*.852f,.012f,BLACKGLASS,ONE,teeth*3,5);
    for(int j=0;j<spokes;j++){
        V d=upright(j*tau/spokes),T=cross(Z,d);
        V p=d*.52f;
        g.bevel(p,T*.041f,d*.326f,Z*h,.0091f,metal,tint,BRASS,gild);
        g.ring(d*.731f+Z*h,T*.068f,d*.071f,.026f,metal,tint,19,6);
        g.sphere(d*.906f+Z*h,.031f,BLACKGLASS,ONE,10,6);
        for(float sign:{1.f,-1.f}){
            g.tube(21,5,[&](float u){
                float angle=sign*.191f*sinf(u*3.76f);
                return (.196f+.62f*u)*(d*cosf(angle)+T*sinf(angle));
            },.0091f,BRASS,tint,.0f,.51f);
        }
    }
    g.rod(-Z*.136f,Z*.136f,.073f,BLACKGLASS,ONE,21);
    g.ring(Z*.091f,X*.102f,Y*.102f,.031f,BRASS,gild,33,8);
    g.ellipsoid(Z*.161f,X*.079f,Y*.079f,Z*.021f,RUBY,metal==BRASS?V{.732,.046,.012}:V{.016,.29,.641},21,11);
}
inline void bezel(Mesh&g,bool portable=false){
    washer(g,ZERO,X,Y,2.153f,2.728f,.181f,VOIDMETAL,ONE,219);
    washer(g,Z*.153f,X,Y,2.176f,2.694f,.031f,IVORY,bone,218);
    for(float r:{2.151f,2.221f,2.631f,2.713f,2.757f,2.81f}){
        g.ring(Z*.177f,X*r,Y*r,r>2.67f?.051f:.023f,BRASS,gild,216,10);
    }
    for(int j=0;j<120;j++){
        float phi=tau*j/120;V D=upright(phi),T=cross(Z,D);
        float h=j%10==0?(portable?.057f:.127f):(j%5==0?.073f:.036f);
        V p=D*(2.574f-h)+Z*.191f;
        g.bevel(p,T*(j%10?.0071f:.023f),D*h,Z*.0091f,.0031f,j%10?BLACKGLASS:BRASS,gild,BRASS,gild*.73f);
        if(j%10==0){
            V u=D*(portable?2.479f:2.34f)+Z*.216f;
            g.crystal(u,T*(portable?.033f:.061f),D*(portable?.044f:.117f),Z*.042f,RUBY,j%30?V{.044,.179,.237}:V{.617,.066,.031},j,4);
            g.ring(D*2.675f+Z*.186f,X*.033f,Y*.033f,.0141f,SILVER,ONE,18,6);
        }
        if(j%3==0)g.sphere(D*2.762f+Z*.233f,.016f,PEARL,pale,12,7);
    }
    if(!portable)for(int j=0;j<3;j++){
        float r=2.91f+.136f*j;
        g.ring(Z*(.159f-.316f*j),X*r,Y*r,.018f,BRASS,gild,215,6);
    }
    // Winding crown and bow.
    g.rod(Y*2.711f,Y*3.113f,.156f,BRASS,gild,24);
    g.ring(Y*3.427f,X*.381f,Y*.397f,.052f,BRASS,gild,64,10);
    for(int j=0;j<6;j++)g.ring(Y*(2.89f+.041f*j),X*.174f,Z*.174f,.021f,MIRROR,gild,27,7);
    if(!portable)for(int j=0;j<72;j++){
        V p=Y*(3.82f+.099f*j);
        g.ring(p,Y*.081f,(j%2?X:Z)*.046f,.011f,BRASS,gild,14,5);
    }
}
inline void secondHand(Shot&q,V center,V U,V Vt,float angle,float r,int index,float bright){
    auto& g=q.g;
    V d=U*cosf(angle)+Vt*sinf(angle),w=Vt*cosf(angle)-U*sinf(angle),Z1=norm(cross(U,Vt));
    V col=index==0?q.s.accent.xyz:q.s.second.xyz;
    Surface glow=index?ICE:FIRE;
    g.bevel(center+d*r*.334f,d*r*.54f,w*.041f,Z1*.016f,.013f,BLACKGLASS,ONE,BRASS,gild);
    g.rod(center-d*r*.167f+Z1*.018f,center+d*r*.927f+Z1*.018f,.0121f,glow,vc(3.63f*bright),6);
    g.ring(center-d*r*.187f,Z1*.041f+d*.11f,w*.11f,.016f,BRASS,gild,31);
    g.crystal(center+d*r*.919f,w*.062f,d*.212f,Z1*.046f,BRASS,gild,0,4);
    g.sphere(center,.116f,SILVER,iceWhite,24,16);
    V p=center+d*r;
    seedLight(q,p,.052f,col,6.171f*bright);
    for(int j=0;j<3;j++){
        float sign=index?-1:1;
        q.g.tube(81,5,[&](float t){
            float phi=angle-sign*t*(.911f+j*.417f);
            return center+(U*cosf(phi)+Vt*sinf(phi))*(r+.057f*j*t)+Z1*(.114f*sinf(t*5+j)*t);
        },j==0?.017f:.006f,glow,vc((j?1.6f:3.71f)*bright),0,.021f);
    }
}
// Each tick sends a brief shower tangentially off a pivot. The previous
// two showers are still in flight as the hand advances to the next notch.
inline void escapement(Shot& q,float beat,float expansion){
    int now=int(floorf(beat*2.f));
    for(int tick=now;tick>=max(0,now-2);tick--){
        int k=tick%2;
        float age=beat-.5f*tick;
        float at=.5f*tick;
        float theta=k?.754f-.413f*at:.683f*at;
        float radius=k?1.736f:2.263f;
        V p=upright(theta)*radius+Z*(.237f+.114f*k+expansion*(2.41f+1.21f*k));
        V d=upright(theta),T=cross(Z,d)*(k?-1.f:1.f);
        V tint=k?q.s.second.xyz:q.s.accent.xyz;
        float hit=peak(age,.142f,.136f);
        if(hit>.037f)q.speck(p,.314f,tint*hit*4.271f,1);
        for(int j=0;j<61;j++){
            int i=tick*1701+j*173;
            float lag=rnd(i+2)*.174f;
            float t=age-lag;
            float life=.331f+.824f*rnd(i+8);
            if(t<0||t>life)continue;
            V v=d*(.21f+.671f*signedR(i+3))+T*(.676f+.573f*rnd(i+7))+Z*(.581f*signedR(i+9));
            v*=1.641f*(.23f+1.69f*rnd(i+4));
            V f=p+v*(t-.213f*t*t)-Y*(1.373f*t*t);
            V tail=v*(1.f-.416f*t)-Y*(2.746f*t);
            float bright=fade(.0f,.068f,t)*fade(life,.0f,t);
            float w=(.0031f+.0086f*sq(rnd(i+1)))*bright;
            if(w<.0004f)continue;
            V glow=lerp(tint,warmWhite,.33f+.74f*rnd(i+23));
            q.g.rod(f,f-tail*(.021f+.083f*sq(rnd(i+41))),w,LAMP,glow*4.341f,4,0,.013f);
            if(j%4==1)q.speck(f,w*5.f,tint*1.63f*bright);
        }
    }
}
inline void clockwork(Shot&q,float x){
    float u=ramp(0,32,x),t=q.t;
    State&s=q.s;
    int part=int(x*.125f);
    float m=drum::tempo(x,.811f),v=sat((m-part*8.f)*.125f);
    float age=x-part*8.f;
    float power,hit=drum::lastStrike(x,{{0,1.157f},{1,.69f},{2,.8f},{3.31f,.425f},
            {4,1.047f},{4.5f,.452f},{5,.64f},{6,.769f},{6.5f,.458f},
            {8,1.063f},{9,.65f},{10,.703f},{11,.517f},{12,1.032f},{13,.636f},{14,.766f},{14.5f,.816f},
            {16,1.16f},{17,.67f},{18,.741f},{18.5f,.52f},{20,1.071f},{21,.669f},{22,.791f},{23,.471f},
            {24,1.281f},{25,.517f},{26.46f,.681f},{27,.641f},{28,.976f},{29.5f,.7f},{30,.876f},{31,.69f}},power);
    // Rapid escapement followed by a softer spring return.
    float swing=fract(x*2);
    float trigger=.5f*(floorf(x*2)+easeOut(ramp(0,.571f,swing))+.062f*sinf(7.67f*swing)*fade(1.f,.44f,swing));
    // Rotation is shared by every meshed gear, including the
    // return stroke. Do not give separate offsets to engaged teeth.
    float wind=motion::reply(x,2.51f,3.19f,1.49f)-.81f*motion::reply(x,10.36f,4.48f,1.94f)
              +1.14f*motion::reply(x,22.78f,5.31f,2.71f);
    auto music=score::read(q);
    float a=trigger*.291f+.048f*music.bass+.119f*wind+.036f*music.accent;
    float expansion=.793f*fade(24,31.971f,m)+.207f*easeOut((x-24)/1.913f);
    // One trip over the movement. Linger for the missing kick, catch
    // the left ruby, cross the centre shaft to the silver pinion, then
    // pull out far enough for the whole movement to open along its axis.
    auto path=phrase::rail(phrase::Watch,m,x,{
        {0,  {0,.176,3.79,-.123},{0,.176,-.14,37.16}},
        {1.8,{1.61,-.69,11.47,.19},{.24,-.083,-.16,33.2}},
        {3.37,{3.447,-1.732,12.873,.321},{.0,-.065,-.14,32.54}},
        {4.11,{3.429,-1.921,13.04,.309},{.0,-.065,-.14,32.54}},
        {6.71,{-3.814,.717,7.846,-.179},{-.376,.013,-.14,36.6}},
        {8.73,{-3.547,1.013,1.824,.521},{-1.742,.083,-.131,31.46}},
        {10.43,{-1.613,.32,2.71,.091},{-1.46,.441,-.13,31.1}},
        {12, { .216,-.573,2.94,-.474},{ .013,.216,.076,37.73}},
        {13.67,{ 2.748,-.46,2.167,-.137},{1.529,-.146,-.1,30.21}},
        {15.61,{ 3.857,1.163,4.43,.433},{.846,-.469,-.141,34.37}},
        {17.7,{5.83,2.97,5.29,.786},{.131,-.117,-.243,43.13}},
        {20.3,{.093,-.36,8.896,-.104},{-.137,.33,-.271,41.22}},
        {22.7,{-5.27,-2.63,6.49,-.48},{-.231,.217,-.13,39.69}},
        {24.31,{-6.49,.571,4.06,.241},{.13,-.111,.269,37.41}},
        {26.64,{-4.91,2.716,11.73,.576},{.061,.261,.77,37.84}},
        {29, {1.78,.74,15.11,-.11},{-.314,.24,1.21,38.42}},
        {32, {13.746,-2.47,12.17,-.811},{0,0,1.83,39.76}}
    });
    // Leave the last arch looking straight along the clock axis.
    // The brass face recedes before the lens begins tracking the ruby.
    float opening=motion::gate(0.f,1.67f,x);
    path.eye.x*=opening;
    path.eye.y=lerp(path.aim.y,path.eye.y,opening);
    path.eye.x+=path.aim.x*(1.f-opening);
    path.eye.y+=.15f*motion::reply(x,15.72f,5.46f,2.26f);
    phrase::follow(q,path,false);
    float macro=fade(6.31f,8.71f,m)*fade(16.17f,14.14f,m);
    float skim=fade(10.86f,13.4f,m);
    plainStudio(q,t,.397f);
    s.fog={.009,.013,.026,.046};
    V key=lerp(V{-.613f,.747f,.14f},V{.81f,.747f,.14f},skim);
    V4 hue=lerp(V4{1,.64,.33,.379f},V4{.417,.74,1,.338f},skim);
    s.sun=pack(norm(lerp(V{.67,.717,.316},key,macro)),1.39f+.424f*macro);
    s.sunRGB=lerp(V4{1,.84,.639,.286},hue,macro);
    s.shadow=pack(ZERO,4.716f);
    s.lens={10.81f+15.97f*macro,41,.172f,.00241f+.00234f*q.kick};
    s.air={.136f,1,.146f,.97f};
    s.aim.w=.774f-.067f*macro+.103f*q.kick;
    s.accent={1,.034,.073,1.08};s.second={.041,.453,1,1};
    q.instance("bezel",trs(Z*expansion*2.11f,1,.0f,.0f,-expansion*1.38f));
    q.instance("rose",trs(Z*(-.89f-3.96f*expansion),3.43f,0,0,t*.417f));
    // Interlocking 48 and 24 tooth wheels, plus a second train behind.
    q.instance("wheel",trs(Z*(-.26f-.69f*expansion),1.042f,0,0,-a));
    for(int j=0;j<6;j++){
        float phi=j*tau/6;
        V p=upright(phi)*1.562f;
        float tilt=expansion*.57f*sinf(j+t*1.361f);
        q.instance("pinion",trs(p*(1.f+.84f*expansion)+Z*(-.26f+1.64f*expansion*float(j%3-1)),.521f,tilt,.21f*tilt,a*2+PI/24));
        if(j%2==0){
            q.instance("wheel",trs(p*1.36f+Z*(-.539f-1.816f*expansion),.591f,0,0,-a*1.77f));
        }
    }
    q.instance("rose",trs(Z*(-3.609f-2.79f*expansion),6.71f,.231f,-.14f,t*.23f));
    for(int j=0;j<2;j++){
        float alpha=j?1.614f-trigger*.413f-.86f:-trigger*.03f+trigger*.713f;
        secondHand(q,Z*(.237f+.114f*j+expansion*(2.41f+1.21f*j)),X,Y,alpha,j?1.736f:2.263f,j,1);
    }
    escapement(q,x,expansion);
    RibbonSpec r;
    r.p=Z*(.44f+expansion*1.31f);r.turn=a;r.roll=-t-.261f*wind;r.phase=t*1.36f;r.pitch=t*.491f;r.size=.813f+.34f*sq(u);
    r.mat=SILVER;r.variant=.87f;r.unfurl=.136f+.31f*sq(u)+.066f*q.impact;
    r.shatter=expansion*.66f;r.stretch=.981f;r.count=4;
    knot(q.g,r);
    if(x>=24)burst(q,Z,expansion,7.92f,381,.96f,.91f,146,1);
    floatDust(q,1476,7,.031f,.936f,612);
    if(part!=1){
        drum::splinters(q,Z*.517f,X,Y,age,part==0?3.87f:3.379f,
                        part==0?414:257,1.179f,41+part*21,part==2?iceWhite:gild,pale);
        if(part==3){
            drum::splinters(q,ZERO,X,Y,age-4.f,6.874f,316,1.317f,316,warmWhite,iceWhite);
        }
    }
    score::pins(q,Z*.381f,X,Y,2.701f,.61f*a,gild,1.097f);
    float tooth=.24f*peak(swing,.21f,.241f)+.76f*music.accent;
    s.fx.x=.076f*q.bar+.163f*expansion+.136f*pulse(x,4.731f);
    s.fx.y=.106f*pulse(x,11.271f);
    s.edits.y=.157f+.23f*q.impact+.106f*tooth;
    s.edits.x=.099f*peak(v,.86f,.11f)+.48f*peak(x,30.64f,.216f)+.41f*peak(x,14.67f,.084f);
    s.lens.w+=.0013f*tooth;
    if(part<=2){
        float quiet=fade(2.651f,3.21f,age)*fade(4.014f,3.69f,age);
        quiet+=fade(6.67f,7.26f,age)*fade(7.981f,7.66f,age);
        s.aim.w*=1.f-.424f*quiet;
        s.eye.w*=1.f+.009f*quiet;
        s.print.y=.761f*quiet;
        s.print.x=(part==2?-.526f:.42f)*peak(age,4.183f,.386f);
    }
    if(part==3){
        s.print.y=.69f*expansion;
        s.fx.z=fade(32.f,31.72f,x);
        s.fx.x+=.276f*sq(expansion);
    }
    drum::pressure(q,hit,part==1?power*.831f:power,part%2?-1.f:1.f,part==1?.314f:.846f);
}
