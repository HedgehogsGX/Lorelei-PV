#pragma once
#include "Stage.h"
#include <vector>
#include <cstdio>
#include <string>
#include <cstdlib>
#include <array>
#include <cmath>
#include <algorithm>
#include <map>
#include <utility>
using namespace std;
constexpr float PI=3.14159265358979323846f, tau=PI*2.f,rad=PI/180.f;
const V X={1,0,0},Y={0,1,0},Z={0,0,1},ZERO={0,0,0},ONE={1,1,1};
const V4 unit4={0,0,0,1};
inline V4 pack(V a,float b=0){return {a.x,a.y,a.z,b};}
inline V vc(float a){return {a,a,a};}
inline V cross(V a,V b){return simd_cross(a,b);}
inline float dot(V a,V b){return simd_dot(a,b);}
inline float length(V a){return simd_length(a);}
inline V norm(V a){float q=dot(a,a);return q<1e-16f?Y:a*(1.f/sqrtf(q));}
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float fract(float x){return x-floorf(x);}
inline float smooth(float q){q=sat(q);return q*q*(3-2*q);}
inline float fade(float x,float y,float p){return smooth((p-x)/(y-x));}
inline float ramp(float x,float y,float p){return sat((p-x)/(y-x));}
inline float easeOut(float t){return 1-powf(1-sat(t),3);}
inline float lerp(float a,float b,float t){return a+(b-a)*t;}
inline V lerp(V a,V b,float t){return a+(b-a)*t;}
inline V4 lerp(V4 a,V4 b,float t){return a+(b-a)*t;}
inline V circle(float a){return {sinf(a),0,cosf(a)};}
inline V upright(float a){return {cosf(a),sinf(a),0};}
inline float sq(float a){return a*a;}
inline int imod(int a,int b){return (a%b+b)%b;}
inline unsigned hash32(unsigned x){
    x^=x>>16; x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return x;
}
inline float rnd(int n){return float(hash32((unsigned)n)>>8)/16777216.f;}
inline float signedR(int n){return 2*rnd(n)-1;}
inline V ball(int n){float y=signedR(n+7397);return circle(rnd(n)*tau)*sqrtf(max(0.f,1-y*y))+y*Y;}
inline float noise(float q){return lerp(signedR(int(floorf(q))),signedR(int(floorf(q))+1),smooth(fract(q)));}
inline float noise2(float x,float y){
    int i=floorf(x),j=floorf(y),k=i+1523*j;
    float a=smooth(fract(x)),b=smooth(fract(y));
    return lerp(lerp(signedR(k),signedR(k+1),a),lerp(signedR(k+1523),signedR(k+1524),a),b);
}
inline float fbm(float x,float y,int layers=5){
    float t=0,amp=.55f;
    while(layers--){t+=amp*noise2(x,y);float q=1.65f*x+1.22f*y;x=1.24f*x-1.64f*y+75.42f;y=q;amp*=.52f;}return t;
}
inline V rotate3(V v,V axis,float a){float c=cosf(a),s=sinf(a);return v*c+cross(axis,v)*s+axis*dot(axis,v)*(1-c);}
inline V rx(V v,float a){float s=sinf(a),c=cosf(a);return V{v.x,c*v.y-s*v.z,s*v.y+c*v.z};}
inline V ry(V v,float a){float s=sinf(a),c=cosf(a);return V{c*v.x+s*v.z,v.y,c*v.z-s*v.x};}
inline V rz(V v,float a){float s=sinf(a),c=cosf(a);return V{c*v.x-s*v.y,s*v.x+c*v.y,v.z};}
inline M matrix4(V u,V v,V w,V o){return M{pack(u),pack(v),pack(w),pack(o,1)};}
const M Identity=matrix4(X,Y,Z,ZERO);
inline M trs(V c,float scale=1,float h=0,float r=0,float z=0){
    auto f=[=](V v){return ry(rx(rz(v,z),r),h)*scale;};return matrix4(f(X),f(Y),f(Z),c);
}
inline V applyP(const M&m,V p){return (m.columns[0]*p.x+m.columns[1]*p.y+m.columns[2]*p.z+m.columns[3]).xyz;}
inline V applyD(const M&m,V p){return (m.columns[0]*p.x+m.columns[1]*p.y+m.columns[2]*p.z).xyz;}
struct Mesh {
    vector<Vertex> v;
    vector<unsigned> i;
    void clear(){v.clear();i.clear();}
    unsigned vert(V p,V n,V c,Surface m,V2 uv={0,0},float a=0){
        v.push_back({p,n,c,uv,(unsigned)m,a});return v.size()-1;
    }
    void tri(unsigned a,unsigned b,unsigned c){i.insert(i.end(),{a,b,c});}
    void quad(unsigned a,unsigned b,unsigned c,unsigned d){i.insert(i.end(),{a,b,c,a,c,d});}
    void face(V a,V b,V c,V d,V n,Surface m,V color,float x=1,float y=1,float phase=0){
        unsigned l=vert(a,n,color,m,{0,0},phase);vert(b,n,color,m,{x,0},phase);
        vert(c,n,color,m,{x,y},phase);vert(d,n,color,m,{0,y},phase);quad(l,l+1,l+2,l+3);
    }
    void box(V p,V u,V b,V w,Surface mat,V c=ONE,float f=0){
        auto side=[&](V a,V d,V n){
            V t=p+n;face(t-a-d,t+a-d,t+a+d,t-a+d,norm(n),mat,c,length(a)*2,length(d)*2,f);
            t=p-n; face(t+a-d,t-a-d,t-a+d,t+a+d,-norm(n),mat,c,length(a)*2,length(d)*2,f);
        };
        side(u,b,w); side(b,w,u); side(w,u,b);
    }
    // Solid steps and plinths cut from chamfered metal with a separate edge finish.
    void bevel(V p,V u,V h,V w,float r,Surface mat,V c,Surface rim=BRASS,V edge=ONE,float phase=0){
        V b[3]={u,h,w},d[3]={norm(u),norm(h),norm(w)};
        for(int j=0;j<3;j++){
            int k=(j+1)%3,l=(j+2)%3;
            for(float s:{-1.f,1.f}){
                V t=p+b[j]*s,a=b[k]-d[k]*r,z=(b[l]-d[l]*r)*s;
                face(t-a-z,t+a-z,t+a+z,t-a+z,s*d[j],mat,c,2*length(a),2*length(z),phase);
                for(float g:{-1.f,1.f}){
                    V A=t+g*(b[k]-d[k]*r),B=p+(b[j]-d[j]*r)*s+b[k]*g;
                    V e=(b[l]-d[l]*r)*(s*g);
                    face(A-e,B-e,B+e,A+e,norm(d[j]*s+d[k]*g),rim,edge,r,2*length(e),phase);
                }
            }
        }
        for(int k=0;k<8;k++){
            V a=(k&1)?X:-X;float s=a.x,t=(k&2)?1:-1,g=(k&4)?1:-1;
            V corner=p+u*s+h*t+w*g,dx=d[0]*(r*s),dy=d[1]*(r*t),dz=d[2]*(r*g),n=norm(dx+dy+dz);
            unsigned j=vert(corner-dy-dz,n,edge,rim);vert(corner-dx-dz,n,edge,rim);vert(corner-dx-dy,n,edge,rim);tri(j,j+1,j+2);
        }
    }
    void link(unsigned first,int cols,int rows){
        for(int j=0;j<rows;j++)for(int k=0;k<cols;k++){unsigned l=first+j*(cols+1)+k;quad(l,l+1,l+cols+2,l+cols+1);}
    }
    template<class Fun>void patch(int nx,int ny,Fun fn,Surface m,V c=ONE,bool calc=true,float attr=0){
        unsigned start=v.size();
        for(int j=0;j<=ny;j++)for(int k=0;k<=nx;k++){
            float x=float(k)/nx,y=float(j)/ny;vert(fn(x,y),ZERO,c,m,{x,y},attr);
        }
        if(calc)for(int j=0;j<=ny;j++)for(int k=0;k<=nx;k++){
            unsigned l=start+j*(nx+1)+k;
            V a=v[l+(k<nx)].p-v[l-(k>0)].p,b=v[l+(j<ny)*(nx+1)].p-v[l-(j>0)*(nx+1)].p;
            v[l].n=norm(cross(a,b));
        }
        link(start,nx,ny);
    }
    template<class Fun>void tube(int seg,int sides,Fun fn,float radius,Surface m,V c=ONE,float phase=0,float taper=1){
        unsigned start=v.size();
        V p=fn(0),prev=p,R=Z;
        for(int k=0;k<=seg;k++){
            float t=float(k)/seg;V next=k==seg?p:fn(float(k+1)/seg);
            V axis=norm(next-prev);
            if(abs(dot(axis,R))>.995f)R=abs(axis.x)<.8f?X:Y;
            V U=norm(cross(axis,R));R=cross(U,axis);
            float width=radius*lerp(1.f,taper,t);
            for(int j=0;j<=sides;j++){
                float q=float(j)/sides,a=q*tau;V n=R*cosf(a)+U*sinf(a);
                vert(p+n*width,n,c,m,{q,t},phase);
            }
            prev=p;p=next;
        }
        link(start,sides,seg);
    }
    void rod(V a,V b,float r,Surface m,V color=ONE,int n=8,float ph=0,float taper=1){
        tube(1,n,[=](float t){return lerp(a,b,t);},r,m,color,ph,taper);
    }
    void ring(V p,V a,V b,float r,Surface m,V c=ONE,int seg=144,int sides=6,float offset=0,float span=tau,float f=0){
        tube(seg,sides,[=](float t){float angle=t*span+offset;return p+cosf(angle)*a+sinf(angle)*b;},r,m,c,f);
    }
    void ellipsoid(V p,V a,V b,V d,Surface m,V c,int lons=20,int lats=12,float ph=0){
        unsigned first=v.size();
        for(int j=0;j<=lats;j++)for(int k=0;k<=lons;k++){
            float u=float(k)/lons,t=float(j)/lats;
            V z=circle(tau*u)*sinf(t*PI)-Y*cosf(t*PI);
            V q=p+a*z.x+b*z.y+d*z.z;
            V n=norm(a*(z.x/dot(a,a))+b*(z.y/dot(b,b))+d*(z.z/dot(d,d)));
            vert(q,n,c,m,{u,t},ph);
        }
        link(first,lons,lats);
    }
    void sphere(V p,float r,Surface m,V c,int lons=24,int lats=16,float ph=0){ellipsoid(p,X*r,Y*r,Z*r,m,c,lons,lats,ph);}
    void crystal(V p,V u,V h,V w,Surface m,V c,float ph=0,int seg=6){
        for(int k=0;k<seg;k++){
            float a=tau*k/seg,b=tau*(k+1)/seg;
            V A=u*cosf(a)+w*sinf(a),B=u*cosf(b)+w*sinf(b),n=norm(A+B);
            V s=p-h*.69f,t=p+h*.61f;
            face(s+A,s+B,t+B,t+A,n,m,c,1,1,ph);
            for(int j=0;j<2;j++){
                V f=j?t:s,end=j?p+h:p-h;
                V r=norm(cross(B-A,end-f-A));if(dot(r,n)<0)r=-r;
                unsigned l=vert(f+A,r,c,m,{0,0},ph);vert(f+B,r,c,m,{1,0},ph);vert(end,r,c,m,{.5,1},ph);tri(l,l+1,l+2);
            }
        }
    }
};
struct Audio {
    vector<array<V4,2>> data;
    Audio(){
        auto f=fopen("Music.f32","rb");if(!f){perror("Music.f32");exit(3);}
        fseek(f,0,SEEK_END);data.resize(ftell(f)/32);rewind(f);fread(data.data(),32,data.size(),f);fclose(f);
    }
    void set(State& u,float t){
        float q=max(0.f,min(t*240,(float)data.size()-1.01f));auto a=data[(int)q],b=data[(int)q+1];
        u.music=lerp(a[0],b[0],fract(q));u.song=lerp(a[1],b[1],fract(q));
    }
};
// All sampling is on the F master. t is local set time for the existing
// rigs and simulations. The score downbeat at 96 is the end of the bells.
constexpr float FirstDownbeat=44.587f, SceneOffset=FirstDownbeat-(92.f/60+96.f*60/215);
inline float scoreBeat(float second){return 96.f+(second-FirstDownbeat)*(215.f/60);}
inline float scoreTime(float beat){return FirstDownbeat+(beat-96.f)*(60.f/215);}
struct Shot {
    float clockF;
    State s={};
    Mesh g,dots;
    bool movingShadows=true;
    struct Draw{string tag; Instance inst; bool casts;};
    vector<Draw> layout,nearby;
    void foreground(string tag,M transform){
        nearby.push_back({tag,{transform,{0,0,0,-1}},false});
    }
    float t,b,p,kick,impact,e,bar;
    void instance(string tag,M transform=Identity,V4 info=unit4,bool shadow=true){
        layout.push_back({tag,{transform,info},shadow});
    }
    void start(float seconds,int w,int h,Audio& a){
        layout.clear();nearby.clear();g.clear();dots.clear();s={};movingShadows=true;
        clockF=seconds;t=seconds-SceneOffset;b=scoreBeat(seconds);
        a.set(s,seconds);
        kick=s.music.x;impact=s.music.y;e=s.song.z;
        p=expf(-fract(b)*5);bar=expf(-fract(b/4)*11);
        s.frame={(float)w,(float)h,t,b};s.eye={0,0,7,.38};s.right={1,0,0,float(w)/h};
        s.up={0,1,0,7};s.aim={0,0,-1,1};
        s.sun=pack(norm(V{.66f,1,.3f}),2);s.sunRGB={1,.92,.8,.6};
        s.lens={9,28,.17f,.0013f};s.look={0,.006f,1,0};
        s.shape={0,0,0,0};s.shadow={0,0,0,0};
        s.fx={0,0,1,0};s.air={.85f,1,0,1};
        s.accent={1,.075,.078,1};s.second={.12,.38,1,1};
        s.center={0,0,0,1};s.world={1,0,1,0};
        s.fog={.07,.083,.115,.014};
    }
    // Preserve the original tilt on the skiff, the single eye match
    // and the coda. Faster sections share one horizon across their cuts.
    float bank(float angle) const {
        if (b>=160 && b<384) return angle*.52f;
        if (b>=408 && b<480) return angle*.63f;
        if (b>=520 && b<720) return angle*(.52f+.48f*fade(716,720,b));
        return angle;
    }
    void camera(V pos,V target,float fov,float roll=0,float focus=-1){
        V d=norm(target-pos);
        V u=norm(cross(d,abs(d.y)>.9999?Z:Y));
        u=rotate3(u,d,bank(roll));V v=cross(u,d);
        s.eye=pack(pos,tanf(fov*rad*.5f));s.aim.xyz=d;s.right.xyz=u;
        s.up=pack(v,focus>0?focus:length(pos-target));
    }
    void speck(V pos,float r,V c,float shape=0,float stretch=1,float angle=0){
        V a=s.right.xyz*r,up=s.up.xyz*r;
        V x=a*cosf(angle)+up*sinf(angle),y=(up*cosf(angle)-a*sinf(angle))*stretch;
        dots.face(pos-x-y,pos+x-y,pos+x+y,pos-x+y,-s.aim.xyz,DUST,c,1,1,shape);
    }
};
