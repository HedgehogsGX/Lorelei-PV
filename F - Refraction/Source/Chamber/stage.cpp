// The three live camera moves and the animated components of the silver spire.
// Run from Source so compose() can read Music.f32. This export needs no GPU.
#include "../Geometry.h"
#include "../Sequence.h"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
namespace fs=std::filesystem;
enum Part { SILVER_FOLDS, SHAFT, VINES, RED, BLUE, FLUTES, SPARKS, TOTAL_PARTS };
enum Coat { METAL, CORE, SIDE, FOLIAGE, SCARLET, LAPIS, SUN, STAR, LIGHT, FRAME, TREAD, TRIM, WALL, GLOW, BLACK, POLLEN };
int group(const Vertex &v,bool pastStair){
    if(v.mat==RHODIUM)return v.attribute>24?FLUTES:(v.attribute==13.f && v.c.x<.9f?SPARKS:SILVER_FOLDS);
    if(v.mat==QUARTZ)return SHAFT;
    if(v.mat==VERDIGRIS)return VINES;
    if(v.mat==FLUTE)return FLUTES;
    if(!pastStair)return -1;
    if(v.mat==FIRE)return RED;
    if(v.mat==ICE)return BLUE;
    if(v.mat==LAMP)return v.c.x>v.c.z?RED:BLUE;
    return -1;
}
int finish(const Vertex& v){
    switch(v.mat){
        case RHODIUM:return v.attribute>24?FRAME:METAL;
        case QUARTZ:return v.c.y>.51f?SIDE:CORE;
        case VERDIGRIS:return FOLIAGE;
        case FLUTE:return v.attribute==-1?BLACK:v.attribute==-2?FRAME:LIGHT;
        case FIRE:return SCARLET;
        case ICE:return LAPIS;
        case LAMP:return max(v.c.x,v.c.z)>6.f?(v.c.x>v.c.z?SUN:STAR):GLOW;
        case DUST:return POLLEN;
        case ENAMEL:return TREAD;
        case BRASS:return TRIM;
        case VOIDMETAL:return WALL;
        default:return FRAME;
    }
}
template<class T>void writeBlock(ostream&out,const T* p,size_t count){
    out.write(reinterpret_cast<const char*>(p),count*sizeof(*p));
    if(!out)throw runtime_error("Could not write the mesh");
}
class Take {
    fs::path path;
    ofstream out;
    vector<unsigned> elements;
    unsigned vertices=0,keys=0;
public:
    void write(const fs::path &file,const Mesh&mesh,uint32_t frame,bool colouredHead=false){
        if(!mesh.v.size())return;
        if(!out.is_open()){
            path=file;
            out.open(path,ios::binary);
            vertices=mesh.v.size();elements=mesh.i;
            uint32_t info[]={vertices,uint32_t(elements.size()/3)};
            writeBlock(out,info,2);
            for(const Vertex&v:mesh.v){
                int f=finish(v);
                if(colouredHead&&v.mat==LAMP)f=v.c.x>v.c.z?SUN:STAR;
                float meta[]={v.c.x,v.c.y,v.c.z,v.uv.x,v.uv.y,float(f),v.attribute};
                writeBlock(out,meta,7);
            }
            writeBlock(out,elements.data(),elements.size());
        }else if(vertices!=mesh.v.size()||elements!=mesh.i){
            throw runtime_error("Shape key topology changed for "+file.string());
        }
        vector<array<float,3>> xyz;xyz.reserve(vertices);
        for(const Vertex&v:mesh.v)xyz.push_back({v.p.x,-v.p.z,v.p.y});
        writeBlock(out,&frame,1);writeBlock(out,xyz.data(),xyz.size());
        ++keys;
    }
    ~Take(){
        if(keys)printf("  %-22s  %6u points  %3u samples\n",path.filename().c_str(),vertices,keys);
    }
};
// Give the floating grains real volume in Cycles. Sample the same drift
// field without camera culling, so they survive a change of viewpoint.
void dustField(Mesh& target,float t,bool close){
    Shot sample;
    sample.t=t;
    sample.camera(Z*61.f,ZERO,53,0);
    if(close)floatDust(sample,417,6.36f,.0157f,.947f,4481);
    else floatDust(sample,1330,12,.026f,1.61f);
    const auto& v=sample.dots.v;
    for(size_t i=0;i<v.size();i+=4){
        V center=(v[i].p+v[i+2].p)*.5f;
        float radius=length(v[i+1].p-v[i].p)*.321f*sqrtf(v[i].c.y);
        V c=norm(v[i].c);
        unsigned base=target.v.size();
        for(V d:{X,Z,-X,-Z,Y,-Y})target.vert(center+d*radius,d,c,DUST);
        for(int j=0;j<4;j++){
            auto a=base+j,b=base+((j+1)%4);
            target.tri(b,a,base+4);target.tri(a,b,base+5);
        }
    }
}
int main(int argc,char**argv){
    if(argc!=2){fprintf(stderr,"Expected output folder\n");return 2;}
    fs::path root=argv[1];fs::create_directories(root);
    ofstream table(root/"Cameras.txt");table<<setprecision(10);
    auto print=[&](V v){table<<" "<<v.x<<" "<<-v.z<<" "<<v.y;};
    Audio sound;Shot q;
    for(const string&id:{"halls","lanterns"}){
        Mesh g;makeAsset(id,g);Take t;t.write(root/(id+".dat"),g,1);
    }
    const char *parts[]={"Silver","Quartz","Ivy","Red","Blue","Lamp","Dust"};
    Take center[3];
    const int cuts[]={1700,1867,2001,2068};
    // The two trails fade in at different rates. Both are dark on frame
    // one, so separate each full-strength colour profile from its envelope.
    Shot lit;
    lit.start(secAt(100),1920,1080,sound);lit.kick=0;
    doubleOrbit(lit,4.f,0.f,false);
    vector<V> profiles[2];
    for(const auto& v:lit.g.v)if(v.mat==FIRE||v.mat==ICE)
        profiles[v.mat==ICE].push_back(v.c/1.041f);
    // The rotor carries all three components together. Save its exact rigid
    // movement so that key interpolation is local to the deformations.
    for(int shot=0;shot<3;shot++){
        int first=cuts[shot],length=cuts[shot+1]-first;
        string prefix=to_string(shot)+"-";
        Take tracks[TOTAL_PARTS];
        Take stairsData,atmosphere;
        if(shot!=1){
            Mesh stair;
            stairs(stair,0,-1.5f,0,0,chamberPhase(beatAt(first/60.f)));
            stairsData.write(root/(prefix+"Steps.dat"),stair,first-cuts[0]+1);
        }
        for(int k=0;k<length;k++){
            int frame=first+k,local=frame-cuts[0]+1;
            q.start(frame/60.f,1920,1080,sound);compose(q);
            const auto&s=q.s;
            if(s.world.w!=6||q.b<96||q.b>=118||(q.b<106?0:q.b<114?1:2)!=shot)return 3;
            float lamps=0,pillars=0;
            for(const auto& a:q.layout){
                V v=a.inst.transform.columns[2].xyz;
                float yaw=atan2f(v.x,v.z);
                if(a.tag=="lanterns")lamps=yaw;
                if(a.tag=="halls")pillars=yaw;
            }
            float spin=chamberSpin(chamberPhase(q.b));
            float envelope[]={1,1};
            if(shot==0){
                bool seen[]={false,false};
                for(const auto& v:q.g.v){
                    if(v.mat!=FIRE&&v.mat!=ICE)continue;
                    int j=v.mat==ICE;
                    if(!seen[j])envelope[j]=v.c.x;
                    seen[j]=true;
                }
            }
            table<<frame<<" "<<shot<<" "<<s.eye.w<<" "<<s.up.w<<" "<<s.lens.x;
            print(s.right.xyz);print(s.up.xyz);print(-s.aim.xyz);print(s.eye.xyz);
            table<<" "<<s.water.y<<" "<<s.water.z<<" "<<lamps<<" "<<pillars<<" "<<spin;
            table<<" "<<s.fx.y<<" "<<s.aim.w<<" "<<s.edits.w
                 <<" "<<envelope[0]<<" "<<envelope[1]<<"\n";
            bool anchor=(k==0||k==length-1||k==length/2||frame==1767||frame==1934);
            if(anchor||k%12==0){
                Mesh motes;
                dustField(motes,secAt(chamberPhase(q.b)),shot==1);
                atmosphere.write(root/(prefix+"Grains.dat"),motes,local);
            }
            bool capture[]={anchor||k%8==0,anchor||k%12==0,anchor||k%24==0,
                            anchor||k%3==0,anchor||k%3==0,k==0,anchor||k%12==0};
            if(!anchor&&k%3&&k%8)continue;
            bool after=false;
            const auto &src=q.g;
            Mesh part[TOTAL_PARTS];
            vector<int> route(src.v.size(),-1);vector<unsigned> remap(src.v.size());
            for(size_t v=0;v<src.v.size();++v){
                Vertex p=src.v[v];
                if(p.mat==QUARTZ)after=true;
                int j=group(p,after);
                if(j<0||!capture[j])continue;
                if(j<3)p.p=ry(p.p,-s.water.y)/s.water.z;
                if(shot==0&&k==0&&(p.mat==FIRE||p.mat==ICE)){
                    p.c=profiles[p.mat==ICE].at(part[j].v.size());
                }
                route[v]=j;remap[v]=part[j].v.size();
                part[j].v.push_back(p);
            }
            for(unsigned id:src.i)if(route[id]>=0)part[route[id]].i.push_back(remap[id]);
            for(int j=0;j<TOTAL_PARTS;j++)if(capture[j]){
                if(j<3)center[j].write(root/(string(parts[j])+".dat"),part[j],local);
                else tracks[j].write(root/(prefix+parts[j]+".dat"),part[j],local,j==RED||j==BLUE);
            }
        }
    }
    return table?0:4;
}
