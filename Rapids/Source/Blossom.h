#pragma once
// Match the stone eyelid to the heart of the flower. Let the new
// petals fill the shot at their own speed, without changing lenses.
inline void inSunlight(Shot&q,float x){
    State&s=q.s;
    exterior(q,.714f,1.16f,.762f);
    s.water.x=0;
    float opening=motion::gate(.51f,6.62f,x);
    s.sun=pack(norm(lerp(V{.78f,.45f,.073f},V{.692f,.54f,.613f},opening)),1.624f-.153f*opening);
    s.sunRGB=pack(V{1,.741f,.522f},.516f);
    s.shadow=pack(V{.22f,-.14f,.64f},1.412f);
    q.instance("cast");
    V lid={.146f,-.094f,.818f};
    V target=lid-X*.021f-Y*.016f;
    q.camera(target+V{.086f,.057f,.746f},target,35.1f);
    rack(q,lid,12.6f,29.4f);
    s.lens.z=.131f;
    s.fx.w=.124f*motion::gate(7.81f,1.3f,x);
    s.fx.y=.046f*pulse(x,2.81f);
    s.aim.w=.656f-.037f*opening;
    s.air.w=.77f;
    s.look.z=1.22f;
}
// Five overlapping petals per whorl, with bifid tips and fine stamens.
inline void wildRose(Shot&q,V O,V A,V B,float scale,float bloom,float t,int seed,bool white=false){
    Mesh&g=q.g;V N=norm(cross(A,B));A=norm(A);B=norm(cross(N,A));
    auto ray=[&](float phi){return A*cosf(phi)+B*sinf(phi);};
    for(int j=0;j<15;j++){
        int k=j*83+seed;
        int layer=j/5;
        float phi=j*tau/5+.612f*layer+.12f*signedR(k)+t;
        float open=fade(layer*.113f,.737f+layer*.131f,bloom);
        float size=scale*(1-.18f*layer)*(.89f+.16f*rnd(k+3));
        float pitch=lerp(1.42f,.034f+.213f*layer+.139f*signedR(k+2),open);
        V D=ray(phi),T=ray(phi+PI*.5f);
        V base=O+scale*(D*(.052f-.014f*layer)+N*(.013f*layer));
        V axis=D*cosf(pitch)+N*sinf(pitch);
        V lift=N*cosf(pitch)-D*sinf(pitch);
        auto petal=[&](float w,float v){
            float s=w*2-1;
            float rounded=powf(max(0.f,sinf(v*PI*.94f)),.46f);
            float edge=.104f*sq(s)*v*v+.081f*powf(1-abs(s),9)*v*v*v;
            float len=(.94f+.07f*cosf(2.1f*v))*v-edge;
            float width=(.46f+.18f*v)*s*rounded*(.57f+.43f*open);
            float curl=.219f*s*s*v+.341f*v*v-.359f*v*v*v+(.07f+.021f*sinf(t*3))*s*v;
            curl+=.038f*cosf(7*s+float(k))*(v*v*v*v);
            V tip=base+size*(axis*len+T*width+lift*curl);
            if(seed!=421)return tip;
            // The young petals overlap in a cup, curling around the
            // pistil at different heights. Unroll the outside ones first.
            float f=1.f-motion::gate(.035f,.789f,open);
            float arch=.612f*sq(s)+.116f*sq(sq(s));
            float a=v*(.968f-.418f*arch);
            float phiTop=phi+(.856f+.227f*a)*s*(.42f+.58f*rounded)+.235f*a;
            float radius=(.045f+.252f*sinf(PI*a)+.046f*sq(a)
                     +.051f*sq(sq(a))*(.87f+.24f*cosf(4.9f*s+k))+.049f*s*sinf(PI*a))*(1.f-.239f*layer);
            float tipY=(.731f+.018f*layer)*a+.019f*sq(a)*cosf(5.45f*s+k+.76f*a);
            V closed=O+scale*(ray(phiTop)*radius+N*tipY);
            return lerp(tip,closed,f);
        };
        V color=white?lerp(V{1,.56,.45},ONE,.42f+.51f*rnd(k+1)):
                        lerp(V{1,.211,.287},V{1,.892,.781},.13f+.671f*rnd(k+3));
        g.patch(seed==421?36:18,seed==421?36:21,petal,BLOSSOM,color);
        if(scale>.17f&&seed!=421){
            for(int n=-2;n<=2;n++)g.tube(12,4,[&](float v){
                return petal(.5f+n*.151f+.013f*sinf(4*v+n),v*.84f)+lift*(.00081f*scale);
            },.00184f*scale,PETAL,lerp(color,gild,.3f),0,.11f);
        }
    }
    for(int j=0;j<41;j++){
        int k=j*37+seed+181;
        V D=ray(2.39996f*j+t*.41f);
        float w=.099f+.118f*rnd(k+1);
        auto path=[&](float v){return O+scale*(D*(v*v*w*bloom)+N*(v*(.233f+.13f*rnd(k+3))));};
        g.tube(6,5,path,scale*.0042f,STEM,gild);
        g.ellipsoid(path(1),A*scale*.016f,B*scale*.022f,N*scale*.013f,j%6?BRASS:LAMP,V{1,.714,.118},12,7);
    }
    if(seed!=421)g.sphere(O+N*.032f*scale,scale*.141f,LEAF,V{1,.394,.017},27,17);
    else {
        g.ellipsoid(O-N*.019f,A*.051f,B*.051f,N*.066f,LEAF,V{.193,.28,.027},29,16);
        for(int j=0;j<5;++j){
            V d=ray(t+j*tau/5+.41f),side=cross(N,d);
            auto sepal=[&](float u,float v){
                float s=2.f*u-1.f;
                float travel=sin(1.56f*v);
                float f=motion::gate(.1f,.91f,bloom);
                return O+scale*(d*(.017f+travel*(.287f+.166f*f))
                    +side*(s*(.118f-.114f*v)*(.531f+.76f*sin(PI*v)))
                    +N*(-.111f+.391f*v*v+.037f*s*s*v-f*(.489f*v*v+.188f*v)));
            };
            g.patch(9,19,sepal,LEAF,V{.224,.392,.034});
        }
    }
}
inline void blossoming(Shot&q,float x){
    State&s=q.s;float u=ramp(0,8,x),t=q.t;
    exterior(q,.71f,2.41f,.742f);s.water.x=0;
    s.sun=pack(norm(V{.46f,.66f,-.61f}),1.713f);
    s.sunRGB={1,.74,.47,.631f};
    s.shadow=pack(ZERO,.94f);
    V O={0,.044f,.17f};
    V axis=norm(V{.054,.82,.53}),B=cross(axis,X);
    float yaw=-.271f;
    V fold=O+axis*.197f;
    q.camera(O+circle(yaw)*1.66f+Y*.959f,O+Y*.129f,34.17f);
    s.center=pack(O+Y*.4f,.11f);
    float radius=.474f;
    // The outer petals release first. The inner whorl turns on the
    // answering note.
    float open=motion::timeCubic(ramp(.041f,.974f,u),.237f,.018f,.373f,.992f);
    float recoil=motion::reply(x,2.164f,3.81f,1.961f);
    wildRose(q,O,X,B,radius,.083f+.917f*open,-.41f+.71f*u+.102f*recoil,421);
    auto stem=[&](float a){return O-axis*(.06f+.56f*a)-Y*(1.48f*a)+X*.19f*sinf(a*6.27f);};
    q.g.tube(62,11,stem,.0197f,STEM,V{.227,.368,.053},0,1.47f);
    for(int j=0;j<7;j++){
        float angle=j*2.399f+t*.086f;
        V d=circle(angle),side=cross(Y,d);
        V p=stem(.163f+.034f*j);
        auto leaf=[&](float u,float v){
            float w=2*u-1;
            return p+d*(.431f*v)+side*(.149f*w*sinf(PI*v))+Y*(.237f*v-.151f*v*v+.036f*w*w*sinf(PI*v));
        };
        q.g.patch(7,19,leaf,LEAF,V{.094,.169,.009});
        q.g.tube(24,5,[&](float v){return leaf(.5f,v);},.0051f,STEM,V{.49,.53,.031},0,.07f);
    }
    q.instance("spring",trs(V{-.966f,-1.02f,-.784f},.746f,.46f,.13f,-.16f),unit4,false);
    q.instance("summer",trs(V{.116f,-.667f,-.375f},.764f,1.86f,.27f,.23f),unit4,false);
    monument(q,trs(V{-.761f,3.26f,-11.64f},.737f,.361f),0,-1,false);
    s.shadow=pack(V{.011f,.047f,.05f},.79f);
    petals(q,V{-.34f,.09f,-.84f},1.92f,114,.66f,.91f,.521f);
    floatDust(q,551,2.16f,.013f,1.26f,562,V{0,0,-.79f});
    rack(q,lerp(fold+circle(yaw)*.112f,O+axis*.121f,fade(.083f,.518f,u)),22.6f,42);
    s.fx.w=.122f*sq(1-u)+.039f*u;
    s.lens.z=.177f;s.fx.y=.035f*peak(u,.251f,.052f);
    s.aim.w=.61f;
}
inline void garland(Shot&q,float opening,float time,bool blue=false){
    Surface metal=BRASS;
    auto&g=q.g;
    auto path=[&](float u){
        float a=lerp(-1.51f,1.51f,u);
        float y=.323f+.365f*cosf(a)+.028f*sinf(5.1f*a+.34f);
        return V{.81f*sinf(a),y-.027f,.333f+.561f*cosf(a)-.028f*sinf(a)
                +.039f*sq(cosf(2*a))+.131f*fade(-1.f,-1.51f,a)};
    };
    g.tube(172,12,path,.019f,metal,gild);
    for(int n=0;n<2;n++){
        g.tube(271,7,[&](float u){
            float a=u*68.f+PI*n;
            return path(u)+Y*.021f*cosf(a)+circle(3.02f*u-1.51f)*.023f*sinf(a);
        },.008f,metal,gild);
    }
    for(int j=0;j<37;j++){
        float a=j/36.f;
        V center=path(a),N=norm(circle(a*3.02f-1.51f)+Y*.39f),A=norm(cross(Y,N)),B=cross(N,A);
        float dir=j%2==0?1.f:-1.f;
        float v=fade(a*.67f-.03f,.46f+a*.64f,opening);
        float size=.13f+.161f*rnd(j+31);
        V ax=norm(B*dir+A*.7f);
        auto leaf=[&](float w,float u){
            float f=2*w-1;
            float len=size*(.13f+.87f*v);
            return center+len*(ax*(u*.816f)+cross(ax,N)*(.21f*f*sinf(PI*u))+N*(.47f*u-.31f*sq(u)+.087f*f*f*sinf(PI*u)));
        };
        if(v>.03f){
            g.patch(4,14,leaf,j%3?LEAF:BRASS,j%3?V{.161,.249,.029}:gild);
            g.tube(24,4,[&](float u){return leaf(.5f,u)+N*.0021f;},.0037f,BRASS,gild,0,.114f);
        }
        if(j%4==1){
            float r=(j%8==1?.146f:.104f)*(j==5?1.386f:1.f)*(.091f+.91f*v);
            wildRose(q,center+N*.049f,A,B,r,v,j*.64f+.13f*sinf(time+j),29+j*15,j%8!=1&&j!=5);
        }else if(j%2==0){
            g.sphere(center+N*.035f,.021f,PEARL,ONE,14,11);
        }
    }
    // The blue stone sits against the temple with the tines disappearing into the hair.
    q.instance("comb",trs(V{.381f,.772f,.789f},.317f,.602f,-.884f,-.24f));
}
// Flowering twigs cross the fingers and curl along the top of the knee.
// The high ridge of the hand is at z=3.86 in the original carving.
inline void posy(Shot&q,float rise,float t){
    auto& g=q.g;
    auto stem=[](float u){
        return V{-.891f+2.29f*u,-5.137f+.58f*u+.121f*sinf(3.463f*u),
                 3.556f+.339f*sinf(PI*(.153f+u))-.297f*u*u};
    };
    g.tube(126,10,stem,.024f,STEM,V{.24f,.369f,.049f},0,.361f);
    for(int j=0;j<32;j++){
        float u=.051f+.91f*j/31.f;
        float w=fade(.47f*u,.47f*u+.52f,rise);
        if(w<.002f)continue;
        V p=stem(u);
        float a=.719f*j+t*.071f;
        V d=norm(V{.32f*cosf(a),.613f+.47f*sinf(a),.571f+.41f*cosf(a)});
        float r=.117f+.194f*rnd(59+j);
        V tip=p+d*r*w;
        V T=norm(cross(d,X)),N=norm(cross(X,T));
        g.rod(p,tip,.009f,STEM,V{.213f,.381f,.018f},6,0,.61f);
        if(j%5==0||j==12){
            V A=norm(cross(Y,N));
            wildRose(q,tip,A,cross(N,A),r*(j==12?1.297f:.719f)*w,w,a,j*31+71,j%3==0);
        }else{
            V axis=norm(X*((j%2?1.f:-1.f)*.71f)+Y*.173f+Z*.074f);
            auto leaf=[&](float x,float y){
                float f=2.f*x-1.f;
                return tip+r*w*(axis*y+T*(.331f*sinf(y*PI)*f)+N*(.26f*y-.38f*y*y+.079f*f*f));
            };
            g.patch(6,16,leaf,LEAF,V{.174f,.312f,.06f});
            g.tube(16,4,[&](float y){return leaf(.5f,y);},.0037f,BRASS,gild,0,.047f);
        }
    }
    q.instance("comb",trs(V{.419f,-4.47f,3.673f},.43f,.297f,-.52f,-.183f));
}
inline void wreath(Shot&q,float x){
    State&s=q.s;float t=q.t,u=ramp(0,16,x);
    august(q,1.19f);
    s.sun=pack(norm(V{.714f,.563f,.337f}),2.173f);
    s.sunRGB={1,.857,.634,.561f};
    q.instance(x<8?"cast":"stone");
    garden(q,Identity,1,true);
    posy(q,.63f+.81f*fade(0.f,5.22f,x),t);
    garland(q,.091f+1.129f*fade(4.16f,12.687f,x),t);
    // Reprise the first hand shot. Reveal the garland on its own cut.
    float climb=fade(.2f,.81f,u),fly=smooth(u);
    V focus={-.161f,-4.728f,3.937f};
    if(x<8){
        float move=travel::step(498.5f,501.49f,504,q.b);
        V aim={.085f,-5.f,3.597f};
        q.camera(travel::arc({1.044f,-4.596f,6.548f},aim,move,12,-.44f,.093f),aim,39.9f);
        rack(q,focus,20.9f,38);
        s.shadow=pack(focus,2.617f);
    }else{
        float reveal=travel::step(504,509.49f,511.98f,q.b);
        V aim={.17f,-4.13f-1.34f*reveal,1.74f};
        q.camera(travel::arc({6.11f,-3.41f,18.41f},aim,reveal,9,-4.63f,.48f),aim,37.31f);
        rack(q,V{-.219f,-3.72f,2.19f},8.16f,35);
        s.shadow=pack(V{0,-5.83f,.57f},11.98f);
    }
    s.lens.z=.137f;s.look.y=.0051f;
    q.movingShadows=false;
    s.aim.w=.521f+.063f*u-.044f*climb;
    s.fog.w=.00113f;
    s.sun.w=1.93f-.233f*fly;
    s.shape.y=2.084f+.92f*climb;
    petals(q,V{0,-4.11f,2.071f},7.613f,534,.747f,1.027f,1.761f);
    floatDust(q,813,8.19f,.023f,1.37f,731,V{0,-4.f,1.f});
    s.fx.w=.149f*peak(u,.786f,.216f);
    s.look.x=-.13f;
}
inline void petalTide(Shot&q,V origin,float size,float angle,float width,int count,int seed,bool paleGold){
    auto& g=q.g;
    for(int j=0;j<count;j++){
        int k=j*17+seed;
        float a=angle*(.39f+.33f*rnd(k+3))+rnd(k+2)*tau;
        float f=rnd(k+1);
        V radial=circle(a),tangent=cross(Y,radial);
        float h=sin(a*2.11f+f*1.57f+angle*.43f)*size*.29f;
        V p=origin+radial*size*(.76f+.23f*f+.11f*signedR(k+7))+Y*(width*signedR(k+5)+h);
        float r=(.018f+.136f*sq(rnd(k+11)))*(.38f+.29f*size);
        r*=fade(.253f,.94f,length(p-q.s.eye.xyz));
        if(r<.0001f)continue;
        float turn=cosf(angle*2.1f+k);
        V D=norm(tangent+Y*(.42f+1.137f*turn));
        V T=rotate3(radial,D,a*3+angle+float(j));
        V N=cross(T,D);
        V tint=lerp(paleGold?V{1,.527f,.107f}:V{1,.301f,.421f},ONE,rnd(k+4));
        g.patch(3,7,[&](float u,float v){
            float s=u*2-1;
            return p+r*(D*(v-.51f)+T*(.364f*s*sqrtf(max(.001f,sinf(PI*v))))+N*(.27f*v*v+.081f*s*s));
        },PETAL,tint);
    }
}
inline void gust(Shot&q,float x){
    float t=q.t,u=ramp(0,8,x);State&s=q.s;
    exterior(q,.51f,2.56f,.657f);s.water.x=0;
    s.sun=pack(norm(V{.116,.569,-.894}),3.71f);
    q.instance("stone");
    garden(q,Identity,1,false);
    q.instance("summit");
    garland(q,1.136f,t);posy(q,1.136f,t);
    float pass=motion::cadence(x,{{3.38,3,2.72,.241},{6.53,1.19,1.41,.138}})/8.f;
    float glide=.583f*pass+.417f*smooth(pass);
    float wind=travel::step(513.13f,517.48f,520,q.b);
    V aim={.13f,-3.29f,1.17f};
    q.camera(travel::arc({-5.79f,-8.21f,14.76f},aim,wind,19,1.39f,.67f),aim,35.7f);
    q.movingShadows=false;
    s.shadow=pack(V{0,-3.95f,1.4f},8.11f);
    rack(q,V{.066f,-3.88f,2.03f},10.67f,46);
    s.center=pack(V{.47f,-2.83f,2.06f},.451f);
    s.sunRGB={1,.821f,.714f,.638f};
    s.fog.w=.0067f;
    s.aim.w=.621f-.092f*glide;
    s.sun=pack(norm(lerp(V{.389f,.69f,-.641f},V{.751f,.361f,.489f},fade(.197f,.687f,glide))),1.893f);
    petals(q,V{0,-3.711f,.761f},9.11f,1197,2.49f,1.124f,2.151f,0,1.f);
    petalTide(q,V{0,-3.314f,.61f},4.219f+5.61f*glide,t*1.29f,1.161f,866,43,false);
    s.fx.w=.244f*peak(u,.31f,.247f);
    s.lens.z=.161f;
    corona(q,V{0,-2.016f,-1.66f},X,Y,4.061f,t*.43f,gild,1.239f,true,0);
    floatDust(q,876,3.81,.021f,1.4f,27);
    s.fx.y=.227f*pulse(x,7.971f);
    float strength;
    float age=drum::lastStrike(x,{{0,.613f},{.78f,.231f},{1.48f,.291f},{2.22f,.279f},{3,.346f},
                        {4,.41f},{4.747f,.267f},{5.47f,.324f},{6.219f,.213f},{7,.416f}},strength);
    drum::pressure(q,age,strength,1,.079f);
    s.print.w=.146f;
    s.fx.z=fade(7.984f,7.58f,x);
}
