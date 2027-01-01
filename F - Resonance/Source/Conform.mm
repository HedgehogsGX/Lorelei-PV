#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <simd/simd.h>
#include <array>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <chrono>
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/avutil.h>
}
using namespace std;
constexpr int W=1920,H=1080,N=13370;
struct Cue {simd_float4 edit, light, optics;};
static void check(bool ok,const char* where){
    if(!ok){fprintf(stderr,"Conform failed at %s\n",where);exit(1);}
}
// Two adjacent pictures allow for a continuous shutter through a speed change.
// Seek only on discontinuities. Use presentation time even across B-frames.
struct Reader{
    AVFormatContext* file=nullptr;
    AVCodecContext* codec=nullptr;
    AVPacket* packet=av_packet_alloc();
    AVFrame *prev=av_frame_alloc(),*last=av_frame_alloc();
    int video=-1,pos=-1;
    AVRational scale{};
    static constexpr AVRational frame={1,60};
    void open(const char* name){
        check(avformat_open_input(&file,name,nullptr,nullptr)>=0,name);
        check(avformat_find_stream_info(file,nullptr)>=0,"tracks");
        const AVCodec* decoder=nullptr;
        video=av_find_best_stream(file,AVMEDIA_TYPE_VIDEO,-1,-1,&decoder,0);
        check(video>=0,"video");
        auto track=file->streams[video];
        scale=track->time_base;
        codec=avcodec_alloc_context3(decoder);
        check(avcodec_parameters_to_context(codec,track->codecpar)>=0,"params");
        codec->thread_count=3;
        check(avcodec_open2(codec,decoder,nullptr)>=0,"decoder");
    }
    void advance(){
        swap(prev,last); av_frame_unref(last);
        for(;;){
            int result=avcodec_receive_frame(codec,last);
            if(!result)break;
            check(result==AVERROR(EAGAIN),"end of source");
            int r;
            do{
                av_packet_unref(packet);r=av_read_frame(file,packet);
            }while(r>=0&&packet->stream_index!=video);
            check(avcodec_send_packet(codec,r<0?nullptr:packet)>=0,"video packet");
        }
        check(last->format==AV_PIX_FMT_YUV420P&&last->width==W&&last->height==H,"picture format");
        pos=int(av_rescale_q(last->best_effort_timestamp,scale,frame));
    }
    AVFrame* read(int i){
        if(pos==i)return last;
        if(i==pos-1&&prev->data[0]&&av_rescale_q(prev->best_effort_timestamp,scale,frame)==i)return prev;
        if(i<pos||i-pos>108){
            check(av_seek_frame(file,video,av_rescale_q(i,frame,scale),AVSEEK_FLAG_BACKWARD)>=0,"seek");
            avcodec_flush_buffers(codec);
            av_frame_unref(last);av_frame_unref(prev);pos=-1;
        }
        while(pos<i)advance();
        if(i!=pos)fprintf(stderr,"requested %d, found %d\n",i,pos);
        check(pos==i,"presentation time");
        return last;
    }
    ~Reader(){
        av_frame_free(&last);av_frame_free(&prev);av_packet_free(&packet);
        avcodec_free_context(&codec);avformat_close_input(&file);
    }
};
int main(int argc,char**argv){@autoreleasepool{
    if(argc<9){fprintf(stderr,"conform EDL refraction daylight bloom release river first last [stride]\n");return 1;}
    vector<Cue> cues(N);
    auto file=fopen(argv[1],"rb");check(file&&fread(cues.data(),sizeof(Cue),N,file)==N,"EDL");fclose(file);
    Reader reels[5];
    for(int k=0;k<5;k++)reels[k].open(argv[k+2]);
    int first=atoi(argv[7]),end=atoi(argv[8]),step=argc>9?atoi(argv[9]):1;
    check(0<=first&&first<end&&end<=N&&step>=1,"frame selection");
    int count=(end-first+step-1)/step;
    auto device=MTLCreateSystemDefaultDevice();check(device,"Metal");
    auto queue=[device newCommandQueue];NSError *err=nil;
    auto src=[NSString stringWithContentsOfFile:@"Light.metal" encoding:NSUTF8StringEncoding error:&err];
    auto lib=[device newLibraryWithSource:src options:nil error:&err];
    if(!lib){NSLog(@"%@",err);return 2;}
    auto pipeline=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"printFilm"] error:&err];
    if(!pipeline){NSLog(@"%@",err);return 2;}
    constexpr int D=3;
    id<MTLTexture> inputs[D][6];
    id<MTLBuffer> dst[D];
    id<MTLCommandBuffer> pending[D]={};
    for(int i=0;i<D;i++){
        for(int j=0;j<6;j++){
            int p=j%3?2:1;
            auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm width:W/p height:H/p mipmapped:j==0];
            desc.storageMode=MTLStorageModeShared;desc.usage=MTLTextureUsageShaderRead;
            inputs[i][j]=[device newTextureWithDescriptor:desc];
        }
        dst[i]=[device newBufferWithLength:W*H*3/2 options:MTLResourceStorageModeShared];
    }
    auto start=chrono::steady_clock::now();
    for(int k=0;k<count+D;k++)@autoreleasepool{
        int i=k%D;
        if(k>=D){
            auto sent=pending[i];[sent waitUntilCompleted];
            if(sent.status==MTLCommandBufferStatusError){NSLog(@"%@",sent.error);return 3;}
            check(fwrite(dst[i].contents,1,W*H*3/2,stdout)==W*H*3/2,"output");
            int done=k-D+1;
            if(done%480==1||done==count)fprintf(stderr,"%d/%d   %.1f fps\n",done,count,done/chrono::duration<double>(chrono::steady_clock::now()-start).count());
        }
        if(k>=count)continue;
        const Cue& u=cues[first+k*step];
        Reader& reader=reels[int(u.edit.x)];
        const int base=int(u.edit.y);
        bool blend=u.edit.y-base>.001f;
        for(int r=0;r<=int(blend);r++){
            auto pic=reader.read(base+r);
            for(int j=0;j<3;j++){
                int p=j?2:1;
                [inputs[i][r*3+j] replaceRegion:MTLRegionMake2D(0,0,W/p,H/p) mipmapLevel:0
                      withBytes:pic->data[j] bytesPerRow:pic->linesize[j]];
            }
        }
        auto cmd=[queue commandBuffer];
        if(u.light.x+u.light.y+u.light.z>.001f){
            auto blit=[cmd blitCommandEncoder];
            [blit generateMipmapsForTexture:inputs[i][0]];[blit endEncoding];
        }
        auto enc=[cmd computeCommandEncoder];
        [enc setComputePipelineState:pipeline];
        for(int j=0;j<6;j++)[enc setTexture:inputs[i][j] atIndex:j];
        [enc setBytes:&u length:sizeof(u) atIndex:0];
        [enc setBuffer:dst[i] offset:0 atIndex:1];
        [enc dispatchThreads:MTLSizeMake(W/2,H/2,1) threadsPerThreadgroup:MTLSizeMake(16,16,1)];
        [enc endEncoding];[cmd commit];pending[i]=cmd;
    }
    return 0;
}}
