#pragma once
// The second drop trades bass phrases with short, metallic responses.
inline void obsidian(Shot&q,float tint,float intensity=1,bool wet=true){
    State&s=q.s;
    plainStudio(q,q.t*.93f,.89f);
    s.fog=pack(lerp(V{.035f,.003f,.012f},V{.001f,.009f,.041f},tint),.024f);
    s.sun=pack(norm(V{-.62f,.89f,-.21f}),2.12f);
    s.sunRGB=pack(lerp(V{1,.19,.071},V{.221,.68,1},tint),.086f);
    s.edits.w=.043f;s.world.x=1.54f;s.world.y=.71f;
    s.center.w=.07f;
    if(wet)s.water={1,0,.43f,1};
    s.air={.029f,1,.46f+.32f*intensity,.971f};
    s.lens={13,34,.146f,.00203f};
    s.look={-.08f,.00071f,1.681f,0};
    s.edits.y=.147f;
    s.accent={1,.027,.068,1.093f};
    s.second={.039,.434,1,1};
    s.aim.w=.811f+.09f*intensity;
}
inline float metallicHit(float t,int take){
    // Holes between the strikes are deliberate. The second response
    // moves by a sixteenth and the last drops out on the seventh beat.
    float hits[]={0,.5,1,1.5,2,2.5,3,3.5,4,4.5,5,5.5,6,6.5,7};
    if(take==1){hits[10]=5.25f;hits[13]=6.25f;}
    float ans=0;
    for(int j=0;j<15;j++){
        float weight=(j==1||j==3||j==4||j==9||j==10)?1.f:(j%2?.76f:.43f);
        ans=max(ans,pulse(t-hits[j],7.6f)*weight);
    }
    return ans;
}
// A deep black, solid moon occludes the old brass dial.
inline void blackSun(Shot&q,V center,V horiz,V vert,float r,float theta,float open,V col,int seed=0,bool petals=true){
    Mesh&g=q.g;V F=norm(cross(horiz,vert));
    auto ray=[&](float a){return horiz*cosf(a)+vert*sinf(a);};
    if(seed==40||seed==2)g.ellipsoid(center,horiz*r,vert*r,F*(r*.116f),OCCULT,col,86,63);
    else g.sphere(center,r,OCCULT,col,86,63);
    g.ring(center,horiz*r*1.013f,vert*r*1.013f,r*.0092f,LAMP,col*3.72f,216,10);
    g.ring(center,horiz*r*1.048f,vert*r*1.048f,r*.0046f,BRASS,gild,216,5);
    for(int j=0;j<7;j++){
        float turn=j*2.3999f+theta*((j%2?1.f:-1.f)*(.41f+.091f*j));
        float tilt=open*(.183f+.68f*rnd(j+39))*sinf(turn);
        float d=r*(1.067f+.21f*j+.37f*open*sinf(turn*2.));
        V u=ray(turn),v=rotate3(cross(F,u),u,tilt);
        g.ring(center,u*d,v*d,r*(j%2?.0041f:.0084f),j%2?BRASS:LAMP,j%2?gild:col*(j==0?1.82f:.579f),164,7,.0f,PI*(.91f+.64f*rnd(j+721)));
        if(j>2)g.ring(center,u*d*1.021f,v*d*1.021f,r*.0033f,MIRROR,gild,164,5,.03f,PI*1.21f);
        V bead=center+u*d;
        g.sphere(bead,r*.038f,BRASS,gild,18,10);
        if(j%3==0)seedLight(q,bead,.016f*r,col,2.4f);
    }
    if(!petals)return;
    for(int j=0;j<120;j++){
        int i=j*27+77+seed*17;
        float u=float(j)/120,a=u*tau+theta*.29f;
        V radial=ray(a),T=cross(F,radial);
        float fold=.5f+.49f*sinf(a*4-theta);
        float v=open*(.29f+.56f*fold+.261f*rnd(i+4));
        float len=r*(.014f+.22f*sq(rnd(i+2))+.21f*v);
        float k=1.151f+.136f*fold+.67f*v*rnd(i+5);
        V axis=rotate3(radial,T,open*.72f*signedR(i+6));
        V N=norm(cross(axis,T));
        V C=center+r*(k*radial+F*v*signedR(i+7))+axis*len;
        bool large=j%6==0;
        float w=r*(large?.021f:.009f);
        if(large){
            g.bevel(C,T*w,axis*len,N*w*.68f,.0031f,BLACKGLASS,gild,BRASS,vc(.57f));
            g.rod(C-axis*len+N*w,C+axis*len+N*w,r*.004f,LAMP,col*1.49f,4);
        }else{
            g.crystal(C,T*w,axis*len,N*w*.78f,j%3?MIRROR:PRISM,iceWhite,i,4);
        }
    }
}
// A thin sheet of ejecta traces the edge of the eclipse. The plasma
// arcs have a bright foot, a dim outer return and a fraying hot tip.
inline void prominences(Shot&q,V o,V a,V b,float r,float x,V col,float power){
    V f=norm(cross(a,b));
    auto normal=[&](float v){return cosf(v)*a+sinf(v)*b;};
    for(int j=0;j<57;j++){
        int k=719+j*31;
        float angle=2.399963f*j+x*(.114f+.219f*rnd(k));
        float pitch=.164f+.521f*rnd(k+2);
        float heat=powf(.5f+.5f*sinf(j*4.16f+2.711f*x),2.1f);
        float height=(.044f+.116f*heat+.257f*sq(rnd(k+1)))*(.477f+.593f*power);
        float phase=j*.633f+x*.67f;
        V color=lerp(col,gild,.421f*rnd(k+5));
        auto spine=[&](float v){
            float s=sin(PI*v);
            float wobble=.026f*sin(v*13.73f+1.6f*x+j)+.037f*noise(6.3f*v+j*5.2f+x);
            return o+r*(normal(angle+pitch*v+wobble*s)*(1.013f+s*(height+wobble))+
                        f*(.116f+.279f*sin(phase+v*3.971f))*s);
        };
        float size=r*(.0017f+.0041f*heat);
        q.g.tube(29,4,spine,size,LAMP,color*(.49f+2.896f*heat)*(.641f+.574f*power),0,.094f);
        if(j%2==0){
            V p=o+r*normal(angle);
            q.speck(p,r*(.043f+.264f*sq(heat)),color*(.82f+1.726f*heat)*power);
            q.speck(spine(.54f),r*.046f,color*(1.1f+.7f*power),1);
        }
    }
}
// Four rebounds pick out the upper voice. Each splash comes from the
// actual position of the pendant on the water at its moment of impact.
inline void answerOnWater(Shot&q,float x,float presence,V tint){
    if(presence<.001f)return;
    float t=q.t;
    // Four impacts share one trajectory with the spray. The pear is
    // 0.157 units deep below its centre. Each arc is under gravity with
    // a small upward impulse carried in the chain on the rebound.
    auto swing=[&](float x){
        float local=2.f*fract((x-.461f)*.5f);
        float elapsed=local*BeatSeconds;
        float y=.137f+elapsed*(4.905f*(2*BeatSeconds-elapsed))+.067f*sq(sinf(PI*local*.5f));
        float travel=sin(1.591f*x+.49f);
        return V{.147f*travel,y,.081f*cosf(x*2.01f)};
    };
    float falling=fade(-1.913f,.461f,x);
    V drop=swing(max(x,.461f))+Y*(3.041f*(1.f-falling));
    V axis=norm(Y-X*drop.x*.527f-Z*drop.z*.56f),top=drop+axis*.282f,anchor=top+axis*2.229f;
    pearStone(q,drop,axis,Z,.238f*presence,t,lerp(tint,ONE,.456f),true);
    for(int j=0;j<36;j++){
        float a=j/36.f;V loc=lerp(top,anchor,a);
        V B=cross(axis,X);
        q.g.ring(loc,(j%2?B:X)*(.016f*presence),axis*.038f,.0048f*presence,BRASS,gild,13,5);
    }
    for(int j=0;j<4;j++){
        float touch=.461f+2.f*j;
        float age=(x-touch+.014f)/(1.951f+.135f*rnd(471+j));
        V center=swing(touch)*V{1,0,1};
        crownSplash(q,center,age,1.081f+.091f*j,76+12*j,.711f,tint);
        if(age>=0&&age<1.31f){
            float r=.058f+.749f*sqrtf(age);
            for(int k=0;k<3;k++){
                float radius=r+.058f*k;
                q.g.ring(center+Y*.016f,X*radius,Z*radius,.0023f,LAMP,tint*(.931f*fade(1.31f,.14f,age)),116,4);
            }
        }
    }
}
// The second answer plays the same eclipse like a music box. The tines
// are attached to the rim throughout the call, then open one by one.
inline void chimeWheel(Shot&q,V o,V A,V B,float radius,float x,float power){
    V f=cross(A,B);
    float lift=fade(5.941f,8.31f,x);
    for(int j=0;j<72;j++){
        float a=j*tau/72.f+.416f*x-.913f*lift;
        V ray=A*cosf(a)+B*sinf(a),side=cross(f,ray);
        float beat=powf(.5f+.5f*cosf(2.f*PI*(x-j/9.f)),9.f);
        float open=.07f+.17f*lift+.78f*lift*beat;
        V along=rotate3(ray,side,-.193f-.81f*lift-.51f*open);
        V base=o+ray*(radius*1.254f)+f*(radius*.361f);
        float size=radius*(.319f+.12f*cosf(12*a-.023f*x)+.46f*open);
        float w=radius*(.017f+.013f*lift);
        V back=norm(cross(side,along));
        q.g.bevel(base+along*(size*.5f),side*w,along*(size*.51f),back*w*.43f,.0051f,
                  j%3?BRASS:OPAL,gild,BRASS,gild);
        V tip=base+along*size;
        V c=j%3?iceWhite:gild;
        q.g.rod(tip,base,.0049f*radius,LAMP,c*(.417f+3.f*open),5);
        q.g.crystal(tip,side*w,along*(.064f*radius),back*w,j%3?SILVER:PRISM,pale,j,5);
        if(beat>.04f&&lift>.001f)seedLight(q,tip,radius*(.011f+.013f*beat),c,(.63f+1.53f*power)*lift*beat);
    }
}
inline phrase::Mark orbitMark(float v,float x,int take){
    if(take==0)return phrase::rail(phrase::LowPool,v,x,{
        {0,  {-1.187,15.96,1.21,.497},{0,2.92,0,42.1}},
        {2,  {-.47,12.21,2.41,.281},{-.148,3.01,0,41.1}},
        {4,  {-.17,8.57,3.49,.026},{0,3.12,0,39.3}},
        {5.76,{ .613,6.36,5.15,-.442},{.169,3.31,.04,37.9}},
        {6.69,{1.07,3.97,3.73,-.667},{.29,2.72,.09,41.7}},
        {7.33,{1.28,2.49,1.92,-.527},{.21,1.21,.18,44.1}},
        {8.36,{1.07,2.96,.196,-.211},{.01,.25,.06,29.6}},
        {10.3,{.62,2.6,.289,-.09},{-.04,.24,-.012,28.7}},
        {12.68,{-.481,1.67,.93,.37},{.03,.31,-.016,24.46}},
        {14.31,{-1.06,2.14,1.31,.527},{.042,.296,.052,23.93}},
        {16, {-1.44,2.75,.62,.125},{-.081,.204,-.06,29.1}}
    });
    if(take==1)return phrase::rail(phrase::Mask,v,x,{
        {0,  {1.484,5.62,8.37,-.68},{.14,2.45,0,46.5}},
        {2.5,{ .734,9.66,3.29,-.171},{-.121,2.74,.13,44.8}},
        {4.7,{-.416,9.17,1.42,.293},{.131,3.07,.14,42.86}},
        {6.8,{-1.03,4.41,2.91,.823},{-.17,3.24,.13,41.4}},
        {8.2,{-.66,3.46,4.32,.64},{-.447,3.49,.16,39.6}},
        {10.4,{.48,3.81,3.16,-.3},{.669,3.73,.65,36.2}},
        {12.7,{1.24,5.74,1.31,-.617},{.437,3.04,.16,35.1}},
        {14.73,{.57,9.11,3.11,.39},{-.536,3.17,.06,39.07}},
        {16,{-.347,7.28,6.72,.76},{.01,3.23,.0,43.7}}
    });
    return phrase::rail(phrase::HighPool,v,x,{
        {0,  {-1.178,3.07,1.71,-.476},{0,3.23,0,40.17}},
        {2.44,{-.29,5.63,2.816,.16},{0,3.23,0,40.3}},
        {4.11,{.17,6.49,4.01,.413},{0,3.23,0,40.17}},
        {6.03,{.91,9.37,7.98,.817},{0,3.18,0,42.61}},
        {7.14,{1.68,6.31,8.71,1.27},{0,2.47,0,38.6}},
        {8.4,{2.41,2.47,3.71,.597},{.09,.23,0,35.9}},
        {10.6,{1.61,1.341,2.9,-.12},{.049,.28,.027,38.2}},
        {12.49,{.641,.69,2.41,-.631},{-.069,.132,.021,37.1}},
        {14.04,{-.36,1.017,1.42,-.43},{-.013,.27,-.041,39.26}},
        {16,{-1.67,2.19,1.77,.092},{.046,.27,.041,40.73}}
    });
}
// A single black pool. The camera takes the low, high and overhead
// routes on the three statements. There is no change of set on the reply.
inline void eclipsed(Shot&q,float x,int take){
    State&s=q.s;float t=q.t,v=drum::tempo(x,.672f),u=ramp(0,8,v);
    float hit=q.impact,chime=x<8?0:metallicHit(x-8,take);
    float response=fade(6.68f,8.41f,v);
    float water=take==1?0:response;
    float shock=peak(x,.358f,.372f)+.771f*peak(x,4.19f,.431f);
    auto m=orbitMark(v,x,take);
    V eye=phrase::orbital(m);
    float bob=.018f*water;
    m.aim.y+=bob*(-.497f*cosf(PI*(x-8.461f))+.361f);
    phrase::follow(q,m);
    float blue=take==1?.93f:(take==0?.071f+.691f*water:.096f);
    obsidian(q,blue,1-water+water*chime);
    V col=take==1?V{.071f,.666f,1}:lerp(V{1,.064f,.091f},V{1,.317f,.094f},take==2?.563f:.0f);
    V tint=take==0?V{.39,.71,1}:V{1,.283,.171};
    float sink=take==2?fade(6.161f,8.231f,v):0.f;
    V o=Y*(3.23f-(take==2?3.277f*sink:1.44f*water));
    s.sun=pack(norm(V{.16f,.64f,-.37f}),1.41f);
    s.center=pack(lerp(o,m.aim.xyz,water),.19f);
    s.fog=lerp(pack(col*.0191f+V{.004,.004,.011},.032f),pack(tint*.0121f,.157f),water);
    s.edits.w=.043f-.039f*water;
    s.water.z=.43f-.311f*water;
    V A=norm(V{1,.076f*sinf(t),.29f*cosf(t*.84f)});
    V B=rotate3(norm(cross(Z,A)),A,.21f*sinf(t*1.3f)+.08f);
    float energy=.39f+.079f*hit+.19f*q.kick+.35f*u+.163f*chime;
    float theta=t*1.417f+.091f*hit+.326f*shock+.77f*response;
    float core=(take==2?1.134f:1.231f+.347f*shock)*(1.f-.47f*water+.415f*sink);
    if(take<2){
        A=norm(lerp(A,s.right.xyz,.371f));
        B=norm(cross(norm(cross(A,lerp(B,s.up.xyz,.37f))),A));
    }else{
        V F=norm(eye-o),H=norm(cross(Y,F));
        V axis=norm(lerp(F,Y,sink));
        A=rotate3(H,axis,-q.bank(m.eye.w));B=cross(axis,A);
    }
    blackSun(q,o,A,B,core,theta,energy+.491f*shock,col,take);
    prominences(q,o,A,B,core,x,col,.914f+.91f*shock+.39f*chime);
    if(x<8)drum::splinters(q,o,A,B,fmodf(x,4.f),4.774f,667,.931f,811+19*take+int(x/4),col,lerp(col,pale,.413f));
    if(take==1)chimeWheel(q,o,A,B,core,x,chime);
    else answerOnWater(q,x-8,fade(5.74f,7.41f,x),tint);
    float R=3.681f-.231f*q.kick;
    for(int j=0;j<154;j++){
        float h=float(j)/154,phi=tau*h+theta*.31f;
        V a=circle(phi),b=cross(Y,a);
        float k=sin(phi*5+theta)*.42f+sin(11*phi-theta)*.28f;
        float height=(1.33f+1.74f*k+.43f*sq(rnd(j+332)))*(.79f+.42f*shock+.17f*q.kick);
        height*=1.f-.751f*fade(.37f,.91f,dot(a,norm(eye*V{1,0,1})))*(.6f+.4f*fade(1.36f,.361f,x));
        height*=1.f-.43f*water;
        float loc=R+.451f*sin(phi*4+q.t)+.16f*signedR(j+4);
        V p=a*loc+Y*(.148f+height*.43f);
        V axis=norm(Y+a*(.31f*k+.14f));
        V c=norm(cross(b,axis));
        float size=.044f+.018f*rnd(j+7);
        q.g.bevel(p,b*size,axis*height*.61f,c*.077f,.013f,VOIDMETAL,vc(.317f),BRASS,vc(.536f));
        if(j%2==0){
            q.g.rod(p+axis*(height*.63f),p+axis*(height*(.67f+.17f*k+.56f*rnd(j+4))),.0083f,LAMP,col*(1.18f+.36f*q.kick),5);
        }
    }
    q.instance("broken",trs(ZERO,1.736f,.017f*q.t));
    if(take==2&&x<8.25f){
        V front=norm(cross(A,B));
        // A small cameo against the red sun. It rotates independently
        // of the outer ring and sheds the plinth before its last turn.
        float swivel=-.861f+1.732f*ease(u);
        float size=.133f+.026f*ease(u);
        V P=o+front*.283f+B*.836f;
        V hor=A*cosf(swivel)-front*sinf(swivel);
        V dir=A*sinf(swivel)+front*cosf(swivel);
        M mask=matrix4(hor*size,B*size,dir*size,P);
        if(x<7.86f)q.instance("cast",mask,V4{1.107f*fade(.413f,.937f,u),1,0,1});
        for(int j=0;j<2;j++){
            float r=(1.154f+j*.035f)*(1.f-.055f*sink);
            q.g.ring(o+front*.059f,A*r,B*r,.0091f*(1-sink),BRASS,gild,184,8);
        }
        s.sun=pack(norm(V{.89f,.61f,.579f}),2.29f);
        s.sunRGB=pack(lerp(col,ONE,.419f),.273f);
        s.shadow=pack(o,2.169f);
        q.movingShadows=false;
        if(x>3.8f)burst(q,o+front*.76f,ramp(.49f,1.06f,u),3.8f,481,.67f*fade(8,7.2f,x),1.8f,67,0);
    }
    traces(q,o,(3.23f-.586f*u)*(1.f-.577f*water+.184f*sink),3.28f*t,1.021f-.78f*water,1.03f,.69f,t*.67f);
    floatDust(q,900,7,.024f,1.43f,327,o);
    glassRain(q,o,8,658,.71f,.76f,1.007f,441);
    s.edits.x=(.231f*q.bar+.29f*peak(x,6.6f,.19f))*(1.f-response)+.157f*chime;
    s.fx.x=.114f*q.p+.243f*q.bar+.191f*chime;
    s.fx.y=.344f*pulse(x,14.8f)+.027f*chime;
    s.edits.y=.213f+.34f*hit;
    s.lens={8+8.74f*water,36,.146f-.038f*water,.0026f+.00141f*hit};
    s.aim.w*=1.079f-.19f*water;
    s.print.x=(take==1?-.371f:.413f)*(.577f+.431f*shock)*(1.f-response);
    s.print.w=.18f;
    if(x<8){
        float strength;
        float since=drum::lastStrike(x,{{0,1.269f},{.96f,.612f},{1.762f,1.047f},{2.301f,.521f},
            {3.0f,.727f},{3.547f,.477f},{4.f,1.092f},{4.349f,.443f},{5.f,.701f},{5.76f,.924f},
            {6.52f,1.117f},{7.11f,.418f}},strength);
        if(take==2&&x<4)strength*=.516f;
        drum::pressure(q,since,strength,take==1?1.f:-1.f,strength>1.f?.941f:.134f);
    }else if(take!=1){
        float local=2.f*fract((x-8.461f)*.5f);
        float lift=peak(local,.161f,.198f);
        s.air.z*=.361f+.363f*lift;
        s.lens.w=.0016f+.003f*lift;
        s.aim.w*=.816f+.19f*lift;
        s.print.w=.313f+.24f*lift;
        s.sunRGB=pack(lerp(tint,ONE,.37f),.16f);
        drum::pressure(q,local,.764f,take?1:-1,.671f,.5f,take?.631f:.786f);
    }else{
        float strength;
        float dt=drum::lastStrike(x-8,{{0,.939f},{.51f,.613f},{1.51f,.811f},{2,.721f},{2.51f,.69f},
            {3,1.08f},{4,.673f},{4.51f,.741f},{5.243f,1.037f},{6.319f,.678f}},strength);
        drum::pressure(q,dt,strength*.816f,x<12?1:-1,.297f);
        s.print.x=-.224f*peak(x,10.72f,.377f)+.314f*peak(x,13.31f,.421f);
    }
    // An audible gap at the end of each answer. The cut is in the gap.
    s.fx.z=fade(15.957f,15.373f,x);
}
inline void orbitDebris(Shot&q,float u,float turn,float height,float scatter,V o,V color){
    auto&g=q.g;
    for(int j=0;j<376;j++){
        int id=71*j+293;
        float a=j*2.399963f+turn*(.26f+.71f*rnd(id+1));
        float r=(.741f+.44f*rnd(id+5))*(2.17f+2.38f*scatter);
        float y=(2.88f+2.37f*scatter)*signedR(id+3);
        V radial=circle(a),T=cross(Y,radial),p=o+radial*r+Y*(y+height);
        float tilt=signedR(id+6)*2.41f+q.t*(.49f+1.57f*rnd(id+7));
        V W=rotate3(T,radial,tilt),H=cross(radial,W);
        float w=(.003f+.091f*sq(rnd(id+12)))*(.38f+.62f*scatter);
        if(j%4==0)g.bevel(p,W*w,H*w*.51f,radial*(w*3.117f),w*.19f,MIRROR,iceWhite,BRASS,gild);
        else g.crystal(p,W*w,H*w*.536f,radial*(w*3.17f),j%13==0?LAMP:PRISM,color,j,4);
        if(j%5==3)q.speck(p,w*1.44f,color*(.96f+.47f*u),1);
    }
}
// The faster fourth statement folds the sun into the water. The same
// corona becomes the rim of a whirlpool. At the bottom the falling print
// turns to meet its reflection on the river in the following phrase.
inline void drain(Shot&q,float x){
    State&s=q.s;
    float t=q.t,u=drum::tempo(x,.53f);
    auto m=phrase::rail(phrase::Drain,u,x,{
        {0,  {-.83,11.64,1.331,-.76},{0,3.07,0,43.21}},
        {2.14,{.246,8.91,5.73,-.13},{.11,2.97,.0,38.17}},
        {4,  {1.56,5.49,8.31,.61},{0,2.48,0,42.7}},
        {6.1,{2.234,3.48,12.67,.41},{-.09,1.31,.0,44.33}},
        {8,  {2.61,1.96,15.11,-.437},{0,.25,0,45.37}},
        {10.3,{2.22,1.56,10.91,-.594},{0,.051,0,45.83}},
        {12.9,{1.237,1.07,6.14,.16},{0,0,0,42.37}},
        {14.94,{.412,.41,2.32,1.39},{0,.037,0,40.76}},
        {16, {.17,.119,.436,1.94},{0,.071,0,43.63}}
    });
    phrase::follow(q,m);
    V eye=s.eye.xyz;
    float a=ramp(0,8,u),b=ramp(8,16,u);
    float close=fade(1.57f,8.17f,u);
    float sink=fade(7.1f,9.54f,u);
    obsidian(q,.093f+.48f*close);
    s.fog=lerp(s.fog,V4{.016f,.019f,.028f,.026f},close);
    s.water.z=.314f;s.world.y=1.07f;
    V o=Y*(3.23f-2.99f*close-1.18f*sink);
    V col=lerp(V{1,.237f,.114f},iceWhite,close);
    V H=norm(cross(Y,eye));
    V F=norm(lerp(norm(eye-o),Y,close));
    V A=rotate3(H,F,-q.bank(m.eye.w)),B=cross(F,A);
    float radius=1.35f+.414f*close+.13f*q.kick;
    if(x<10){
        blackSun(q,o,A,B,radius,t*2.31f,.49f+.37f*q.kick,col,2);
        prominences(q,o,A,B,radius,x,col,.893f+.679f*q.kick);
    }
    q.instance("broken",trs(ZERO,1.736f,.017f*t));
    // The vanes around the eclipse peel out in two spirals. They carry
    // the camera over the lip of the pool on the last rapid fill.
    float release=fade(0,10,u);
    float whirl=fade(5,13,u);
    for(int j=0;j<182;++j){
        float h=j/182.f;
        float angle=2*tau*h+1.34f*u+3.51f*whirl*h;
        V axis=A*cosf(angle)+B*sinf(angle),side=cross(F,axis);
        float reach=2.711f+1.31f*h+release*(.46f+2.61f*h)+.14f*sinf(23*h+u);
        V p=o+axis*reach+F*((h-.5f)*(.29f+7.34f*release)+.411f);
        V w=rotate3(side,axis,.19f+release*(.614f+.53f*sinf(h*31.f+u)));
        V n=cross(axis,w);
        float size=.256f+.19f*sinf(h*47.f+1.57f*u);
        V hue=j%2?col:pale;
        q.g.bevel(p,w*.069f,axis*size,n*.024f,.006f,BRASS,gild,VOIDMETAL,ONE);
        q.g.rod(p-axis*size+n*.026f,p+axis*size+n*.026f,.0063f,LAMP,hue*(1.36f+q.kick),5);
    }
    orbitDebris(q,a,t*2.74f,-b*2.38f,(.35f+.649f*a)*(1.f-b),lerp(o,Y*1.37f,close),pale);
    traces(q,lerp(o,Y*(.36f+1.17f*(1-b)),close),(.33f+3.43f*(1-b)),t*3.37f+u*.39f,.45f-.36f*close,1.27f,.74f,t*.83f);
    if(x<7.61f)drum::splinters(q,o,A,B,fmodf(x,4.f),6.611f,413,.887f,97,gild,pale);
    for(int j=0;j<10;j++){
        float v=fract(j*.1f+u*.034f);
        float r=.17f+6.3f*v;
        q.g.ring(Y*.032f,X*r,Z*r,.008f,MIRROR,pale,184,5);
    }
    if(x>8)crownSplash(q,ZERO,b,1.36f,57,2.73f,V{.741f,.832f,1});
    q.instance("card",trs(Y*(-.161f+.252f*fade(6.82f,9.67f,x)),3.71f,.67f+b*1.87f,.04f),V4{0,0,.716f,1});
    if(x>8)seedLight(q,V{.09,.111,-.19},.025f+.054f*sq(b),warmWhite,.91f+3.64f*powf(b,6.f));
    s.fx.x=.146f+.17f*q.bar+.53f*sq(b);
    s.fx.y=1.64f*fade(14.96f,16,x);
    s.lens.x=12.61f;
    s.lens.z=.121f;
    s.up.w=length(eye-lerp(o,Y*.09f,close));
    s.lens.w+=.0035f*q.bar;
    s.edits.x=.186f*max(q.impact,.31f)+.33f*peak(x,12.7f,.44f);
    s.edits.y=.23f;
}
inline void secondDrop(Shot&q){
    float u=q.b-320;
    if(u<48){
        int part=int(u/16);
        eclipsed(q,u-part*16,part);
    }else{
        float x=u-48;
        drain(q,x);
        float d=fmodf(x,4.f);
        float strength;
        float age=drum::lastStrike(d,{{0,1.117f},{.4375f,.61f},{1.271f,.893f},{1.714f,.751f},
                         {2,1.119f},{2.486f,.617f},{3.21f,.773f},{3.56f,.69f}},strength);
        if(x<8){
            q.s.print.x=.411f*cosf(x*PI*.27f);
            q.s.edits.x=.7f*peak(d,2.713f,.137f);
            q.s.print.y=.719f*peak(x,7.376f,.741f);
            drum::pressure(q,age,strength,d<2?1:-1,.67f);
        }else{
            float stop=fade(13.466f,8.141f,x);
            drum::pressure(q,age,strength*stop,1,.394f);
            q.s.lens.w+=.0063f*fade(8.71f,13.24f,x)*fade(15.136f,14.11f,x);
        }
    }
}
