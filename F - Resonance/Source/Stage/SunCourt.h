#pragma once
namespace rapids {
// From the submerged window to its bearings high above the river.
// A pair of curved pipe ranks grows out of the two stone wings.
// Short notes climb the strings. Each pipe has a fixed foot.
inline void pipes(Shot&q,V centre,float side,Sound&v){
    auto&g=q.g;
    auto foot=[&](float u){
        return centre+V{side*(3.47f+12.87f*u),-6.24f+8.14f*u*u,-2.31f+2.19f*u+4.11f*u*u};
    };
    auto reach=[](float u){return 3.57f+4.81f*sinf(PI*.86f*u)+1.19f*cosf(PI*3.84f*u);};
    for(int j=0;j<36;j++){
        float u=(j+.5f)/36;
        V p=foot(u);
        float h=reach(u);
        float pulse=v.rim[(j+(side>0?0:4))%8];
        g.rod(p,p+Y*h,.123f,j%3?SILVER:BRASS,pale*.78f,11);
        g.rod(p+Y*(h-.172f),p+Y*h,.154f,BRASS,gild*.556f,11);
        g.rod(p+Y*h,p+Y*(h+.014f),.091f,VOIDMETAL,vc(.04f),9);
        V line=p+Z*.141f;
        g.rod(line,line+Y*h*.93f,.018f,LAMP,warmWhite*(.44f+.64f*pulse),6);
        V jewel=line+Y*h*(.41f+.37f*pulse);
        g.crystal(jewel,X*.062f,Y*.156f,Z*.055f,SKYGLASS,iceWhite);
        q.speck(jewel,.149f,pale*pulse,1);
        if(j%4==0){
            g.rod(p,p-Y*8.21f,.061f,BRASS,gild*.61f,7);
            pendant(q,p-Z*.44f,1.66f+2.61f*u,1.14f,2.71f*u,.54f);
        }
    }
    g.tube(83,10,foot,.221f,IVORY,bone);
    for(float y:{.28f,-.23f})
        g.tube(83,7,[&](float u){return foot(u)+Y*y;},.044f,BRASS,gild);
    g.tube(83,7,[&](float u){return foot(u)+Y*(reach(u)+.56f);},.049f,BRASS,gild);
}
// Long stem and radial lobes tying the small brass gimbal to the
// architectural tracery. The approach side remains open to the lens.
inline void dais(Shot&q,V centre,Sound&v){
    float t=q.t,b=q.b;
    q.instance("rose",trs(centre-3.16f*Z,6.49f,0,0,.036f*(b-584)),unit4,false);
    for(float side:{-1.f,1.f}){
        pipes(q,centre,side,v);
        V o=centre+X*side*6.28f;
        for(int n=0;n<3;n++){
            q.g.tube(61,9,[&](float x){
                return o+V{side*1.67f*sinf(PI*x),-13.81f*x,1.41f*(x-1)+n*.353f};
            },n==1?.28f:.13f,n==1?IVORY:BRASS,bone);
        }
        q.g.rod(o-Z*2.12f,centre+X*side*4.67f,.14f,BRASS,gild,12);
        q.g.ring(o-Z*1.41f,X*.479f,Y*.479f,.14f,BRASS,gild,40);
        q.instance("schist",trs(V{side*13.1f,-1.72f,-4.78f},1.63f,.89f*side),unit4,false);
    }
    for(int i=0;i<24;i++){
        float a=i*PI/12.f;
        V radial=upright(a),tangent=cross(Z,radial);
        V p=centre+radial*6.94f-Z*3.16f;
        q.g.crystal(p,tangent*.187f,radial*(i%3?.71f:1.22f),Z*.118f,BRASS,gild*.71f);
        if(i%3==0)seedLight(q,p+radial*1.28f,.062f,gild,.831f);
    }
    q.instance("promontory",trs(Z*-.96f,1.91f));
    for(int i=0;i<7;i++){
        float r=5.61f-.51f*i;
        q.g.ring(Y*(1.23f+i*.41f)-Z*.96f,X*r,Z*r,.041f,SILVER,bone);
    }
    observatory::instrument(q,centre,1.41f,(b-584)*.397f+.21f,
                             .32f+.55f*fade(585,599,b),.754f,true);
}
inline void sky(Shot&q){
    Sound v(q,false);
    auto&s=q.s;float t=q.t,b=q.b,x=b-584;
    V heart=Y*10.34f;
    float air=.63f*travel::step(583.14f,586.241f,591.33f,b)+.37f*travel::step(590.64f,595.96f,601.5f,b);
    float rush=.34f*travel::step(599.68f,601.93f,605.83f,b)+.66f*travel::step(603.76f,606.73f,608.92f,b);
    aerialLight(q,.47f,.16f,.27f,true);
    s.fog={.37f,.348f,.469f,.006f};s.sun=pack(norm(V{.49f,.72f,.33f}),2.42f);
    s.sunRGB={1,.886f,.741f,.48f};s.lens={5.1f,26,.105f,.0012f};
    s.center=pack(heart,.16f);s.shape.y=2.42f;s.aim.w=.674f;
    s.water.z=.34f;s.look.x=-.16f;
    if(b<600){
        // Peeling away from the stone: brass, the rose, the whole river.
        float spin=travel::step(584,586.21f,593,b);
        float distance=6.14f+28.43f*air;
        V eye=heart+circle(-.561f+.533f*spin+.114f*air)*distance+Y*(-.72f+11.87f*air);
        q.camera(eye,heart-Y*(1.56f*air),44.7f);
        rack(q,heart,8.83f-5.18f*air,28.f);
    }else{
        // Past two banks of strings, grazing the rising keys on the way up.
        V eye={-1.89f+2.14f*rush,3.34f+6.87f*rush,39.21f-32.38f*rush};
        q.camera(eye,heart-Y*(2.17f*(1-rush)),49.47f,0,19.81f-12.78f*rush);
    }
    q.instance("rhine",trs(V{0,-1.f,-5.13f},2.27f,-.31f),unit4,false);
    dais(q,heart,v);
    for(int j=0;j<49;j++){
        float u=j/48.f,z=39.62f-32.31f*u,y=1.46f+5.63f*u*u;
        V p={-1.38f+1.59f*u,y,z};
        V D=X*(1.49f+.22f*cosf(u*7.21f));
        if(z<s.eye.z+1.1f){
            q.g.bevel(p,D,.058f*Y,Z*.261f,.032f,IVORY,bone,BRASS,gild);
            q.g.rod(p+D+Z*.266f,p-D+Z*.266f,.016f,LAMP,gild*(.62f+1.29f*v.rim[j%8]));
        }
        if(j%4)continue;
        for(float side:{1.f,-1.f}){
            V foot=p+X*side*(4.14f+.93f*sinf(u*7.92f));
            float h=10.37f+2.51f*sinf(PI*u*2.71f);
            q.g.rod(foot-Y*8.3f,foot+Y*h,.13f,IVORY,bone,14);
            q.g.rod(foot+Y*(h-.21f),foot+Y*(h+.28f),.22f,BRASS,gild*.76f,14);
            q.g.crystal(foot+Y*(h+.49f),X*.16f,Y*.65f,Z*.16f,PRISM,pale);
            pendant(q,foot+Y*(h-.17f)-side*X*.51f,h-1.44f,1.11f,u*3.14f,.56f);
            if(j%8==0){
                V color=side<0?V{.51f,.17f,.13f}:V{.07f,.16f,.331f};
                flag(q,foot+Y*(h-.17f)+side*X*.94f,X*1.91f,-Y*(h*.65f),t*.49f,color,side+u*7.48f);
            }
        }
    }
    for(int j=0;j<2;j++){
        auto at=[&](float w){
            float angle=x*.552f-1.21f*w+j*PI;
            if(b<600)return heart+V{cosf(angle)*(2.72f+2.76f*air),
                         sinf(angle)*(1.47f+1.76f*air),3.11f+1.17f*sinf(2*angle)};
            float a=rush-.101f*w;
            return V{-1.28f+1.63f*a+1.63f*cosf(angle),3.02f+7.48f*a+1.03f*sinf(angle),32.f-29.07f*a};
        };
        wakeLight(q,j,at,b<600?.107f:.112f,1.31f);
    }
    floatDust(q,1062,12.17f,.032f,.781f,613,s.eye.xyz-Z*7.1f);
    petals(q,heart+Z*11,17.4f,537,1.37f,1.31f,1.67f,2);
    s.fx.y=.218f*pulse(x,2.31f)+.074f*peak(x,16,.49f)+.49f*sq(fade(606.37f,608,b));
    s.fx.x=.037f*sq(fade(605,608,b));s.lens.z=.091f+.046f*v.high;
}
}
