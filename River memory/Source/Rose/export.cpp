// The first drop has two real cameras. Compile in a temporary directory,
// with the four calls to the animated meshes instrumented in Excerpt.h.
#include "../Geometry.h"
#include "../Sequence.h"
#include "../StudyMesh.h"
constexpr int first=2772,cut=3307,endShot=3843;
int take=0;
bool recordGeometry=false;
float thetaNow,scaleNow;
Snapshot flower1("roseA"),flower2("roseB"),red1("trailA"),red2("trailB");
inline void collectDial(Shot&q,V o,V a,V y,float size,float turn,float phase,float open,int n,int tone=0,const aperture::Reply*sound=nullptr){
    thetaNow=turn;scaleNow=size;
    if(!recordGeometry)return;
    int j=q.g.v.size(),i=q.g.i.size();
    starDial(q,o,a,y,size,turn,phase,open,n,tone,sound);
    (take?flower2:flower1).put(q.g,j,i);
}
template<class... T> inline void collectTrails(Shot& q,T... a){
    if(!recordGeometry)return;
    int j=q.g.v.size(),i=q.g.i.size();
    traces(q,a...);
    red1.put(q.g,j,i);
}
template<class... T>inline void collectWake(Shot& q,T... a){
    if(!recordGeometry)return;
    int j=q.g.v.size(),i=q.g.i.size();
    current(q,a...);
    red2.put(q.g,j,i);
}
#include "Excerpt.h"
int main(int argc,char**argv){
    if(argc!=2)return 2;
    out=argv[1];fs::create_directories(out);
    Shot q;Audio song;
    for(const string name:{"rib","aisle","rose"}){
        Mesh g;makeAsset(name,g);Snapshot a(name);a.put(g);
    }
    for(int k:{0,1}){
        Shot p;corona(p,ZERO,X,Y,1.f,.184f,warmWhite,1,true,k);
        Snapshot gate(k?"aperture1":"aperture0");gate.put(p.g);
    }
    Shot ticks;
    for(int k=0;k<36;k++){
        V r=upright(tau*k/36.f),v=cross(Z,r);
        ticks.g.crystal(r*1.12f,v*.015f,r*.185f,Z*.037f,BRASS,ONE,k*.19f,5);
    }
    Snapshot teeth("teeth");teeth.put(ticks.g);
    Shot base;
    V feet=Z*2.43f;
    for(int j=0;j<3;++j){
        V c=feet+Y*(.02f+j*.125f);
        float r=2.06f-.19f*j;
        base.g.rod(c-Y*.067f,c+Y*.067f,r,VOIDMETAL,ONE,84);
        base.g.ring(c+Y*.047f,X*r,Z*r,.018f,BRASS,gild,96,6);
        base.g.ring(c-Y*.024f,X*r,Z*r,.009f,LAMP,warmWhite,96,6);
    }
    Snapshot well("well");well.put(base.g);
    ofstream csv(out/"moves.txt");
    csv<<setprecision(10);
    auto frame=[&](double f,float anchor,bool shapes){
        local=float(f-first+1);
        q.start(float(f/60.),1920,1080,song);
        if(anchor>0)q.b=anchor;
        recordGeometry=shapes;
        if(take)recording::aisleRun(q);else recording::window(q);
        auto &s=q.s;
        V pos=toStage(s.eye.xyz),d=s.aim.xyz;
        float bank=atan2f(-s.right.y,s.up.y);
        csv<<take<<' '<<local<<' '<<q.b<<' '<<pos.x<<' '<<pos.y<<' '<<pos.z
           <<' '<<PI*.5f+asinf(d.y)<<' '<<-atan2f(d.x,-d.z)<<' '<<-bank
           <<' '<<54.f*9.f/(32*s.eye.w)<<' '<<s.up.w<<' '<<s.lens.x
           <<' '<<thetaNow<<' '<<scaleNow<<' '<<q.kick<<' '<<q.impact<<'\n';
    };
    for(take=0;take<2;take++){
        int a=take?cut:first,b=take?endShot:cut;
        double atCut=92.+192.*3600./215.;
        if(take)frame(atCut,192,false);
        // Include the lead and release of every hinge. Notes in the two
        // fills can be only two frames apart at the timeline rate.
        for(int f=a;f<b;f++)frame(f,0,true);
        if(!take)frame(atCut,192,false);
    }
    return 0;
}
