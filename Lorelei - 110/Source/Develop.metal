#include <metal_stdlib>
using namespace metal;
struct Cue{float3 mean,sigma,side,sky;};
struct Input{Cue src,dst;float4 timing,hit;float3 local[15],target[15];};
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
// Sample smoothly between the five broad strips of light in each band.
// Limit the correction to keep a crossing lamp from tinting its neighbours.
float3 diffuse(constant float3* table,int i,float2 a){
    return mix(mix(table[i],table[i+1],a.x),mix(table[i+5],table[i+6],a.x),a.y);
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
            int2 q=int2((uv-.5)*float2(1700.,956.))+int2(192,32);
            v=cardAt(card,q);
            for(int k=1;k<=14;k++){
                v+=(cardAt(card,q+int2(k,0))+cardAt(card,q-int2(k,0)))*.078*exp(-float(k*k)/81.);
            }
            v*=(1.-smoothstep(6437.,6442.,float(f)))*.859;
            v+=.118*exp(-dot(float2(q-int2(192,32))/float2(162,23),float2(q-int2(192,32))/float2(162,23)));
        }
        dest.write(float4(v,v*.977,v*.931,1.),xy);return;
    }
    bool physical=(f<3208)||(f>=5904&&f<6138);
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
    if((f>=4930&&f<4948)||(f>=5868&&f<5904)){
        float release=f>=5868?98.4:82.466667;
        speed=.968*smoothstep(release-.097,release,t);
    }
    if(f>=4548&&f<4814)speed=.187*bell(t,80.117,.325);
    if(f>=5904&&f<6086)speed=.04*bell(t,98.51,.173)+.029*bell(t,100.547,.173);
    if(speed>.002){
        float2 p0=t<54?float2(.499,.633):float2(.5,.5);
        if(f>=6086&&f<6138)p0=float2(.5,.246);
        float2 ray=(pos-p0)*speed;
        float3 sum=c;
        for(int j=1;j<23;j++)sum+=img.sample(scan,pos-ray*(float(j)/22.-.31),level(max(0.f,level0+1.4))).rgb;
        c=mix(c,sum/23.,smoothstep(.0,.139,speed)*.96);
    }
    float3 basePlate=c;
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
        light=exposure*(.127*hot+.155*scatter+.047*veil)*float3(1.044,1.008,.967);
        c=mix(c,local,.083);c=mix(c,broad,.028);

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
            float strip=clamp(uv.x*5.-.5,0.,4.);
            int left=min(3,int(strip))+(uv.y>.5?10:0);
            float3 edge=mix(p.target[left],p.target[left+1],strip-min(3.,floor(strip)));
            dest.write(float4(edge,1.),xy);return;
        }
        if(key<.022 && (t<14.4||t>88.03)){
            matched=c*(key+.001)/(L(a)+.001);
            amt=.991;light*=.1;
        }
        c=mix(c,matched,amt);
        bool letterbox=(f>=2468&&f<2670);
        if(!letterbox && key>.025 && !(f>=6086&&f<6138)){
            float bottom=(f<3208?141.:(f<5354?177.:123.));
            float2 grid=clamp(float2(uv.x,(uv.y*180.-3.)/(bottom-3.))*float2(5.,3.)-.5,float2(0),float2(4.,2.));
            int2 idx=min(int2(floor(grid)),int2(3,1));
            float2 q=grid-float2(idx);
            q=mix(q,q*q*(3.-2.*q),.618);
            int corner=idx.x+idx.y*5;
            float3 plate=diffuse(p.local,corner,q);
            float3 aim=diffuse(p.target,corner,q);
            float3 residual=aim-mix(plate,(plate-a)*gain+b+cast,amt);
            float intensity=(f<3208?.514:(f<4230?.321:(f<4814?.614:.573)));
            if(f>=5354)intensity=.642;
            if(f>=5282 && f<5354)intensity=.103;
            float gate=.353+.647*smoothstep(.012,.141,L(c))*(1.-smoothstep(.681,1.12,L(c)));
            float3 luma=float3(L(residual));
            c+=clamp(mix(luma,residual,1.19),-.29,.29)*intensity*gate;
        }
        // A warmer penumbra and lower glitter as the camera looks across the keel.
        if(f<864||(f>=1938&&f<2274)){
            float bright=smoothstep(.37,.849,L(c));
            float3 diff=mix(local,broad,.339);
            c+=bright*(diff-c)*.397;
            c*=1.-.116*bright*(1.-smoothstep(.19,.49,key));
            c+=float3(-.009,.004,.011)*smoothstep(.05,.19,key)*smoothstep(.29,.78,uv.y);
            c+=bright*float3(.022,.009,-.006);
        }
        if((f>=4930&&f<4948)||(f>=5066&&f<5082)||(f>=5868&&f<5904)||(f>=6208&&f<6220))c=mix(c,float3(L(c)),.937);
        if(f>=864&&f<1132){
            float warmth=smoothstep(.023,.124,c.x-c.z);
            float depth=smoothstep(.12,.332,abs(uv.y-.515));
            c=mix(c,float3(L(c)),.52*depth+.091);
            c-=warmth*.086*(1.-depth)*smoothstep(.31,.52,L(c));
        }
        if(f>=1314&&f<1400)c+=clamp((local-basePlate)*gain,-.211,.211)*.277;
        if(f>=1400&&f<1672)c+=clamp((local+.098*(broad-local)-basePlate)*gain,-.219,.219)*.338;
        if(f>=1672&&f<1938){
            float2 m=(uv-float2(.642,.473))*float2(1.49,1.);
            float preserve=exp(-dot(m,m)*10.);
            float3 here=(local-a)*gain+b;
            c+=(c-here)*preserve*.16;
            c+=float3(.041,.025,.005)*preserve*(1.-wash);
            c-=float3(.071,.065,.049)*smoothstep(.62,.973,uv.x)*(1.-wash);
        }
        if(f>=1400&&f<1938){
            // Let the backlight spread into the narrow spaces between reeds,
            // then into the cheek. Keep a clean black at the roots.
            float2 point=float2(.57,.48)+float2(.19*sin(t*2.41),.16*sin(t*.67));
            float2 off=(uv-point)*float2(1.771,1.);
            float spill=smoothstep(.112,.387,length(tint))*exp(-3.2*dot(off,off));
            c+=max(float3(0.),tint)*spill*.273;
        }
        if(f>=2938&&f<3072){
            float2 u=uv-float2(.47,.371);
            c+=float3(.064,.056,.05)*exp(-7.*dot(u,u))*(1.-c);
            float stone=1.-smoothstep(.38,.61,uv.x);
            float focusPull=1.-smoothstep(48.976,49.29,t);
            c=mix(c,c+(local+.314*(broad-local)-basePlate)*gain,focusPull*.873);
            c-=float3(.13,.081,.035)*stone*smoothstep(.12,.706,L(c));
            c+=float3(-.012,.003,.007)*smoothstep(.41,.76,L(c));
            c-=float3(.114,.162,.081)*smoothstep(.05,.147,c.g-c.b)*(1.-smoothstep(.05,.317,uv.x));
            c+=(local-basePlate)*.091;
            c+=float3(.081,.047,.023)*exp(-dot(u,u)*12.);
            c-=float3(.056,.062,.049)*exp(-6.1*uv.x*uv.x)*(1.-c);
            c+=float3(.052,.031,.03)*smoothstep(.71,.99,uv.x)*(1.-c);
        }
        if(f>=3072&&f<3208){
            float foliage=smoothstep(.002,.126,c.g-c.b);
            c-=float3(.147,.126,.066)*foliage*smoothstep(.08,.39,L(c));
            c*=1.-.151*smoothstep(.52,.98,uv.x)*smoothstep(.48,.85,uv.y);
            c+=float3(.052,.057,.047)*exp(-pow(abs(uv.x-.5)*12.,2.))*smoothstep(.19,.6,uv.y);
        }
        if(f>=2670&&f<2938){
            c+=.132*(c-float3(L(c)))*smoothstep(.06,.31,L(c));
            c-=.13*(1.-c)*smoothstep(.12,.47,L(c))*(.71+.29*bell(t,46.61,1.21));
        }
        if((f>=3208&&f<4230)||(f>=5354&&f<5618)){
            float axis=.49+.061*sin(1.182*t);
            float x=uv.x-axis;
            float column=.041*exp(-x*x*133.)+.028*exp(-pow(abs(x-.097)*31.,2.))+.021*exp(-pow(abs(x+.14)*39.,2.));
            c+=float3(1.03,1.022,.94)*column*(1.-c)*(.34+.66*(1.-uv.y));
        }
        if(f>=3208&&f<4230){
            float ray=exp(-dot((uv-float2(.54,-.03))*float2(3.13,2.52),(uv-float2(.54,-.03))*float2(3.13,2.52)));
            c+=float3(.117,.111,.106)*ray*(1.-c);
        }
        if(f>=3208&&f<4230){
            // The lamps stay neutral against black. The two orbit colors
            // should be present even when the average frame is neutral.
            c+=.163*(local-float3(L(local)));
            c+=.069*max(float3(0.),local-.31)*(1.-c);
            c+=float3(.036,.033,.028)*smoothstep(.322,.65,L(veil))*(1.-c);
            // Preserve the bright line of the pendant while bringing the
            // surrounding negative space back down after the pullback.
            float3 darkening=(f<3742?float3(.124,.135,.166):
                (f<4008?float3(.076,.083,.096):float3(.135,.155,.181)));
            c*=1.-darkening*(1.-smoothstep(.661,.995,L(c)));
            if(f>=4210)c*=float3(1.,.917,.803);
        }
        if((f>=4278&&f<4814)||(f>=5618&&f<5750)||(f>=6154&&f<6200)){
            float2 r=(uv-.5)*float2(1.48,1.);
            float dist=dot(r,r);
            c*=1.-.163*smoothstep(.144,.793,dist);
            c+=.043*broad*(1.-c);
            if(f>=4548&&f<4814){
                float2 fall=uv-float2(.503,.497+.211*(1.-smoothstep(77.32,78.12,t)));
                fall.x*=1.78;
                float d=dot(fall,fall);
                float opening=smoothstep(77.146,77.988,t);
                float push=smoothstep(79.336,80.014,t);
                float scattering=.364*exp(-d*5.97)+.289*exp(-d*24.51)+.226*exp(-d*134.);
                c*=1.-.165*opening*smoothstep(.11,.67,d);
                c+=float3(.061,.051,.036)*exp(-d*6.2)*(1.-opening)*smoothstep(75.74,76.34,t);
                c+=opening*float3(1.002,.956,.991)*scattering*(1.-c)*(.87+push*.13);
                float spill=exp(-d*91.)*opening;
                c+=float3(.102,.078,.056)*spill;
            }
        }
        if((f>=4814&&f<4930)||(f>=6288&&f<6354)){
            float2 m=uv-float2(.5,.504);
            float3 high=max(float3(0.),basePlate-local);
            float ring=exp(-dot(m,m)*68.);
            c+=high*.47*ring+.05*float3(.84,.91,.95)*ring*smoothstep(.017,.231,key);
        }
        if((f>=4930&&f<4948)||(f>=5868&&f<5904)){
            c=mix(c,float3(L(c)),.953);
            c+=.039*(1.-smoothstep(.09,.239,L(c)));
            c+=(local-basePlate)*.312;
        }
        if((f>=5082&&f<5216)||(f>=5750&&f<5816)){
            float energy=smoothstep(.16,.934,L(c));
            c+=float3(.121,.104,.098)*energy*(1.-c)+.051*local;
            if(f>=5098&&f<5116)c=mix(c,float3(L(c)),.83);
        }
        if(f>=5282&&f<5354){
            float2 d=abs(uv-.5);
            float line=exp(-d.y*d.y*813.)*exp(-d.x*d.x*39.);
            c+=float3(1.,.96,.92)*line*(.083+.12*L(veil))*smoothstep(88.02,88.32,t)*(1.-smoothstep(88.87,89.134,t));
            // Echoes of the first and last letter disperse at the sides.
            float opening=bell(t,88.574,.349);
            float2 dx=float2(.046+.166*abs(t-88.54),0.);
            c+=.171*opening*(pyramid(img,uv+dx,max(0.,level0+2.79))+pyramid(img,uv-dx,max(0.,level0+2.79)));
        }
        if(f>=5904&&f<6086){
            // The flash passes across the casting. Preserve the contour
            // opposite it so each exposure still has a shadow side.
            float3 ink=max(float3(0),b-a);
            float2 d=(uv-float2(.51+.287*sin(11.24*(t-98.61)),.463+.11*cos(t*9.731)))*float2(1.6,1.);
            float spot=exp(-dot(d,d)*4.29);
            float flare=smoothstep(.078,.378,length(ink));
            c+=(spot-.224)*ink*.901*flare;
            c+=float3(.103,.121,.179)*spot*flare;
            c+=float3(.068,.044,.029)*bell(t,99.51,.173)*exp(-dot(d,d)*2.2);
            c-=float3(.064,.048,.036)*smoothstep(.374,.963,uv.y);
            c+=.102*(c-float3(L(c)));
            float3 flareTint=float3(.021,.047,.054);
            c-=flareTint*(1.-smoothstep(.913,1.105,key));
            c+=float3(.126,.081,.086)*bell(t,99.51,.183)*exp(-pow(abs(uv.x-.529)*6.9,2.))*(1.-c);
        }
        if(f>=6086&&f<6138){
            float2 d=(uv-.5)*float2(1.78,1.);
            float hot=bell(t,102.204,.092);
            float shape=exp(-d.x*d.x*31.-d.y*d.y*3.1);
            c*=float3(.748,.835,.664);
            c+=float3(.002,.011,.023)*smoothstep(.31,.691,abs(uv.y-.5));
            c+=float3(.069,.09,.067)*shape;
            c+=float3(.91,.811,.71)*hot*exp(-dot(d,d)*29.);
            c+=.14*float3(.271,.291,.641)*(1.-smoothstep(102.,102.16,t));
        }
        if(f>=6200&&f<6220){
            float line=exp(-pow(abs(uv.y-.5)*7.6,2.));
            c*=.873+.079*line;
            c+=(local-basePlate)*.327;
            c+=line*(.032+.039*bell(t,103.361,.083));
        }
        if(f>=3072&&f<3208){
            float2 d=(uv-float2(.5,.66))*float2(1.78,1);
            c+=float3(.962,.979,1)*bell(t,53.356,.132)*(.278*exp(-dot(d,d)*31.)+.579*exp(-dot(d,d)*234.));
        }
    }
    c+=light*max(float3(.0),1.-c);
    dest.write(float4(saturate(c),1),xy);
}
