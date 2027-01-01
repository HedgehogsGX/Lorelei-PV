// Four cameras, one roll action. The camera hinges stay at their
// mathematical beat positions, including non-integer frame times.
#include "../Geometry.h"
#include "../Sequence.h"
#include "../StudyMesh.h"
constexpr int first=9201,last=10273;
constexpr int bounds[]={9201,9469,9737,10005,10273};
inline void stage(Shot&q,int take,float y){
    switch(take){
        case 0:meridian(q,min(15.99996f,y));break;
        case 1:meridian(q,16+min(16.f,y));break;
        case 2:passageOfTheSun(q,y);break;
        case 3:skyBridge(q,y);break;
    }
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    out=argv[1];fs::create_directories(out);
    Audio audio;Shot q;
    local=1;
    for(string tag:{"ecliptic","horizon","equator","sapphire","arch","rhine","card","hull","rose"}){
        Snapshot a(tag);Mesh g;makeAsset(tag,g);a.put(g);
    }
    Mesh pin;
    pin.sphere(ZERO,.031f,LAMP,ONE,12,8);
    pin.rod(-Y*.159f,ZERO,.009f,LAMP,ONE,8,0,.37f);
    Snapshot("point").put(pin);
    ofstream cam(out/"moves.txt"),actors(out/"actors.txt");
    cam<<setprecision(10);actors<<setprecision(10);
    Snapshot run("stream"),petals("iris");
    for(int i=0;i<4;i++){
        int b=544+16*i;
        int a=bounds[i],c=bounds[i+1];
        auto at=[&](double f,bool join,float y){
            local=float(f-first+1);
            q.start(float(f/60.),1920,1080,audio);
            if(join)q.b=float(b)+y;
            else y=q.b-float(b);
            stage(q,i,y);
            auto &s=q.s;
            V eye=toStage(s.eye.xyz),d=s.aim.xyz;
            auto voice=score::read(q);
            cam<<i<<' '<<local<<' '<<q.b<<' '<<eye.x<<' '<<eye.y<<' '<<eye.z<<' '
               <<PI*.5f+asinf(d.y)<<' '<<-atan2f(d.x,-d.z)<<' '<<-atan2f(-s.right.y,s.up.y)
               <<' '<<54.f*9.f/(32*s.eye.w)<<' '<<s.up.w<<' '<<s.lens.x
               <<' '<<voice.bass<<' '<<voice.accent<<' '<<voice.bright<<' '<<voice.run
               <<' '<<voice.air<<' '<<voice.turn<<' '<<voice.advance<<'\n';
            if(join)return;
            int j=0;
            for(auto &a:q.layout){
                if(a.tag=="arch"&&f!=bounds[i])continue;
                M t=a.inst.transform;
                actors<<a.tag<<' '<<i<<' '<<(a.tag=="arch"?j++:0)<<' '<<local;
                for(V v:{t.columns[3].xyz,t.columns[0].xyz,-t.columns[2].xyz,t.columns[1].xyz}){
                    V p=toStage(v);actors<<' '<<p.x<<' '<<p.y<<' '<<p.z;
                }
                actors<<'\n';
            }
            if(i==3&&((int(f)-a)%3==0||f==c-1)){
                Shot host;
                host.start(q.t,1920,1080,audio);
                float m=motion::cadence(drum::tempo(y,.764f),{{4,3.78,3.19,.22},{8.12,1.55,2.13,.17},{12.1,1.85,2.96,.193}});
                float speed=fade(6.97f,15.43f,m),pull=fade(11.427f,16.f,y);
                V goal={0,6.379f,-56.64f},target=s.eye.xyz+s.aim.xyz*s.up.w;
                current(host,lerp(target-X*.14f,goal,pull),q.t*3.67f+pull*4.991f,1.44f,2.02f-.81f*speed-.89f*pull,
                        14.47f,1.29f-.76f*speed-.39f*pull,1.31f-.741f*pull);
                run.put(host.g);host.g.clear();
                starDial(host,goal,X,Y,5.61f,-q.t*.73f+1.73f*sq(pull),q.b*.27f,.67f+.2f*q.kick+.11f*pull,20,0);
                petals.put(host.g);
            }
        };
        if(i>0)at(92.+b*3600./215.,true,0);
        for(int j=a;j<c;j++)at(j,false,0);
        if(i<3)at(92.+(b+16)*3600./215.,true,16);
    }
}

