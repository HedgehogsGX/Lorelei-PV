#include <metal_stdlib>
using namespace metal;
struct Cue{float3 mean,sigma,side,sky;};
struct Input{Cue src,dst;float4 timing,hit;};
constexpr sampler scan(coord::normalized, address::clamp_to_edge, filter::linear, mip_filter::linear);
float L(float3 c){return dot(c,float3(.2126,.7152,.0722));}
float bell(float t,float a,float span){float v=(t-a)/span;return exp(-v*v);}
float3 pyramid(texture2d<float,access::sample> t,float2 p,float lvl){
    float2 d=exp2(lvl)*.48/float2(t.get_width(),t.get_height());
    float3 m=t.sample(scan,p,level(lvl)).rgb*2.;
    m+=t.sample(scan,p+d,level(lvl)).rgb+t.sample(scan,p-d,level(lvl)).rgb;
    d.x*=-1.;
    m+=t.sample(scan,p+d,level(lvl)).rgb+t.sample(scan,p-d,level(lvl)).rgb;
    return m/6.;
}
float cardAt(const device uchar *card,int2 p){
    return all(p>=0)&&p.x<384&&p.y<64 ? float(card[p.x+384*p.y])/255.f:0.f;
}
kernel void develop(texture2d<float,access::sample> img[[texture(0)]],
                    texture2d<float,access::write> dest[[texture(1)]],
                    constant Input& p[[buffer(0)]],const device uchar* card[[buffer(1)]],
                    uint2 xy[[thread_position_in_grid]]){
    float2 uv=(float2(xy)+.5)/p.timing.zw;
    int f=int(p.timing.x);float t=p.timing.y;
    if(f>=6422&&f<6600){
        float v=0.;
        if(f<6442){
            int2 q=int2((uv-.5)*float2(1920.,1080.))+int2(192,32);
            v=cardAt(card,q);
            for(int k=1;k<=14;k++){
                v+=(cardAt(card,q+int2(k,0))+cardAt(card,q-int2(k,0)))*.054*exp(-float(k*k)/81.);
            }
            v*=(1.-smoothstep(6437.,6442.,float(f)))*.859;
            v+=.063*exp(-dot(float2(q-int2(192,32))/float2(162,23),float2(q-int2(192,32))/float2(162,23)));
        }
        dest.write(float4(v,v*.977,v*.931,1.),xy);return;
    }
    bool physical=(f<3208)||(f>=5904&&f<6138)||(f>=7498&&f<8570)||
          (f>=10043&&f<10177)||(f>=10679&&f<10847)||(f>=11785&&f<12052)||f>=13124;
    bool drop=(f>=10177&&f<11249)||(f>=12052&&f<13124);
    float2 pos=uv;
    if(f>=6086&&f<6138){
        float2 a=uv-.5;
        pos=float2(.5,.246)+float2(-abs(a.x),abs(a.y)*1.46)*(.997-.19*smoothstep(101.91,102.24,t));
    }
    float level0=log2(p.timing.z/1920.);
    float3 c=img.sample(scan,pos,level(0.f)).rgb;
    // Keep the center of each push in focus. The 3D shutter carries
    // most of the movement. A short radial tail runs along the edges.
    float speed=0.;
    if(f>=3072&&f<3208)speed=.41*bell(t,53.34,.238);
    if(f>=3208&&f<3742)speed=.206*bell(t,62.343,.082);
    if(f>=4008&&f<4200)speed=.142*bell(t,66.871,.141);
    if(f>=6086&&f<6138)speed=.46*bell(t,102.27,.152);
    if(drop)speed=.083*bell(t,171.68,.22)+.103*bell(t,187.32,.186)
                 +.087*bell(t,201.13,.282)+.106*bell(t,210.04,.369);
    if(speed>.002){
        float2 p0=t<54?float2(.499,.633):float2(.5,.5);
        if(f>=6086&&f<6138)p0=float2(.5,.246);
        float2 ray=(pos-p0)*speed;
        float3 sum=c;
        for(int j=1;j<23;j++)sum+=img.sample(scan,pos-ray*(float(j)/22.-.31),level(max(0.f,level0+1.4))).rgb;
        c=mix(c,sum/23.,smoothstep(.0,.139,speed)*.96);
    }
    float3 local=pyramid(img,pos,max(0.f,level0+2.56));
    float3 broad=pyramid(img,pos,max(0.f,level0+5.36));
    float3 veil=pyramid(img,pos,max(0.f,level0+6.93));
    float3 light=0.;
    if(physical){
        // Local halation, driven by the source highlights. The wider
        // scattering lobe is attenuated in the hand shot and during fades.
        float3 hot=local*smoothstep(.48,.925,L(local))+.29*max(0.,local-.47);
        float3 scatter=(broad*.64+veil*.36)*smoothstep(.198,.931,L(broad*.71+veil*.29));
        float exposure= (f>=2468&&f<2670)?.53:1.;
        light=exposure*(.115*hot+.132*scatter+.036*veil)*float3(1.044,1.008,.967);
        c=mix(c,local,.072);c=mix(c,broad,.021);
        if(f>=7498)light*=.84;
    }
    if(f<6422){
        float3 a=p.src.mean,b=p.dst.mean,sc=p.src.sigma,goal=p.dst.sigma;
        float channelGate=smoothstep(.008,.073,L(sc));
        float3 weight=clamp((goal+.018)/(sc+.018),.49,1.64);
        float3 gain=mix(float3(L(weight)),weight,.69);
        float key=L(b),drive=smoothstep(.063,.243,length(b-a));
        float3 tint=b-a;
        float wash=smoothstep(.052,.203,length(tint-float3(L(tint))));
        gain=mix(float3(1),gain,.91*channelGate);
        float3 white=smoothstep(float3(.767),float3(.982),b)*(1.-smoothstep(float3(.031),float3(.134),goal));
        gain*=1.-.91*white;
        float3 grad=clamp(p.dst.side-p.src.side*gain,-.29,.29);
        float3 tilt=clamp(p.dst.sky-p.src.sky*gain,-.28,.28);
        float y=(f>=2468&&f<2670)?.5:(f>=5354?.395:.417);
        float2 z=clamp(float2(uv.x-.5,y-uv.y)*float2(2.39,2.93),-1.,1.);
        float3 cast=(z.x*grad+z.y*tilt)*(.325+.268*wash);
        float3 offset=(c-a)*gain;
        if((f>=4470&&f<4590)||(f>=4814&&f<5354)){
            float chroma=smoothstep(.025,.137,length(tint-float3(L(tint))));
            offset=mix(offset,float3(L(offset)),chroma*.861);
        }
        float3 matched=offset+b+cast;
        float amt=mix(.803,.961,drive);
        if(f>=3208&&f<4230)amt=.89;
        if(f>=4814&&f<6422)amt=.852+.133*drive;
        // On the hand the black bars catch the colored light only.
        if(f>=2468&&f<2670 && min(uv.y,1.-uv.y)<.2186){
            float fill=smoothstep(43.99,44.5,t);
            matched=mix(max(float3(.0),tint*.533+cast*.5),b,fill);
            light*=.22;
        }
        if(key<.022 && (t<14.4||t>88.03)){
            matched=c*(key+.001)/(L(a)+.001);
            amt=.991;light*=.1;
        }
        float3 neutral=mix(c,matched,amt);
        c=neutral;
        if((f>=4930&&f<4948)||(f>=5066&&f<5082)||(f>=5868&&f<5904)||(f>=6208&&f<6220))c=mix(c,float3(L(c)),.937);
        if(f>=1400&&f<1938){
            // Let the backlight spread into the narrow spaces between reeds,
            // then into the cheek. Keep a clean black at the roots.
            float2 point=float2(.57,.48)+float2(.19*sin(t*2.41),.16*sin(t*.67));
            float2 off=(uv-point)*float2(1.771,1.);
            float spill=smoothstep(.112,.387,length(tint))*exp(-3.2*dot(off,off));
            c+=max(float3(0.),tint)*spill*.392;
        }
        if(f>=2938&&f<3072){
            float2 u=uv-float2(.39,.371);
            c+=float3(.13,.079,.029)*exp(-dot(u,u)*12.);
        }
        if(f>=3208&&f<4230){
            float ray=exp(-dot((uv-float2(.54,-.03))*float2(3.13,2.52),(uv-float2(.54,-.03))*float2(3.13,2.52)));
            c+=float3(.15,.141,.126)*ray*(1.-c);
        }
        if(f>=3208&&f<4230){
            // The lamps stay neutral against black. The two orbit colors
            // should be present even when the average frame is neutral.
            c+=.29*(local-float3(L(local)));
        }
        if(f>=5904&&f<6086){
            // The flash passes across the casting. Preserve the contour
            // opposite it so each exposure still has a shadow side.
            float3 ink=max(float3(0),b-a);
            float2 d=(uv-float2(.51+.287*sin(11.24*(t-98.61)),.463+.11*cos(t*9.731)))*float2(1.6,1.);
            float spot=exp(-dot(d,d)*4.29);
            float flare=smoothstep(.078,.378,length(ink));
            c+=(spot-.224)*ink*.901*flare;
            c+=float3(.109,.144,.206)*spot*flare;
        }
        if(f>=6086&&f<6138){
            float2 d=(uv-.5)*float2(1.78,1.);
            float hot=bell(t,102.204,.092);
            float shape=exp(-d.x*d.x*31.-d.y*d.y*3.1);
            c+=float3(.199,.188,.212)*shape;
            c+=float3(.91,.811,.71)*hot*exp(-dot(d,d)*29.);
            c+=.14*float3(.271,.291,.641)*(1.-smoothstep(102.,102.16,t));
        }
        if(f>=3072&&f<3208){
            float2 d=(uv-float2(.5,.66))*float2(1.78,1);
            c+=float3(.962,.979,1)*bell(t,53.356,.132)*(.278*exp(-dot(d,d)*31.)+.579*exp(-dot(d,d)*234.));
        }
    }else{
        // The break is measured on the F piano. Keep a cool floor under
        // the amber garden light as the flecks sink below the surface.
        float low=1.-smoothstep(.046,.612,L(c));
        c*=mix(float3(1.014,1.007,.985),float3(.903,1.006,1.043),low);
        c+=float3(.002,.004,.006)*low;
        if(drop){
            float hit=.062*p.hit.x+.04*p.hit.y;
            c=(c-.235)*1.081+.226;
            c+=(.57*local+.43*broad)*hit*(1.-c);
        }
        if(f<6625)c*=smoothstep(6599.,6624.,p.timing.x);
    }
    c+=light*max(float3(.0),1.-c);
    if(f>13322)c*=1.-smoothstep(13322.,13369.,float(f));
    dest.write(float4(saturate(c),1),xy);
}
