#pragma once
// The flood joins the river, rose and winding stair in one space.
inline void brokenColonnade(Mesh&g){
    for(int j=0;j<52;j++){
        int i=j*67+930;
        float a=j*tau/52+.031f*signedR(i);
        V d=circle(a),x=cross(Y,d);
        float r=10.2f+7.1f*rnd(i+1),h=3.57f+10.17f*rnd(i+2);
        V origin=d*r;
        float width=.215f+.316f*rnd(i+4);
        g.rod(origin-Y*.83f,origin+Y*h,width,VOIDMETAL,vc(.43f),14);
        for(int m=0;m<9;m++){
            float angle=tau*m/9;
            V p=origin+circle(angle)*width;
            g.rod(p,p+Y*h,width*.136f,BLACKGLASS,vc(.74),6);
        }
        for(float t:{.032f,.069f,.87f,.94f,.958f,.996f}){
            V p=origin+Y*(h*t);g.rod(p-Y*.047f,p+Y*.042f,width*1.37f,BRASS,gild*.56f,14);
        }
        g.bevel(origin+Y*h,d*width*1.42f,Y*.108f,x*width*1.42f,.037f,BLACKGLASS,ONE,BRASS,gild*.42f);
        if(j%2==1){
            V p=origin-d*width*1.23f;
            g.rod(p+Y*.009f,p+Y*.875f*h,.027f,LAMP,lerp(gild,pale,rnd(i))*1.36f,6);
        }
    }
}
inline void deepWater(Shot&q,float hue=0){
    State&s=q.s;
    s.water={2,6.4f,.83f,0};
    s.sun=pack(norm(V{-.29f,.86f,-.29f}),2.36f);
    s.sunRGB=pack(lerp(V{.47,.84,1},V{1,.734,.486},hue),.163f);
    s.fog=pack(lerp(V{.004,.046,.081},V{.031,.061,.117},hue),.114f);
    s.air={0,.82f,.57f,.69f};
    s.lens={15,37,.167f,.00233f};
    s.aim.w=.91f;
    s.shape={0,0,0,q.t*.21f};s.world.w=3;
    s.center.w=.041f;
    s.look={-.59f,.0025f,1.261f,0};
}
inline void midnight(Shot&q,float electric,float dusk=0){
    State&s=q.s;
    exterior(q,.313f,2.957f,.96f);
    s.sun=pack(norm(V{.623f,.71f,-.366f}),1.01f);
    s.sunRGB=pack(lerp(V{.431,.621,1.},V{1,.619,.361},dusk),.091f);
    s.world.w=2;
    s.world.z=.53f;
    s.shape.z=.801f;
    s.shape.w=q.t*.731f;
    s.fog=pack(lerp(V{.003,.011,.031},V{.049,.018,.034},dusk),.053f);
    s.water={1,0,.629f+.43f*electric,1};
    s.lens={11,32,.202f,.00222f};
    s.look={-.491f,.00123f,1.139f,0};
    s.air={.088f,1,electric,.62f+q.kick*.33f};
    s.accent={.99,.037,.081,1.16};s.second={.069,.422,1,1};
    s.edits.y=.219f;
}
inline void glassRain(Shot&q,V origin,float radius,int count,float intensity,float rate,float size,int seed=570){
    auto &g=q.g;
    float t=q.t;
    for(int j=0;j<count;j++){
        int k=seed+j*111;
        float speed=(1.51f+6.16f*rnd(k+1))*rate;
        float h=fract(rnd(k+2)-t*speed/(radius*1.72f));
        float turb=sin(t*1.74f+float(j))*radius*.052f;
        V p=origin+V{signedR(k+3)*radius+turb,(h-.5f)*radius*1.72f,signedR(k+4)*radius};
        if(dot(p-q.s.eye.xyz,q.s.aim.xyz)<.1f)continue;
        V a=Y+X*.071f;
        float w=size*(.001f+.011f*powf(rnd(k+7),3.f));
        float l=w*(2.8f+16.f*rnd(k+16));
        if(j%4==2)g.crystal(p,X*w,a*l,Z*w,PRISM,iceWhite*intensity,rnd(k+9),4);
        else q.speck(p,w*2.41f,lerp(iceWhite,ONE,rnd(k))*intensity*(.1f+.77f*rnd(k+9)),0,l/(1.77f*w),.076f);
    }
}
inline void glassSchool(Shot&q,V center,float size,int count,float phase,float open,int theme){
    auto &g=q.g;
    for(int j=0;j<count;j++){
        int k=17*j+133;
        float a=j*2.3999632f;
        float f=rnd(k+3),r=size*(.29f+.72f*sqrtf(f));
        float z=lerp(-1.12f,1.21f,rnd(k+7));
        float time=phase*(.31f+.43f*rnd(k+2));
        float angle=a+time;
        V radial=circle(angle),side=cross(Y,radial);
        float wave=.28f*sinf(4*a+phase*1.937f);
        V p=center+radial*(r*(.5f+.51f*open))+Y*(size*(z*.391f+wave)*open);
        float tilt=(.52f+.49f*rnd(k+10))*sinf(time*1.64f+k)+(.82f-open)*PI*.63f;
        V A=rotate3(side,radial,tilt);
        V B=rotate3(Y,radial,tilt);
        V normal=rotate3(radial,B,time+float(k));
        V C=norm(cross(B,normal));
        float w=size*(.009f+.052f*sq(rnd(k+14)));
        float h=w*(1.44f+2.84f*sq(rnd(k+82)));
        if(theme==0){
            // A clear cone in front of the statue. The faces of the mirrors fold
            // into thin glints at its edge instead of sweeping across the eyes.
            V axis=norm(V{.09f,2.44f,1.14f}-q.s.eye.xyz),from=p-q.s.eye.xyz;
            float clear=fade(.14f,.36f,length(cross(norm(from),axis)));
            clear=max(clear,fade(.31f,2.51f,dot(p-V{0,2.4f,1.03f},axis)));
            clear*=fade(.67f,1.71f,length(from));
            if(clear<.01f)continue;
            w*=.48f*clear;h*=.73f*clear;
        }
        float thickness=w*.065f;
        V ink=lerp(pale,gild,rnd(k+9));
        if(theme==1){
            g.face(p-C*w+B*h,p+C*w+B*h,p+C*w-B*h,p-C*w-B*h,normal,(k%3==1)?PAPER:PRINT,ink);
        }else{
            Surface m=j%6==0?BRASS:(j%5==0?MIRROR:GEM);
            g.bevel(p,C*w,B*h,normal*thickness,thickness*.77f,m,ink,BRASS,ink*.72f,j);
            if(j%7==0){
                g.rod(p+C*w-B*h,p+C*w+B*h,.003f*size,theme==0?(j%2?ICE:FIRE):LAMP,ink*2.97f,4);
            }
        }
    }
}
inline void wavesOfGlass(Shot&q,float center,float speed,float shift,float turn,float response,float width,int count,int type=0){
    // Ribbed crescents recall the comb in the miniature. They are swept out of the water.
    auto&g=q.g;
    for(int j=0;j<count;j++){
        float t=float(j)/count,a=t*tau+turn;
        V n=circle(a),T=cross(Y,n);
        float w=(.5f+.5f*sinf(a*3.0f-shift))*(.58f+.42f*cosf(a*7+shift*1.72f));
        float amp=.27f+powf(w,2)*speed;
        float tip=2.1f*amp+.41f*response+.75f*sq(rnd(j+1));
        float h=tip*.5f;
        V d=norm(Y+n*(.15f+.27f*w));
        V p=n*(center+.12f*sinf(a*2+shift)) + Y*(h-.021f);
        float size=width*(.65f+.49f*rnd(j+12));
        if(type==0){
            g.crystal(p,T*size,d*h,n*size,j%9==0?SILVER:PRISM,ONE,j*1.2f,5);
            if(j%3==0){
                g.rod(p-d*h,p+d*h,.013f,j%2?ICE:FIRE,vc(1.84f+w*.75f),5);
            }
        }else{
            g.bevel(p,T*size,d*h,cross(T,d)*size,.012f,IVORY,bone*.61f,BRASS,vc(.79));
            g.rod(p-d*h-n*size,p+d*h-n*size,.0081f,LAMP,gild*1.268f,4);
        }
    }
}
inline void descent(Shot&q){
    float b=q.b,t=q.t,x=b-224,u=x/64;
    State&s=q.s;V center={0,3.1,0};
    if(x<16){
        float travel=motion::cadence(drum::tempo(x,.20f),{{2.63,2.19,1.39,.08},{8,3.1,2.651,.07},{11.41,.951,1.36,-.074}});
        float r=ease(.0625f*travel);
        float lift=fade(.0f,2.576f,x);
        float twist=fade(3.97f,8.f,x);
        float cut=fade(10.71f,12.046f,x);
        float plummet=fade(12.11f,15.817f,x);
        // The orbit continues between the lifts. The old dwell at the
        // end of each rise left the lens parked for several counts.
        float yaw=-.381f+.186f*travel+.514f*lift+1.216f*twist+.639f*cut+1.11f*plummet;
        float d=13.04f-4.716f*lift-2.541f*twist+4.411f*cut-6.49f*plummet+.537f*sinf(travel*1.091f);
        float height=.743f+1.381f*lift+4.196f*twist+6.63f*cut-8.673f*plummet+.461f*sinf(.82f*travel);
        center.y=1.911f+1.186f*lift+.17f*sin(2.71f*t);
        q.camera(circle(yaw)*d+Y*height,center-Y*(.31f-.39f*r),
           51.38f-12.97f*lift-2.331f*twist+6.691f*cut-7.873f*plummet,
           -.431f+.433f*lift+.43f*twist+.257f*cut-1.517f*plummet+.166f*sinf(.717f*travel)
                 +.106f*motion::reply(x,3.27f,5.38f,2.01f));
        midnight(q,.67f);
        s.center=pack(center,.81f);
        s.air.w=.96;
        s.world.y=1.37f-.271f*lift;
        s.shadow=pack(center,7.131f);
        q.instance("broken",trs(ZERO,1.437f,.02f*t));
        float wave=(.181f+.837f*lift)*(1.43f+.461f*peak(x,8.251f,1.336f));
        wavesOfGlass(q,4.12f,wave,travel*.493f+.167f*t,.047f*t,q.kick,.056f,141);
        float open=.313f*fade(.056f,.33f,x)*fade(1.967f,.48f,x)+.596f*plummet;
        float light=.467f+.27f*q.kick+.16f*q.impact;
        floodedColumn(q,center.y,1.196f+.093f*q.kick,yaw*.531f-.113f-travel*.061f,t*.651f,
                      .141f+.733f*open,open+.211f*q.kick,light);
        traces(q,center,3.64f-1.28f*r,t*2.93f,.57f,1.4f,1.22f,t);
        glassRain(q,center,10,893,.911f,1.536f,.836f);
        s.fx.y=.571f*pulse(x,14.76f);
        s.fx.x=.112f*q.bar+.317f*sq(plummet);
        s.lens.z=.118f;
        s.lens.w=.0027f+.0031f*q.impact;
        s.water.z=.788f;
        s.print.x=-.184f+.456f*fade(7.11f,10.39f,x);
        s.print.y=.617f*fade(12.89f,15.892f,x);
        if(x>8.f){
            float appear=fade(8.f,11.74f,x)*fade(15.671f,13.26f,x);
            float phase=.441f*t;
            for(int j=0;j<3&&appear>.001f;j++)
                corona(q,Y*(.073f+.14f*j),X,Z,5.23f+.971f*j,phase*(j%2?1:-1),
                    j==1?iceWhite:gild,.82f*appear,j==0,j%2);
        }
        s.aim.w=.774f+.09f*q.kick;
        if(x<4.f||x>=8.f){
            float age=x<4?x:x-8;
            drum::splinters(q,center,X,Y,age,5.146f,754,1.34f,51+int(x/8),s.accent.xyz,s.second.xyz);
        }
        float strength=imod(int(x),4)==0?1.133f:imod(int(x),2)==0?.867f:.546f;
        drum::pressure(q,fract(x),strength,x<8?-1:1,strength>.976f?.921f:.086f);
        if(x<12)drum::pickup(q,4.f-4.f*fract(x/4),.751f);
        if(x>=12){
            s.edits.x+=.36f*peak(x,13.641f,.183f);
            s.edits.x+=.56f*peak(x,14.793f,.129f);
            s.fx.z=1.f-.956f*fade(15.439f,15.939f,x);
        }
    }else if(x<32){
        float v=ramp(16,32,16.f+drum::tempo(x-16.f,.667f));
        // On the stuttering answer the lens goes up the OUTSIDE of
        // the steps, clears the highest tread, then falls down the well.
        float a=16.f*v;
        float pull=fade(4.81f,7.26f,a);
        float rush=fade(12.f,16.f,a);
        auto m=phrase::rail(phrase::Well,a,x-16.f,{
            { 0, {-.426,11.13, .79,-.43}, { .84,2.73,.27,47.9}},
            { 2, { .387,8.92,5.27,-.27}, { .36,3.69,-.33,45.5}},
            { 4, {1.341,7.91,15.44,.28}, {-.27,3.81,-.37,52.1}},
            { 6, {2.443,2.91,20.67,.57}, {-.16,4.33,.13,48.5}},
            { 8, {3.911,1.26,14.4,.31}, { .0,4.73,.09,47.1}},
            {10, {5.151,2.78,10.99,-.27},{.21,4.87,.14,48.7}},
            {12, {6.119,3.91,5.71,-.65}, { .04,4.52,.31,52.6}},
            {14, {7.276,3.84,3.26,.17}, { .17,4.77,-.19,47.7}},
            {16, {8.216,2.94,6.38,1.141},{-.41,5.07,-.31,41.9}}
        });
        phrase::follow(q,m);
        float yaw=m.eye.x;
        float height=2.56f+2.31f*fade(0,10,a);
        float plunge=fade(2.73f,5.4f,a)*fade(10.13f,7.371f,a);
        midnight(q,.891f,.26f+.158f*plunge);
        q.instance("broken",trs(ZERO,1.161f));
        float twist=1.19f+.23f*v;
        stairs(q.g,twist,0,.18f,.26f+.115f*q.kick,b,.77f,1);
        stairs(q.g,twist+PI,0,.27f,.35f,b+.57f,.74f,2);
        wavesOfGlass(q,3.84f,1.232f,t*3.76f,.059f*t,q.kick,.077f,92);
        floodedColumn(q,height,1.167f,yaw*.411f-.81f,t,.31f+.294f*rush,.29f+.23f*pull,.437f);
        s.aim.w=.816f;
        s.lens.z=.127f;
        traces(q,Y*height,3.46f,t*2.08f,1.31f,1.06f,.741f,t*.73f);
        s.fx.x=.126f+.08f*q.p;
        s.lens.x=5.71f;
        s.edits.x=.27f*peak(x,29.f,.2f);
        glassRain(q,center,11,960,.94f,.97f,1.043f);
        float strength;
        float age=drum::lastStrike(x,{{16,1.239f},{16.747f,.641f},{18,.873f},{18.731f,.749f},
            {20,1.113f},{20.754f,.579f},{22,.816f},{22.747f,.547f},
            {24,1.121f},{24.718f,.717f},{26,.819f},{26.733f,.766f},
            {28,1.086f},{28.77f,.711f},{29.473f,.837f},{30.281f,.927f},{31,1.16f}},strength);
        drum::pressure(q,age,strength,x<24?-1:1,.56f);
        s.print.x=.117f-.314f*pull+.462f*rush;
        if(plunge>.002f){
            V hub={0,4.173f,0};
            float f=x-20;
            corona(q,hub,X,Z,4.479f,t*.39f,iceWhite,1.739f*plunge,true,0);
            corona(q,hub-Y*.41f,X,Z,3.541f,-t*.33f,gild,1.11f*plunge,true,1);
            drum::splinters(q,hub,X,Z,f,5.31f,604,1.29f,397,pale,gild);
            s.print.x=lerp(s.print.x,.514f,plunge);
            s.world.y=1.136f*plunge;
            s.aim.w*=1.f+.24f*plunge;
            s.fx.x+=.196f*sq(f*.25f)*plunge;
        }
        s.print.y=.57f*rush;
        s.edits.x+=rush*.261f*peak(age,.091f,.164f);
        s.fx.z*=1.f-.621f*fade(31.437f,31.89f,x);
    }else if(x<48){
        float v=ramp(32,48,motion::cadence(x,{{35.61,3.56,3.6,.278},{41.23,2.86,2.83,.226},{45.8,1.73,1.8,.289}}));
        // Skim the surface, bank under the halo, and pull out through
        // the suspended glass. Arrive above the plinth on the next accent.
        float lift=fade(.043f,.94f,v);
        float arc=.597f*drum::sweep(v,.62f)+.403f*fade(.021f,.846f,v);
        V focus={.69f-.844f*arc,3.063f+.107f*lift,1.087f-.714f*lift};
        float yaw=-2.396f+2.949f*arc;
        float gap=14.91f-4.016f*easeOut(v*1.49f)-.823f*sq(sin(v*PI))-.364f*sq(v);
        // Both halves meet at beat 272. Match world position,
        // velocity and bank derivative there, including the target.
        float d=x-48.f,da=.597f*1.62f/16.f;
        float n=motion::slope(d,2.83f,1.f);
        focus.x+=n*(.844f*da);
        yaw+=n*(.237f-2.949f*da);
        gap+=n*(.082f+.728f/16.f);
        float high=-2.415f+3.617f*lift-.601f*sinf(v*tau)+n*(.601f*tau/16.f-.085f);
        float roll=-.42f+.629f*arc+.14f*sinf(1.44f*tau*v);
        roll+=n*(-.105f-.629f*da-.14f*1.44f*tau*cosf(1.44f*tau)/16.f);
        roll+=motion::slope(x-32,2.61f,.244f-.629f*da-.14f*1.44f*tau/16.f);
        roll+=.073f*motion::reply(x,34.7f,7.16f,2.673f);
        V eye=focus+circle(yaw)*gap+Y*high;
        q.camera(eye,focus,40.236f-1.146f*lift,roll);
        midnight(q,.57f,.291f);
        q.instance("broken",trs(ZERO,1.543f));
        M tr=trs(V{0,5.391f,0},.563f,.079f);
        monument(q,tr,0,-1,false);
        V halo=V{0,3.682f,-.58f};
        s.center=pack(V{-.517f,2.93f,1.62f},.493f);
        s.sun=pack(norm(V{.758f,.596f,.328f}),1.661f);
        s.shadow=pack(V{.026f,2.731f,.679f},4.734f);
        s.sunRGB={.49,.726,1,.321};
        float light=.74f+.31f*peak(fract(x*.25f),.081f,.117f);
        corona(q,halo,X,Y,2.677f,-.261f*t,warmWhite,light,true,1);
        traces(q,V{0,1.517f,0},3.36f,t*2.319f,.096f,1.116f,.809f,t*.28f);
        for(int ring=0;ring<3;ring++){
            float a=fract((x-32.f)*.125f+ring/3.f);
            float size=1.93f+4.36f*a;
            q.g.ring(Y*.033f+Z*.736f,X*size,Z*size,.0091f,LAMP,iceWhite*(.297f+.73f*light)*sinf(PI*a),176,5);
        }
        glassSchool(q,V{0,2.48f,-.36f},4.26f,106,t*.73f,.98f,0);
        glassRain(q,focus,8.96f,1368,1.23f,1.271f,1.25f);
        floatDust(q,750,7,.039f,1.56f);
        rack(q,V{.024f,2.984f,1.061f},12.9f,33);s.lens.z=.162f;
        s.world.y=.62f;q.movingShadows=false;
        s.edits.y=.18f;
        s.fx.x=.071f*q.bar;
        // The light around the dial takes over after the burst of glass.
        float strength=.712f*fade(6.11f,.113f,x-32.f);
        drum::pressure(q,fract(x),strength*(int(x)%2?.577f:1.f),-1,.31f);
        if(x<36)drum::splinters(q,V{0,2.147f,.014f},X,Y,x-32.f,4.72f,428,1.41f,246,iceWhite,s.second.xyz);
        s.air.w+=.251f*peak(fract(x),.173f,.174f);
    }else if(x<60){
        float v=ramp(48,60,motion::cadence(x,{{51.94,3.46,2.51,.231},{56.75,2.08,2.74,.207}}));
        float turn=fade(.014f,.982f,v),sweep=.64f*drum::sweep(v,.761f)+.36f*turn;
        float release=fade(.0f,.227f,v);
        float dist=lerp(10.53f,13.16f,sweep)-2.643f*sq(sinf(v*PI));
        V pivot=lerp(V{-.154f,3.17f,.373f},V{0,3.178f+.049f*turn,.478f},release);
        float ds=.64f*1.761f/12.f,n=motion::slope(x-48,2.83f,1.f);
        dist+=n*(.082f-2.63f*ds);
        float yaw=.553f+3.086f*sweep+n*(.237f-3.086f*ds);
        float bank=-.42f+.629f+.14f*sinf(1.44f*tau)-1.6555f*sweep+n*(-.105f+1.6555f*ds);
        q.camera(pivot+circle(yaw)*dist+Y*(1.202f+10.589f*turn-.085f*n),
                 pivot,39.09f-8.88f*turn,bank-.163f*motion::reply(x,50.14f,5.74f,2.54f));
        midnight(q,.57f+.294f*release,.291f*(1.f-release));
        q.instance("broken",trs(ZERO,1.543f));
        M tr=trs(V{0,5.391f,0},.563f,.079f);
        float separation=.261f*fade(.019f,.37f,v)+.431f*fade(.227f,.721f,v)+.352f*fade(.671f,.923f,v);
        monument(q,tr,separation,-1,false);
        s.shadow=lerp(V4{.026,2.731,.679,4.734},V4{0,2.761,1.136,4.923},release);
        s.sun=pack(norm(lerp(V{.758f,.596f,.328f},V{.621f,.642f,.493f},release)),1.661f+.369f*release);
        s.sunRGB=lerp(V4{.49,.726,1,.321},V4{.53,.73,1,.281},release);
        s.center=lerp(V4{-.517,2.93,1.62,.493},V4{.12,2.633,1.788,.53},release);q.movingShadows=false;
        traces(q,V{0,1.517f+v*3.18f,0},3.36f-1.717f*ease(v),t*2.319f+.172f*motion::reply(x,50.61f,5.52f,2.63f),.096f+.44f*v,1.116f,.809f,t*.28f);
        glassSchool(q,V{0,2.48f-.24f*release,-.36f+.36f*release},4.26f-.72f*release+1.67f*v,
                    106,t*.73f+v*v*3.66f,.98f+release*(1.173f*v-.98f),0);
        burst(q,V{0,2.13f,.73f},ramp(.062f,1.f,v),6.73f,401,.57f,2.18f,47,1);
        corona(q,V{0,3.682f,-.58f},X,Y,2.677f,-.261f*t,warmWhite,.69f+.42f*turn,true,1);
        glassRain(q,pivot,8.96f,1368,1.23f,1.271f,1.25f);
        floatDust(q,750,7,.039f,1.56f);
        rack(q,lerp(V{.024f,2.984f,1.061f},pivot,release),12.9f,33);
        s.lens.z=.162f+.039f*release;s.world.y=.62f*(1.f-release);
        s.edits.x=.25f*(.47f*q.impact+.96f*peak(x,51.89f,.17f));
        s.fx.x=.384f*peak(x,48.1,.296f)+.052f*q.bar;
        float d=x-48;
        for(int n=0;n<3;n++){
            float at=d-4*n;
            if(at<0||at>3.39f)continue;
            drum::pressure(q,at,n==0?.422f:.891f,n%2?-1:1,.607f);
            if(n>0)drum::splinters(q,pivot,X,Y,at,4.386f,591,1.491f,77+37*n,gild,pale);
        }
        s.print.x=.321f*peak(d,4.23f,1.141f)-.43f*peak(d,8.16f,1.17f);
        s.fx.z=.16f+.84f*fade(60.f,59.25f,x);
    }else{
        float a=fade(60.04f,63.8f,x);
        midnight(q,.637f);
        q.instance("broken",trs(ZERO,1.543f));
        s.aim.w=.637f;
        s.print.y=.436f*fade(63.f,60.1f,x);
        q.camera(circle(.33f-.94f*a)*(6.176f-2.27f*a)+Y*(1.58f-.63f*a),V{0,1.33f,0},27.4f,-.293f+.571f*a);
        s.fog={.001,.003,.009,.048};s.air.x=.01;s.water={1,0,.46f,1};
        corona(q,Y*.062f,X,Z,3.258f,t*.17f,iceWhite,.207f*(1-a),true,1);
        s.world.z=.32f;
        glassRain(q,Y*2.f,6.12f,411,.781f-.721f*a,1.047f,.76f);
        V center={0,1.13f,0};
        for(int j=0;j<2;j++){
            float dir=j?1:-1;
            auto d=[&](float v){float w=a-v*.108f,angle=v*2.67f-w*5.87f;return center+dir*(1.07f*(1.-w)*upright(angle)+Z*.44f*sinf(angle)*(1-w))+Y*.34f*sinf(w*PI);};
            seedLight(q,d(0),.043f,j?s.second.xyz:s.accent.xyz,7);
            q.g.tube(61,5,d,.011f,j?ICE:FIRE,vc(2.3f),0,.01f);
        }
        s.fx.y=.36f*peak(x,63.96f,.21f);
    }
}

