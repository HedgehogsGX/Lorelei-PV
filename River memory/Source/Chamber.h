#pragma once
// The winding stair, hanging organ lights, ribbons, crystal spine, and the two traces.
const V bone={.88,.814,.738},gild={1,.887,.68},pale={.74,.84,1},dark={.15,.16,.196};
inline void floatDust(Shot& q,int count,float rad,float size,float gain,int seed=16,V center=ZERO){
    float t=q.t;for(int i=0;i<count;i++){
        int j=i*31+seed;
        V pos=center+V{signedR(j)*rad,signedR(j+1)*rad*.8f,signedR(j+2)*rad};
        pos+=V{.61f*sinf(.3f*t+float(j)),.45f*cosf(.38f*t+float(j)),.54f*sinf(float(j)+.23f*t)};
        float brightness=(.16f+.84f*sq(cosf(.87*t+j)))*gain*(.4f+.65f*rnd(j+3));
        float r=(.18f+.82f*powf(rnd(j+4),2.5f))*size;
        if(dot(q.s.aim.xyz,pos-q.s.eye.xyz)<.05f)continue;
        q.speck(pos,r,lerp(pale,gild,rnd(j+5))*brightness,(j%14)?0:1);
    }
}
inline void hallLights(Mesh& g){
    // The lamps are suspended from the ceiling by dark cables and brass ferrules.
    for(int layer=0;layer<3;layer++){
        float r=layer==0?8.8f:(layer==1?14.5f:21.2f);
        int count=layer==0?13:(layer==1?17:21);
        for(int j=0;j<count;j++){
            int seed=layer*312+j*7+217;
            float ang=(j+.29f*signedR(seed)+.15f)*tau/count;
            V n=circle(ang),T=cross(Y,n);
            if(n.z>(layer==0?.84f:(layer==1?.71f:.66f)))continue;
            V p=n*(r+1.3f*signedR(seed+1));
            float h=signedR(seed+3)*9.2f;
            float half=.88f+1.79f*rnd(seed+2),width=.032f+.053f*rnd(seed+4);
            V center=p+Y*h;
            if(j%3!=2)g.rod(center+Y*(half+.06f),p+Y*20,.006f,VOIDMETAL,vc(.48),5);
            g.rod(center-Y*half,center+Y*half,width,LAMP,lerp(pale,gild,rnd(seed+6))*(2.5f+3*rnd(seed+5)),12);
            for(float s:{1.f,-1.f}){
                V v=center+Y*(half+.028f)*s;
                g.rod(v-Y*.039f,v+Y*.039f,width*1.24f,BRASS,vc(.49),12);
                g.rod(v+Y*(s*.034f),v+Y*(s*.14f),width*.79f,BLACKGLASS,vc(.67),12);
            }
            for(float k:{-1.f,1.f}){
                V v=center+T*(width+.026f)*k;
                g.rod(v-Y*half,v+Y*half,.009f,MIRROR,pale*.6f,5);
            }
        }
    }
}
inline void hallPillars(Mesh& g){
    for(int j=0;j<73;j++){
        float a=(j+.12f)*tau/73;V n=circle(a),T=cross(Y,n);
        float h=9+12*rnd(j+962),r=39.4f+4*signedR(j+726);
        V P=n*r+Y*(signedR(j+879)*6);
        float width=.17f+.29f*rnd(j+473);
        if(n.z>.57f)continue;
        g.box(P,T*width,Y*h,n*.46f,VOIDMETAL,vc(.13+.13*rnd(j+977)));
        if(j%4==0)g.rod(P-n*.47f-Y*h,P-n*.47f+Y*h,.018f,BRASS,vc(.33),5);
    }
}
inline void stairs(Mesh& g,float spin,float shift,float spread,float fold,float b,float intensity=0,int which=0,float wind=1,float gap=100){
    const int steps=80;
    float pitch=8.7f;
    int low=which==-1?-62:-119,high=which==-1?63:120;
    for(int j=low;j<=high;j++){
        float phase=(j+shift)*tau/steps;
        float th=spin+phase*wind;
        float force=spread*(.77f+.24f*sinf(phase*3.f+1.78f));
        V n=circle(th),T=cross(Y,n);
        float height=phase/tau*pitch+force*(.67f*signedR(j+33));
        float r=5.54f+force*(.77f+.49f*signedR(j+41));
        float k=sin(phase*3.f+b*.121f);
        V center=n*r+Y*height;
        float tilt=fold*(.64f+1.4f*sq(k))+.41f*force*signedR(j+57);
        V a=rotate3(T,n,tilt),h=rotate3(Y,n,tilt);
        V z=rotate3(n,a,fold*(.43f*k)+force*.21f*signedR(j+11));
        h=norm(cross(z,a));
        float scale=1.f+fold*.29f;
        float bright=powf(max(0.f,cosf(phase*3.0f-b*PI*.25f)),11)*intensity;
        V tint=bone*(.63f+.12f*cosf(float(j)*.36f))*(.41f+.41f*intensity);
        if(which==1)tint=lerp(pale,ONE,.27f)*.49f;
        V dx=a*.166f,dy=h*.044f,dz=z*(.619f*scale);
        if(gap<99){
            float reveal=fade(.958f,.73f,cosf(th-gap));
            if(reveal<.18f)continue;
            dx*=reveal;dz*=reveal;
        }
        g.bevel(center,dx,dy,dz,.021f,which==2?BLACKGLASS:ENAMEL,tint,BRASS,gild*.21f,j);
        if(j%4==0||intensity>0){
            V mid=center+dy*1.035f-z*(.534f*scale);
            g.box(mid,a*.139f,h*.004f,z*.013f,bright>.14f?(j%2==0?ICE:FIRE):BRASS,vc(.41f+4.3f*bright));
        }
        if(bright>.14f)g.box(center-dz*1.004f,dx*.85f,dy*.43f,z*.004f,j%2==0?FIRE:ICE,vc(11*bright));
    }
}
inline void spire(Mesh& g,V origin,float radius,float length,int count,float t,float glow,float fracturing,float pitch=0){
    for(int j=0;j<count;j++){
        int id=137+j*13;
        float a=j*2.39996f+t*.31f;
        float r=radius*sqrtf((j+.5f)/count);
        V n=circle(a),T=cross(Y,n);
        float len=length*(.39f+.61f*rnd(id+1))*(1.f-.69f*r/radius);
        V p=origin+n*r+Y*(length*.21f*signedR(id));
        float kick=fracturing*sq(rnd(id+5));
        p+=kick*(n*(1.8f+2.7f*rnd(id+8))+Y*(signedR(id+9)*5.3f));
        float tilt=kick*(.37f+1.66f*signedR(id+4))+pitch*(r/radius);
        V dir=rotate3(Y,T,tilt),across=rotate3(n,T,tilt);
        float width=radius*(.044f+.142f*rnd(id+7));
        V tint=lerp(pale,gild,rnd(id+2));
        g.crystal(p,T*width,dir*len,across*width,(j%7==1?MIRROR:PRISM),tint,.12f*j,5);
        if(j%3==0){
            V pos=p+across*(width*.9f);
            g.rod(pos-dir*len*.99f,pos+dir*len*.99f,.011f+radius*.014f,LAMP,tint*(1.4f+glow*3.5f),5);
        }
    }
}
struct RibbonSpec {
    V p=ZERO;
    float size=1,stretch=1,turn=0,pitch=0,roll=0,unfurl=0,phase=0;
    float shine=1,shatter=0,variant=0;
    int count=5;
    Surface mat=MIRROR;
};
inline void knot(Mesh& g,const RibbonSpec &r){
    // Fold polished strips over offset, non-planar closed curves.
    // A changing Darboux frame carries the width and the two fine rolled seams.
    for(int k=0;k<r.count;k++){
        float index=(k+.5f)/r.count,mid=index-.5f;
        float alpha=k*2.399963f;
        float a0=r.phase*.52f+alpha;
        float sweep=tau*(.86f+.27f*cosf(k*31.4f+1.5f))*(1-.23f*r.shatter);
        auto orient=[&](V a){return rz(ry(rx(a,r.pitch),r.turn),r.roll);};
        auto point=[&](float t){
            float a=a0+sweep*t;
            float rad=(.753f+.132f*cosf(a*2+alpha+r.phase*.3f)+.073f*sinf(3*a-alpha));
            rad+=r.unfurl*(.31f+1.61f*sq(2*t-1)+.6f*sinf(a*2+alpha));
            rad+=r.shatter*(1.51f+.98f*sinf(alpha+.571f));
            float y=mid*1.83f+(t-.5f)*.83f+.216f*sinf(a*2.0f-alpha+r.phase*.34f);
            y+=r.unfurl*(sinf(a*1.0f+alpha)*.77f+mid*.31f);
            y+=r.shatter*(mid*2.f+.63f*cosf(alpha));
            V v=circle(a)*rad+Y*y*r.stretch;
            if(r.variant>0)v=rotate3(v,circle(alpha),r.variant*(.41f+mid*2.51f));
            return r.p+orient(v*r.size);
        };
        auto loft=[&](float t,float f){
            V center=point(t),axis=norm(point(t+.0004f)-point(t-.0004f));
            V out=norm(cross(axis,orient(Y))),up=norm(cross(out,axis));
            float angle=.48f+1.27f*sinf(t*tau*1.24f+alpha+r.phase*.5f)+.48f*cosf(t*4.29f+r.phase);
            float taper=powf(max(.00004f,sinf(PI*t)),.68f);
            float width=(.194f+.09f*sinf(6.5f*t+k*4.2f))*(1+.24f*r.unfurl);
            float b=(2*f-1);
            V span=up*cosf(angle)+out*sinf(angle);
            V bend=out*cosf(angle)-up*sinf(angle);
            V z=(span*(width*b)+bend*(.045f*b*b+.008f*cosf(b*PI)))*taper*r.size;
            return center+z;
        };
        auto tint=lerp(ONE,pale,.27f)*r.shine;
        g.patch(130,10,loft,r.mat,tint,true,k);
        for(int j=0;j<2;j++){
            g.tube(116,5,[&](float t){return loft(t,j==0?.006f:.994f);},.0068f*r.size,j?SILVER:BRASS,tint*(j?.65f:.73f));
        }
    }
}
inline void traces(Shot& q,V origin,float R,float theta,float tilt,float power,float spread,float orbit=0,int mode=0){
    Mesh& g=q.g;
    for(int k=0;k<2;k++){
        float dir=k?1.f:-1.f;
        float turn=theta*(k?1.f:-.932f)+k*PI;
        auto path=[&](float a){
            float r=R*(1+.065f*sinf(2*a+q.t*.68f+dir));
            V v=circle(a)*r;
            v.y+=R*spread*.071f*sinf(3*a+q.t*1.4f+dir);
            return origin+ry(rz(rx(v,.11f+dir*.21f),dir*tilt),orbit+dir*.1f);
        };
        Surface m=k?ICE:FIRE;V color=k?q.s.second.xyz:q.s.accent.xyz;
        float size=max(.17f,R/4);
        if(mode!=2){
            g.tube(320,5,[&](float t){return path(t*tau);},.010f*size,m,vc(1.52f*power));
        }
        V head=path(turn);
        float len=(1.32f+spread*.53f);
        g.tube(144,6,[&](float t){return path(turn-t*len*dir);},(.011f+.019f*spread)*size,m,vc(3.f*power),0,.033f);
        if(spread>.1f)for(int i=0;i<6;i++){
            float z=rnd(71+i);
            g.tube(64,4,[&](float t){
                float a=turn-t*len*dir*(.63f+z*.89f);
                return path(a)+circle(t*9.f+z*12.f)*spread*size*.13f*t+Y*sinf(14*t+i)*t*size*.083f*spread;
            },.007f*size,m,vc(power*1.76f),0,.01f);
        }
        g.sphere(head,size*(.051f+.055f*spread),LAMP,(color*.86f+ONE*.14f)*(power*6.7f),24,16);
        q.speck(head,size*.66f*power,color*1.25f,1);
        q.speck(head,size*.48f*power,color*5.f,0,.054f);
        for(int j=0;j<98;j++){
            float p=fract(rnd(j+457+k*191)-q.t*.32f);
            V P=path(turn-p*dir*len)+ball(j*43+3)*p*(.11f+.53f*spread)*size;
            q.speck(P,(.018f+.044f*rnd(j+17))*size,color*(1-p)*power*1.14f);
        }
    }
}
#include "Mercury.h"
inline void chamber(Shot& q,float move,float scale,float fold,float intensity,float spread,float angle=0){
    State &s=q.s;
    s.fog={.004,.005,.009,.010};s.air={.348,1,intensity,1.02};
    s.sun=pack(norm(V{-.27f,.89f,.21f}),1.11f);
    s.sunRGB={1,.934,.878,.66};s.center={0,0,0,.76};
    s.lens={13.4f,33,.174,.00274};
    s.shape.w=move*.41f;s.look={.08,.0007f,1.15,0};
    s.aim.w=.74;s.world.x=1.72f;
    float yaw=atan2f(s.eye.x,s.eye.z);
    q.instance("lanterns",trs(ZERO,1,yaw+angle+.176f*sinf(move*.73f)));
    q.instance("halls",trs(ZERO,1,yaw+.115f*sinf(move*.31f)));
    bool last=q.b>=704;
    bool interior=q.b>=112&&q.b<128;
    float rack=fade(112.f,128.f,q.b);
    stairs(q.g,move*.16f-.41f,-1.5f,spread,fold,q.b,intensity,0,1,interior?yaw:100.f);
    float theta=last?move*.74f:interior?yaw-.843f+1.541f*rack:-.86f+.381f*move;
    float swell=last?max(0.f,spread-.031f):0.f;
    float turns=last?.89f+move*.53f:move*.61f;
    float size=(interior?1.f:.947f)*scale;
    s.world.y=interior?.668f:(last?.54f:.741f);
    s.edits.w=interior?.477f:.374f;
    s.lens.z=interior?.124f:.134f;
    reliquary(q,size,theta,turns,.58f*swell,fold+.07f*intensity);
    if(interior){
        s.accent={1,.052f,.083f,1};
        s.second={.159f,.389f,1.f,1};
        traces(q,ZERO,3.67f,move*.964f,-.49f+.127f*sinf(move),.481f,.027f,.43f);
    }else{
        traces(q,ZERO,4.15f,move*1.38f,.4f+.077f*sinf(move),1.f+.29f*intensity,intensity,.24f*sinf(move*.7f));
    }
    floatDust(q,1330,12,.026f,1.61f);
}
