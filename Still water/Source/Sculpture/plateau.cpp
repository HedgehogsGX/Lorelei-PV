// Export the four live camera setups and the shared foliage prototypes.
// The scene is read directly from the film. No GPU is required here.
#include "../Geometry.h"
#include "../Sequence.h"
#include <fstream>
#include <iomanip>
#include <filesystem>

namespace fs = std::filesystem;

void vec3(ostream& out, V a){
    out << ' ' << a.x << ' ' << a.y << ' ' << a.z;
}
void mesh(const fs::path &dir, const string &name){
    Mesh m;
    makeAsset(name,m);
    ofstream file(dir/(name+".dat"),ios::binary);
    auto elements=[&](const auto* data,size_t count){
        file.write((const char*)data,count*sizeof(*data));
    };
    uint32_t lengths[]={uint32_t(m.v.size()),uint32_t(m.i.size()/3)};
    elements(lengths,2);
    for(const Vertex& a:m.v){
        const float packed[]={a.p.x,a.p.y,a.p.z,a.c.x,a.c.y,a.c.z,
            a.mat==LEAF||a.mat==STEM?a.attribute:0.f,
            a.mat==LEAF?1.f:a.mat==PETAL?2.f:0.f,a.uv.x,a.uv.y};
        elements(packed,10);
    }
    elements(m.i.data(),m.i.size());
    if(!file||m.v.empty())exit(3);
    printf("%s  %u vertices  %u triangles\n",name.c_str(),lengths[0],lengths[1]);
}
int main(int argc,char**argv){
    if(argc!=2){fprintf(stderr,"Expected an output directory\n");return 1;}
    fs::path dir=argv[1];
    fs::create_directories(dir);
    Shot q;
    Audio music;
    ofstream cameras(dir/"Cameras.txt"), scene(dir/"Plateau.txt");
    cameras<<setprecision(9);scene<<setprecision(9);
    int last=-1;
    const vector<string> assets={"aspen","summer","summit","verge","blades"};
    for(int f=1164;f<1700;f++){
        q.start(f/60.f,1920,1080,music);
        compose(q);
        if(q.b<64||q.b>=96)return 2;
        const State& s=q.s;
        const int take=q.b<68?0:q.b<78?1:q.b<88?2:3;
        cameras<<f<<' '<<take<<' '<<2.f*atanf(s.eye.w)<<' '<<s.up.w<<' '<<s.lens.x;
        for(auto a:{s.right.xyz,s.up.xyz,-s.aim.xyz,s.eye.xyz,s.sun.xyz,s.sunRGB.xyz})vec3(cameras,a);
        cameras<<' '<<s.sun.w<<' '<<q.b<<' '<<s.shape.y<<' '<<s.shape.w
            <<' '<<s.fx.y<<' '<<s.fx.w<<' '<<s.aim.w<<'\n';
        if(take==last)continue;
        last=take;
        for(const auto* set:{&q.layout,&q.nearby})for(const auto&draw:*set){
            if(find(assets.begin(),assets.end(),draw.tag)==assets.end())continue;
            scene<<take<<' '<<draw.tag<<' '<<int(!draw.casts)<<' '<<int(set==&q.nearby);
            for(int j=0;j<4;++j)vec3(scene,draw.inst.transform.columns[j].xyz);
            scene<<'\n';
        }
    }
    if(!scene||!cameras)return 4;
    for(const auto&name:assets)mesh(dir,name);
    return 0;
}
