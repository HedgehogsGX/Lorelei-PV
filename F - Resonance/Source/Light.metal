#include <metal_stdlib>
using namespace metal;
struct Cue {
    float4 edit;  // reel, source frame, F time, beat
    float4 light; // transient, reflected light, directed flare, warm/cool
    float4 optics;// shutter, short displacement, position of flare, contrast
};
constexpr sampler smp(coord::normalized, filter::linear, address::clamp_to_edge);
constant uint w=1920,h=1080;
inline uchar print8(float x){return uchar(clamp(round(x),0.f,255.f));}
// Remain in 709 throughout. No second colour conversion on already graded shots.
kernel void printFilm(texture2d<float> y [[texture(0)]],texture2d<float> cb [[texture(1)]],
            texture2d<float> cr [[texture(2)]],texture2d<float> next [[texture(3)]],
            texture2d<float> nc [[texture(4)]],texture2d<float> nr [[texture(5)]],
            constant Cue& s [[buffer(0)]],device uchar* buf [[buffer(1)]],
            uint2 g [[thread_position_in_grid]]){
    float2 p=(float2(g)+.5f)/float2(w/2,h/2);
    float blend=fract(s.edit.y),gate=s.optics.x,slit=s.optics.y;
    uint2 at=g;
    if(abs(slit)>.0001f){
        float r=fract(7.f*p.y+.53f*floor(s.edit.z*30));
        float stripe=smoothstep(.39f,.43f,r)*(1-smoothstep(.76f,.79f,r));
        float sign=fract(floor(p.y*7.f)*.38f)>.45f?1.f:-.67f;
        at.x=uint(clamp(round(float(g.x)+sign*slit*stripe*31.f),0.f,959.f));
    }
    float2 uv=float2(cb.read(at).r,cr.read(at).r);
    if(blend>.001f)uv=mix(uv,float2(nc.read(at).r,nr.read(at).r),blend);
    float flash=s.light.x,halo=s.light.y,flare=s.light.z,warm=s.light.w;
    float fine=0,glow=0,strip=0;
    if(flash+halo+flare>.001f){
        fine=y.sample(smp,p,level(3.f)).r;
        glow=y.sample(smp,p,level(6.f)).r;
        float distance=(p.x-.25f*(p.y-.5f)-s.optics.z);
        strip=exp2(-distance*distance*9.8f);
    }
    // Opposite colours trace the orbit of the red and blue lights in the set.
    // The warm/cool bias is driven by the score and applied only to lit areas.
    float bloom=halo*smoothstep(.12f,.79f,glow)*.145f
               +flash*(.058f+.186f*smoothstep(.25f,.75f,fine))
               +flare*(.058f+strip*(.115f+.31f*glow));
    float iris=1.f;
    if(gate<.9999f){
        float a=.003f+.527f*gate;
        iris=smoothstep(a-.017f,a+.017f,abs(p.y-.5f));
        iris=(1-iris)*saturate(gate*2.5f);
    }
    float sum=0;
    for(uint j=0;j<2;j++)for(uint i=0;i<2;i++){
        uint2 loc=2*at+uint2(i,j);
        float l=y.read(loc,0).r;
        if(blend>.001f)l=mix(l,next.read(loc,0).r,blend);
        l=(l*255-16.f)/219.f;
        float haloWeight=smoothstep(.005f,.19f,l);
        float gain=bloom*haloWeight;
        l+=gain*(1-l*.91f)+s.optics.w*l*(1-l)*(2.75f*l-.61f);
        sum+=gain;
        buf[(2*g.y+j)*w+2*g.x+i]=print8(l*219*iris+16);
    }
    float2 tint=mix(float2(15,-23),float2(-19,29),warm*.5f+.5f);
    float2 chroma=(uv*255.f-128)*(1.f-.054f*sum)+tint*sum*.25f;
    uint j=w*h+g.y*(w/2)+g.x;
    buf[j]=print8(128+iris*chroma.x);
    buf[j+w*h/4]=print8(128+iris*chroma.y);
}
