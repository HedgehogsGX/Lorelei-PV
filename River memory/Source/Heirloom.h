#pragma once
// A brass comb, fitted with lapis, enamel leaves and river pearls.
// Model space is centred on the blue cabochon. The teeth point down.
inline void barrette(Mesh &g){
    V au={1,.827,.528},aqua={.031,.448,.529},indigo={.007,.094,.177};
    auto back=[](float x){return V{x,.01f-.375f*sq(x/1.72f),-.21f*x*x};};
    auto tooth=[&](float x,float t){
        V a=back(x);
        return a+V{-.073f*x*t*t,-(.893f+.075f*cosf(x*3.27f))*t,.29f*t*(.85f-t)};
    };
    for(int j=0;j<35;j++){
        float x=(j-17)*.094f;
        g.tube(22,10,[&](float v){return tooth(x,v);},.031f,BRASS,au,0,.151f);
        g.sphere(tooth(x,0),.038f,BRASS,au,11,8);
        if(j%2==1)g.sphere(tooth(x,.151f)+Z*.024f,.015f,SILVER,bone,8,6);
    }
    for(int j=0;j<4;j++){
        float h=j*.052f;
        g.tube(112,14,[&](float t){return back((t-.5f)*3.26f)+Y*h;},.038f,j==0||j==3?BRASS:RUBY,j==0||j==3?au:indigo);
    }
    for(int j=0;j<64;j++){
        V base=back((j-31.5f)*.05f)+Y*.077f+Z*.047f;
        g.sphere(base,j%2?.012f:.02f,j%2?BRASS:PEARL,j%2?au:bone,10,7);
    }
    for(float dir:{1.f,-1.f}){
        auto arch=[&](float t){
            float x=dir*(.036f+1.641f*t);
            return back(x)+Y*(.16f+.146f*(1.f-t)+.45f*sinf(PI*t)*(.73f+.21f*cosf(tau*t)))+Z*.008f;
        };
        g.tube(96,11,arch,.026f,BRASS,au,0,.38f);
        for(int row=0;row<2;row++){
            for(int j=0;j<9;j++){
                float u=(j+.04f)/9.8f;
                V base=arch(u);
                float len=(.129f+.218f*(1-u))*(.944f+.042f*sinf(j*4.8f));
                V axis=norm(V{dir*(.42f+1.48f*u),row?1.f-u*.38f:-.747f,-1.32f*u})*len;
                V normal=norm(V{.71f*u*dir,0,1}),wing=cross(normal,axis);
                auto leaf=[&](float w,float t){
                    float mid=2*w-1;
                    return base+t*axis+wing*(.18f*mid*sinf(PI*t))+
                         length(axis)*normal*(.146f*sinf(t*PI)+.106f*t*t-.099f*sq(mid)*sinf(PI*t));
                };
                g.patch(6,22,leaf,row?RUBY:BRASS,row?lerp(aqua,indigo,.36f*u):au);
                for(float w:{.01f,.5f,.99f})g.tube(25,5,[&](float t){return leaf(w,t)+normal*.003f;},w==.5f?.004f:.006f,BRASS,au,0,.44f);
                if(!row&&j%2==0)g.sphere(leaf(.51f,.66f),.023f,PEARL,ONE,12,8);
            }
        }
        for(int j=0;j<3;j++){
            float u=.521f*j+.291f;
            V o=back(dir*u)+Y*(.337f-.031f*j);
            g.tube(76,7,[&](float t){
                float a=PI*(t*2.61f-.78f);V v=V{dir*cosf(a),sinf(a),-.291f*dir*u*cosf(a)};
                return o+v*(.21f-.166f*t);
            },.012f,BRASS,au,0,.41f);
            g.sphere(o,.041f,PEARL,ONE,16,11);
        }
        for(int j=0;j<4;j++){
            V pos=arch(.86f+.049f*j)+Y*(.071f+.031f*j);
            g.sphere(pos,.027f,PEARL,ONE,13,9);
        }
        V end=back(dir*1.635f)+Y*.111f;
        g.ellipsoid(end,X*.065f,Y*.131f,Z*.067f,BRASS,au,26,19);
        g.ellipsoid(end+Z*.034f,X*.051f,Y*.105f,Z*.081f,RUBY,aqua,18,10);
    }
    V O={0,.291f,.124f};
    for(int j=0;j<19;j++){
        float a=j*(PI*1.5f/18.f)-.25f*PI;
        V D=upright(a),T=cross(D,Z);
        float l=.24f+.066f*cosf(a*8)+.049f*cosf(a*12);
        V p=O+D*.221f-Z*.089f;
        V end=p+D*l;
        g.ellipsoid(p+D*(l*.49f),T*.054f,D*l*.54f,Z*.039f,BRASS,au,18,13);
        g.crystal(p+D*(l*.48f)+Z*.023f,T*.047f,D*l*.46f,Z*.032f,RUBY,j%2?indigo:aqua,j,5);
        g.sphere(end,.026f,PEARL,ONE,10,8);
        if(j%3==0)g.rod(end,end+D*.096f,.007f,BRASS,au,7,0,.24f);
    }
    for(int j=0;j<3;j++)g.ring(O+Z*(.021f*j),X*(.237f-.019f*j),Y*(.31f-.027f*j),.027f,BRASS,au,72,10);
    for(int j=0;j<37;j++)g.sphere(O+upright(j*tau/37.f)*V{.228f,.291f,0}+Z*.065f,.012f,PEARL,ONE,10,7);
    g.ellipsoid(O+Z*.041f,X*.191f,Y*.243f,Z*.157f,RUBY,aqua,37,24);
    g.ring(O+Z*.085f,X*.198f,Y*.25f,.014f,BRASS,au,72,10);
}

