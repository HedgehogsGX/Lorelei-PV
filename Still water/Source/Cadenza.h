#pragma once
// The singer and the rose share a single pool. The melody opens the
// window above the plinth. Its answer races through the same arcades.
namespace volley {
// Both rails meet the beat with the same travel speed, pan, tilt,
// vertical zoom and roll. Different scenery needs a different position.
// Correct only the two ends. All offsets vanish at the change of set.
inline void throughGlass(Shot&q,float d,bool aisle,float roll){
    if(d<=-.67f||d>=1.66f)return;
    // Quintic with specified velocity and acceleration at the join.
    // The value and two derivatives are zero at the remote end.
    auto link=[&](float w,float dv,float da){
        float u=abs(d)/w;
        if(u>=1.f)return 0.f;
        float k=1.f-u;
        return k*k*k*d*((1.f+3.f*u)*dv+.5f*d*da);
    };
    auto&s=q.s;
    // Resolve pan and tilt in the unbanked tangent plane. These are
    // additions to the analytic endpoint derivatives of the two rails.
    V ray=s.aim.xyz;
    V right=norm(cross(ray,Y)),up=cross(right,ray);
    float x=aisle?link(.77f,.01761f,-.222f):link(.47f,.15962f,2.175f);
    float y=aisle?link(.82f,.13189f,-1.067f):link(.51f,-.41464f,-4.842f);
    float lens=aisle?link(1.66f,.09385f,-.487f):link(.67f,-.17947f,.223f);
    float move=aisle?link(.77f,-.8893f,5.343f):link(.41f,.6987f,9.851f);
    V tangent=aisle?V{.19397f,-.26094f,-.94567f}:V{-.17764f,-.22095f,-.95897f};
    V eye=s.eye.xyz+tangent*move,dir=norm(ray+right*x+up*y);
    float fov=(2.f*atanf(s.eye.w)+lens)/rad;
    q.camera(eye,eye+dir*s.up.w,fov,roll,s.up.w);
}
inline void window(Shot&q){
    State&s=q.s;
    float x=q.b-160.f,t=q.t;
    float u=drum::tempo(x,.67f);
    V heart=Y*7.63f;
    // One crane. Pull back on the bass, clear the cage and climb to the
    // rose. The next two replies pass opposite rims of the SAME window.
    auto m=phrase::rail(phrase::Rose,u,x,{
        {0,  { .232,14.91,.792,-.157},{ .00,3.69,1.9,36.07}},
        {1,  {-.063,20.48,1.36,.172},{ .13,4.68,.91,38.9}},
        {3,  {-.346,14.18,5.37,-.181},{ .56,6.52,.4,41.3}},
        {4.5,{-.211,11.6,8.94,-.507},{ .12,7.65,.1,40.1}},
        {7.75,{ .731,7.34,10.2,.52},{-.59,7.81,.0,37.8}},
        {9.6,{1.14,5.08,8.75,.76},{-.72,7.81,.24,46.1}},
        {12, { .338,6.03,5.39,.026},{ .67,7.61,.15,43.6}},
        {14, {-.512,9.47,5.12,-.554},{ .58,7.23,.14,38.3}},
        {16, {-.529,11.6,7.28,-.337},{ .00,7.41,.15,41.5}},
        {18.6,{ .014,8.69,11.61,.506},{ .27,7.21,.15,39.1}},
        {20.6,{ .718,6.47,9.6,.847},{ .82,7.14,.12,36.7}},
        {22, {1.03,4.97,7.2,.22},{1.08,7.94,.21,42.1}},
        {24, { .54,8.77,5.32,-.615},{-.16,7.13,.04,45.3}},
        {26, {-.072,15.49,1.03,-.116},{-.73,5.55,1.09,38.9}},
        {28, {-.44,10.77,6.9,.601},{-.12,7.51,.36,43.2}},
        {30, {-.19,6.95,9.46,.424},{ .74,7.94,.01,38.1}},
        {31, { .23,5.46,8.41,-.11},{ .4,7.61,.38,33.07}},
        {32, { .11,2.07,7.64,-.86},{ .017,7.63,.59,46.7}}
    });
    // Round the rim in depth. The horizontal crest precedes the
    // vertical one, avoiding a simultaneous stop in the three axes.
    m.eye.z+=-.248f*motion::reply(x,7.07f,4.61f,2.3f)+.149f*motion::reply(x,15.66f,5.51f,2.06f);
    m.eye.y+=.172f*motion::reply(x,12.17f,4.77f,2.54f);
    m.aim.w+=2.17f*motion::gate(30.78f,32.f,x);
    phrase::follow(q,m);
    throughGlass(q,x-32.f,false,m.eye.w);
    float lift=fade(.063f,2.09f,x);
    float spin=fade(23,28,u);
    float answer=fade(8.06f,9.21f,u)*fade(16.f,12.f,u);
    float close=fade(19.f,22.f,u)*fade(24.7f,23.36f,u);
    float unfold=.45f+.507f*lift-.51f*answer-.59f*close-.11f*q.kick;
    float temperature=fade(3.19f,.0f,x);
    nave(q,26.88f,.044f*temperature,.81f,1,9);
    s.center=pack(heart,1.06f);
    s.lens={7,27,.155f,.00239f+.00244f*q.impact};
    s.air.w=.438f+.212f*q.kick;
    s.accent={1,.057,.12,1.07};s.second={.09,.433,1,1};
    s.sun=pack(norm(V{.71f,1.28f,1.73f}),2.18f+.271f*temperature);
    s.sunRGB=pack(lerp(iceWhite,warmWhite,.28f+temperature*.72f),.573f);
    s.world.y=.67f;
    s.fog.w=.020f;
    V feet=Z*2.43f;
    monument(q,trs(feet+Y*4.45f,.411f,-.129f),0,-1,false);
    for(int i=0;i<27;++i){
        float a=tau*i/27.f;
        V p=feet+circle(a)*(1.37f+.14f*rnd(i+39))+Y*.316f;
        q.instance("summer",trs(p,.216f+.211f*rnd(i+176),a+.72f*rnd(i+24),.241f,.19f),unit4,false);
    }
    s.shadow=pack(Y*5.f,8.25f);
    // A brass plinth and lamps reflected back up into the marble.
    for(int j=0;j<3;j++){
        float r=2.06f-.19f*j;
        V c=feet+Y*(.02f+j*.125f);
        q.g.rod(c-Y*.067f,c+Y*.067f,r,VOIDMETAL,ONE,84);
        q.g.ring(c+Y*.047f,X*r,Z*r,.018f,BRASS,gild,96,6);
        q.g.ring(c-Y*.024f,X*r,Z*r,.009f,LAMP,warmWhite*1.46f,96,6);
    }
    // Carry the rose turn into the trails. The metal crests
    // first, the streamers continue round it a fraction later.
    auto response=[](float b){
        return .349f*motion::reply(b,3.77f,5.96f,2.34f)-.49f*motion::reply(b,10.771f,4.93f,1.87f)
              +.424f*motion::reply(b,19.21f,4.37f,1.67f)-.342f*motion::reply(b,26.21f,3.87f,1.51f);
    };
    unfold+=.172f*response(x-.19f);
    float theta=response(x)+x*.171f+.28f*(u-x)+.81f*fade(11.6f,13.21f,u)+1.426f*spin;
    const auto note=aperture::hear(q);
    starDial(q,heart,X,Y,3.246f+.069f*q.kick,theta,u*.566f,unfold,16,0,&note);
    traces(q,heart-Y*(2.67f*temperature)-Z*(2.7f*temperature),4.28f,t*3.17f+.316f*(u-x)+.913f*response(x-.361f),.24f+.297f*sinf(t*1.97f),1.174f+.42f*note.high,.91f,t*.51f);
    corona(q,heart-Z*.26f,X,Y,4.019f,t*.346f,pale,.457f+.54f*note.low+.17f*note.high,true,1);
    floatDust(q,1313,11.54f,.04f,1.07f,76,heart);
    shoal::shock(q,feet+Y*3.11f,x,.651f);
    float force=0,d=aperture::quarter(q,force,.496f,.874f,1.169f);
    if(aperture::at(q,184.f)>=0){
        d=aperture::mainTime(q,160.f,{{24,1.14f},{24.54f,.59f},{25.54f,.711f},{26,1.083f},{26.53f,.574f},{27.5f,.646f},
             {28,1.28f},{28.76f,.813f},{29.39f,.598f},{30,1.064f},{30.493f,.633f}},force);
    }
    for(int i:{4,16,28})
        drum::splinters(q,heart,X,Y,x-i,4.81f,678,1.824f,641+i,s.accent.xyz,s.second.xyz);
    if(x>24&&x<28)burst(q,heart,(x-24)*.245f,11.71f,441,1.37f*fade(28,27,x),1.32f,981);
    s.aim.w=.728f+.092f*q.kick;
    s.print.x=.266f*temperature-.388f*answer+.33f*close-.313f*peak(x,25.81f,1.48f);
    s.print.y=.67f*fade(29,31.98f,x);
    s.fx.x=.147f*q.bar+.108f*q.impact+.451f*peak(x,4,.362f)+.571f*fade(30,32,x);
    s.fx.y=.831f*pulse(x,12.16f)+.164f*peak(x,31.98f,.13f);
    s.edits.x=.268f*peak(x,24.09f,.18f)+.479f*peak(x,26.12f,.19f)+.584f*peak(x,29.363f,.157f);
    s.edits.y=.167f+.166f*q.impact;
    drum::pressure(q,d,force,x<16?1:-1,force>.93f?1.08f:.243f);
    s.aim.w*=.986f+.024f*note.high+.023f*note.low;
    if(x>2&&x<24)drum::pickup(q,4.f-4.f*fract(x/4.f),.68f);
}

// The answering run never doubles back. The accelerating triplets ring
// the passing gates, while the far rose remains visible down the aisle.
inline void aisleRun(Shot&q){
    State&s=q.s;float x=q.b-192;
    float u=drum::tempo(x,.64f),t=q.t;
    auto m=phrase::rail(phrase::Aisle,u,x,{
        {0,  {-.67,5.24,28.12,-.86},{.07,4.42,9.3,53.2}},
        {3,  {2.14,1.46,14.42,-.181},{.9,2.64,8.37,55.5}},
        {6,  {-1.7,2.17,2.31,.474},{-.18,3.13,8.4,54.2}},
        {8.3,{ .14,4.96,-9.43,-.91},{1.74,5.57,8.79,55.5}},
        {11.3,{2.52,6.14,-22.36,-.17},{.177,5.47,9.13,50.7}},
        {13.8,{-.714,6.9,-30.36,.796},{-.211,4.51,7.41,48.5}},
        {16, {-2.05,2.38,-37.19,.521},{.62,3.72,8.6,56.6}},
        {18.9,{1.74,4.66,-51.3,-.236},{.79,5.39,8.4,50.6}},
        {21.4,{1.14,7.11,-62.91,-.681},{-.79,5.89,8.12,53.1}},
        {23.6,{-2.21,5.32,-73.1,.16},{-1.1,5.08,8.59,56.7}},
        {26.4,{1.42,2.71,-85.1,.84},{1.07,4.1,9.11,54.1}},
        {28, {1.86,1.986,-90.28,.21},{.17,4.46,10.5,52.7}},
        {30.1,{-1.12,3.26,-95.09,-.527},{.0,5.24,11.11,43.1}},
        {32, { .54,5.71,-103.4,.927},{.0,5.24,2.8,41.3}}
    });
    V eye=m.eye.xyz,goal={0,5.24f,-106.2f};
    V head={m.aim.x,m.aim.y,eye.z-m.aim.z};
    head=lerp(head,goal,fade(26,30.1f,u));
    // The rose becomes the vanishing point. Continue the bank
    // through the splice before letting the aisle unwind it.
    float enter=motion::gate(2.68f,0,x);
    head.x+=.358f*enter; head.y+=.171f*enter;
    q.camera(eye,head,m.aim.w-4.33f*enter,m.eye.w);
    throughGlass(q,x,true,m.eye.w);
    nave(q,33.6f,0,.858f,1,23);
    s.lens.x=3.1f;
    s.air.w=.56f+.33f*q.kick;
    s.aim.w=.898f;
    s.center=pack(head,.657f);
    s.fog.w=.012f;
    float ratio=1.f-fade(26,31.76f,u);
    const auto note=aperture::hear(q);
    current(q,head,t*4.118f+.336f*(u-x)+.041f*note.coil,1.6f,2.48f*ratio,18.91f,1.43f*ratio,.941f+.373f*note.high);
    int j=0;
    for(float z:{14.19f,2.37f,-11.93f,-25.31f,-34.8f,-43.7f,-55.14f,-67.8f,-82.43f,-90.77f}){
        j++;
        if(z>eye.z+2||z<eye.z-67)continue;
        V gate=V{0,4.44f+.811f*sinf(1.83f*j+2.13f),z};
        if(j==6)gate.y=5.21f;
        float size=4.64f+.241f*sinf(t*1.7f+j);
        float strike=peak(z,eye.z-5.3f,4.87f);
        float emerge=fade(67,43,eye.z-z);
        float touch=peak(z,eye.z-8.81f,6.27f);
        float answer=touch*(1.78f*note.high+.62f*note.low);
        corona(q,gate,X,Y,size,t*(j%2?.81f:-.64f),j%2?gild:pale,(.663f+.45f*q.kick+.69f*strike+answer)*emerge,true,j%2);
        if(j%3!=0){
            for(int k=0;k<36;k++){
                V r=upright(tau*k/36+(j%2?1:-1)*u*.132f),v=cross(Z,r);
                q.g.crystal(gate+r*(size+.567f),v*.071f,r*((.821f+.551f*strike+.286f*answer)*emerge),Z*.174f,BRASS,ONE,k*.19f,5);
            }
        }
    }
    starDial(q,goal,X,Y,4.56f,-t*.73f,q.b*.38f,.93f-.32f*fade(23,32,u),24,0,&note);
    floatDust(q,2991,25.17f,.052f,1.6f,328,V{0,4,-11.5f});
    if(u>24){
        burst(q,goal,fade(24,31.99f,u),13.87f,705,1.11f,1.56f,170);
        s.fx.y=.34f*peak(u,31.84,.26);
        s.edits.x=.291f*peak(u,28,.43)+.21f*peak(u,30.5,.33);
    }
    s.fx.x=.117f+.132f*q.bar+.247f*pulse(x,1.45f)+.52f*fade(30,32,x);
    s.lens.w=.00183f+.0031f*q.impact;
    s.edits.y=.163f+.117f*q.kick;
    float power=0,d=aperture::quarter(q,power,.593f+.171f*q.impact,.839f,1.033f);
    if(aperture::at(q,204)>=0&&aperture::at(q,208)<0){
        d=aperture::mainTime(q,192,{{12,1},{12.6875f,.751f},{13.34375f,.868f},{14,1.17f},{14.66f,.684f},{15.3f,.379f}},power);
        s.print.x=.543f*fade(12,14,x)*fade(16.f,15.f,x);
        s.edits.x+=.36f*peak(d,.051f,.136f);
        s.aim.w*=1.f-.553f*fade(15.24,15.98,x);
    }
    if(x>=16&&x<24){
        float frac=.125f*(x-16);
        s.print.x=-.486f*(1.f-frac);
        s.fx.w=.171f*peak(x,19.71f,.98f);
        float t=(x-16);
        V origin=V{0,5.21f,-43.7f};
        drum::splinters(q,origin,X,Y,t,5.413f,691,1.973f,473,gild,pale);

    }
    if(aperture::at(q,216)>=0){
        d=aperture::mainTime(q,192,{{24,1.26f},{24.691f,.641f},{25.522f,.691f},{26,1.08f},{26.667f,.863f},
            {27.38f,.962f},{28,1.234f}},power);
        float v=x-24;
        if(v<4){
            s.edits.x+=.34f*peak(d,.013f,.121f);
            s.print.x=(v<2?-.34f:.379f);
        }else{
            s.print.y=fade(4,5.16f,v);
            s.aim.w*=1.f-.62f*fade(4,6.702f,v);
            s.fx.x*=.61f;
            s.fx.y*=.041f;
            s.fx.z=1.f-.944f*fade(7.193f,7.92f,v);
            s.edits.x=.49f*peak(v,6.58f,.216f);
            s.eye.w*=1.f+.147f*fade(4,6.78f,v)-.407f*sq(fade(6.77f,8.f,v));
        }
    }
    drum::pressure(q,d,power,x<16?1:-1,power>1.f?1:.14f);
    s.aim.w*=.984f+.023f*note.high+.019f*note.low;
    if(x<12)drum::pickup(q,4.f-4.f*fract(x/4),.74f);
}
}
