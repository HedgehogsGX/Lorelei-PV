#pragma once
// The nearest pendants use a separate model so that threads, flutes and
// ferrules stay legible when a lens pulls focus from less than a metre away.
inline void pendant(Mesh&g){
    const V brass={.71f,.74f,.762f};
    float r=.082f;
    g.rod(ZERO,Y*2.71f,r,LAMP,vc(2.7f),44);
    for(int j=0;j<16;j++){
        V d=circle(tau*j/16);
        V p=d*r*1.088f;
        if(j%4==0)g.rod(p,p+Y*2.708f,.0056f,MIRROR,brass,8);
        else g.rod(p,p+Y*2.71f,.0019f,PRISM,pale,5);
    }
    for(int side:{0,1}){
        float k=side?1:-1;
        V O=Y*(2.71f*side);
        auto tube=[&](float h,float h2,float w,Surface m,V col,float taper=1){
            g.rod(O+Y*(k*h),O+Y*(k*h2),w,m,col,44,0,taper);
        };
        tube(-.047f,.02f,.111f,BLACKGLASS,ONE);
        tube(.02f,.033f,.114f,BRASS,gild);
        tube(.033f,.097f,.098f,VOIDMETAL,brass);
        tube(.097f,.116f,.103f,MIRROR,pale);
        tube(.116f,.18f,.091f,BRASS,gild,.42f);
        tube(.18f,.201f,.043f,MIRROR,brass);
        tube(.201f,.213f,.046f,BRASS,gild);
        for(int i=0;i<41;i++){
            V d=circle(i*tau/41);
            V p=O+d*.098f+Y*(k*.049f);
            g.rod(p,p+Y*(k*.042f),.0021f,BRASS,brass,4);
        }
        g.sphere(O+Y*(k*.211f),.039f,BLACKGLASS,pale,20,14);
    }
    g.ring(Y*(-.243f),X*.024f,Y*.041f,.0073f,BRASS,gild,37,7);
    g.rod(Y*2.91f,Y*17.f,.0054f,VOIDMETAL,bone,7);
}
inline void mobile(Shot&q,V location,float theta,float y,float amplitude,int seed=14){
    M pose=trs(location,1,theta,.012f*sinf(q.t*1.37f+seed),.037f*sinf(q.t*.713f+seed));
    q.instance("pendant",pose);
    V origin=applyP(pose,V{0,-.273f,0});
    V p=location-Y*y;
    V h=rotate3(Y,Z,.18f*sinf(q.t*1.41f+seed));
    V U=ry(X,theta*.81f),W=norm(cross(U,h));U=cross(h,W);
    q.g.rod(origin,p,.0038f,BRASS,gild,6);
    q.g.bevel(p,U*.367f,h*.026f,W*.179f,.0116f,BLACKGLASS,bone,BRASS,gild);
    q.g.bevel(p+h*.028f,U*.336f,h*.0051f,W*.152f,.0033f,IVORY,ONE,MIRROR,gild);
    q.g.ring(p+h*.037f,U*.133f,W*.133f,.00381f,BRASS,gild,61,6);
    for(int j=0;j<3;j++){
        V A=rotate3(U,W,theta*.42f+j*.34f+.31f);
        float r=amplitude*(.483f+.11f*j);
        q.g.ring(p+Y*(.17f+.19f*j),A*r,W*r,.00191f,j%2?BRASS:LAMP,j%2?gild:iceWhite,128,4,j,tau*(.83f+.07f*j));
    }
    V outside=p+W*.179f;
    q.g.rod(outside-U*.28f,outside+U*.28f,.004f,LAMP,warmWhite*2.24f,6);
    if(seed==14){
        V drop=p-Y*.223f;
        q.g.rod(p,drop+Y*.152f,.0031f,BRASS,gild,6);
        pearStone(q,drop,Y,Z,.126f,theta,iceWhite,true);
    }
}
// Tresses are individual, curved strips with narrower wire highlights.
// Their common path runs through the comb, then breaks into long arcs.
inline void spunGold(Shot&q,V origin,float theta,float bend,float amount,int count,bool night=true){
    auto& g=q.g;
    for(int j=0;j<count;j++){
        int id=j*47+193;
        float alpha=tau*rnd(id),freq=.714f+.42f*rnd(id+3);
        float side=signedR(id+9),r=.12f+.61f*rnd(id+5);
        float y=side*.47f+.16f*sinf(alpha);
        float off=.18f*signedR(id+4);
        auto path=[&](float u){
            float x=2*u-1;
            float time=theta-3.07f*x;
            float phi=time*freq+alpha*.19f;
            float w=cosf(phi+x*3.17f)*sq(x)*bend;
            float a=x*(3.71f+.86f*side)+bend*sinf(phi)*.48f;
            V p={x*7.63f, y+.78f*sinf(2.19f*x+time*.38f)+w*1.63f,off-.11f};
            p+=V{.38f*cosf(2.91f*x+alpha),cosf(a)*r,sinf(a)*r}*(.4f+1.61f*abs(x));
            p.y+=x*(1.72f*sinf(theta*.39f+off)+.35f*side);
            p.z+=.86f*sinf(x*3.77f+.36f*theta)+1.18f*sq(x)*sinf(6.3f*x+alpha);
            // The ribbon passes to the far side of the gold crest.
            p.z-=1.08f*expf(-x*x*10);
            p.y-=.24f*expf(-x*x*17);
            return origin+p;
        };
        float w=amount*(.0019f+.021f*powf(rnd(id+10),5));
        V tint=lerp(V{1,.53,.17},gild,rnd(id+2));
        float p=powf(max(0.f,cosf(j*.66f-PI*q.b*.5f)),6);
        Surface type=j%17==0?LAMP:(j%7==0?SILVER:BRASS);
        V col=type==LAMP?tint*(.23f+.83f*p):(type==SILVER?ONE:tint);
        if(j%11==0){
            g.patch(4,154,[&](float u,float v){
                float a=theta*.93f+v*11.71f+j;
                V side=V{.17f*sinf(3*v+j),sinf(a),cosf(a)};
                return path(v)+w*5.31f*(side*(2*u-1)+cross(X,side)*(.323f*sq(2*u-1)));
            },j%2?OPAL:SILVER,lerp(col,ONE,.57f));
        }else{
            g.tube(109,5,path,w,type,col,0,.69f);
        }
        if(j%7==0){
            float a=fract(q.b*.078f+rnd(id+11));
            q.speck(path(a),.153f,tint*(3.21f*min(1.f,amount)),1);
        }
    }
}
// One room, one travelling shot. The small suspended weight points out
// the quartz. In the answering line the focus runs along a golden strand
// to the comb on the other side of the hall.
inline void pendulums(Shot&q,float x){
    State&s=q.s;
    float u=drum::tempo(x,.357f),t=q.t;
    float turn=.51f+t*.46f;
    float click=pulse(fract(x),5.436f);
    float answer=peak(x,7.71f,.434f)+peak(x,15.714f,.451f);
    float free=fade(5.3f,12.7f,u);
    float song=fade(12.27f,19.15f,u);
    float back=fade(25.97f,31.97f,u);
    float warmth=song*(1.f-.64f*back);
    V offset={1.53f,0,1.334f},O=offset+Y*.46f;
    auto m=phrase::rail(phrase::Lyre,u,x,{
        {0,  { .39,.263,1.895,.27},{1.39,.38,1.344,30.6}},
        {2.4,{ .64,.117,2.504,.13},{1.415,.224,1.344,30.6}},
        {5.4,{1.93,-.04,3.418,-.25},{1.524,-.136,1.344,31.3}},
        {7.5,{3.08,-.327,3.287,-.427},{1.594,-.341,1.271,32.6}},
        {9.7,{4.61,-1.41,2.513,-.19},{1.116,-.024,1.31,39.1}},
        {12, {2.96,-.313,5.76,.391},{.14,.056,.127,43.6}},
        {14.3,{ .63,1.647,6.61,.593},{-.886,.21,.766,38.7}},
        {16, {-.3,1.19,4.89,.347},{-2.22,.29,2.991,33.7}},
        {18, {-1.537,.71,4.739,.071},{-3.06,.437,3.31,34.6}},
        {21.3,{-2.92,-.204,5.691,-.21},{-2.594,.821,3.224,30.82}},
        {24, {-4.567,-.39,5.773,-.417},{-2.39,.612,3.13,32.1}},
        {26.6,{-6.06,.643,7.315,.052},{-2.247,-.171,2.731,36.6}},
        {29, {-3.287,2.97,9.17,.459},{-1.97,-.041,2.496,37.1}},
        {32, {2.49,3.213,8.897,-.74},{-.163,.113,.287,32.5}}
    });
    phrase::follow(q,m,false);
    plainStudio(q,turn+.67f*song,.047f+.267f*warmth);
    s.sun=pack(norm(lerp(V{.37f,.717f,.22f},V{-.46f,.82f,.37f},warmth)),1.41f+.216f*song);
    s.sunRGB=lerp(V4{1,.79,.566,.51},V4{1,.71,.38,.31},warmth);
    s.fog=lerp(V4{.023,.023,.032,.071f-.03f*free},V4{.032,.013,.009,.081f},warmth);
    s.air={.312f-.14f*warmth,1,.14f,.71f+.17f*q.impact};
    s.aim.w=.806f-.051f*song+.134f*q.kick;
    s.lens={31.7f-18.53f*free+4.83f*warmth,52-11*free,.144f,.00274f};
    s.center=pack(Y*.047f,.38f);
    q.instance("lanterns",trs(ZERO,1,.54f+.0275f*u));
    q.instance("halls",trs(ZERO,.97f,.49f));
    mobile(q,O,turn,.791f+.079f*sinf(3.47f*t)-.029f*click,1.233f);
    for(int j=0;j<18;j++){
        int k=94+j*17;
        float a=1.743f+(j/17.f)*2.74f+.067f*signedR(k);
        float r=3.644f+1.34f*rnd(k+5);
        V P=circle(a)*r+Y*(signedR(k+3)*3.29f+.251f*sinf(t*.712f+j));
        mobile(q,P+offset,turn+.6f*j,.81f+.67f*rnd(k+8),.741f+1.07f*rnd(k+7),k);
    }
    float gain=.196f+.383f*free-.413f*warmth;
    floodedColumn(q,.04f,.647f,.231f-.14f*x,.87f+t*.471f,.111f*answer,.137f*click,gain);
    float a=1.389f+t*.742f;
    corona(q,Y*.034f,circle(a),Y,1.517f,a,pale,.317f+.161f*free,true,1);
    // The setting stays fixed. Light on the prongs travels from one end
    // to the other at the same rate as the sixteenth-note articulation.
    float f=fade(12,32,u),h=x-16;
    V jewel={-3.24f+1.63f*f,.348f+.279f*sinf(h*.39f),3.22f-.213f*back};
    M pose=trs(jewel,1,-.34f+.731f*f,.14f*cosf(t*1.97f),.418f-.759f*f);
    q.instance("comb",pose);
    float thread=fade(10.71f,17.27f,u);
    if(thread>.0001f){
        spunGold(q,V{-2.47f,0,2.21f},t*2.13f,1.21f,.96f*thread,132);
        for(int j=0;j<35;j++){
            float k=(j-17)*.094f;
            V p=applyP(pose,V{k,-.043f-.375f*sq(k/1.72f),.035f-.21f*k*k});
            float w=powf(max(0.f,cosf(PI*(x-j*.152f))),9)*thread;
            if(w<.01f)continue;
            V end=applyP(pose,V{k*(1.f-.051f*w),-.22f-.62f*w-.375f*sq(k/1.72f),.062f-.21f*k*k});
            seedLight(q,end,.017f*w,j%2?iceWhite:gild,(1.23f+.75f*click)*w);
            q.g.rod(p,end,.0067f,LAMP,(j%2?iceWhite:gild)*1.74f*w,4);
        }
    }
    V focus=lerp(O-Y*(.194f+.819f*fade(1.31f,6.6f,u)),Y*.176f,fade(8.67f,12.47f,u));
    V stone=applyP(pose,V{-.72f+.78f*fade(14.7f,20.61f,u),-.36f+.616f*fade(15.81f,20.17f,u),.221f});
    focus=lerp(focus,stone,fade(12.63f,16.31f,u));
    focus=lerp(focus,Z*.283f,fade(29.6f,32.f,u));
    s.up.w=dot(s.aim.xyz,focus-s.eye.xyz);
    s.lens.x*=1.f-.431f*peak(u,13.93f,2.67f);
    petals(q,V{-.4f,.34f,-2.13f},3.79f,153,1.241f,1.13f,.89f,1);
    floatDust(q,1524,6.41f,.021f+.011f*warmth,1.46f,67);
    s.fx.x+=.123f*q.bar+.051f*click+.211f*sq(answer)+.241f*back;
    s.fx.y=.183f*pulse(x,12.8f)+.26f*fade(31.794f,32,x);
    s.fx.w=-.176f*back;
    s.edits.y=.17f+.139f*q.impact+.134f*click;
    s.print.x=.112f*warmth;
    s.lens.w+=.00286f*sq(back);
    drum::pressure(q,fract(x),x<1.f?.849f:(imod(int(x),4)==0?.397f:.189f),x<16?1:-1,.183f);
    s.look.z=1.14f;
}
