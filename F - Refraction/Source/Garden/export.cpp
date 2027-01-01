// Read both sides of the garden cut from the same 3D takes as the film.
#include "../Geometry.h"
#include "../Sequence.h"
#include "../StudyMesh.h"
constexpr int first=8130,last=8398;
constexpr int bounds[]={first,8264,last};
int main(int argc,char **argv){
    if(argc!=2)return 2;
    out=argv[1];fs::create_directories(out);
    Audio audio;Shot q;
    ofstream cam(out/"moves.txt");
    cam<<setprecision(11);
    Snapshot outer("Outer"),middle("Middle"),inner("Inner"),core("Heart"),green("Leaves");
    for(int i=0;i<2;i++){
        auto pose=[&](double f,bool edge){
            local=float(f-first+1);
            q.start(float(f/60.),1920,1080,audio);
            if(edge)q.b=488;
            if(!i)inSunlight(q,q.b-480);
            else blossoming(q,q.b-488);
            auto&s=q.s;
            V p=toStage(s.eye.xyz),d=s.aim.xyz,l=toStage(s.sun.xyz);
            cam<<i<<' '<<local<<' '<<q.b<<' '<<p.x<<' '<<p.y<<' '<<p.z<<' '
               <<PI*.5f+asinf(d.y)<<' '<<-atan2f(d.x,-d.z)<<' '<<-atan2f(-s.right.y,s.up.y)
               <<' '<<54.f*9.f/(32*s.eye.w)<<' '<<s.up.w<<' '<<s.lens.x
               <<' '<<l.x<<' '<<l.y<<' '<<l.z<<' '<<s.sun.w<<'\n';
            if(edge||!i)return;
            // The first 15 patches are three sets of five petals. Separate
            // them here so the whorls can be re-timed in the Shape Editor.
            Mesh* sets[5];Mesh part[5];for(int k=0;k<5;k++)sets[k]=&part[k];
            vector<int>group(q.g.v.size(),-1),index(q.g.v.size());
            int whorl=0;
            for(size_t k=0;k<q.g.v.size();++k){
                auto& v=q.g.v[k];
                if(v.mat==PETAL)break; // the wind carries these through the background
                if(v.mat==LEAF)whorl=4;
                else if(v.mat==BLOSSOM)whorl=int(k)/(5*37*37);
                else if(whorl<4)whorl=3;
                if(whorl<0||whorl>4)throw runtime_error("Unexpected petal resolution");
                group[k]=whorl;
                auto& m=*sets[whorl];index[k]=int(m.v.size());m.v.push_back(v);
            }
            for(size_t k=0;k<q.g.i.size();k+=3){
                int a=q.g.i[k],b=q.g.i[k+1],c=q.g.i[k+2],j=group[a];
                if(j<0)continue;
                if(group[b]!=j||group[c]!=j)throw runtime_error("Petal topology changed");
                sets[j]->tri(index[a],index[b],index[c]);
            }
            outer.put(part[0]);middle.put(part[1]);inner.put(part[2]);
            core.put(part[3]);green.put(part[4]);
        };
        double join=92+488.*3600./215.;
        if(i)pose(join,true);
        for(int f=bounds[i];f<bounds[i+1];f++)pose(f,false);
        if(!i)pose(join,true);
    }
}

