#pragma once
// Aspen, silver undersides and rounded leaves on long moving petioles.
inline void catkin(Mesh &g,V root,V dir,float span,int level,int k,float age){
    V top=root+dir*span,curve=ball(k+31)*span*.127f+Y*.08f*span;
    auto run=[&](float u){return lerp(root,top,u)+curve*sinf(PI*u);};
    float rad=span*(.0039f+.0026f*level);
    g.tube(6,5,run,rad,STEM,V{.192,.131,.068},age,.41f);
    int count=level==3?9:(level==2?6:4);
    if(level>0){
        for(int j=0;j<count;j++){
            int seed=j*39+k*17+61;
            V around=circle(j*2.399f+k*1.33f);
            V d=norm(around*(.46f+.54f*rnd(seed+4))+dir*(.281f+.414f*rnd(seed))+Y*(.27f+.47f*rnd(seed+1))+ball(seed+3)*.261f);
            float u=.04f+.934f*(j+rnd(seed+2))/count;
            catkin(g,run(u),d,span*(.414f+.286f*rnd(seed+1))*(1.11f-u*.26f),level-1,seed,age+.419f);
        }
    }
    if(level>1)return;
    for(int j=0;j<(level==0?18:8);j++){
        int seed=k*47+43*j;
        V p=run((j+.36f)/18.4f);
        V axis=norm(circle(j*2.399f+float(k%627))+.26f*dir+ball(seed+2)*.644f+Y*signedR(seed+3)*.397f);
        V side=norm(cross(axis,Y+ball(seed+9)*.834f));
        V n=cross(axis,side);
        float w=.0371f+.0593f*rnd(seed+1),len=w*.594f;
        V hue=lerp(V{.011,.032,.007},V{.176,.296,.093},.006f+.96f*sq(rnd(seed+6)));
        hue+=V{.017,.019,.008}*sat(p.y*.341f);
        hue*=.69f+.81f*fade(.71,2.91,p.y);
        g.patch(2,4,[&](float u,float v){
            float f=u*2-1,mid=powf(max(.00001f,sinf(PI*powf(v,.829f))),.529f);
            return p+axis*(w*v)+side*(f*len*mid*.693f)+n*(w*(.086f*abs(f)+.216f*v*v));
        },LEAF,hue,true,age*(.85f+.41f*rnd(seed+11)));
    }
}
inline void garden(Shot&q,M m,int season=0,bool hilltop=true){
    auto pos=[&](string k,V at,float size,float yaw,float pitch,float roll,bool shadows=false){
        q.instance(k,simd_mul(m,trs(at,size,yaw,pitch,roll)),unit4,shadows);
    };
    // Deep foliage frames the back of the monolith. A gap on its right opens to the sky.
    for(int j=0;j<11;j++){
        int k=j*71+111;
        float x=-13.4f+1.986f*j;
        float h=-15.7f+2.74f*signedR(k+1);
        float size=(4.01f+2.49f*rnd(k))*lerp(1.f,.77f,fade(-3.71f,7.f,x));
        pos("aspen",V{x,h,-3.5f-3.412f*rnd(k+2)},size,6.18f*rnd(k+4),.03f+.136f*signedR(k+3),-.16f*signedR(k+7));
        if(j%2==1)pos("summer",V{x-2.f,h,-7.5f},size*.927f,rnd(k+47)*tau,.01f,.61f);
    }
    for(int j=0;j<12;j++){
        int k=j*67+314;
        float s=j%2?1.f:-1.f,x=(3.2f+5.41f*rnd(k))*s;
        string kind=season==0?"aspen":(season==1?"spring":"autumn");
        V p={x,-14.821f+1.184f*signedR(k+1),.68f+1.116f*signedR(k+3)};
        float size=(3.286f+1.372f*rnd(k+9))*(s>0?.79f:.973f);
        pos(j%5==0?kind:"aspen",p,size,rnd(k+12)*tau,.08f+.134f*signedR(k+8),.217f*signedR(k+7));
    }
    for(int j=0;j<15;j++){
        int k=j*211+931;
        float x=signedR(k)*10.19f;
        string kind=season==0?"aspen":(season==1?"spring":"autumn");
        V p={x,-15.821f-.61f*rnd(k+3),3.61f+1.42f*rnd(k+1)};
        pos(j%4==0?kind:"aspen",p,(1.236f+2.013f*rnd(k+9))*(fabs(x)<3.2f?.52f:1.16f),rnd(k+11)*tau,-.06f,.247f*signedR(k+6),true);
    }
    if(hilltop){
        for(int j=0;j<14;j++){
            int k=j*139+374;float u=j/13.f;
            V p={-25.67f+26.21f*u,-17.799f+1.118f*signedR(k+5),-8.46f+2.151f*signedR(k+9)};
            pos("aspen",p,(7.42f+1.8f*rnd(k)),5.61f*rnd(k+2),.25f*signedR(k+6),.401f*signedR(k+23));
        }
        for(int j=0;j<13;j++){
            int k=j*37+564;float u=j/12.f;
            V p={-21.52f+16.11f*u,-17.896f+.51f*signedR(k+4),.277f+5.03f*signedR(k+9)};
            pos("aspen",p,3.87f+2.26f*rnd(k),6.18f*rnd(k+2),.084f*signedR(k+3),.52f*signedR(k+6));
        }
        for(int j=0;j<8;j++){
            int k=51*j+41;
            pos("aspen",V{3.28f+1.23f*j,-16.319f+.93f*signedR(k+1),5.138f+1.29f*signedR(k+6)},3.13f+.763f*signedR(k+5),6.28f*rnd(k+3),.09f,.24f*signedR(k+4));
        }
        pos("aspen",V{-10.28f,-14.478f,-5.471f},6.956f,2.887f,.069f,-.237f);
        pos("aspen",V{-18.28f,-14.978f,-3.561f},7.285f,1.181f,-.109f,.287f);
        pos("aspen",V{.467f,-12.11f,-5.491f},5.23f,-1.83f,.11f,.04f);
        pos("aspen",V{1.348f,-14.381f,-6.231f},5.827f,1.732f,.12f,.161f);
        pos("aspen",V{-2.621f,-13.947f,2.981f},1.79f,2.286f,.41f,.117f);
        // A dark stand of trees rises behind the left side of the figure.
        for(int j=0;j<9;j++){
            int k=887+53*j;float u=j*.125f;
            V p={-27.87f+30.31f*u,-15.891f+2.94f*signedR(k+9),-10.17f-3.81f*rnd(k+1)};
            pos("aspen",p,7.62f+2.91f*rnd(k+8),4.03f+1.129f*signedR(k+5),.13f,.37f*signedR(k+4));
        }
        pos("aspen",V{-16.21f,-17.11f,.91f},6.73f,-.67f,-.21f,.39f);
        pos("aspen",V{10.31f,-16.77f,-6.78f},5.32f,-.19f,-.29f,-.13f);
        pos("aspen",V{15.21f,-18.1f,-3.08f},5.26f,-.861f,-.04f,.1f);
        pos("aspen",V{-8.11f,-14.61f,6.03f},1.92f,-1.11f,-.26f,.04f);
        pos("aspen",V{7.41f,-14.42f,7.49f},1.82f,.634f,-.265f,-.09f);
        pos("rhine",V{-15.41f,-44.1f,-23.87f},4.58f,0.f,0,0);
        pos("summit",ZERO,1,0,0,0,true);
        pos("verge",ZERO,1,0,0,0,true);
        pos("blades",V{-8.67f,-13.78f,5.76f},1.71f,-1.63f,-.08f,.061f);
        pos("blades",V{9.52f,-13.772f,6.14f},1.94f,-.07f,-.11f,-.163f);
    }
}
inline void august(Shot&q,float azimuth){
    auto&s=q.s;
    exterior(q,1,azimuth,1.019f);
    s.water.x=0;s.world.w=4;
    s.sun=pack(norm(V{.921f,.498f,.213f}),2.484f);
    s.sunRGB={1,.823,.759,.717f};
    s.look={.072f,.021f,.618f,0};
    s.fog={.632,.584,.671,.00421f};
    s.lens={13.98f,43,.147f,.000911f};
    s.shadow=pack(V{.02f,-1.31f,.136f},4.631f);
}
inline float vergeHeight(float x,float z){
    float h=fbm(x*.084f,z*.1f)*.97f+.21f*fbm(x*.41f,z*.541f)+.074f*fbm(x*1.341f,z*1.66f);
    h*=.47f+.67f*fade(1.79f,5.74f,fabsf(x));
    return -14.23f+h-.054f*max(0.f,fabsf(x)-7.f)-.034f*max(0.f,z-5.f);
}
inline float pathEdge(float x,float z){
    return fabsf(x-.107f*z-.577f*sinf(z*.471f))+.943f*fbm(x*1.091f,z*.451f)-3.5f-.063f*z;
}
inline void wayside(Mesh& g){
    // Broken grass tufts and gravel on both sides of an irregular path.
    for(int i=0;i<4281;i++){
        int k=i*47+812;
        float x=13.8f*signedR(k+1),z=i<3281?3.83f+16.42f*rnd(k+2):20.25f+6.31f*rnd(k+2);
        V root={x,vergeHeight(x,z)-.016f,z};float edge=pathEdge(x,z);
        if(edge<-.251f&&rnd(k+4)<.789f){
            V d=circle(k*.43f),F=cross(Y,d);
            float r=.01f+sq(rnd(k+5))*.109f;
            root.y+=.014f;
            g.crystal(root,d*r*1.51f,(Y+d*.21f)*r*.452f,F*r,DARKROCK,V{1.27,1.03,.941}*(.51f+.87f*rnd(k+3)),.731f+.23f*rnd(k+8),5);
            continue;
        }
        float size=(.31f+.781f*rnd(k+8))*(.04f+.96f*fade(-1.5f,1.7f,edge));
        float a=rnd(k+9)*tau;V wind=V{.39f,.18f,-.11f}*size;
        V color=lerp(V{.026,.046,.008},V{.261,.241,.044},sq(rnd(k+27)));
        for(int j=0;j<13;j++){
            int seed=k+j*59;
            V d=circle(a+j*2.399963f);V foot=root+d*(.069f*rnd(seed));
            V blade=(Y*(.39f+.82f*rnd(seed+4))+d*.071f)*size;
            V lean=wind+d*(.61f*size*signedR(seed+7));
            V across=norm(cross(Y,d))*size*(.007f+.029f*sq(rnd(seed+9)));
            V col=color*(.61f+.72f*rnd(seed+10));
            g.patch(1,4,[&](float u,float v){
                return foot+blade*v+lean*v*v+across*((2*u-1)*(1.026f-v*v));
            },LEAF,col,true,.41f);
        }
        if(i%17==0&&edge>-.21f){
            V p=root+wind+Y*size*1.09f;
            g.rod(root,p,.0061f,STEM,color,4);
            V tint=i%3?V{1.,.841,.621}:V{.992,.481,.477};
            for(int b=0;b<5;b++){
                V f=circle(a+b*tau/5),p1=f*.051f+Y*.019f;
                g.ellipsoid(p+p1*.79f,p1,cross(Y,f)*.028f,Y*.011f,PETAL,tint,6,4);
            }
            g.sphere(p,.024f,PETAL,gild,5,4);
        }
    }
}
inline void pathToStone(Mesh& g){
    int a=g.v.size();
    g.patch(257,222,[&](float u,float v){
        float x=69.f*u-34.5f,z=52.815f*v-16.f;
        return V{x,vergeHeight(x,z),z};
    },CLIFF,ONE);
    for(int j=a;j<g.v.size();j++){
        Vertex&v=g.v[j];float x=v.p.x,z=v.p.z;
        float moss=fade(-.74f,.962f,pathEdge(x,z));
        v.c=lerp(V{1.67,1.121,1.201},V{.287,.431,.194},moss);
        v.attribute=.83f;
    }
}
