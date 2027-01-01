#pragma once
// The small folded object binds the three scales of this move together.
// Work from the perimeter of a shell, pleat the edge, then open the
// interior along a second, steeper crease.
inline void nacre(Mesh&g,V p,float size,float t,float turn,float roll,float tilt,float unfurl=0.f,float shine=1.f){
    auto orient=[&](V q){return p+rz(ry(rx(q,tilt),turn),roll)*size;};
    for(int k=0;k<3;k++){
        float winding=k==1?-1.f:1.f;
        float a0=1.36f*k+t*.216f*winding;
        auto sheet=[&](float u,float v){
            float a=a0+u*tau,alpha=a+.291f*sinf(3*a-k*1.68f)+.317f*t;
            float folds=.5f+.5f*cosf(4*a+.723f*k+t*.387f);
            float fin=powf(folds,6.31f);
            float lobe=.483f+(.505f+.139f*sinf(a*3.+1.472*k+t)) * fin+.117f*sinf(3*a+t);
            float rim=1+.29f*sinf(3*a+.31f*t+2.62f*k);
            float r=.053f+v*lobe*(k==1?.931f:k==2?.817f:1.f)+.21f*unfurl;
            float phi=alpha+.91f*winding*(1.f-v)+.34f*k+.27f*unfurl;
            float z=(.047f+v*.219f)*sinf(3*a+v*1.52f+.971f*k+.387f*t)
                +.317f*v*fin*(k==1?-.79f:1.f)+.199f*(k-1.f)+.197f*unfurl*sinf(a*2.f+v);
            V q={r*cosf(phi),r*sinf(phi)*rim,z};
            return orient(rz(ry(rx(q,k==2?-.81f:.143f),.35f*(k-1)),k*1.43f));
        };
        g.patch(161,26,sheet,FOLD,vc(shine*(1.f-.069f*k)),true,k);
        g.tube(211,5,[&](float u){return sheet(u,.999f);},.00276f*size,FOLD,pale*1.899f);
    }
    // A knife edge, in the eye of the fold.
    g.patch(63,4,[&](float u,float v){
        float h=2.f*u-1.f,span=1.-fabsf(h);
        return orient(V{1.113f*h,.073f*span*(2*v-1.f)+.027f*sinf(4*h+t),.143f+.071f*sinf(h*2.7f+t)});
    },FOLD,vc(1.73f));
}
// A long, curling edge of hammered silver, with undulations travelling
// along the bias. Neighbouring panels break apart at the trailing end.
inline void shawl(Mesh&g,V center,float size,float t,float sweep,float bottom,float top,float radius,float phase,float lift=1.f,float weight=1.f){
    int count=int(131*sweep/tau)+9;
    auto corner=[&](float u,float v){
        float f=2*v-1;
        float x=u*sweep;
        float wind=x-.519f*t;
        float y=lerp(bottom,top,u);
        float taper=fade(0,.065f,u)*fade(1,.912f,u);
        float hem=powf(fabsf(f),3.6f);
        float b=.324f*sinf(4.82f*wind+1.72f*f)+.159f*cosf(6.45f*x+t*.57f-f*2.3f)
            +.083f*sinf(10.*x+f*4.19f-1.08f*t);
        b+=hem*(.081f*sinf(x*23.2f+3.61f*f-t)+.134f*noise(x*16.13f+f*.83f+t*.51f));
        float roll=1.123f+.581f*sinf(2.1f*wind+.473f)+.241f*cosf(4.1f*x+v+t*.48f);
        float fold=f*(.861f+.319f*cosf(x*2.21f-t*.91f)+.14f*sinf(x*3.f+t+f))*taper*1.11f;
        float r=radius+fold*sinf(roll)+b+.361f*sinf(x*.77f+t*.201f);
        y+=.877f*sinf(x*1.214f-.411f*t+.6f)+.536f*b+fold*cosf(roll)+.177f*f;
        float a=x+phase+.53f*t+.079f*b+.029f*sinf(1.1f*x-t);
        return center+size*(circle(a)*r+Y*(y*lift));
    };
    g.patch(count,22,corner,VEIL,vc(weight),true,phase);
    for(float rim:{0.f,1.f}){
        g.tube(count*2,4,[&](float u){return corner(u,rim);},.0031f*size,FOLD,pale*weight*.81f);
    }
}
inline void fallingPipes(Shot&q,V p,float size,float t,float radius,int count,float lift){
    auto&g=q.g;
    for(int j=0;j<count;++j){
        int k=169+j*37;
        float phase=2.3999632f*j+.138f*t;
        float distance=radius*(.844f+.94f*rnd(k+1));
        float height=(.763f+1.67f*rnd(k+3))*size;
        float w=(.042f+.117f*rnd(k+2))*size;
        V pos=p+circle(phase)*distance+Y*(lift*(.53f+signedR(k+4))-(t-1.f)*(.84f+rnd(k+17)));
        V tangent=cross(Y,circle(phase));
        g.rod(pos-Y*height,pos+Y*height,w,TUBE,vc(.664f),16);
        for(float a:{-1.f,1.f}){
            V end=pos+Y*(height*a);
            g.rod(end-Y*.021f,end+Y*.021f,1.071f*w,BLACKGLASS,vc(.47f),16);
            g.ring(end+Y*(.022f*a),X*w,Z*w,.0061f,SILVER,vc(.83f),24,4);
        }
        V v=pos+tangent*w-circle(phase)*w*.081f;
        g.rod(v-Y*height,v+Y*height,.0046f,LAMP,pale*(.193f+.96f*rnd(k+9)),4);
    }
}
inline void ivoryStep(Mesh&g,V center,V right,V ahead,float size,float shine){
    V a=right*size*.671f,h=Y*(.037f*size),d=ahead*(.174f*size);
    g.bevel(center,a,h,d,.013f*size,IVORY,bone*shine,BRASS,gild*.317f);
    g.box(center+h*1.016f,a*.978f,h*.041f,d*.94f,LAMP,vc(shine)*V{1,.937,.879});
    g.box(center-d*1.004f,a*.988f,h*.34f,d*.017f,BRASS,gild*.317f);
}
inline void clockFace(Shot&q,V p,float size,float rot,float brightness){
    V x=q.s.right.xyz,y=q.s.up.xyz;
    auto line=[&](float a){return cosf(a)*x+sinf(a)*y;};
    for(int j=0;j<3;++j){
        float r=size*(j==0?1.0f:j==1?.736f:.752f);
        q.g.ring(p,x*r,y*r,size*(j?.00071f:.0013f),LAMP,vc(brightness*(j==2?.307f:1.f)),192,4,rot*(j?1:-.5f),j==2?4.19f:tau);
    }
    for(int j=0;j<96;++j){
        V d=line(tau*j/96+rot);
        float length=(j%8==0?.061f:.014f);
        q.g.rod(p+d*size,p+d*size*(1.f-length),size*.0013f,LAMP,vc(.53f*brightness),4);
        if(j%24==0)q.g.sphere(p+d*size,.012f*size,LAMP,vc(1.31f*brightness),8,6);
    }
}
inline void spiral(Shot&q){
    auto&s=q.s;auto&g=q.g;
    float x=q.b<122?q.b-118.f:4.f+(q.b-122.f)*(8.f/6.f),t=x*BeatSeconds;
    plainStudio(q,.541f*t,.04f);
    s.air={.296f,.61f,.061f,.809f};
    s.shadow=pack(V{0,3.6f,0},10.37f);
    s.sun=pack(norm(V{-.373f,.798f,.376f}),1.26f);
    s.sunRGB={1,.967,.913,.536f};
    s.accent.w=.631f;s.look={.129f,.0031f,1.03f,0};
    s.world.w=9;
    s.fog={.107,.114,.159,.057f};
    s.lens={21.21f,43,.142f,.00267f};
    s.edits.y=.163f;
    if(x<4){
        // The first bars move along the risers, the second bars pull back.
        // Keep the rotating fold above the centre of the credit.
        float u=x*.25f;
        float pull=.24f*travel::step(-.14f,.116f,.337f,u)+
             .68f*travel::step(.32f,.51f,.718f,u)+.08f*travel::step(.53f,.79f,1.18f,u);
        float arc=-.12f-.62f*u-.451f*pull;
        float d=5.81f+3.19f*pull;
        V core={0,1.498f,0};
        V eye=circle(arc)*d+Y*(.986f+1.38f*pull);
        V aim=Y*(.863f+.587f*pull);
        q.camera(eye,aim,38.42f);
        rack(q,core,13.74f,44);
        s.center=pack(core,q.clockF<102?.926f:.041f);s.air.x=.316f;
        s.fog={.047,.064,.071,.054f};s.aim.w=.694f+.053f*q.impact;
        float phase=-.177f+.168f*travel::step(-.19f,.131f,.381f,u)+.489f*u;
        // An open arc leaves the silver centre legible between the treads.
        for(int i=-17;i<28;i++){
            float a=i*.276f+phase;
            V n=circle(a);
            float local=a-arc;
            float y=q.clockF>102?.593f-1.374f*(u-.285f)-.051f*a:.417f-.462f*a-.512f*pull;
            V p=n*3.69f+Y*y;
            if((q.clockF>102 && (local>1.13f||local< -1.17f))||local>2.6f||local< -1.84f)continue;
            V tangent=cross(Y,n);
            float w=.328f+.077f*sq(cosf(local));
            V A=tangent*w,B=Y*.029f,C=n*.723f;
            g.bevel(p,A,B,C,.014f,IVORY,bone*.683f,BRASS,gild*.343f);
            g.box(p+B*1.031f,A*.931f,B*.071f,C*.947f,LAMP,V{.77,.721,.678});
            g.box(p-B*1.03f,A*.966f,B*.16f,C*.939f,BLACKGLASS,vc(.36));
        }
        // Far steps arc back into view as the camera passes the first group.
        for(int i=0;i<31;i++){
            float a=-2.76f-.116f*i+.36f*pull;
            V n=circle(a);
            ivoryStep(g,n*4.68f+Y*(4.03f+.107f*i),n,cross(Y,n),1.09f,.736f);
        }
        fallingPipes(q,core,.86f,t,3.061f,21,8.73f);
        if(q.clockF<102){
        shawl(g,core+q.s.right.xyz*2.79f-q.s.aim.xyz*.41f,.89f,t*.391f,1.06f*tau,-4.31f,6.2f,1.84f,-.28f,1,.437f);
        nacre(g,core,1.071f+.098f*pull,.571f*t,.413f-.517f*t,.286f+.153f*t,-.93f,.081f,.62f);
        }
        clockFace(q,eye+s.aim.xyz*1.43f,.385f,.21f*t,.52f);
        s.fx.w=-.143f*fade(.47f,1.f,u);
        s.fx.x=.091f*pulse(x,2.15f);
        s.fx.z=1;
    }else{
        float u=(x-4.f)/8.f,plunge=.341f*u+.659f*u*u;
        float lift=travel::step(.048f,.314f,.561f,u);
        float sweep=travel::step(-.196f,.461f,.984f,u);
        float dive=travel::step(.558f,.935f,1.109f,u);
        float h=4.18f+12.93f*lift;
        float pan=fade(.265f,.578f,u);
        V eye=circle(-.34f-1.637f*sweep)*(8.67f-6.78f*lift)+Y*h;
        eye*=1.f-.757f*dive;
        q.camera(eye,Y*(5.186f-3.946f*pan-.628f*dive),42.17f);
        rack(q,Y*2.31f,16.7f,52);
        s.aim.w=.602f+.067f*q.impact;
        s.sun=pack(norm(V{-.42f,.817f,.358f}),1.238f);
        s.air.x=.247f;s.fog={.062,.067,.088,.051f};
        s.look.x=.173f;s.accent.w=1.047f;s.center=pack(ZERO,.664f+1.39f*plunge);
        for(int j=-6;j<=5 && q.clockF<102;j++){
            float a=.271f*j-.53f+.464f*u;
            V p=circle(a);
            ivoryStep(g,p*5.22f+Y*(3.64f-.526f*a-7.f*lift),p,cross(Y,p),1.713f,.91f);
        }
        // As the camera goes over the rim the far flight sweeps into view.
        // Build each bevel in the moving frame of the lens. The steps have
        // increasing depth towards the inside and pass behind the silver.
        float phase=q.clockF>100?.137f+.101f*sat((q.clockF-103.03333f)/.3f):u;
        V E=s.aim.xyz,R=s.right.xyz,U=s.up.xyz;
        float rise=fade(.058f,.359f,phase);
        float high=fade(.186f,.379f,phase);
        float open=fade(.196f,.468f,phase);
        float retreat=fade(.643f,.964f,phase);
        float centerY=1.378f-1.056f*rise-.331f*open;
        float centerX=.077f*(1-open)-.021f;
        for(int i=-8;i<54;++i){
            float a=(i+.31f)*.1277f+.681f*phase-.301f;
            float growing=fade(1.22f,4.88f,a);
            float r=(.402f+.112f*growing)*expf(.104f*a)*(1+1.238f*retreat);
            float reach=(1-open)*(.402f-.612f*growing)+.494f*growing*(1.f-fade(.106f,.369f,phase));
            float y=-centerY-reach+r*cosf(a);
            if(y < -1.061f || fabs(r*sinf(a)+centerX)>1.151f)continue;
            float dist=length(eye)*(.928f-.235f*growing-.053f*rise);
            float size=dist*(2.f*s.eye.w);
            V radial=R*sinf(a)+U*cosf(a);
            V side=R*cosf(a)-U*sinf(a);
            V center=eye+E*dist+(R*(r*sinf(a)+centerX)+U*y)*size;
            float angle=.431f*(1-high)+.197f*sin(a);
            V n=radial*cosf(angle)-E*sinf(angle);
            V h=E*cosf(angle)+radial*sinf(angle);
            V A=n*(size*r*.081f),B=side*(size*r*.041f),C=h*(size*r*.005f);
            float k=.515f+.11f*cosf(a*2.19f-t*2.1f);
            g.bevel(center,A,B,C,size*r*.0031f,IVORY,bone*k,BRASS,gild*.347f);
            g.box(center-C*1.061f,A*.97f,B*.95f,C*.019f,LAMP,V{.951,.878,.839}*k);
        }
        V base=q.s.right.xyz*(2.353f*(1.f-pan))-Y*(3.58f*(1-pan)+1.61f*pan);
        shawl(g,base,1,t*.763f,1.11f*tau,-2.76f,5.43f,3.01f,1.61f,.913f,.518f);
        shawl(g,base,.91f,t*.816f,.81f*tau,-2.93f,2.719f,3.27f,-.47f,.98f,.389f);
        fallingPipes(q,ZERO,.836f,t,3.37f,31,8.91f);
        for(int j=0;j<4;j++){
            float az=1.571f*j+.72f+.31f*t;
            V pivot=circle(az)*(2.749f+.386f*j)+Y*(14.41f-j*1.76f-.29f*t);
            g.rod(pivot-Y*1.696f,pivot+Y*1.693f,.14f,TUBE,vc(.517),24);
            g.ring(pivot+Y*1.694f,X*.139f,Z*.139f,.009f,SILVER,pale,22,4);
        }
        // From above, the silver folds sit in the middle of the mossy ledge.
        q.instance("cast",trs(Y*.181f,.247f,1.073f+.32f*t));
        for(int j=0;j<26;j++){
            float a=2.3996f*j+.32f*t;
            V p=circle(a)*(.472f+1.029f*rnd(715+j))-Y*(.29f+.733f*rnd(298+j));
            q.instance("summer",trs(p,.229f+.374f*rnd(354+j),a+.743f,.637f),unit4,false);
        }
        for(int j=0;j<396;j++){
            float a=t*1.932f+j*.159f;
            V d=circle(a);
            V p=d*(.608f+1.283f*rnd(j+728)+.456f*cosf(a*3.5f+t))+Y*(.51f+.422f*sinf(a*2.f+1.401f*t));
            q.speck(p+ball(j*7+72)*.283f,.021f+.082f*sq(rnd(j+2584)),V{.379,.51,1.74}*.986f);
        }
        nacre(g,Y*.597f,.88f,t,.21f*t,.27f*t,-1.31f,.093f,.62f);
        float dist=length(eye)*.311f;
        clockFace(q,eye+s.aim.xyz*dist,dist*.347f,.117f*t,.816f*fade(.68f,.241f,u));
        float burst=fade(.881f,1.059f,u);
        seedLight(q,Y*.44f,.044f+.267f*burst,V{1,.887,.826},.64f*lift+1.39f*burst);
        s.fx.x=.061f*peak(x,4,.375f)+.251f*burst;
        s.fx.y=.128f*peak(x,4,.198f)+.126f*powf(burst,12.f);
        s.lens.w+=.014f*sq(burst);
    }
    float visibility=fade(.0f,.419f,x)*fade(8.39f,5.94f,x);
    s.score={x<4?4.f:3.f,visibility,x<4?.413f:.157f,.50f};
    floatDust(q,798,8,.027f,.91f);
}
