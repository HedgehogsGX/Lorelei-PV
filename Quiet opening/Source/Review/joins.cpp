// Resolve the boundary more finely than the integer 60 Hz picture grid.
// Provide exact dyadic score points on each side of a musical boundary.
#include "Geometry.h"
#include "Sequence.h"
int main(int argc,char**argv){
    Audio song;Shot q;
    for(int i=1;i<argc;i++){
        float boundary=atof(argv[i]);
        for(int j=-6;j<=6;j++){
            if(!j)continue;
            float beat=boundary+j/128.f;
            q.start(float(92./60.+double(beat)*60./215.),1920,1080,song);
            q.b=beat;q.s.frame.w=beat;
            q.bar=expf(-fract(q.b/4.f)*11.f);
            q.p=expf(-fract(q.b)*5.f);
            compose(q);
            auto &s=q.s;
            double roll=atan2(-double(s.right.y),double(s.up.y))*180./M_PI;
            double fov=atan(double(s.eye.w))*360./M_PI;
            printf("%.6g %.8g %.10g %.10g %.10g %.10g %.10g %.10g %.10g %.10g\n",
                boundary,beat-boundary,roll,fov,
                s.eye.x,s.eye.y,s.eye.z,s.aim.x,s.aim.y,s.aim.z);
        }
    }
}
