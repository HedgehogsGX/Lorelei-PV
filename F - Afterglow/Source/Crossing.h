#pragma once
namespace rapids {
// Each pier has its own waterline. A broken arch leans in the shallows.
// The central opening lines up with the far bank on the first frame.
inline void causeway(Shot&q){
    float b=q.b,t=q.t;
    q.instance("rhine",trs(Z*4.f),unit4,false);
    for(int i=-2;i<=2;++i){
        V p={i*7.189f-.43f,-1.62f,-6.1f+.81f*i};
        if(i==1)p.y-=3.75f;
        q.instance("arch",trs(p,.7f,-.112f,0,i==1?-.27f:.0f));
        V top=p+Y*7.47f;
        if(i<=0){
            q.g.bevel(top+.27f*Y,X*3.62f,Y*.42f,Z*.56f,.061f,IVORY,bone);
            q.g.bevel(top+.76f*Y,X*3.64f,Y*.091f,Z*.65f,.021f,PEARL,bone);
        }
        for(int j=0;j<4;++j){
            V v=p+V{3.48f+.56f*signedR(j),5.3f+1.71f*rnd(85*i+j),.54f};
            q.instance("summer",trs(v,.83f+.44f*rnd(j),1.91f*j,.84f),unit4,false);
        }
    }
    for(float d:{-1.f,1.f}){
        q.instance("schist",trs(V{d*9.7f,-2.f,-3.1f},1.24f,-.74f*d),unit4,false);
        for(int j=0;j<3;j++){
            V p={d*(4.68f+.43f*j),-2.2f,4.f+6.76f*j};
            q.instance("arch",trs(p,.66f,PI*.5f),unit4,false);
            q.instance("summer",trs(p+Y*6.73f,1.44f,.63f*j),unit4,false);
            if(j==0||j==2)flag(q,p+V{-.93f*d,5.64f,1.39f},X*1.08f,-Y*2.69f,t*.36f,
                      d>0?V{.49f,.26f,.19f}:V{.13f,.19f,.32f},d+2.71f*j);
            q.instance("reeds",trs(p+V{0,2.21f,2.93f},.66f,.517f*d),unit4,false);
        }
    }
    if(b<272){
        // A single flock clears the parapet. Quick wingbeats alternate
        // with gliding, with a shallow bend at the wrist.
        for(int j=0;j<12;j++){
            int key=j*81;
            float a=b-256;
            V p={-9.1f+1.26f*a+3.2f*signedR(key),6.1f+.14f*a+1.4f*signedR(key+2),-1.86f+3.1f*signedR(key+3)};
            float phase=t*14.1f+key;
            float wing=.24f+.64f*sinf(phase)*fade(-.63f,.39f,cosf(t*2.9f+key));
            V color={.26,.236,.194};
            q.g.ellipsoid(p,X*.126f,Y*.031f,Z*.037f,IVORY,color,9,5);
            for(float side:{-1.f,1.f})q.g.patch(2,7,[&](float w,float y){
                return p+Z*(side*.38f*y)+X*(.15f*y-.28f*y*y+(.5f-w)*.149f*(1-y*y))
                    +Y*(.27f*y*wing+.072f*sinf(PI*y)-.13f*y*y*cosf(phase));
            },IVORY,color);
        }
        petals(q,V{0,2.53f,12.11f},9.4f,196,.64f,.81f,1.39f,1);
    }
    fallenLeaves(q,V{0,.012f,11.7f},3.31f,.12f,70);
    q.movingShadows=false;
}
// A silver dace along a bending spine. The narrow caudal peduncle
// and forked tail lag the body, the paired fins stay near the gills.
inline void dace(Shot&q,V p,V head,float size,float phase,float tilt,float light){
    V axis=norm(head);
    V wing=rotate3(norm(cross(axis,Y)),axis,tilt),up=norm(cross(wing,axis));
    auto &g=q.g;
    auto spine=[&](float x){
        return p+size*(axis*(.46f-x)+wing*(.104f*x*x*sinf(phase-x*4.8f)));
    };
    auto skin=[&](float u,float x){
        float a=tau*u;
        float r=powf(max(.00001f,sinf(PI*x)),.6f)*(1.21f-.8f*x);
        return spine(x)+size*(up*(cosf(a)*(.159f*r+.016f*x))+wing*(sinf(a)*(.093f*r+.011f*x)));
    };
    V pearl=lerp(iceWhite,warmWhite,.28f);
    g.patch(8,11,skin,SCALE,pearl*.86f);
    auto fin=[&](float w,float f){
        float a=2.f*w-1;
        float stretch=f*(.081f+.191f*abs(a));
        return spine(1+stretch)+up*size*(a*(.022f+.127f*f));
    };
    g.patch(4,3,fin,SILVER,pale*.62f);
    g.patch(2,3,[&](float w,float h){return skin(.0f,.323f+.197f*w+.139f*h)+up*(size*.087f*h*(1-w));},SILVER,pale*.48f);
    for(float d:{-1.f,1.f}){
        g.patch(2,2,[&](float w,float h){return skin(.5f+.21f*d,.25f+.072f*w+.16f*h)
                 +size*(wing*d*.081f-up*.061f)*(1-w)*h;},SILVER,iceWhite*.83f);
        g.tube(8,3,[&](float a){return skin(.5f+d*.26f,.129f+.791f*a);},
               .0096f*size,LAMP,iceWhite*light,0,.13f);
        if(size>.28f)g.sphere(skin(.5f+d*.302f,.137f),.021f*size,BLACKGLASS,vc(.03f),6,4);
    }
}
// The slower rear rank and the fast crossing in front of the print
// establish the direction of travel before the submerged tracking shot.
inline void crossing(Shot&q){
    float b=q.b;
    for(int j=0;j<54;j++){
        int k=67*j+151;
        float x=(b-299.51f)*1.21f+signedR(k)*6.61f;
        float h=8.16f+.21f*x+.69f*signedR(k+1)+.68f*sinf(x*.82f);
        V pos={x,h,-3.82f+1.32f*signedR(k+2)};
        if(fabsf(x)<11.f)dace(q,pos,V{1,.21f+.55f*cosf(.82f*x),.13f},
                   .41f+.36f*rnd(k+9),q.t*21.f+float(k),.21f*sinf(x),1.13f);
    }
    if(b<304)return;
    for(int j=0;j<28;j++){
        int k=j*113;
        float x=.98f*(b-316.55f)+4.27f*signedR(k+1);
        if(fabsf(x)>6)continue;
        V p={x,2.39f+.63f*signedR(k+2)+.27f*x+.15f*sinf(x),-.38f+1.27f*signedR(k+3)};
        dace(q,p,V{1,.26f+.15f*cosf(x),-.33f},.31f+.46f*rnd(k+4),q.t*17.f+k,.11f*x,1.39f);
    }
}
}
