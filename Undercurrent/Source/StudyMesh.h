#pragma once
// Common 3D Blender study interchange. Audio time and coordinates are in film units.
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <filesystem>
using namespace std;
namespace fs=std::filesystem;
fs::path out;
float local;
template<class T>void scalar(ofstream &s,T x){s.write((const char*)&x,sizeof(x));}
V toStage(V p){return {p.x,-p.z,p.y};}
void xyz(ofstream&f,V p){float a[]={p.x,-p.z,p.y};f.write((const char*)a,12);}
struct Snapshot {
    string name;
    unsigned nv=0,nt=0;
    ofstream frames;
    explicit Snapshot(const string& tag):name(tag){}
    void put(const Mesh& g,int v=0,int i=0){
        unsigned n=g.v.size()-v,m=(g.i.size()-i)/3;
        if(!nv){
            nv=n;nt=m;
            ofstream f(out/(name+".geo"),ios::binary);
            scalar(f,n);scalar(f,m);
            for(size_t k=i;k<g.i.size();k++)scalar(f,unsigned(g.i[k]-v));
            for(size_t k=i;k<g.i.size();k+=3){
                auto &a=g.v[g.i[k]];
                scalar(f,a.mat);
                scalar(f,a.c.x);scalar(f,a.c.y);scalar(f,a.c.z);
            }
            frames.open(out/(name+".xyz"),ios::binary);
            cout<<name<<": "<<n<<" vertices, "<<m<<" triangles"<<endl;
        }
        if(n!=nv||m!=nt)throw runtime_error("Topology changed for "+name);
        scalar(frames,local);
        for(size_t k=v;k<g.v.size();k++)xyz(frames,g.v[k].p);
    }
};
