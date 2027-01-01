// Compile from gestures.py to add the local observation points.
#include "Geometry.h"
namespace recorder {
    float first,second,whorl[3];int count;
    void capture(float a,float b){first=a;second=b;count++;}
}
#include "Sequence.h"
int main(int argc,char**argv){
    if(argc!=4)return 2;
    Shot q;Audio track;
    int id=atoi(argv[1]),lo=atoi(argv[2]),hi=atoi(argv[3]);
    for(int i=lo;i<hi;i++){
        q.start(i/60.f,1920,1080,track);
        recorder::count=0;recorder::whorl[0]=recorder::whorl[2]=-1.f;
        switch(id){
            case 0:volley::window(q);break;
            case 1:
                blossoming(q,q.b-488.f);
                if(recorder::whorl[0]<0||recorder::whorl[2]<0)return 3;
                recorder::capture(recorder::whorl[0],recorder::whorl[2]);break;
            case 2:meridian(q,q.b-544.f);break;
            case 3:{
                auto v=score::read(q);
                recorder::capture(max(v.accent,.41f*v.bright),score::torsion(q));
                break;
            }
            case 4:{
                auto v=aperture::hear(q);
                recorder::capture(max(v.low,v.high),v.coil);
                break;
            }
            default:return 4;
        }
        if(recorder::count!=1)return 5;
        printf("%.9g %.9g\n",recorder::first,recorder::second);
    }
    return 0;
}