inline void airBells(Shot&q,V origin,float r,int count,float speed,float gain,int seed=3491){
    for(int j=0;j<count;j++){
        int k=j*37+seed;
        float l=rnd(k+7),a=tau*rnd(k+3)+q.t*(1.71f+1.44f*rnd(k+2));
        float h=fract(rnd(k+1)+q.t*speed*(.047f+.077f*rnd(k)));
        float ripple=.074f*sinf(a)+.012f*cosf(a*3);
        V p=origin+V{r*signedR(k+5)+ripple,r*(h-.5f)*2.3f,r*signedR(k+6)+.08f*cosf(a)};
        if(p.y>q.s.water.y||dot(p-q.s.eye.xyz,q.s.aim.xyz)<.18f)continue;
        float w=.003f+.064f*powf(l,5);
        float v=fade(0,.057f,h)*fade(1,.92f,h);
        V tint=lerp(V{.33f,.786f,1.f},ONE,.43f*rnd(k+4));
        q.speck(p,w,tint*gain*v*(.28f+.44f*rnd(k+9)),3,.94f+.077f*sinf(a*1.3f),a*.17f);
        if(l>.73f){
            q.speck(p-X*w*.4f-Y*w*.56f,w*.61f,tint*gain*.43f*v,1);
        }
    }
}
// The skiff casts its silhouette across the skylight. The same print falls
// into the flood. The camera is carried up past it by two twisting currents.
inline void immersedHull(Mesh& g){
    rowboat(g);
    // Inner cedar shell joins the lapstrake boards below deck. It closes
    // the lower hull when seen through the moving waterline from beneath.
    for(float side:{-1.f,1.f}){
        g.patch(128,26,[&](float u,float v){
            float along=2*u-1;
            V p=hullPoint(along,v*.87f,side);
            p.x-=side*.012f;
            return p;
        },WOOD,vc(.27f));
    }
    g.patch(128,12,[&](float u,float v){
        V p=hullPoint(u*2-1,0);
        p.x=(2*v-1)*(p.x+.014f);p.y-=.063f*sinf(v*PI);
        return p;
    },WOOD,vc(.37f));
    g.tube(104,8,[&](float u){
        V p=hullPoint(2*u-1,0);p.x=0;p.y-=.074f;return p;
    },.046f,WOOD,vc(.49f));
}
inline void windowOfLight(Shot&q){
    State& s=q.s;
    float x=q.b-288,u=ramp(0,16,x),t=q.t;
    float surge=powf(ramp(7.8f,16,x),2.54f);
    float y=-.71f+2.31f*u+4.61f*surge;
    V target=V{-.13f,4.46f+.73f*surge,-.84f};
    V camera=V{-.24f+.331f*u+1.374f*sinf(5.1f*u+.753f),y,2.64f-1.51f*u-1.54f*surge};
    V photo={1.33f-1.16f*u,3.37f-1.436f*u,.293f+.21f*sinf(PI*u)};
    V aim=lerp(photo+V{.031f,.46f,-.16f},target+Y*(2.38f*surge),fade(6.86f,14.1f,x));
    camera.x+=.07f*motion::reply(x,.91f,6.11f,2.63f);
    q.camera(camera,aim,52.f-9.6f*u+15.7f*surge,-.533f+1.196f*ease(u)-1.913f*surge
             +motion::slope(x-16,2.38f,-.25f-1.196f*.41f/16.f+1.913f*2.54f/8.2f)
             +.122f*motion::reply(x,4.3f,5.9f,2.34f));
    deepWater(q,.08f);
    s.sun=pack(norm(V{-.141f,.966f,-.33f}),2.23f);
    s.shape.x=.94f;s.shape.y=1.67f;s.world.z=.93f;
    q.instance("immersed",trs(V{-.71f+.81f*u,6.34f,-1.08f},1.18f,1.04f+.27f*u,.041f,.058f));
    q.instance("card",trs(photo,3.89f,-.31f+.553f*u,PI-.86f+.39f*sinf(t*2.17f)+1.62f*fade(6.1f,13.f,x),-.34f-sinf(t*2.13f)*.312f),V4{0,0,1.27f,1});
    s.up.w=lerp(length(photo-camera),.86f,fade(9,15.27f,x));s.lens.x=12.81f;
    s.aim.w=.88f+.37f*u;
    s.center=pack(photo+Z*.43f,.37f);
    airBells(q,V{0,3,0},3.51f,866,1.f,.87f);
    floatDust(q,2040,4.7f,.026f,.95f,621,V{0,3.91f,0});
    for(int j=0;j<2;j++){
        float dir=j?-1:1;
        auto arc=[&](float v){
            float w=u*1.26f-.293f*v;float a=w*9.47f+.63f;
            return V{-.15f,1.28f+w*4.131f,-.36f}+circle(a)*dir*(.236f+1.f*sq(sinf(PI*w)));
        };
        float a=fade(0,1.7f,x)*fade(14.68f,11.24f,x);
        if(a>.005f){
            seedLight(q,arc(0),.022f*a,j?s.second.xyz:s.accent.xyz,5.16f*a);
            q.g.tube(94,6,arc,.0067f*a,j?ICE:FIRE,vc(2.14f*a),0,.056f);
        }
    }
    s.edits.y=.191f;
    s.fx.x=.062f+.48f*surge;s.fx.y=.16f*pulse(x,2.f)+.72f*fade(15.43f,16,x);
    s.lens.w=.0023f+.0091f*surge;
}
