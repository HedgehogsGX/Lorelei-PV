// Sample the camera state at frame centres without rendering images.
#include "Geometry.h"
#include "Sequence.h"
int main(int argc,char**argv){
    if(argc!=2)return 1;
    FILE*f=fopen(argv[1],"wb");if(!f)return 2;
    Shot q;Audio music;
    for(int i=0;i<12394;i++){
        q.start(i/60.f,1920,1080,music);
        compose(q);
        if(fwrite(&q.s,sizeof(State),1,f)!=1)return 3;
    }
    return fclose(f);
}

