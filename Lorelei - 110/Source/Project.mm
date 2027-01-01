// LORELEI • offline 3D cinematography on Apple Metal
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <ImageIO/ImageIO.h>
#import <CoreGraphics/CoreGraphics.h>
#include "Geometry.h"
#include "Sequence.h"
#include "Glass.h"
#include <chrono>
#include <unistd.h>
#include <sstream>
#include <fstream>
#include <filesystem>

using Tex=id<MTLTexture>;
using Buffer=id<MTLBuffer>;
using Cmd=id<MTLCommandBuffer>;
using RenderPS=id<MTLRenderPipelineState>;
using ComputePS=id<MTLComputePipelineState>;
using DepthState=id<MTLDepthStencilState>;
using Device=id<MTLDevice>;
using namespace std::chrono;
const auto RG=MTLPixelFormatRGBA16Float,DEP=MTLPixelFormatDepth32Float;
static void fail(string why){fprintf(stderr,"LORELEI: %s\n",why.c_str());exit(2);}
static string readText(string name){
    ifstream f(name);if(!f.good())fail("No "+name);
    ostringstream ss;ss<<f.rdbuf();return ss.str();
}
struct DrawBuffer {
    Buffer v=nil,idx=nil;
    int size=0;
    DrawBuffer()=default;
    DrawBuffer(Device dev,const Mesh&m){
        if(m.i.empty())return;
        v=[dev newBufferWithBytes:m.v.data() length:m.v.size()*sizeof(Vertex) options:MTLResourceStorageModeShared];
        idx=[dev newBufferWithBytes:m.i.data() length:m.i.size()*sizeof(unsigned) options:MTLResourceStorageModeShared];size=m.i.size();
    }
    struct Cluster {unsigned first,count; V center,halfSize;};
    vector<Cluster> bins;
    void group(const Mesh&m){
        // Keep the original triangles, but bin them by position. The extreme
        // close-ups of the eyes can omit the whole plinth and the back.
        map<int,vector<unsigned>> buckets;
        for(size_t i=0;i<m.i.size();i+=3){
            V p=m.v[m.i[i]].p;
            int y=floorf(p.y*(p.y>=-1.5f?4.f:1.33f));
            // Separate the upper and lower bands at the change in pitch.
            if(p.y<-1.5f)y-=10;
            int key=y*1000000+int(floorf(p.z*2.1f))*1000+int(floorf(p.x*2.1f));
            auto& b=buckets[key];
            b.insert(b.end(),{m.i[i],m.i[i+1],m.i[i+2]});
        }
        unsigned k=0;auto *d=static_cast<unsigned*>(idx.contents);
        for(const auto&kv:buckets){
            const auto& order=kv.second;
            V lo=vc(999),hi=-lo;
            for(unsigned j:order){
                V a=m.v[j].p;lo=simd_min(lo,a);hi=simd_max(hi,a);d[k++]=j;
            }
            unsigned n=order.size();
            bins.push_back({k-n,n,(lo+hi)*.5f,(hi-lo)*.5f+.001f});
        }
    }
    void cropped(id<MTLRenderCommandEncoder> enc,const Instance& ins,const State&s)const{
        if(!size)return;
        if(bins.empty()){draw(enc,ins);return;}
        M T=ins.transform;
        V r=s.right.xyz,u=s.up.xyz,f=s.aim.xyz,y=f*(s.eye.w*1.021f),x=y*s.right.w;
        V planes[5]={f,x+r,x-r,y+u,y-u};
        V normals[5],absNormals[5];float b[5];
        for(int k=0;k<5;k++){
            V n=planes[k];
            normals[k]=V{dot(n,T.columns[0].xyz),dot(n,T.columns[1].xyz),dot(n,T.columns[2].xyz)};
            b[k]=dot(n,T.columns[3].xyz-s.eye.xyz)+.0007f;
            absNormals[k]=simd_abs(normals[k]);
        }
        [enc setVertexBuffer:v offset:0 atIndex:0];
        [enc setVertexBytes:&ins length:sizeof(Instance) atIndex:2];
        unsigned start=0,len=0;
        auto send=[&](){
            if(len)[enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:len indexType:MTLIndexTypeUInt32 indexBuffer:idx indexBufferOffset:start*sizeof(unsigned)];
            len=0;
        };
        for(const auto&g:bins){
            bool visible=true;
            for(int k=0;k<5;k++){
                if(dot(normals[k],g.center)+b[k]+dot(absNormals[k],g.halfSize)<0.f){
                    visible=false;break;
                }
            }
            if(!visible)continue;
            if(g.first>start+len+768)send();
            if(!len)start=g.first;
            len=g.first+g.count-start;
        }
        send();
    }
    void draw(id<MTLRenderCommandEncoder> enc,const Instance&ins)const{
        if(!size)return;[enc setVertexBuffer:v offset:0 atIndex:0];
        [enc setVertexBytes:&ins length:sizeof(Instance) atIndex:2];
        [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:size indexType:MTLIndexTypeUInt32 indexBuffer:idx indexBufferOffset:0];
    }
};
struct Engine {
    string version=getenv("LORELEI_VERSION")?getenv("LORELEI_VERSION"):"A";
    Tex neutral;
    Device dev;
    id<MTLCommandQueue> queue;
    id<MTLLibrary> lib;
    RenderPS objects,sky,shadow,sprites;
    ComputePS accum,defocus,reduce,finish,diffuse,visual;
    State printState={};
    vector<array<float,glassprint::bands>> spectrum;
    bool exposed=false;
    DepthState nearer,writeAll,soft;
    map<string,DrawBuffer> bank;
    Tex boatman,credit,original;
    Tex maps[10],zmap,depth,scene,surf,linear,foreground,glow[6],dof,result,reflected,reflectZ,blank;
    Buffer staging;
    int w,h,sw,quality;
    bool fast=false;
    Shot shot;
    Audio song;
    Tex tex(int x,int y,MTLPixelFormat fmt,MTLTextureUsage use,bool mip=false,bool shared=false){
        auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:x height:y mipmapped:mip];
        d.usage=use;d.storageMode=shared?MTLStorageModeShared:MTLStorageModePrivate;
        Tex t=[dev newTextureWithDescriptor:d];if(!t)fail("GPU texture allocation");return t;
    }
    void mipmap(Tex t,Cmd cmd){
        auto enc=[cmd blitCommandEncoder];[enc generateMipmapsForTexture:t];[enc endEncoding];
    }
    Tex upload(void *p,int x,int y,int stride,MTLPixelFormat fmt,bool mip=true){
        Tex t=tex(x,y,fmt,MTLTextureUsageShaderRead,mip,true);
        [t replaceRegion:MTLRegionMake2D(0,0,x,y) mipmapLevel:0 withBytes:p bytesPerRow:x*stride];
        if(mip){auto cmd=[queue commandBuffer];mipmap(t,cmd);[cmd commit];[cmd waitUntilCompleted];}
        return t;
    }
    Tex bitmap(const char* name,bool gamma=true){
        auto url=[NSURL fileURLWithPath:[NSString stringWithUTF8String:name]];
        auto src=CGImageSourceCreateWithURL((__bridge CFURLRef)url,nil);if(!src)fail(name);
        auto pic=CGImageSourceCreateImageAtIndex(src,0,nil);int x=CGImageGetWidth(pic),y=CGImageGetHeight(pic);
        vector<unsigned> mem(x*y);
        auto cs=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        auto ctx=CGBitmapContextCreate(mem.data(),x,y,8,4*x,cs,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
        CGContextDrawImage(ctx,CGRectMake(0,0,x,y),pic);
        CGColorSpaceRelease(cs);CGContextRelease(ctx);CGImageRelease(pic);CFRelease(src);
        return upload(mem.data(),x,y,4,gamma?MTLPixelFormatRGBA8Unorm_sRGB:MTLPixelFormatRGBA8Unorm);
    }
    Tex radiance(const char* name){
        FILE* file=fopen(name,"rb");if(!file)fail(name);
        char line[256];int x=0,y=0;
        while(fgets(line,256,file))if(sscanf(line,"-Y %d +X %d",&y,&x)==2)break;
        if(x<8||x>16384||y<1||y>8192)fail("Sky header");
        vector<__fp16> pic(x*y*4);
        vector<unsigned char> row(x*4);
        for(int j=0;j<y;j++){
            unsigned char head[4];if(fread(head,1,4,file)!=4||head[0]!=2||head[1]!=2)fail("Sky RLE header");
            for(int k=0;k<4;k++)for(int i=0;i<x;){
                int run=getc(file);
                if(run<=0)fail("Sky RLE count");
                int n=run>128?run-128:run;
                if(i+n>x)fail("Sky RLE overflow");
                if(run>128)memset(row.data()+x*k+i,getc(file),n);
                else if(fread(row.data()+x*k+i,1,n,file)!=n)fail("Sky RLE data");
                i+=n;
            }
            for(int i=0;i<x;i++){
                float mul=ldexpf(1.f,row[i+3*x]-136);int pos=4*(j*x+i);
                for(int k=0;k<3;k++)pic[pos+k]=min(90.f,mul*row[i+k*x]);pic[pos+3]=1;
            }
        }
        fclose(file);return upload(pic.data(),x,y,8,RG);
    }
    id<MTLFunction> function(const char* s){
        id<MTLFunction> f=[lib newFunctionWithName:[NSString stringWithUTF8String:s]];if(!f)fail(s);return f;
    }
    RenderPS pipeline(const char* v,const char* fs,bool blend=false){
        auto d=[MTLRenderPipelineDescriptor new];d.vertexFunction=function(v);d.depthAttachmentPixelFormat=DEP;
        if(fs){
            d.fragmentFunction=function(fs);auto out=d.colorAttachments[0];out.pixelFormat=RG;
            if(blend){
                out.blendingEnabled=YES;
                out.sourceRGBBlendFactor=MTLBlendFactorOne;
                out.destinationRGBBlendFactor=MTLBlendFactorOne;
                out.sourceAlphaBlendFactor=MTLBlendFactorZero;out.destinationAlphaBlendFactor=MTLBlendFactorOne;
            }
        }
        NSError* err=nil;auto p=[dev newRenderPipelineStateWithDescriptor:d error:&err];
        if(!p)fail(err.localizedDescription.UTF8String);return p;
    }
    ComputePS compute(const char* name){
        NSError* err=nil;auto p=[dev newComputePipelineStateWithFunction:function(name) error:&err];
        if(!p)fail(err.localizedDescription.UTF8String);return p;
    }
    DepthState depthMode(MTLCompareFunction mode,bool write){
        auto dd=[MTLDepthStencilDescriptor new];dd.depthCompareFunction=mode;dd.depthWriteEnabled=write;
        return [dev newDepthStencilStateWithDescriptor:dd];
    }
    void setup(int width,int height,int q){
        dev=MTLCreateSystemDefaultDevice();if(!dev)fail("Metal GPU unavailable. Run this local renderer with access to the display GPU.");
        queue=[dev newCommandQueue];w=width;h=height;quality=q;fast=q==0;
        string shader=readText("Stage.h")+"\n"+readText("Light.metal")+"\n"+readText("Diffraction.metal")+"\n"+readText("Print.metal")+"\n"+readText("Camera.metal");
        if(version=="C")shader+="\n"+readText("Glass.metal");
        NSError* error=nil;auto options=[MTLCompileOptions new];
        options.preprocessorMacros=@{@"QUALITY":@(q)};
        lib=[dev newLibraryWithSource:[NSString stringWithUTF8String:shader.c_str()] options:options error:&error];
        if(error)fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);
        if(!lib)exit(1);
        sky=pipeline("canvas","atmosphere");
        objects=pipeline("place","material");
        sprites=pipeline("place","motes",true);
        shadow=pipeline("inLight",nullptr);
        accum=compute("combine");defocus=compute("aperture");reduce=compute("soften");finish=compute("film");diffuse=compute("mist");
        if(version=="C"){
            visual=compute("prismPrint");
            ifstream input("Spectrum.f32",ios::binary);
            spectrum.resize(12394);
            if(!input.read((char*)spectrum.data(),sizeof(spectrum[0])*spectrum.size()))fail("Missing Spectrum.f32");
        }
        nearer=depthMode(MTLCompareFunctionLessEqual,true);writeAll=depthMode(MTLCompareFunctionAlways,true);
        soft=depthMode(MTLCompareFunctionLess,false);
        auto rt=MTLTextureUsage(MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead);
        auto rw=MTLTextureUsage(MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead);
        depth=tex(w,h,DEP,MTLTextureUsageRenderTarget);scene=tex(w,h,RG,rt);
        foreground=tex(w,h,RG,rt,true);
        sw=fast?1024:(q>1?3072:2048);zmap=tex(sw,sw,DEP,rt);
        int ax=q>1?w:((w+1)/2),ay=q>1?h:((h+1)/2);
        reflected=tex(ax,ay,RG,rt,true);reflectZ=tex(ax,ay,DEP,MTLTextureUsageRenderTarget);
        linear=tex(w,h,RG,rw,true);dof=tex(w,h,RG,rw);
        for(int j=0;j<6;j++)glow[j]=tex(max(1,w>>(1+j)),max(1,h>>(1+j)),RG,rw);
        result=tex(w,h,MTLPixelFormatRGBA8Unorm,rw,false,true);
        if(version=="AB")neutral=tex(w,h,MTLPixelFormatRGBA8Unorm,rw,false,true);
        unsigned pixel=0;blank=upload(&pixel,1,1,4,MTLPixelFormatRGBA8Unorm,false);
        boatman=bitmap("Art/Boatman.png");credit=bitmap("Art/Music.png",false);original=bitmap("Art/Original.png",false);
        maps[0]=radiance("Art/July.hdr");maps[1]=radiance("Art/Vespers.hdr");
        maps[2]=bitmap("Art/rough_wood_diff.jpg");maps[3]=bitmap("Art/rough_wood_nor_gl.jpg",false);
        maps[4]=bitmap("Art/marble_rock_01_diff.jpg");maps[5]=bitmap("Art/marble_rock_01_nor_gl.jpg",false);
        maps[6]=bitmap("Art/mossy_rock_diff.jpg");maps[7]=bitmap("Art/mossy_rock_nor_gl.jpg",false);
        maps[8]=bitmap("Art/Rhine.png");maps[9]=bitmap("Art/Lettering.png",false);surf=bitmap("Art/Call.png",false);
        fprintf(stderr,"%s  •  %d × %d  quality %d\n",dev.name.UTF8String,w,h,q);
    }
    DrawBuffer& asset(const string& k){
        auto it=bank.find(k);
        if(it!=bank.end())return it->second;
        Mesh mesh;makeAsset(k,mesh);
        if(mesh.i.empty())fail("Unknown mesh "+k);
        bank[k]=DrawBuffer(dev,mesh);
        if(k=="cast")bank[k].group(mesh);
        return bank[k];
    }
    void drawWorld(id<MTLRenderCommandEncoder> enc,const DrawBuffer& moving,bool casting,const State&s){
        for(auto& job:shot.layout){
            if(casting){
                if(job.casts)asset(job.tag).draw(enc,job.inst);
            }else if(job.tag!="cast")asset(job.tag).draw(enc,job.inst);
        }
        // Keep the moving mirrors out of the portrait's key. They can be
        // centimetres from the lens, far from the figure on the water.
        if(!casting||shot.movingShadows)moving.draw(enc,{Identity,unit4});
        if(!casting)for(auto& job:shot.layout)if(job.tag=="cast")asset(job.tag).cropped(enc,job.inst,s);
    }
    void sunMap(Cmd buffer,const State&s,const DrawBuffer&moving){
        auto d=[MTLRenderPassDescriptor renderPassDescriptor];
        d.depthAttachment.texture=zmap;d.depthAttachment.loadAction=MTLLoadActionClear;d.depthAttachment.clearDepth=1;
        d.depthAttachment.storeAction=MTLStoreActionStore;
        auto enc=[buffer renderCommandEncoderWithDescriptor:d];[enc setRenderPipelineState:shadow];[enc setDepthStencilState:nearer];
        [enc setVertexBytes:&s length:sizeof(s) atIndex:1];[enc setDepthBias:0.00002f slopeScale:1.8f clamp:.002f];
        drawWorld(enc,moving,true,s);[enc endEncoding];
    }
    void pass(Cmd buffer,State s,const DrawBuffer& moving,const DrawBuffer& points,bool mirror){
        auto desc=[MTLRenderPassDescriptor renderPassDescriptor];
        desc.colorAttachments[0].texture=mirror?reflected:scene;
        desc.colorAttachments[0].loadAction=MTLLoadActionDontCare;desc.colorAttachments[0].storeAction=MTLStoreActionStore;
        desc.depthAttachment.texture=mirror?reflectZ:depth;desc.depthAttachment.loadAction=MTLLoadActionClear;
        desc.depthAttachment.clearDepth=1;desc.depthAttachment.storeAction=version=="C"&&!mirror?MTLStoreActionStore:MTLStoreActionDontCare;
        if(mirror){
            s.eye.y=s.water.y*2-s.eye.y;s.aim.y*=-1;s.right.y*=-1;s.up.y*=-1;s.water.x=-1;
        }
        auto enc=[buffer renderCommandEncoderWithDescriptor:desc];
        [enc setVertexBytes:&s length:sizeof(s) atIndex:1];[enc setFragmentBytes:&s length:sizeof(s) atIndex:1];
        for(int j=0;j<10;j++) [enc setFragmentTexture:maps[j] atIndex:j];
        [enc setFragmentTexture:boatman atIndex:12];
        [enc setFragmentTexture:zmap atIndex:10];[enc setFragmentTexture:mirror?blank:reflected atIndex:11];
        [enc setRenderPipelineState:sky];[enc setDepthStencilState:writeAll];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [enc setRenderPipelineState:objects];[enc setDepthStencilState:nearer];
        drawWorld(enc,moving,false,s);
        if(points.size&&!mirror){
            [enc setRenderPipelineState:sprites];[enc setDepthStencilState:soft];points.draw(enc,{Identity,unit4});
        }
        [enc endEncoding];
        if(mirror)mipmap(reflected,buffer);
    }
    // Resolve near foliage independently. This lets the aperture see the
    // entire background along the silhouette of a branch, even for a fast lens.
    void nearby(Cmd buffer,State s){
        auto desc=[MTLRenderPassDescriptor renderPassDescriptor];
        desc.colorAttachments[0].texture=foreground;
        desc.colorAttachments[0].loadAction=MTLLoadActionClear;
        desc.colorAttachments[0].clearColor=MTLClearColorMake(0,0,0,0);
        desc.colorAttachments[0].storeAction=MTLStoreActionStore;
        desc.depthAttachment.texture=depth;desc.depthAttachment.loadAction=MTLLoadActionClear;
        desc.depthAttachment.clearDepth=1;desc.depthAttachment.storeAction=MTLStoreActionDontCare;
        auto enc=[buffer renderCommandEncoderWithDescriptor:desc];
        s.shadow.w=0;s.timing.xy=V2{0,0};
        [enc setVertexBytes:&s length:sizeof(s) atIndex:1];[enc setFragmentBytes:&s length:sizeof(s) atIndex:1];
        for(int j=0;j<10;j++) [enc setFragmentTexture:maps[j] atIndex:j];
        [enc setFragmentTexture:boatman atIndex:12];
        [enc setFragmentTexture:zmap atIndex:10];[enc setFragmentTexture:blank atIndex:11];
        [enc setRenderPipelineState:objects];[enc setDepthStencilState:nearer];
        for(auto& job:shot.nearby)asset(job.tag).draw(enc,job.inst);
        [enc endEncoding];
        mipmap(foreground,buffer);
    }
    void filter(Cmd b,ComputePS p,const State& s,initializer_list<Tex> texs,int arg=0){
        auto e=[b computeCommandEncoder];[e setComputePipelineState:p];
        [e setBytes:&s length:sizeof(s) atIndex:0];[e setBytes:&arg length:sizeof(int) atIndex:1];
        if(version=="C"&&p==visual){
            auto &row=spectrum[std::clamp(int(roundf(s.frame.z*60)),0,12393)];
            [e setBytes:row.data() length:sizeof(row) atIndex:2];
        }
        int j=0;Tex last=nil;for(Tex t:texs){[e setTexture:t atIndex:j++];last=t;}
        [e dispatchThreads:MTLSizeMake(last.width,last.height,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];
        [e endEncoding];
    }
    void render(float seconds,int samples,float fps,float angle,vector<unsigned char>&bytes){
        if(version=="C"){
            if(!exposed){
                expose(47.61f,quality>1?8:4,60,0,bytes);
                printState=shot.s;exposed=true;
            }
            readGlass(renderGlass(seconds,result),result,bytes);return;
        }
        // Two exposures of the live sets. Keep both cameras, reflections
        // and depth of field on the same instant of the original soundtrack.
        using namespace filmF;
        if((fabsf(seconds-91.2f)<.134f || fabsf(seconds-92.5f)<.093f)){
            vector<unsigned char> next;
            float view=seconds<92?91.2f:92.5f,window=seconds<92?.134f:.093f;
            expose(seconds,samples,fps,angle,bytes,view-.25f);
            expose(seconds,samples,fps,angle,next,view+.25f);
            float r=motion::gate(view-window,view+window,seconds);
            for(size_t i=0;i<bytes.size();i++){
                float x=bytes[i],y=next[i];
                bytes[i]=(unsigned char)(sqrtf((1-r)*x*x+r*y*y)+.5f);
            }
            return;
        }
        if(seconds<hand && (fabsf(seconds-glance)<.312f||fabsf(seconds-again)<.162f||seconds>=37.9f)){
            vector<unsigned char> next;
            float view=seconds<30?glance:(seconds<35?again:40.f);
            float r;
            if(seconds<35){
                float span=seconds<30?.312f:.162f;
                expose(seconds,samples,fps,angle,bytes,view-.41f);
                expose(seconds,samples,fps,angle,next,view+.41f);
                r=motion::gate(view-span,view+span,seconds);
            }else{
                expose(seconds,samples,fps,angle,bytes,38.f);
                expose(seconds,samples,fps,angle,next,41.124f);
                // Keep only the suspended print in this exposure. Its projected
                // half-width tracks the dolly in filmF::paper.
                float u=travel::step(38.12f,39.96f,41.6f,seconds);
                float width=.0857f/(1.f-.104f*u);
                r=.84f*fade(37.91f,39.79f,seconds);
                for(int j=0;j<h;j++)for(int i=0;i<w;i++){
                    float cx=(i+.5f)/w-.5f,cy=(j+.5f)/h-.505f;
                    float dx=(cx+.0303f*cy)/width,dy=(cy-.099f*cx)/(2.648f*width);
                    float edge=max(fabsf(dx)/(1.f+.032f*dy),fabsf(dy));
                    float amt=r*fade(1.08f,.846f,edge);
                    int n=4*(w*j+i);
                    if(amt>0)for(int c=n;c<n+3;c++){
                        float a=bytes[c],b=next[c];
                        bytes[c]=(unsigned char)(sqrtf((1-amt)*a*a+amt*b*b)+.5f);
                    }
                }
                return;
            }
            for(size_t i=0;i<bytes.size();i++){
                float x=bytes[i],y=next[i];
                bytes[i]=(unsigned char)(sqrtf((1-r)*x*x+r*y*y)+.5f);
            }
            return;
        }
        expose(seconds,samples,fps,angle,bytes);
    }
    Cmd renderGlass(float seconds,Tex dest){
        shot.start(seconds,w,h,song);
        auto&s=shot.s;
        auto f=s.frame,u=s.song,m=s.music;
        s=printState;s.frame=f;s.song=u;s.music=m;s.timing={};
        glassprint::dust(shot);
        DrawBuffer points(dev,shot.dots);
        auto cm=[queue commandBuffer];
        auto d=[MTLRenderPassDescriptor renderPassDescriptor];
        d.colorAttachments[0].texture=scene;
        d.colorAttachments[0].loadAction=MTLLoadActionClear;
        d.colorAttachments[0].clearColor=MTLClearColorMake(0,0,0,0);
        d.colorAttachments[0].storeAction=MTLStoreActionStore;
        d.depthAttachment.texture=depth;
        d.depthAttachment.loadAction=MTLLoadActionLoad;
        d.depthAttachment.storeAction=MTLStoreActionStore;
        auto enc=[cm renderCommandEncoderWithDescriptor:d];
        [enc setVertexBytes:&s length:sizeof(s) atIndex:1];[enc setFragmentBytes:&s length:sizeof(s) atIndex:1];
        [enc setRenderPipelineState:sprites];[enc setDepthStencilState:soft];
        points.draw(enc,{Identity,unit4});[enc endEncoding];
        filter(cm,visual,s,{dof,glow[1],glow[3],glow[5],reflected,maps[9],scene,linear,dest});
        [cm commit];
        return cm;
    }
    void readGlass(Cmd cm,Tex dest,vector<unsigned char>&bytes){
        [cm waitUntilCompleted];if(cm.error)fail(cm.error.localizedDescription.UTF8String);
        bytes.resize(w*h*4);
        [dest getBytes:bytes.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
    }
    void expose(float seconds,int samples,float fps,float angle,vector<unsigned char>&bytes,float take=-100.f){
        auto setupTime=[&](float t){
            shot.start(t,w,h,song);
            if(version=="C")glassprint::still(shot);
            else if(take>85)filmF::reprise(shot,take);
            else if(take> -50.f)filmF::preludeShot(shot,take);
            else compose(shot);
        };
        auto cm=[queue commandBuffer];
        for(int j=0;j<samples;j++){
            float v=(j+.5f)/samples-.5f;
            float time=shutterTime(seconds,v*angle/fps);
            setupTime(time);
            auto& s=shot.s;
            // The stratified pattern covers both axes exactly once at production quality.
            constexpr int x8[8]={4,3,6,2,1,0,5,7}, y8[8]={2,5,4,1,6,3,7,0};
            // 16 unique strata on x, y and time. Adjacent shutter
            // samples do not trace a diagonal across a pixel.
            constexpr int x16[16]={12,4,6,9,3,11,15,2,8,0,10,7,13,1,5,14};
            constexpr int y16[16]={0,11,15,7,5,2,9,13,10,1,14,3,12,8,4,6};
            constexpr int y4[4]={1,3,0,2};
            int step=samples==8?3:(samples==6?5:(samples==4?3:1));
            float jx=((samples==16?x16[j]:samples==8?x8[j]:j)+.5f)/samples-.5f;
            float jy=((samples==16?y16[j]:samples==8?y8[j]:samples==4?y4[j]:((j*step+samples/2)%samples))+.5f)/samples-.5f;
            s.timing={jx,jy,(float)j,(float)samples};
            DrawBuffer moving(dev,shot.g),dots(dev,shot.dots);
            if(s.shadow.w>0&&j==0)sunMap(cm,s,moving);
            if(s.water.x>.5f&&s.water.w>.01f)pass(cm,s,moving,dots,true);
            pass(cm,s,moving,dots,false);
            filter(cm,accum,s,{scene,linear});
        }
        // Composite titles, depth of field, flashes and foreground at
        // the actual film frame, independent of the shutter sample count.
        if(samples>1)setupTime(seconds);
        auto &s=shot.s;
        mipmap(linear,cm);
        if(!shot.nearby.empty())nearby(cm,s);else s.look.w=0;
        filter(cm,defocus,s,{linear,foreground,dof});
        for(int j=0;j<6;j++)filter(cm,reduce,s,{j?glow[j-1]:dof,glow[j]},j);
        // Reuse the finished shutter buffer for the glass diffusion pass.
        bool glass=s.world.w==6;
        auto print=[&](Tex dst,float warmth){
            s.stock.x=warmth;
            filter(cm,finish,s,{dof,glow[0],glow[1],glow[2],glow[3],glow[4],glow[5],s.score.x==1?maps[9]:(s.score.x==3?credit:(s.score.x==4?original:surf)),glass?linear:dst});
            if(glass)filter(cm,diffuse,s,{linear,dst});
        };
        print(result,version=="B"?0.f:1.f);
        if(version=="AB")print(neutral,0.f);
        [cm commit];[cm waitUntilCompleted];if(cm.error)fail(cm.error.localizedDescription.UTF8String);
        bytes.resize(w*h*4*(version=="AB"?2:1));
        [result getBytes:bytes.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
        if(version=="AB")[neutral getBytes:bytes.data()+w*h*4 bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
    }
};
void save(const string &name,vector<unsigned char>&bytes,int w,int h){
    auto cs=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto data=CGDataProviderCreateWithData(nullptr,bytes.data(),bytes.size(),nullptr);
    auto pic=CGImageCreate(w,h,8,32,w*4,cs,kCGImageAlphaNoneSkipLast|kCGBitmapByteOrder32Big,data,nullptr,false,kCGRenderingIntentDefault);
    auto url=[NSURL fileURLWithPath:[NSString stringWithUTF8String:name.c_str()]];
    auto out=CGImageDestinationCreateWithURL((__bridge CFURLRef)url,CFSTR("public.png"),1,nil);
    if(!out)fail(name);CGImageDestinationAddImage(out,pic,nil);if(!CGImageDestinationFinalize(out))fail(name);
    CFRelease(out);CGImageRelease(pic);CGDataProviderRelease(data);CGColorSpaceRelease(cs);
}
// Export the simultaneous transform, projection and focus distance for a
// set of film lenses. Coordinates follow the glTF convention of -Z forward.
int lensList(int count,char**args){
    Shot q;Audio music;
    for(int j=0;j<count;j++){
        string name=args[j];
        float time=name[0]=='b'?scoreTime(atof(name.c_str()+1)):atof(name.c_str());
        q.start(time,1920,1080,music);
        compose(q);
        const State&s=q.s;
        printf("%.9g %.9g %.9g ",time,2.f*atanf(s.eye.w),s.up.w);
        for(auto a:{s.right.xyz,s.up.xyz,-s.aim.xyz,s.eye.xyz}){
            printf("%.9g %.9g %.9g ",a.x,a.y,a.z);
        }
        printf("\n");
    }
    return 0;
}
int main(int argc,char**argv){@autoreleasepool{
    if(argc>=3&&string(argv[1])=="--cameras")return lensList(argc-2,argv+2);
    if(argc<8){fprintf(stderr,"Usage: render width quality samples fps shutter preview_folder times...  OR  ... - startFrame endFrame\n");return 1;}
    int w=atoi(argv[1]),h=w*9/16,q=atoi(argv[2]),samples=atoi(argv[3]);
    float fps=atof(argv[4]),angle=atof(argv[5]);
    if(w<128||w%16||w>7680||!samples||fps<=0)fail("Render format");
    string prefix=argv[6];bool raw=prefix=="-";
    Engine e;e.setup(w,h,q);vector<unsigned char> bytes;
    auto began=steady_clock::now();int start=raw?atoi(argv[7]):7,end=raw?atoi(argv[8]):argc;
    // Keep a bounded queue of visualizer frames in flight. Static depth,
    // light maps and the shared particle target stay on one Metal queue.
    if(raw&&e.version=="C"){
        constexpr int count=12;
        Tex targets[count];
        Cmd buffer[count];
        auto rw=MTLTextureUsage(MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead);
        e.expose(47.61f,q>1?8:4,60,0,bytes);
        e.printState=e.shot.s;
        for(int k=0;k<count;k++)targets[k]=e.tex(w,h,MTLPixelFormatRGBA8Unorm,rw,false,true);
        for(int i=start;i<end+count;i++){@autoreleasepool{
            int k=(i-start)%count;
            if(i-start>=count){
                int frame=i-count;
                e.readGlass(buffer[k],targets[k],bytes);
                if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())return 3;
                if(frame%240==0||frame==end-1){
                    double sec=duration<double>(steady_clock::now()-began).count();
                    fprintf(stderr,"%d/%d • %.4fs • %.2f frames/s\n",frame+1-start,end-start,frame/fps,(frame+1-start)/sec);
                }
            }
            if(i<end)buffer[k]=e.renderGlass(i/fps,targets[k]);
        }}
        return 0;
    }
    for(int i=start;i<end;i++){@autoreleasepool{
        string name=raw?"":argv[i];
        float time=raw?i/fps:(name[0]=='b'?scoreTime(atof(name.c_str()+1)):atof(name.c_str()));
        e.render(time,samples,fps,angle,bytes);
        if(raw){if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())return 3;}
        else save(prefix+"/"+name+".png",bytes,w,h*(e.version=="AB"?2:1));
        if(!raw||i%120==0||i==end-1){
            double sec=duration<double>(steady_clock::now()-began).count();
            fprintf(stderr,"%d/%d • %.4fs • beat %.2f • %.2f frames/s\n",i+1-start,end-start,time,e.shot.b,(i+1-start)/sec);
        }
    }}
    return 0;
}}
