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
        float k=motion::cadence(x,{{1.86,1.79,1.96,.234}})*.25f;
        float swivel=fade(.49f,1.072f,k);
        auto path=[](float a){return V{-4.31f+4.31f*cosf(a),.789f*a-.36f,6.3f-4.31f*sinf(a)};};
        float a=-.616f+.859f*k+.177f*powf(k,3.1f);
        V core={.161f,1.296f,0};
        V eye=path(a)+Y*(.78f+.971f*swivel);
        V target=core+V{-1.684f+1.328f*k,-.917f+.702f*k,1.14f};
        q.camera(eye,target,41.16f+.72f*k,-.084f+.173f*k+.861f*sq(fade(.517f,1.f,k))
                 +motion::slope(x-4,1.67f,.45675f));
        rack(q,lerp(path(.476f),core,fade(.04f,.47f,k)),17.3f,46);
        s.center=pack(core,.827f);s.air.x=.249f;
        s.fog={.071,.058,.061,.084f};
        s.aim.w=.783f+.103f*q.impact;
        for(int i=-6;i<=40;++i){
            float a=i*.1391f;
            V p=path(a),right=circle(PI*.5f-a);
            ivoryStep(g,p,right,cross(right,Y),1.178f,.886f+.18f*sinf(1.27f*a+q.t));
        }
        fallingPipes(q,core,.93f,t,2.46f,28,6.93f);
        shawl(g,core,.961f,t*.474f,1.291f*tau,-4.2f,6.72f,2.74f,1.637f,1,.319f);
        nacre(g,core,.901f,.86f*t,.734f+.512f*t,.109f+.626f*t,-.72f,.07f,.247f);
        clockFace(q,eye+s.aim.xyz*1.42f,.437f,.29f*t,1.39f);
        s.fx.w=-.201f*fade(.38f,1.f,k);
        s.fx.x=.228f*pulse(x,2.15f)+.318f*swivel;
        s.fx.z=.131f+.869f*fade(0,.36f,x);
    }else{
        float u=motion::cadence((x-4.f)/8,{{.522,.498,.418,.254}}),plunge=.341f*u+.659f*u*u;
        float d=19.267f-15.3f*plunge;
        V dir=circle(-1.039f+.343f*t);
        V eye=Y*d+dir*(12.81f*powf(1.f-u,3.271f)+.499f);
        V target={.163f*(1.f-u),-.05f,.057f};
        q.camera(eye,target,42.171f-5.91f*u,.95f+2.831f*u+1.513f*powf(u,3.f)
            +motion::slope(u*6,1.79f,.5f-2.831f/6.f)+.111f*motion::gate(.3f,.76f,u));
        rack(q,Y*(.81f+2.06f*(1-u)),16.7f,52);
        s.aim.w=.602f+.067f*q.impact;
        s.sun=pack(norm(V{-.42f,.817f,.358f}),1.238f);
        s.air.x=.247f;s.fog={.062,.067,.088,.051f};
        s.look.x=.173f;s.accent.w=1.047f;s.center=pack(ZERO,.664f+1.39f*plunge);
        for(int j=-26;j<63;++j){
            float z=j*.0831f;
            V p=circle(z+.313f+.502f*t);
            ivoryStep(g,p*5.31f+Y*(z*1.547f+.71f),p,cross(Y,p),.887f,.828f+.128f*cosf(z*5.f-4.f*t));
        }
        shawl(g,ZERO,1,t*.83f,1.27f*tau,-2.76f,7.12f,3.23f,1.61f,.913f,.562f);
        shawl(g,ZERO,.961f,t*.816f,1.06f*tau,-2.93f,4.719f,2.91f,-.47f,.98f,.584f);
        fallingPipes(q,ZERO,.836f,t,3.37f,31,8.91f);
        for(int j=0;j<4;j++){
            float az=1.571f*j+.72f+.31f*t;
            V pivot=circle(az)*(1.613f+.366f*j)+Y*(14.41f-j*1.76f-.29f*t);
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
        float burst=fade(.672f,1.f,u);
        seedLight(q,Y*.44f,.044f+.267f*burst,V{1,.887,.826},1.32f*burst);
        s.fx.x=.411f*peak(x,4,.375f)+.369f*burst;
        s.fx.y=.134f*peak(x,4,.198f)+.947f*powf(burst,12.f);
        s.lens.w+=.014f*sq(burst);
    }
    float visibility=fade(.02f,.91f,x)*fade(7.44f,5.36f,x);
    s.score={3,visibility,.186f+.016f*fade(0,8,x),.501f};
    floatDust(q,798,8,.027f,.91f);
}