// A cut drop and its small, articulated gold setting.
inline void pearStone(Shot&q,V p,V axis,V tangent,float r,float phase,V color,bool jewelry){
    auto &g=q.g;
    V Y1=norm(axis),X1=norm(cross(Y1,tangent)),Z1=cross(X1,Y1);
    auto point=[&](float u,float v){
        float a=u*tau+phase;
        float w=powf(max(.000013f,sinf(PI*v)),.635f)*(.746f-.578f*v);
        return p+r*(Y1*lerp(-.661f,1.f,v)+(X1*cosf(a)+Z1*sinf(a))*w);
    };
    g.patch(76,63,point,CLEARWATER,color);
    if(!jewelry)return;
    for(int j=0;j<4;j++){
        float a=.25f*j;
        g.tube(52,7,[&](float v){return point(a,1-.251f*v);},.0084f*r,BRASS,gild,0,.12f);
    }
    g.ellipsoid(p+axis*r*.99f,X1*(.067f*r),Y1*(.11f*r),Z1*(.067f*r),BRASS,gild);
    g.ring(p+axis*r*1.125f,Y1*r*.121f,X1*r*.121f,r*.016f,BRASS,gild,46);
}

// The wave front has a raised, corrugated, droplet-throwing rim. The
// independent beads fall freely and disappear below the water plane.
inline void crownSplash(Shot&q,V center,float age,float energy,int seed,float size,V color){
    float u=sat(age),t=age*.61f;
    if(age<0||age>1.33f)return;
    float r=(.093f+.88f*sqrtf(u))*size;
    float h=powf(max(0.f,sinf(PI*powf(u,.72f))),.77f)*size*energy*.48f;
    // Cavities in the lip get wider as the film thins. Increasing the
    // azimuthal irregularity breaks the equal teeth of a circular crown.
    auto path=[&](float a,float v){
        float phi=.79f*seed;
        float w=a+.063f*cosf(a*7+phi*4)+.054f*sinf(a*4+phi+u)+.034f*sinf(13*a+2.74f*u);
        float n=.51f+.176f*cosf(a*5-phi)+.121f*sinf(23*a+.791f*phi)+.073f*sinf(41*a+phi-3.*u);
        float crest=powf(.5f+.5f*cosf(w*(12+(seed%5))+phi+sin(a*7+phi)),4.1f);
        float spike=crest*(.491f+.42f*sq(cosf(4*a+phi)));
        float wave=.163f+n*.613f;
        float l=r*(.614f+.399f*powf(v,2.7f)+(.061f*sinf(a*19+seed)*v)+.031f*cosf(a*5+phi));
        l+=size*(.027f*sinf(a*6+v*2.f+q.t)+.024f*cosf(24*a+u*3.13f))*v;
        float shiver=h*wave*.09f*sinf(31.f*a+3.19f*v+u*6.1f+phi);
        float y=(h*(wave+spike*powf(v,3.64f))+shiver)*v-.008f;
        return center+circle(a+.027f*sinf(a*13+4.6f*u)*v)*l+Y*y;
    };
    if(h>.001f){
        q.g.patch(277,16,[&](float w,float v){return path(tau*w,v);},CLEARWATER,color);
        q.g.tube(271,7,[&](float w){return path(tau*w,1);},.009f*size,CLEARWATER,color);
    }
    for(int j=0;j<263;j++){
        int k=seed*23+j*39;
        float th=rnd(k+2)*tau;
        V hand=circle(th);
        float velocity=2.66f*energy*(.451f+.83f*rnd(k+1));
        float vy=velocity-9.81f*t;
        float v=.57f+1.94f*rnd(k+3);
        V off=hand*(.16f+v*t)+Y*(velocity*t-4.905f*t*t);
        if(off.y<.0f)continue;
        V p=center+off*size;
        float w=(.0026f+sq(rnd(k+6))*.0197f)*size*fade(1.18f,.862f,age);
        if(w<.0001f)continue;
        V D=norm(hand*v+Y*vy),A=cross(hand,Y),B=cross(D,A);
        q.g.ellipsoid(p,A*w,B*w,D*w*(1.f+.291f*fabsf(vy)),CLEARWATER,color,8,5);
        if(j%5==0)q.speck(p,w*.96f,color*.59f,1);
    }
}
