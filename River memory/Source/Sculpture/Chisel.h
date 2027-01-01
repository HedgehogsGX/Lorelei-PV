#pragma once
// Implicit modelling tools for the Loreley. +x points to the viewer's right,
// +y is up and +z points out of the rock. All measurements are in scene units.
#include <simd/simd.h>
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <chrono>
#include <limits>
#include <dispatch/dispatch.h>
using namespace std;
using V=simd_float3;
using B=simd_float4;
using I=simd_uint3;
V all(float v){return {v,v,v};}
constexpr V X={1,0,0},Y={0,1,0},Z={0,0,1},O={0,0,0},unit={1,1,1};
constexpr float Pi=3.14159265f;
float sq(float x){return x*x;}
float sat(float v){return min(1.f,max(0.f,v));}
float sm(float a,float b,float x){float v=sat((x-a)/(b-a));return v*v*(3.f-2.f*v);}
float smin(float a,float b,float k){
    if(k<=0)return min(a,b);
    float x=max(k-fabsf(a-b),0.f);return min(a,b)-.25f*x*x/k;
}
float len(V a){return sqrtf(simd_dot(a,a));}
V norm(V a){return a/max(1.e-13f,len(a));}
V rx(V v,float a){float s=sinf(a),c=cosf(a);return V{v.x,c*v.y-s*v.z,s*v.y+c*v.z};}
V ry(V v,float a){float s=sinf(a),c=cosf(a);return V{c*v.x+s*v.z,v.y,c*v.z-s*v.x};}
V rz(V v,float a){float s=sinf(a),c=cosf(a);return V{c*v.x-s*v.y,s*v.x+c*v.y,v.z};}
template<typename T> T mix2(T a,T b,float u){return a+(b-a)*u;}
float bell(float x){return expf(-x*x);}
float mound(float x,float y,float w,float h){return expf(-sq(x/w)-sq(y/h));}
unsigned hash3(unsigned x){
    x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return x;
}
float random1(int s){return float(hash3(unsigned(s))>>8)/8388608.f-1.f;}
float n3(V p){
    V f=V{floorf(p.x),floorf(p.y),floorf(p.z)}; V r=p-f;r=r*r*(3.f-2.f*r);
    int k=int(f.x)+int(f.y)*1019+int(f.z)*70189;
    auto row=[&](int q){return mix2(random1(q),random1(q+1),r.x);};
    auto slice=[&](int q){return mix2(row(q),row(q+1019),r.y);};
    return mix2(slice(k),slice(k+70189),r.z);
}
float fb(V p){
    float w=.64f,v=0.f;
    for(int j=0;j<4;j++){v+=w*n3(p);p=ry(rx(p,.47f),.78f)*2.053f+V{15,6,23};w*=.48f;}
    return v;
}
template<typename T> T spline(T a,T b,T c,T d,float u){
    return b+.5f*u*((c-a)+u*((2.f*a-5.f*b+4.f*c-d)+u*(3.f*(b-c)+d-a)));
}
template<typename F> void parallel(int n,const F &fn){
    auto call=[](void* ptr,size_t i){(*static_cast<const F*>(ptr))(int(i));};
    dispatch_apply_f(n,dispatch_get_global_queue(QOS_CLASS_UTILITY,0),(void*)(&fn),call);
}
struct Axis:vector<float>{
    Axis(float a,initializer_list<pair<float,float>> steps,float pitch){
        push_back(a);
        for(auto [end,h]:steps){
            int n=ceilf((end-a)/(pitch*h));
            for(int i=1;i<=n;i++)push_back(a+(end-a)*i/n);
            a=end;
        }
    }
    int index(float x)const{return int(lower_bound(begin(),end(),x)-begin());}
};
struct Model{
    vector<V> p,n;
    vector<I> faces;
    vector<float> ao;
    void normals(){
        n.assign(p.size(),O);
        for(auto f:faces){
            V a=p[f.x],b=p[f.y],c=p[f.z];
            V u=simd_cross(b-a,c-a);u=u/sqrtf(max(1.e-13f,len(u)));
            for(int k=0;k<3;k++)n[f[k]]+=u;
        }
        for(auto&v:n)v=norm(v);
    }
    void relax(int passes,float start=.58f,float end=-.26f){
        vector<float>w(p.size(),0.f);vector<V>r(p.size(),O);
        for(auto f:faces)for(int j=0;j<3;j++)w[f[j]]+=2;
        for(float& v:w)v=1.f/max(v,1.f);
        for(int pass=0;pass<passes*2;pass++){
            fill(r.begin(),r.end(),O);
            for(auto f:faces)for(int j=0;j<3;j++)r[f[j]]+=p[f[(j+1)%3]]+p[f[(j+2)%3]];
            for(size_t j=0;j<p.size();j++)p[j]+=(r[j]*w[j]-p[j])*(pass%2?end:start);
        }
    }
    // The folds in the hair have seen more exposure than the incisions in
    // the face. Relax just these crests, keeping their natural variations.
    void softenLocks(){
        vector<float> w(p.size(),0.f),mix(p.size(),0.f);vector<V> sum(p.size(),O);
        vector<I> keep;
        for(int i=0;i<p.size();i++){
            V q=p[i];mix[i]=sm(-.55f,-1.031f,q.x)*sm(-2.613f,-1.589f,q.y);
        }
        for(auto f:faces){
            if(mix[f.x]+mix[f.y]+mix[f.z]==0)continue;
            keep.push_back(f);
            for(int j=0;j<3;j++)w[f[j]]+=2;
        }
        vector<int> local;
        for(int i=0;i<p.size();i++)if(mix[i]>.0001f&&w[i]>0)local.push_back(i);
        for(int k=0;k<11;k++){
            for(int i:local)sum[i]=O;
            for(auto f:keep)for(int j=0;j<3;j++)sum[f[j]]+=p[f[(j+1)%3]]+p[f[(j+2)%3]];
            for(int i:local)p[i]+=(sum[i]/w[i]-p[i])*(.62f*mix[i]);
        }
    }
    void save(string path){
        FILE*f=fopen(path.c_str(),"wb");
        if(!f){perror(path.c_str());exit(1);}
        unsigned size[2]={(unsigned)p.size(),(unsigned)faces.size()};fwrite(size,4,2,f);
        for(size_t j=0;j<p.size();j++){
            float d[7]={p[j].x,p[j].y,p[j].z,n[j].x,n[j].y,n[j].z,ao[j]};
            fwrite(d,4,7,f);
        }
        for(auto f3:faces)fwrite(&f3,4,3,f);fclose(f);
        printf("Saved %s  ·  %u vertices, %u triangles\n",path.c_str(),size[0],size[1]);
    }
};
struct Grid {
    Axis x,y,z;
    int nx,ny,nz,plane;
    vector<float>d;
    // Nonuniform sampling resolves the eyelids, nostrils, lips and fingertips.
    Grid(float pitch):
      x(-5.9f,{{-2.5f,.069f},{-1.31f,.026f},{-.61f,.012f},{-.362f,.0067f},{.362f,.00524f},{.61f,.0067f},{1.43f,.016f},{2.7f,.027f},{5.9f,.069f}},pitch),
      y(-18.6f,{{-9.11f,.071f},{-5.972f,.035f},{-4.29f,.011f},{-1.31f,.024f},{-.817f,.013f},{-.512f,.0067f},{.169f,.00519f},{.621f,.0067f},{1.43f,.016f}},pitch),
      z(-4.21f,{{-1.21f,.065f},{.421f,.021f},{.606f,.0069f},{1.001f,.00519f},{1.16f,.0069f},{2.79f,.023f},{4.12f,.013f},{6.6f,.047f}},pitch),
      nx(x.size()),ny(y.size()),nz(z.size()),plane(nx*nz),d(plane*ny,50.f){
        fprintf(stderr,"Sampling %d × %d × %d, %.0f MB\n",nx,ny,nz,d.size()*4.e-6);
    }
    template<typename Fn>void box(V low,V high,Fn brush){
        int a=x.index(low.x),b=x.index(high.x),c=y.index(low.y),e=y.index(high.y),g=z.index(low.z),h=z.index(high.z);
        if(a>=b||c>=e||g>=h)return;
        auto row=[&](int u){
            int j=u+c;
            for(int k=g;k<h;k++){
                float *buf=d.data()+j*plane+k*nx;
                for(int i=a;i<b;i++)brush(V{x[i],y[j],z[k]},buf[i]);
            }
        };
        if((e-c)*(h-g)*(b-a)>930000)parallel(e-c,row);
        else for(int u=0;u<e-c;u++)row(u);
    }
    void ball(V p,V axes,float soft,V angles=O,bool cut=false,float power=2.f){
        auto turn=[&](V v){return rz(ry(rx(v,angles.x),angles.y),angles.z);};
        V dim=simd_abs(turn(X)*axes.x)+simd_abs(turn(Y)*axes.y)+simd_abs(turn(Z)*axes.z)+all(soft+.094f);
        V ax=turn(X)/axes.x,ay=turn(Y)/axes.y,az=turn(Z)/axes.z;
        float h=simd_reduce_min(axes);
        box(p-dim,p+dim,[&](V q,float& raw){
            V v=q-p;
            V u={simd_dot(v,ax),simd_dot(v,ay),simd_dot(v,az)};
            float val;
            if(power==2)val=len(u);
            else if(power==4)val=sqrtf(len(u*u));
            else val=powf(powf(fabsf(u.x),power)+powf(fabsf(u.y),power)+powf(fabsf(u.z),power),1.f/power);
            float f=(val-1.f)*h;
            raw=cut?-smin(-raw,f,soft):smin(raw,f,soft);
        });
    }
    // Drag a varying ellipsoidal tool along a C1 continuous, tapered path.
    struct Pt{float x,y,z,r;};
    void stroke(initializer_list<Pt> controls,float soft,V ratios=unit,bool cut=false,int sub=5){
        vector<B> q;
        for(auto p:controls)q.push_back(B{p.x,p.y,p.z,p.r});
        stroke(q,soft,ratios,cut,sub);
    }
    void stroke(const vector<B>& knots,float soft,V ratios=unit,bool cut=false,int sub=5){
        if(knots.size()<2)return;
        V low=all(1e6f),high=-low;
        vector<B> seq;
        for(int i=0;i<int(knots.size())-1;i++){
            B a=knots[max(0,i-1)],b=knots[i],c=knots[i+1],e=knots[min(int(knots.size()-1),i+2)];
            int k=knots.size()==2?1:sub;
            for(int j=0;j<k;j++)seq.push_back(spline(a,b,c,e,float(j)/k));
        }
        seq.push_back(knots.back());
        for(B b:seq){
            V dim=ratios*max(b.w,0.f)+all(.068f+soft);
            low=simd_min(low,b.xyz-dim);high=simd_max(high,b.xyz+dim);
        }
        int x0=x.index(low.x),x1=x.index(high.x),y0=y.index(low.y),y1=y.index(high.y),z0=z.index(low.z),z1=z.index(high.z);
        int width=x1-x0,slab=width*(z1-z0);
        if(slab<=0||y0>=y1)return;
        vector<float> scratch((y1-y0)*slab,1e6f);
        V inv=unit/ratios;
        float scale=simd_reduce_min(ratios);
        for(size_t m=1;m<seq.size();m++){
            B a=seq[m-1],b=seq[m];
            V dim=ratios*max(a.w,b.w)+all(.066f+soft);
            low=simd_min(a.xyz,b.xyz)-dim;high=simd_max(a.xyz,b.xyz)+dim;
            V path=(b.xyz-a.xyz)*inv,origin=a.xyz;
            float l2=simd_dot(path,path),delta=b.w-a.w,il=1.f/max(l2,1.e-10f);
            float slope=delta/sqrtf(max(1.e-10f,l2-delta*delta));
            int u0=max(x0,x.index(low.x)),u1=min(x1,x.index(high.x)),v0=max(y0,y.index(low.y)),v1=min(y1,y.index(high.y)),w0=max(z0,z.index(low.z)),w1=min(z1,z.index(high.z));
            auto write=[&](int j){
                j+=v0;
                for(int k=w0;k<w1;k++){
                    float *p=scratch.data()+(j-y0)*slab+(k-z0)*width;
                    for(int i=u0;i<u1;i++){
                        V v=(V{x[i],y[j],z[k]}-origin)*inv;
                        float t=simd_dot(v,path)*il;
                        t=sat(t+slope*sqrtf(max(0.f,simd_dot(v,v)*il-t*t)));
                        float value=(len(v-path*t)-a.w-t*delta)*scale;
                        p[i-x0]=min(p[i-x0],value);
                    }
                }
            };
            if((u1-u0)*(v1-v0)*(w1-w0)>360000)parallel(v1-v0,write);
            else for(int j=0;j<v1-v0;j++)write(j);
        }
        auto merge=[&](int j){
            j+=y0;
            for(int k=z0;k<z1;k++){
                float *p=scratch.data()+(j-y0)*slab+(k-z0)*width;
                float *v=d.data()+j*plane+k*nx;
                for(int i=x0;i<x1;i++)v[i]=cut?-smin(-v[i],p[i-x0],soft):smin(v[i],p[i-x0],soft);
            }
        };
        if(scratch.size()>520000)parallel(y1-y0,merge);else for(int j=0;j<y1-y0;j++)merge(j);
    }
    void extract(Model& model){
        // Dual grid with one representative per intersected cell. Each signed
        // transition owns the four surrounding faces, even across pitch changes.
        vector<unsigned> id(plane*2,0);
        int o[3]={1,plane,nx};
        int offset[8]={0,1,plane,plane+1,nx,nx+1,nx+plane,nx+plane+1};
        for(int j=0;j<ny-1;j++)for(int k=0;k<nz-1;k++)for(int i=0;i<nx-1;i++){
            int index=i+j*plane+k*nx;
            float *v=d.data()+index;
            int mask=0;
            for(int a=0;a<8;a++)mask|=(v[offset[a]]<0)<<a;
            if(!mask||mask==255)continue;
            V p=O;int count=0;
            for(int a=0;a<7;a++)for(int b=0;b<3;b++){
                int e=1<<b;if(a&e)continue;
                if(((mask>>a)^(mask>>(a+e)))&1){
                    float f=v[offset[a]],g=v[offset[a]+o[b]];
                    V q={float(a&1),float((a>>1)&1),float((a>>2)&1)};
                    q[b]=f/(f-g);p+=q;count++;
                }
            }
            p=V{x[i],y[j],z[k]}+V{x[i+1]-x[i],y[j+1]-y[j],z[k+1]-z[k]}*(p/(float)count);
            int idx=index%(2*plane);
            unsigned a=model.p.size();id[idx]=a;model.p.push_back(p);
            for(int b=0;b<3;b++){
                if(!((mask^(mask>>(1<<b)))&1))continue;
                if(!i||!j||!k)continue;
                int s=o[(b+1)%3],t=o[(b+2)%3];
                if(!(mask&1))swap(s,t);
                unsigned b1=id[(idx+2*plane-s)%(2*plane)],b2=id[(idx+2*plane-s-t)%(2*plane)],b3=id[(idx+2*plane-t)%(2*plane)];
                model.faces.push_back(I{a,b1,b2});model.faces.push_back(I{a,b2,b3});
            }
        }
        fprintf(stderr,"Surface net extracted: %zu triangles\n",model.faces.size());
    }
};
