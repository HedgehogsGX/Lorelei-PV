#pragma once
#include <unordered_map>
namespace sanctuary {
// At a distance, merge subpixel triangles in local stone coordinates.
// Use smaller cells at the eyelids and fingers. Macro shots use the full cast.
inline void stone(Mesh& g){
    Mesh in;carving(in);
    unordered_map<long long,unsigned> dict;
    vector<int> mass;
    vector<unsigned> index(in.v.size());
    for(unsigned j=0;j<in.v.size();++j){
        auto a=in.v[j];V p=a.p;
        int band=p.y> -1.22f?0:p.y < -6.34f?3:p.y< -4.f&&p.z>2.f?1:2;
        float f=band==0?46:band==1?32:band==2?20:12;
        long long key=band;for(float x:{p.x,p.y,p.z})key=key*4096+2048+int(roundf(x*f));
        auto it=dict.try_emplace(key,g.v.size());
        unsigned k=it.first->second;index[j]=k;
        if(it.second){g.v.push_back(a);mass.push_back(1);}
        else{
            auto& w=g.v[k];w.p+=a.p;w.n+=a.n;w.attribute+=a.attribute;mass[k]++;
        }
    }
    for(unsigned j=0;j<g.v.size();++j){
        auto& a=g.v[j];a.p/=float(mass[j]);a.n=norm(a.n);a.attribute/=float(mass[j]);
    }
    for(unsigned j=0;j<in.i.size();j+=3){
        auto a=index[in.i[j]],b=index[in.i[j+1]],c=index[in.i[j+2]];
        if(a!=b&&a!=c&&b!=c)g.tri(a,b,c);
    }
}
inline void walls(Mesh& g){
    for(int i=0;i<93;i++){
        float a=tau*(i+.26f)/93;
        V d=circle(a),x=cross(Y,d);
        int k=31+i*71;
        V column=d*(40.f+5.2f*rnd(k));
        float h=14+24*rnd(k+1);
        float r=.18f+.87f*sq(rnd(k+2));
        g.rod(column-Y*2,column+Y*h,r,TUBE,vc(.24f+.36f*rnd(k+3)),16);
        if(i%4==1){
            V at=column-d*r;
            g.rod(at,at+Y*h,.021f,LAMP,V{.16,.176,.23},5);
        }
        if(i%7==2)g.rod(column-Y*2+x*r,column+Y*(h+1)+x*r,.024f,BRASS,gild*.326f,5);
    }
    // A narrow band of light admits the sky between the roof ribs.
    for(int j=0;j<64;j++){
        V d=circle(tau*j/64.f),u=cross(Y,d);
        g.box(Y*29+d*8.27f,d*3.23f,Y*.081f,u*.273f,LAMP,lerp(gild,bone,rnd(j+113))*1.41f);
        g.box(Y*29+d*15.64f,d*3.97f,Y*.191f,u*.57f,VOIDMETAL,vc(.276f));
    }
    g.ring(Y*28.92f,X*4.79f,Z*4.79f,.062f,SILVER,pale*.641f);
    g.ring(Y*29.06f,X*4.51f,Z*4.51f,.013f,LAMP,gild*2.821f);
}
inline void island(Shot&q,float green,bool close){
    q.instance(close?"cast":"stone",trs(Y*10.18f,.583f,-.069f));
    for(int j=0;j<24;j++){
        int k=j*143+3721;
        float a=tau*j/24.f;
        V p=circle(a)*(2.57f+.81f*rnd(k+4))+Y*(.741f+1.08f*rnd(k+2));
        q.instance("summer",trs(p,green*(.536f+.49f*rnd(k+8)),a+1.79f*rnd(k+1),.247f*signedR(k+7),.29f*signedR(k+3)),unit4,false);
    }
    for(int j=0;j<11;j++){
        float u=j/10.f;
        V v={-2.02f+1.13f*u+.17f*sinf(j*4.9f),2.06f+7.17f*u,.74f-1.38f*u};
        q.instance("summer",trs(v,(.421f+.203f*rnd(j+535))*green,j*.73f,-.291f,.141f),unit4,false);
    }
    q.g.rod(-Y*.74f,Y*.65f,3.96f,TUBE,vc(.147f),114);
    q.g.rod(Y*.652f,Y*.762f,4.01f,SILVER,vc(.118f),114);
    q.g.ring(Y*.689f,X*4.015f,Z*4.015f,.0124f,LAMP,pale*.741f,208);
    q.movingShadows=false;
}
// Angles are unwrapped. The stair turns behind the sitter, crosses above
// the prism and continues up into the aperture.
inline V stairPoint(float j,float open,float turn=0){
    float a=-.917f-j*tau/62.f+turn;
    float r=8.88f+.813f*sinf(.078f*j)+open*(.93f+1.71f*rnd((int)j+713));
    return circle(a)*r+Y*(.062f+j*.267f+open*.31f*signedR((int)j+744));
}
struct Sound {
    float bass,high,drive,open,light;
    float rim[8]={};
    Sound(const Shot& q,bool still){
        float b=q.b;
        auto window=aperture::hear(q);
        auto last=score::read(q);
        bass=max(q.kick,last.bass);
        high=max(q.impact*.81f,max(window.high,max(last.accent,last.bright)));
        drive=sat(.68f*q.e+.32f*q.s.song.y);
        open=.41f*motion::arch(b,211,222,237)+.76f*motion::arch(b,346,364,381)
             +.776f*motion::arch(b,580,603,633)+1.42f*motion::arch(b,669,689,719);
        if(still)open*=.22f;
        light=.51f*bass+.29f*high+.20f*q.s.music.z;
        for(int i=0;i<8;i++){
            int n=(i+int(floorf(b*2.f)))%8;
            rim[i]=max(window.edge[i],(n==0||n==1?high:.18f*high));
        }
    }
};
inline void flight(Shot&q,const Sound& v,float spin,float wave,float mode){
    float b=q.b;
    for(int j=0;j<110;++j){
        int k=j+317;
        V p=stairPoint(j,v.open,spin);
        V n=norm(p-Y*p.y),a=cross(Y,n);
        float h=powf(.5f+.5f*cosf(.305f*j-.785398f*b),8.f);
        float l=v.rim[j%8]*.68f;
        float glow=(.354f+.86f*h+.53f*l)*(.82f+.18f*sinf(j*.71f));
        float tilt=wave*(.017f+.051f*h)*sinf(b*.4f-.16f*j)+v.open*signedR(k)*.92f;
        V x=rotate3(a,n,tilt),y=rotate3(Y,n,tilt);
        V A=.308f*x,H=.062f*y,D=n*(1.31f-.18f*cosf(j*.17f));
        p+=Y*(wave*(.114f*h+.031f*l));
        q.g.bevel(p,A,H,D,.024f,SILVER,vc(.342f),BRASS,gild*.27f);
        q.g.box(p+H*1.024f,A*.988f,H*.017f,D*.983f,LAMP,lerp(bone,pale,mode)*glow);
        q.g.box(p+D+H*.43f,A*.98f,H*.39f,n*.004f,LAMP,gild*glow);
        q.g.box(p-D+H*.47f,A*.98f,H*.377f,n*.004f,LAMP,pale*(glow*.81f));
    }
}
inline void lamps(Shot&q,const Sound& v,float lift){
    // Translucent reed banks varying in height and distance. The envelope
    // travels along the banks after the line of the steps has lit.
    for(int j=0;j<43;j++){
        int k=j*163+401;
        float a=j*2.399963f+.03f*rnd(k);
        float r=17.1f+12.1f*rnd(k+1);
        V d=circle(a),u=cross(Y,d);
        if(d.z>.67f)continue;
        float len=1.3f+6.3f*sq(rnd(k+2));
        float y=1.14f+20.3f*rnd(k+4)+lift*(.35f+1.331f*rnd(k+70));
        V p=d*r+Y*y;
        float power=(.243f+.52f*rnd(k+3))*(1.f+2.34f*v.rim[j%8]);
        float width=.061f+.23f*rnd(k+6);
        q.g.rod(p,p+Y*len,width,TUBE,vc(.66f),14);
        q.g.rod(p+Y*len,p+Y*40,.008f,VOIDMETAL,vc(.311f),4);
        V edge=p-d*width;
        q.g.rod(edge,edge+Y*len,.022f+.021f*rnd(k+5),LAMP,lerp(pale,bone,rnd(k+7))*power,6);
        for(float h : {0.f,len}){
            q.g.ring(p+Y*h,d*width,u*width,.017f,SILVER,pale*.53f,20,4);
        }
    }
}
inline void stream(Shot&q,const Sound& v,float centre,float radius,float phase,float width,float lift=0){
    // The long arcs are the same two lights first seen at the staircase.
    // Trail samples are delayed along the orbit, with the short sparks
    // left in world space. The light heads can pass behind the stone.
    for(int j=0;j<2;j++){
        float sign=j?1.f:-1.f;
        V tint=j?q.s.second.xyz:q.s.accent.xyz;
        auto path=[&](float lag){
            float a=phase*sign*(j?1.f:.918f)+j*3.11f-lag*sign;
            float swing=.267f+.226f*sinf(phase*.329f+j);
            V n=rz(rx(circle(a)*radius,swing),sign*.431f);
            return n+Y*(centre+lift*cosf(a*.7f+.33f*phase));
        };
        float len=2.342f+1.81f*v.drive;
        q.g.tube(165,5,[&](float u){return path(u*len);},.0181f*width,j?ICE:FIRE,vc(1.73f+.51f*v.high),0,.032f);
        V p=path(0);
        seedLight(q,p,.058f*width,tint,1.21f+.24f*v.high);
        for(int i=0;i<164;i++){
            int k=37*i+673*j;
            float u=fract(rnd(k)-q.t*.216f);
            V pos=path(len*u)+ball(k+31)*(.026f+.29f*u)*width;
            q.speck(pos,(.013f+.067f*sq(rnd(k+117)))*width,tint*(1.85f+.84f*v.high)*(1.f-u));
        }
    }
}
inline void silk(Shot&q,float high,float yaw,float sweep,float radius,float amount,float t){
    // Fold the veil around the spiral, leaving the centre clear.
    auto field=[&](float u,float v){
        float w=2*v-1, a=yaw-u*sweep;
        float z=.28f*powf(fabsf(w),2.f);
        float ripple=.27f*sinf(23*u+3*w-1.5f*t)+.11f*sinf(51*u-4*w+.714f*t)+.08f*sinf(84*u+7*w-t);
        float twist=2.1f*a+.43f*t+.24f*sinf(5.3f*a-t);
        float span=powf(max(.0001f,sinf(PI*u)),.6f)*amount;
        float depth=(1.71f*w*cosf(twist)+ripple+z)*span;
        return circle(a)*(radius+1.5f*sinf(3.41f*u+.33f*t)+depth)
             +Y*(high+u*15.f+span*(w*1.83f*sinf(twist)+1.51f*ripple+.49f*cosf(a*2.431f+t)));
    };
    q.g.patch(146,28,field,VEIL,vc(.725f),true,.81f);
    for(float side:{0.f,1.f})q.g.tube(166,4,[&](float f){return field(f,side);},.0061f,SILVER,bone*.52f);
}
inline void air(Shot&q,Sound& v,float night=0){
    auto&s=q.s;
    s.sun=pack(norm(V{.419f,.782f,.427f}),2.38f+.371f*v.bass);
    s.sunRGB=pack(lerp(V{1,.917,.831},V{.46,.593,1},night),.392f);
    s.fog=pack(lerp(V{.005,.006,.011},V{.001,.007,.029},night),.0231f);
    s.air={.228f,.8f,.067f,.893f+.209f*v.light};
    s.accent={1,.073,.122,.971f};s.second={.137f,.343f,1,.82f};
    s.center={0,8.1f,0,.362f};
    s.shape.w=q.t*.113f;
    s.water={1,0,.29f+.16f*v.bass,.962f};
    s.shadow={0,5.81f,0,7.46f};
    s.world={2.83f,.033f+.061f*v.bass,1,16};
    s.lens={11.61f,37,.123f+.054f*v.high,.00129f+.00084f*v.bass};
    s.aim.w=.771f+.125f*v.light;
    s.look={.02f,.0014f,1.34f,0};
    s.edits.y=.025f+.116f*v.high;
}
}
