#pragma once
// A dive down the axis of the clock. Two helices finish as enamel hands.
inline void fallingHours(Shot&q,float x){
    State&s=q.s;
    // Start on the enamel pivot and back out between the trains. As
    // the roll builds, swing clear of the rim and dive back down the
    // same axis. Keep a clear line through the middle of the gears.
    float m=drum::tempo(x,.561f),u=ramp(0,8,m),t=q.t;
    auto music=score::read(q);
    float hit=.391f*q.impact+.609f*music.accent;
    // Stay on a single swept path across the hit. Let the brass fragments
    // reverse on the beat; the camera reaches the diving line two beats later.
    float lead=motion::gate(3.44f,1.52f,x);
    float advance=1.f-sq(1.f-u);
    float dist=8.155f+30.891f*sq(1-u);
    float yaw=1.053f*sq(1-u)*cosf(1.967f*PI*u);
    float lift=lerp(.303f,-.343f,advance)-.24f*sinf(tau*u)*(1-u);
    float roll=.032f-1.956f*sq(1-u)+.69f*sinf(1.33f*tau*u)*(1-u);
    // Back away from the escapement slightly BEFORE the final chime.
    // The 19 mm-per-unit scale of the boat prop sets the next dolly.
    float recover=motion::slope(x-8,2.32f,1.f);
    dist+=2.04f*recover;
    roll+=recover*(.069f+.69f*sinf(1.33f*tau)*(1+.561f*PI*.103f)/8.f);
    V eye=circle(yaw)*cosf(lift)*dist+Y*sinf(lift)*dist;
    auto track=phrase::rail(phrase::Fall,m,x,{
        {-8,   {1.41,-.61,4.89,.376},{0,0,.13,36.31}},
        {-6.56,{-.74,.641,11.01,-.38},{0,.12,.16,34.64}},
        {-5.63,{-2.81,1.47,14.43,-.71},{0,.053,1.22,33.37}},
        {-4.16,{1.31,-3.391,26.33,-.024},{-.71,.41,4.79,39.21}},
        {-2.76,{2.73,.494,39.61,.246},{.87,-.461,10.61,42.16}},
        {-1.13,{28.69,14.873,37.94,-1.095},{1.716,.136,9.711,46.19}},
        {-.06, {32.41,11.743,19.74,-1.69},{.269,.012,.269,44.36}},
        {1.16, {12.37,-1.37,27.91,-.858},{0,0,0,42.86}},
        {1.99, {.79,-4.04,25.42,-.633},{0,0,0,42.15}},
        {2.97, {-5.48,-4.1,19.81,-.714},{0,0,0,41.36}},
        {4,    {-4.03,-2.86,15.04,-.756},{0,0,0,40.62}}
    });
    q.camera(lerp(eye,track.eye.xyz,lead),track.aim.xyz*lead,
             lerp(44.27f-4.87f*advance,track.aim.w,lead),lerp(roll,track.eye.w,lead));
    plainStudio(q,t+u*3,.096f);
    s.sun=pack(norm(V{.416f,.71f,.18f}),1.979f);
    s.sunRGB={1,.69,.38,.467f};
    s.fog=lerp(V4{.008f,.014f,.034f,.032f},V4{.046f,.021f,.014f,.019f},u);
    s.air.x=.117f;s.air.w=1.f;
    s.aim.w=.87f+.14f*hit;
    s.shadow=pack(ZERO,4.341f);
    s.lens={13.29f,41,.196f,.00341f+.00261f*hit};
    s.center=pack(ZERO,.467f);
    s.look.z=1.21f;
    q.instance("lanterns",trs(ZERO,2.19f,.806f-.83f*u,PI*.5f,.74f*t));
    float collapse=fade(7.872f,2.33f,x),R=1-u;
    float pull=max(0.f,-m),motion=pull*pull/(pull+.573f);
    float w=finalAzimuth+tau*.811f*sq(R)-.397f*motion;
    M face=trs(ZERO,1,0,0,w);
    float rewind=R*R*4.84f*PI+.106f-1.417f*motion;
    movement(q,face,10.267f*sq(R)-.57f*motion,rewind);
    score::pins(q,Z*.269f,X,Y,2.482f,w,gild,fade(7.63f,5.171f,x));
    q.instance("rose",trs(-Z*3.71f,6.56f,0,0,t*.736f));
    for(int j=0;j<9;j++){
        float a=j*2.399963f+t*(j%2?.897f:-.753f);
        // Stagger the two wheels nearest the camera's return path.
        a+=(j==8?.866f:(j==5?.371f:0.f));
        float z=3.77f+j*3.084f;
        V D=Y*sinf(.17f*z)*1.74f;
        float size=1.873f+.159f*j;
        q.instance(j%2?"pinion":"wheel",trs(D+Z*z+upright(a)*9.461f,size,.361f*cosf(a),.361f*sinf(a),a));
        if(j%2)corona(q,D+Z*z,X,Y,7.41f+.86f*sinf(a),a,gild,.576f*collapse+.191f,true);
    }
    for(int k=0;k<2;k++){
        float turn=w+(k?2.719f-rewind*.431f:.71f+rewind);
        auto run=[&](float h){
            float r=(k?1.86f:2.37f)+(1+3.91f*h)*collapse;
            float a=turn+(k?1:-1)*h*(1.f+7.41f*collapse);
            return upright(a)*r+Z*(.316f+.11f*k+collapse*h*25.81f);
        };
        V tint=k?s.second.xyz:s.accent.xyz;
        q.g.tube(366,7,run,.016f*collapse+.003f,k?ICE:FIRE,vc(4.67f*collapse+.26f),0,.062f);
        seedLight(q,run(0),.087f*collapse+.017f,tint,5.41f*collapse+.86f);
    }
    if(x>-.66f)burst(q,ZERO,.11f*fade(-.66f,0.f,x)+.87f*u,13.849f,417,.73f,.91f,106,1);
    drum::splinters(q,Z*1.21f,X,Y,x+8,4.937f,479,1.173f,625,gild,warmWhite);
    drum::splinters(q,Z*6.27f,X,Y,x+6,5.713f,461,1.246f,725,warmWhite,gild);
    drum::splinters(q,Z*17.f,X,Y,x+4,9.148f,541,1.317f,978,iceWhite,gild);
    drum::splinters(q,Z*28.f,X,Y,x+2,10.519f,442,1.336f,138,gild,iceWhite);
    floatDust(q,1360,14.41f,.043f,1.44f,236,Z*6.f);
    // The last roll tightens into the actual positions of both hands.
    // Move the light around the rim once for each group of four pulses.
    float note=x*4.f,click=max(.23f*music.beat,max(music.bright,music.accent));
    float ring=fade(7.667f,5.214f,x);
    for(int j=0;j<3;j++){
        float th=-.614f*note+j*tau/3.f;
        V p=upright(th)*2.691f+Z*.317f;
        q.speck(p,.576f,gild*ring*(1.061f+1.917f*click),.87f);
    }
    for(int i=0;i<3;i++){
        float radius=5.437f+i*1.241f;
        V p=Z*(3.91f+i*4.713f);
        drum::splinters(q,p,X,Y,x-.623f-i*1.431f,radius,244,.987f,963+7*i,i%2?s.second.xyz:s.accent.xyz,gild);
    }
    s.fx.x=.157f*pulse(x,3.71f)+.139f*hit+.141f*collapse+.17f*peak(x,7.72f,.58f);
    s.fx.y=.086f*pulse(x,6.71f)+.413f*peak(x,8,.174f);
    s.edits.x=.143f*hit*collapse+.641f*peak(x,4.75f,.277f);
    s.edits.y=.204f+.181f*hit;
    s.fx.w=.237f*fade(4,8,x);
    s.print.w=.137f*ring;
    s.lens.w+=.00141f*ring*click;
    s.aim.w*=1.f+ring*(.137f*click-.061f);
    float power,age=drum::lastStrike(x,{{0,1.259f},{1,.61f},{2,.811f},{3,.547f},
                    {4,1.061f},{5,.511f},{6,.413f},{7,.279f}},power);
    if(x<0){
        age=drum::lastStrike(x+8,{{0,1.013f},{1,.431f},{2,1.092f},{2.5f,.73f},{2.75f,.481f},
                   {3.5f,.619f},{4,1.267f},{5,.661f},{6,.921f},{6.75f,.69f},{7.25f,.683f}},power);
        drum::pickup(q,-x,.74f);
        s.edits.x+=.371f*peak(x,-5.83f,.083f)+.337f*peak(x,-1.81f,.117f);
        s.fx.y+=.146f*pulse(x+8,7.33f)+.086f*pulse(x+4,8.11f);
    }
    drum::pressure(q,age,power,(x<0?x<-4:x<4)?1.f:-1.f,(x<0?.91f:.661f)*ring);
}
