#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <simd/simd.h>
#include <cstdio>
#include <algorithm>
#include <vector>
#include <cmath>
#include <chrono>
using namespace std;
using RGB=simd_float3;
struct Cue {RGB mean,sigma,side,sky;};
struct Input {Cue src,dst;simd_float4 timing;simd_float4 hit; RGB local[15],target[15];};
struct Patch {float c[15][3];};
struct Table {float c[4][3];};
template<class T> void load(const char* file,vector<T>& data){
    FILE* f=fopen(file,"rb");
    if(!f || fread(data.data(),sizeof(T),data.size(),f)!=data.size()){
        fprintf(stderr,"Missing or incomplete %s\n",file);exit(1);
    }
    fclose(f);
}
static Cue meter(const unsigned char* data,int w,int h,int f){
    int a=10,b=140;
    if(f>=2468&&f<2670)a=43,b=137;
    else if(f>=5354)a=17,b=125;
    // A grid of small area samples. Match the area scale used for the
    // reference. In particular do not let the lamp cores set the contrast.
    RGB mean={},ms={},lr={},tb={};int n=0,step=max(1,w/960);
    for(int y=a;y<b;y+=2){
        int iy=min(h-1-step,(2*y+1)*h/360);
        for(int x=10;x<310;x+=2){
            int ix=min(w-1-step,(2*x+1)*w/640);
            int my=iy,mx=ix;
            if(f>=6086&&f<6138){
                float edge=clamp((f/60.f-101.91f)/.33f,0.f,1.f);
                float mag=.997f-.19f*edge*edge*(3.f-2.f*edge);
                mx=clamp(int((.5f-fabsf((ix+.5f)/w-.5f)*mag)*w),0,w-1-step);
                my=clamp(int((.246f+fabsf((iy+.5f)/h-.5f)*1.46f*mag)*h),0,h-1-step);
            }
            const auto* p=data+4*(my*w+mx);
            auto pixel=[&](int i){return RGB{float(p[i]),float(p[i+1]),float(p[i+2])};};
            RGB rgb=(pixel(0)+pixel(4*step)+pixel(4*w*step)+pixel(4*(w+1)*step))*(1.f/1020);
            mean+=rgb;ms+=rgb*rgb;lr+=x<160?-rgb:rgb;tb+=(y<(a+b)/2)?rgb:-rgb;++n;
        }
    }
    mean/=float(n);
    return {mean,simd::sqrt(simd::max(ms/float(n)-mean*mean,RGB{.000009f,.000009f,.000009f})),lr*(2.f/n),tb*(2.f/n)};
}
static void fillZones(Input& u,const unsigned char* data,int w,int h,int f,const vector<Patch>& chart){
    // Coarse exposure readings. Skip the lower third graphics on the reprise.
    int top=f>=2468 && f<2670?42:3;
    int end=f>=2468 && f<2670?138:(f>=5354?123:(f<3208?141:177));
    int band=(end-top)/3;
    int a=f/2,b=min(a+1,3299);
    float phase=0;
    if(f%2){
        float delta=0;
        for(int k=0;k<15;k++)for(int j=0;j<3;j++)
            delta+=fabsf(chart[a].c[k][j]-chart[b].c[k][j]);
        if(delta<4.9f)phase=.5f;
    }
    for(int k=0;k<15;k++){
        RGB col={}; int n=0;
        int x0=(k%5)*64,y0=top+(k/5)*band;
        for(int y=y0+1;y<y0+band;y+=2){
            int iy=min(h-1,(2*y+1)*h/360);
            for(int x=x0+1;x<x0+64;x+=2){
                int ix=min(w-1,(2*x+1)*w/640);
                const auto* v=data+4*(iy*w+ix);
                col+=RGB{float(v[0]),float(v[1]),float(v[2])};++n;
            }
        }
        u.local[k]=col/(255.f*n);
        for(int j=0;j<3;j++)u.target[k][j]=chart[a].c[k][j]*(1.f-phase)+chart[b].c[k][j]*phase;
    }
}
static Cue reference(const vector<Table>& light,int f){
    int a=f/2,b=min(a+1,3299);
    float w=f%2?.5f:0.f;
    for(int k=0;k<3;k++)if(abs(light[b].c[0][k]-light[a].c[0][k])>.24f)w=0.f;
    auto v=[&](int i){
        RGB out={};for(int k=0;k<3;k++)out[k]=(1-w)*light[a].c[i][k]+w*light[b].c[i][k];return out;
    };
    return {v(0),v(1),v(2),v(3)};
}
int main(int argc,char**argv){@autoreleasepool{
    if(argc<5){fprintf(stderr,"develop WIDTH HEIGHT FIRST COUNT [FRAME ...]\n");return 1;}
    const int w=atoi(argv[1]),h=atoi(argv[2]),first=atoi(argv[3]),count=atoi(argv[4]);
    if(argc>5&&argc!=5+count)return 2;
    vector<Table> light(3300);
    vector<Patch> zones(3300); load("Zones.f32",zones);
    vector<float> music(6600*32);
    vector<unsigned char> card(384*64);
    load("Lighting.f32",light);load("Music.f32",music);load("Call.gray",card);
    auto device=MTLCreateSystemDefaultDevice();
    if(!device){fprintf(stderr,"No Metal device\n");return 2;}
    auto queue=[device newCommandQueue];NSError *error=nil;
    auto source=[NSString stringWithContentsOfFile:@"Develop.metal" encoding:NSUTF8StringEncoding error:&error];
    auto lib=[device newLibraryWithSource:source options:nil error:&error];
    if(!lib){fprintf(stderr,"%s\n",[[error localizedDescription] UTF8String]);return 3;}
    auto fn=[lib newFunctionWithName:@"develop"];
    auto pipeline=[device newComputePipelineStateWithFunction:fn error:&error];
    if(!pipeline){fprintf(stderr,"%s\n",[[error localizedDescription] UTF8String]);return 4;}
    auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:w height:h mipmapped:YES];
    desc.storageMode=MTLStorageModeShared;desc.usage=MTLTextureUsageShaderRead;
    constexpr int depth=3;
    id<MTLTexture> plates[depth],prints[depth];
    id<MTLCommandBuffer> pending[depth]={};
    for(int i=0;i<depth;i++)plates[i]=[device newTextureWithDescriptor:desc];
    desc.mipmapLevelCount=1;desc.usage=MTLTextureUsageShaderWrite;
    for(int i=0;i<depth;i++)prints[i]=[device newTextureWithDescriptor:desc];
    auto text=[device newBufferWithBytes:card.data() length:card.size() options:MTLResourceStorageModeShared];
    vector<unsigned char> bytes(w*h*4);
    auto begin=chrono::steady_clock::now();
    auto region=MTLRegionMake2D(0,0,w,h);
    for(int i=0;i<count+depth;++i)@autoreleasepool{
        int index=i%depth;
        auto input=plates[index],out=prints[index];
        if(i>=depth){
            auto submitted=pending[index];
            [submitted waitUntilCompleted];
            if(submitted.status==MTLCommandBufferStatusError){NSLog(@"%@",submitted.error);return 6;}
            [out getBytes:bytes.data() bytesPerRow:w*4 fromRegion:region mipmapLevel:0];
            if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())return 7;
            int n=i-depth+1;
            if(n%240==1||n==count)fprintf(stderr,"%d/%d  •  %.1f fps\n",n,count,n/chrono::duration<double>(chrono::steady_clock::now()-begin).count());
        }
        if(i>=count)continue;
        const int f=argc>5?atoi(argv[5+i]):first+i;
        if(f<0||f>=6600)return 5;
        if(fread(bytes.data(),1,bytes.size(),stdin)!=bytes.size()){fprintf(stderr,"Short input at %d\n",f);return 5;}
        Input u={};
        if(f<6422){u.src=meter(bytes.data(),w,h,f);u.dst=reference(light,f);fillZones(u,bytes.data(),w,h,f,zones);}
        u.timing={(float)f,f/60.f,(float)w,(float)h};
        const float *m=music.data()+32*f;
        u.hit={m[0],m[1],m[6],m[7]};
        [input replaceRegion:region mipmapLevel:0 withBytes:bytes.data() bytesPerRow:w*4];
        auto cmd=[queue commandBuffer];
        auto blit=[cmd blitCommandEncoder];
        [blit generateMipmapsForTexture:input];[blit endEncoding];
        auto enc=[cmd computeCommandEncoder];
        [enc setComputePipelineState:pipeline];[enc setTexture:input atIndex:0];[enc setTexture:out atIndex:1];
        [enc setBytes:&u length:sizeof(u) atIndex:0];[enc setBuffer:text offset:0 atIndex:1];
        [enc dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(16,16,1)];
        [enc endEncoding];[cmd commit];pending[index]=cmd;
    }
    return 0;
}}
