// Reflective hall, river atmosphere, water, sunlight, and physical surfaces.
constant float TAU=6.28318530718f;
constant float PII=3.14159265359f;
constant float NEAR=.008;
constant float FAR=1500.;
constant float3 WHITE=float3(1.,.968,.905);
constexpr sampler tile(coord::normalized,address::repeat,filter::linear,mip_filter::linear);
constexpr sampler viewS(coord::normalized,address::clamp_to_edge,filter::linear,mip_filter::linear);
constexpr sampler envS(coord::normalized,s_address::repeat,t_address::clamp_to_edge,filter::linear,mip_filter::linear);
inline float sqr(float a){return a*a;}
inline float3 sqr(float3 a){return a*a;}
inline float lin(float a,float b,float x){return saturate((x-a)/(b-a));}
inline float cubic(float a,float b,float x){float t=lin(a,b,x);return t*t*(3.-2.*t);}
inline float h2(float2 p){
    float3 a=fract(p.xyx*float3(.1031,.103,.0973));
    a+=dot(a,a.yzx+33.33);return fract((a.x+a.y)*a.z);
}
inline float smoothNoise(float2 p){
    float2 u=fract(p),k=floor(p);u=u*u*(3.-2.*u);
    return mix(mix(h2(k),h2(k+float2(1,0)),u.x),mix(h2(k+float2(0,1)),h2(k+1.),u.x),u.y);
}
inline float fnoise(float2 p){
    float v=0,f=.5;for(int k=0;k<4;k++){v+=f*smoothNoise(p);p=float2(1.6*p.x+1.21*p.y,1.25*p.x-1.62*p.y)+5.3;f*=.5;}return v;
}
inline float lum(float3 col){return dot(col,float3(.2126,.7152,.0722));}
inline float dep(float z){return (z*FAR-FAR*NEAR)/(FAR-NEAR);}
inline float2 rotate2(float2 p,float a){float c=cos(a),s=sin(a);return float2(c*p.x-s*p.y,s*p.x+c*p.y);}
inline float3 nrm(float3 a){return a*rsqrt(max(1.e-12f,dot(a,a)));}
inline float3 lightPoint(float3 p,constant State& s){
    float3 L=s.sun.xyz;
    float3 u=normalize(cross(float3(0,1,0),L)),v=cross(L,u);
    float3 d=(p-s.shadow.xyz)/max(.0001f,s.shadow.w);
    return float3(dot(d,u),dot(d,v),.50-dot(d,L)*.125);
}
vertex float4 inLight(uint id[[vertex_id]],device const Vertex* vs[[buffer(0)]],
                       constant State& s[[buffer(1)]],constant Instance& inst[[buffer(2)]]){
    if(vs[id].mat==PETAL||vs[id].mat==STARDUST||vs[id].mat==CLEARWATER)return float4(2,2,1,1);
    float3 p=(inst.transform*float4(vs[id].p,1)).xyz;
    return float4(lightPoint(p,s),1);
}
inline float shadowing(float3 p,float3 n,depth2d<float> depth,constant State& s){
    if(s.shadow.w<=0)return 1;
    float3 q=lightPoint(p+.00038*s.shadow.w*n,s);
    float a=max(abs(q.x),abs(q.y));
    if(a>1||q.z<.01||q.z>.99)return 1;
    float2 uv=q.xy*float2(.5,-.5)+.5;
    constexpr sampler sh(address::clamp_to_edge,filter::linear,compare_func::less_equal);
    float value=0;
    float radius=1.48/float(depth.get_width());
    for(int i=0;i<8;i++){
        float r=radius*sqrt((i+.5)/8.);
        float2 xy=r*float2(cos(float(i)*2.39996),sin(float(i)*2.39996));
        value+=depth.sample_compare(sh,uv+xy,q.z-.000025);
    }
    return mix(value*.125,1.,cubic(.88,1.,a));
}
// A broad key on the carved stone. Estimate the contact distance in
// the light's orthographic depth map. Projecting the receiving plane
// for each tap keeps the shadow off the eyelid on a grazing angle.
inline float plasterShadow(float3 p,float3 n,depth2d<float> depth,constant State& s){
    if(s.shadow.w<=0)return 1.;
    float3 q=lightPoint(p+.00045*s.shadow.w*n,s);
    float a=max(abs(q.x),abs(q.y));
    if(a>1.||q.z<.01||q.z>.99)return 1.;
    float2 uv=q.xy*float2(.5,-.5)+.5;
    float3 L=s.sun.xyz,u=normalize(cross(float3(0.,1.,0.),L)),v=cross(L,u);
    float2 slope=float2(dot(n,u),-dot(n,v))*(.25/max(.245,dot(n,L)));
    constexpr sampler readZ(coord::normalized,address::clamp_to_edge,filter::nearest);
    constexpr sampler shadowTap(address::clamp_to_edge,filter::linear,compare_func::less_equal);
    float px=1./float(depth.get_width());
    float sum=0.,hits=0.;
    for(int i=0;i<10;i++){
        float2 offset=float2(cos(i*2.39996),sin(i*2.39996))*(.00118*float(i));
        float dist=(q.z+dot(offset,slope))-depth.sample(readZ,uv+offset);
        float w=cubic(.00038,.0041,dist);
        sum+=w*min(dist,.075);hits+=w;
    }
    float width=s.world.w==2?.92:.57;
    float radius=clamp(width*sum/(hits+1.51),1.52*px,.022);
    float value=0.;
    // Rotate the sampling disk through one revolution over the shutter.
    float spin=6.283185*fract(s.timing.z*.381966);
    float2 rot=float2(cos(spin),sin(spin));
    for(int i=0;i<24;i++){
        float r=radius*sqrt((i+.5)/24.);
        float2 xy=r*float2(cos(float(i)*2.39996),sin(float(i)*2.39996));
        xy=xy*rot.x+float2(-xy.y,xy.x)*rot.y;
        float z=q.z+dot(xy,slope)-.000052;
        value+=depth.sample_compare(shadowTap,uv+xy,z);
    }
    return mix(value/24.,1.,cubic(.88,1.,a));
}
struct Pxl {
    float4 pos[[position]];
    float3 v;
    float3 norm;
    float3 tint;
    float2 uv;
    uint mat[[flat]];
    float attr;
    float3 op;
    float4 flags[[flat]];
};
vertex Pxl place(uint id[[vertex_id]],device const Vertex* vs[[buffer(0)]],
                 constant State& s[[buffer(1)]],constant Instance& inst[[buffer(2)]]){
    Vertex a=vs[id];Pxl out;
    out.op=a.p;out.flags=inst.data;
    out.v=(inst.transform*float4(a.p,1)).xyz;
    out.norm=(inst.transform*float4(a.n,0)).xyz;
    if(a.mat==LEAF||a.mat==STEM){
        float wind=s.frame.z*(s.frame.w<96. ? .68 : 1.8)+out.v.x*1.13+out.v.y*.41;
        out.v+=float3(.029*sin(wind)+.019*sin(wind*2.5),.037*cos(wind),.013*sin(wind*3))*a.attribute;
    }
    float3 p=out.v-s.eye.xyz;
    float z=dot(p,s.aim.xyz);
    float2 xy=float2(dot(p,s.right.xyz)/(s.right.w*s.eye.w),dot(p,s.up.xyz)/s.eye.w);
    out.pos=float4(xy+s.timing.xy*2*z/s.frame.xy,dep(z),z);
    out.tint=a.c;out.uv=a.uv;out.attr=a.attribute;out.mat=a.mat;
    return out;
}
vertex float4 canvas(uint id[[vertex_id]]){
    return float4(float2((id<<1)&2,id&2)*2.-1.,1.,1.);
}
inline float3 ray(float2 uv,constant State& s){
    float2 q=(uv-.5)*float2(2,-2)-s.timing.xy*2/s.frame.xy;
    return normalize(s.aim.xyz+s.eye.w*(s.right.xyz*q.x*s.right.w+s.up.xyz*q.y));
}
inline float3 daylight(float3 rd,float mip,constant State& s,texture2d<float> july,texture2d<float> dusk){
    float2 uv=float2((atan2(rd.x,rd.z)-s.shape.y)/TAU+.597,acos(clamp(rd.y,-1.f,1.f))/PII);
    float a=s.shape.x;float3 v=0;
    if(a>.00001)v+=july.sample(envS,uv,level(mip)).rgb*a*.66;
    if(a<.99999)v+=dusk.sample(envS,uv,level(mip)).rgb*(1.-a)*float3(.46,.34,.274);
    if(s.world.w==1)v*=float3(.18,.28,.5);
    if(s.world.w==2)v*=float3(.02,.065,.155);
    if(s.world.w==4){
        float3 haze=float3(.114,.245,.49)*(.81+.36*cubic(.98,.21,rd.y));
        v=(v*float3(1.243,1.376,1.657)+haze)*float3(.82,.923,1.);
        v=mix(v,float3(.97,.742,.83)*lum(v)*1.16,cubic(.45,1.,lum(v))*.71);
    }
    v*=s.world.z;
    return v;
}
inline float3 studio(float3 d,float rough,constant State& s){
    float h=d.y,u=atan2(d.x,d.z)+s.shape.w;
    float sky=cubic(-.67,.78,h);
    float3 c=mix(float3(.006,.006,.009),float3(.135,.157,.186),sky);
    float w=rough*.65;
    float a=sin(u*4.5+.7*h);
    float b=cos(u*8.5-.27*h);
    float l=abs(sin(u*2.5+.14));
    c*=.19+.75*cubic(.0,.18+w,cos(3*u+2.*h));
    c+=WHITE*1.34*cubic(.4-w,.43+w,h)*cubic(.56+w,.54-w,h);
    c+=float3(.62,.71,1.)*1.11*cubic(.028+w,.002,abs(h+.28-.13*sin(3.*u)));
    c+=WHITE*2.2*cubic(.2+w,.11-w,l)*cubic(.55+w,.31,abs(h-.24*cos(u*4.0)));
    c+=float3(.87,.91,1.)*3.3*cubic(.095+w,.002,abs(a))*cubic(.81,.53,abs(h+.14*sin(5.*u)));
    c+=float3(.81,.86,1.)*2.3*cubic(.135+w,.085-w,abs(b))*cubic(.49,.21,abs(h-.48));
    c+=float3(.88,.95,1.)*4.5*cubic(.76,.99,h)+WHITE*1.8*cubic(-.65,-.84,h);
    c+=s.accent.rgb*(.09+1.6*s.air.z)*cubic(.14+w,.01,abs(h+.2*sin(u)))*(.5+.5*cos(u));
    c+=s.second.rgb*(.12+2.2*s.air.z)*cubic(.11+w,0.,abs(h-.24*sin(u)))*(.5-.5*cos(u));
    return c*(.65+.35*s.second.w);
}
inline float3 reflectWorld(float3 d,float rough,constant State& s,texture2d<float> j,texture2d<float> v){
    float3 col=studio(d,rough,s);
    if(s.shape.z>.0){
        float3 a=daylight(d,rough*6.+1.8,s,j,v);
        a*=mix(.19,1.,cubic(-.3,.17,d.y));
        col=mix(col,a+.19*col,s.shape.z*.91);
    }
    return col;
}
inline float3 airy(float3 P,float3 D,float z,constant State& s){
    float3 p=P-s.center.xyz;
    float3 v=D;
    float l=clamp(-dot(v.xz,p.xz)/max(.0001,dot(v.xz,v.xz)+.025),0.f,min(65.f,z));
    float3 m=p+v*l;
    float beam=exp(-.049*dot(m.xz,m.xz)/max(.1,s.world.x));
    float lumina=cubic(-8.,9.,m.y+1.5);
    float a=atan2(D.x,D.z);
    float curtains=.60+.21*cos(a*21.+.7)+.09*cos(a*47.+.03*s.frame.z)+.05*cos(a*92.);
    curtains+=.23*smoothNoise(float2(a*12.+.042*s.frame.z,1.));
    float3 c=beam*(.17+.8*lumina)*curtains*float3(.82,.883,1.)*.225;
    c+=float3(1.,.95,.8)*beam*beam*lumina*lumina*.17;
    return c*s.air.x*cubic(0.,6.,z);
}
inline float3 haze(float3 c,float3 w,constant State& s){
    float z=length(w-s.eye.xyz);
    float f=exp(-z*s.fog.w);
    float3 d=normalize(w-s.eye.xyz);
    float3 air=s.fog.rgb;
    if(s.shape.z>.1)air+=s.sunRGB.rgb*pow(saturate(dot(d,s.sun.xyz)),13.f)*.37*s.shape.z;
    float3 a=mix(air,c,f);
    if(s.shape.z<1&&s.air.x>0)a+=airy(s.eye.xyz,d,z,s)*(1.-s.shape.z)*mix(.17,.75,cubic(21.,32.,z));
    return a;
}
inline float3 background(float3 d,constant State& s,texture2d<float> july,texture2d<float> dusk){
    float3 c=float3(.0018,.0031,.006);
    if(s.shape.z<1){
        c+=airy(s.eye.xyz,d,150.,s);
        c+=s.fog.rgb*(.18+.33*saturate(d.y+.2));
        c+=s.second.rgb*.025*s.air.z*(.5+.5*d.x)+s.accent.rgb*.014*s.air.z*(.5-.5*d.x);
    }
    if(s.shape.z>.0){
        float3 ray=d;
        if(s.world.w==4&&s.shape.w>1.)
            ray=nrm(d+(d-s.aim.xyz)*(s.shape.w-1.)+float3(0.,-.251,0.));
        float3 sky=daylight(ray,.4,s,july,dusk);
        float k=pow(saturate(dot(d,s.sun.xyz)),90.f);
        sky+=k*s.sunRGB.rgb*s.sun.w*.17;
        sky=mix(s.fog.rgb*.83,sky,cubic(-.1,.05,d.y));
        if(s.world.w==2){
            float2 q=float2(atan2(d.x,d.z),asin(d.y))*370.;
            float seed=h2(floor(q));sky+=smoothstep(.994,.9998,seed)*exp(-dot(fract(q)-.5,fract(q)-.5)*38.)*.54;
        }
        c=mix(c,sky,s.shape.z);
    }
    return c;
}
// A sum of gravity swells, shorter capillary waves and a circular disturbance.
inline float3 waveData(float2 pos,float t,float footprint,float amp,float ripple){
    float2 f=float2(0);
    float h=0;
    float l=2.1;
    for(int j=0;j<10;j++){
        float angle=float(j)*2.399963+.41;
        float2 axis=float2(cos(angle),sin(angle));
        float a=dot(pos,axis)*l+sqrt(9.81*l)*t*(j%2?1.:-1.)+.75*sin(1.2*pos.x+pos.y*.19+t*.85);
        float w=(.047+.026*cos(j*1.3))*cubic(4.,.38,footprint*l);
        f+=axis*(w*cos(a));h+=w/l*sin(a);
        l*=1.78;
    }
    float2 q=pos*float2(15,28)+float2(t*.8,t);
    f+=float2(smoothNoise(q)-.5,smoothNoise(q*1.9+19.)-.5)*.22*cubic(.2,.006,footprint);
    float r=length(pos);
    f+=ripple*pos/max(.01,r)*.22*cos(r*23.-t*9.)*exp(-r*.17);
    return float3(h,f)*amp;
}
// Looking into Snell's window. Distance to the ceiling is measured along the
// view ray, so that the surface and shaft parallax survive the camera rise.
inline float3 depths(float3 D,constant State& s,texture2d<float> j,texture2d<float> dusk){
    float t=s.frame.z;
    float3 O=s.eye.xyz,L=s.sun.xyz;
    float dy=s.water.y-O.y;
    float hit=max(.01,dy)/max(.019,D.y);
    float3 w=O+D*hit;
    float3 n0=waveData(w.xz,t*.56,hit*s.eye.w*2./s.frame.y,s.water.z,0.);
    w+=D*clamp(n0.x/max(.05,D.y),-.24,.24);
    float3 dh=waveData(w.xz,t*.56,hit*s.eye.w*2./s.frame.y,s.water.z,0.);
    float3 N=normalize(float3(dh.y,-1.,dh.z));
    float3 U=refract(D,N,1.3333);
    float3 blue=s.fog.rgb;
    float3 absorption=exp(-float3(.41,.187,.133)*hit);
    float3 glow=float3(.25,.65,.93)*pow(saturate(dot(D,L)),3.);
    float3 up=blue*(.16+.49*cubic(-.22,.72,D.y))+.033*glow;
    float3 ripple=float3(.001,.091,.128)*sqr(saturate(dot(D,-N)));
    if(dot(U,U)>.05){
        float3 b=daylight(U,1.,s,j,dusk);
        float k=pow(saturate(dot(U,L)),5.);
        ripple+=b*float3(.24,.56,.85)+k*(.9+23.*pow(saturate(dot(U,L)),215.))*s.sunRGB.rgb;
    }
    ripple+=float3(.7,1.,1.)*5.2*pow(saturate(dot(reflect(-L,-N),D)),74.);
    float edge=cubic(.02,.32,D.y);
    float3 c=up+ripple*absorption*edge;
    // Low-frequency sheets of light converge on the submerged print.
    float2 uv=(D.xz-L.xz*(D.y/L.y));
    float l=length(uv);
    float a=atan2(uv.y,uv.x);
    float spread=.24+.68*smoothNoise(float2(a*15.4+t*.114,1.3))+.71*smoothNoise(float2(a*21.-t*.12,1.));
    float sheets=0.;
    for(int k=0;k<4;k++){
        float2 p=O.xz+(D.xz-D.y*L.xz/L.y)*(k+1.63)*2.3+dy*L.xz/L.y;
        sheets+=pow(smoothNoise(p*1.57+float2(.14*t,-.29*t)),3.);
    }
    c+=s.sunRGB.rgb*(.049*spread*spread+.08*sheets)*exp(-l*3.04)*cubic(-.15,.82,D.y);
    c+=float3(.091,.5,.87)*.141*pow(saturate(dot(D,L)),21.);
    return c;
}
struct Lit {float4 color [[color(0)]];float z [[depth(any)]];};
fragment Lit atmosphere(float4 position[[position]],constant State& s[[buffer(1)]],
            texture2d<float> july[[texture(0)]],texture2d<float> dusk[[texture(1)]],
            depth2d<float> shade[[texture(10)]],texture2d<float> reflected[[texture(11)]]){
    float2 uv=position.xy/s.frame.xy;
    if(s.water.x<0)uv=position.xy/float2(round(s.frame.xy.x*(QUALITY>1?1.:.5)),ceil(s.frame.y*(QUALITY>1?1.:.5)));
    float3 D=ray(uv,s);
    float3 col=background(D,s,july,dusk);float z=FAR;
    if(s.world.w==3){
        col=depths(D,s,july,dusk);
        z=min(FAR,max(.02,s.water.y-s.eye.y)/max(.0001,D.y)*dot(D,s.aim.xyz));
    }else if(s.water.x>.5&&D.y<-.00001&&s.eye.y>s.water.y){
        float wt=s.frame.z*(s.frame.w<96. ? .24 : .68);
        float d0=(s.water.y-s.eye.y)/D.y,d=d0;
        float3 w=s.eye.xyz+D*d;
        float fp=d0*2.*s.eye.w/s.frame.y;
        float3 dh=waveData(w.xz,wt,fp,s.water.z,s.world.y);
        d=max(.001,d0+dh.x/min(-.045,D.y));w=s.eye.xyz+D*d;
        dh=waveData(w.xz,wt,fp,s.water.z,s.world.y);
        // Motion of a circular wave packet at the point of contact.
        if(s.stock.w>0.){
            float age=s.stock.w;
            float r=max(.0001,length(w.xz));
            float x=r-.346*age;
            float phase=(r-.297*age)*138.;
            float envelope=exp(-sqr(x/(.031+.108*age))-1.63*age);
            dh.yz+=w.xz/r*(.318*envelope*cos(phase))*cubic(.0,.074,age);
        }
        if(s.world.w==8){
            float2 shift=w.xz*float2(186.,247.)+wt*float2(3.1,5.8);
            float hi=cubic(.012,.001,fp);
            dh.yz+=hi*(float2(smoothNoise(shift),smoothNoise(shift*.86+79.))-.5)*.231;
        }
        float3 n=normalize(float3(-dh.y,1.,-dh.z));
        float3 rd=reflect(D,n);
        float3 R=background(rd,s,july,dusk);
        float a=saturate(dot(n,-D));
        float fres=.043+.957*pow(1.-a,4.f);
        float3 L=s.sun.xyz,H=normalize(L-D);
        float sunVis=shadowing(w,n,shade,s);
        float3 glint=(pow(saturate(dot(n,H)),730.)*5.+pow(saturate(dot(n,H)),2700.)*23.)*s.sunRGB.rgb*s.sun.w;
        if(s.edits.w>0)glint*=s.edits.w;
        float3 beneath=mix(float3(.005,.011,.019),float3(.012,.054,.062),s.shape.z);
        beneath*=.34+.8*sunVis;
        if(s.water.w>.001){
            float2 offset=float2(dot(n.xz,s.right.xz),dot(n.xz,s.aim.xz));
            float2 suv=uv+offset*float2(.13,.14)*(.65+.75*a);
            float fade=cubic(.001,.036,min(min(suv.x,suv.y),min(1.-suv.x,1.-suv.y)));
            float3 other=reflected.sample(viewS,suv,level(.7+1.7*abs(offset.y))).rgb;
            R=mix(R,other,fade*s.water.w);
        }
        if(s.world.w==15.){
            // Long ripples break the vertical image of the plinth in the pool.
            float w0=smoothNoise(w.xz*float2(2.94,14.43)+float2(wt,4.1*wt));
            float w1=smoothNoise(w.xz*float2(6.12,35.6)+float2(-wt,5.17*wt));
            float v=(.69*w0+.31*w1-.5)*cubic(.627,.821,uv.y);
            float2 screen=uv+float2(.073*v+.131*dh.y,.159*v+.21*dh.z);
            float3 mirror=reflected.sample(viewS,screen,level(.181+1.14*cubic(.697,1.,uv.y))).rgb;
            R=(.868+.472*v)*mirror*float3(1.012,1.039,1.101)+float3(.013,.014,.012)*exp(-sqr(.98*uv.x-.51)*8.);
            R+=float3(.026,.031,.026)*exp(-sqr((uv.y-.663-.042*dh.y)*283.))*cubic(.46,.25,uv.x);
            fres=max(.864,fres);
            R*=.72+.56*cubic(.26,.864,w0+.17*dh.z);
            if(s.edits.w>=0.){
                // A second, lower-frequency swell breaks the reflected steps
                // and keeps a coherent, vertical band of light under the stone.
                float2 flow=w.xz*float2(1.63,3.46)+float2(-.39,1.63)*wt;
                float sw=smoothNoise(flow)-.49;
                float band=smoothNoise(w.xz*float2(3.47,11.17)+float2(.76,2.29)*wt)-.49;
                float damp=cubic(.642,.816,uv.y);
                float2 drift=float2(.106*sw+.031*band+.043*dh.y,.051*sw+.052*band+.113*dh.z);
                float2 face=uv+drift*damp;
                face.y+=.061*cubic(.683,.993,uv.y);
                float3 m=reflected.sample(viewS,face,level(.24+.31*damp)).rgb;
                float3 ripple=reflected.sample(viewS,face+float2(.022*sw,.017*v),level(.61)).rgb;
                float3 sheen=mix(m,ripple,.241)*float3(1.041,1.107,1.232);
                float gloss=.377+1.151*cubic(-.304,.219,band+.171*sw);
                R=R*.172+(.831+.161*damp)*sheen*gloss;
                R*=(1.-.251*damp*exp(-sqr(14.*(uv.x-.496))));
                float facet=cubic(.063,.309,sw+.71*band);
                R+=float3(.123,.117,.101)*facet*pow(saturate(lum(m)*2.11),.567)*damp;
                R+=float3(.009,.012,.009)*exp(-sqr((uv.x-.45)*4.))*(1.06+sw);
                R+=float3(.06,.057,.051)*exp(-sqr((uv.y-.663-.04*dh.y)*317.))*cubic(.471,.25,uv.x);
            }
            glint*=.15; beneath=float3(.006,.0063,.0057);
        }
        if(s.world.w==8){
            float r=exp(-sqr((uv.x-.562+.151*(uv.y-.211)+dh.y*.049)*14.12));
            float rip=pow(saturate(dot(n,H)),2048.);
            glint=glint*.137+float3(1.,.812,.746)*r*rip*5.98;
            R=R*float3(.308,.287,.279)+.004;
            float streaks=smoothNoise(w.xz*float2(156.,264.)+float2(-.04,5.41)*wt)*.624
                          +smoothNoise(w.xz*float2(338.,529.)+wt*float2(.016,-3.71))*.376;
            float show=pow(cubic(.23,.815,streaks),2.);
            float gloss=exp(-sqr((rd.x+.21-.013*wt/10.)*6.1)-sqr((rd.y-.106)*9.84));
            R*=.257+show*1.29;
            R+=(gloss*show+.072*show)*float3(.921,.827,.802)*.64;
            R*=.25+.75*cubic(.834,.69,uv.x); glint*=.084+.93*r; R+=float3(1.,.821,.706)*(31.3*r+.173)*cubic(.716,.868,streaks)*(.81+.19*sunVis);
        }
        if(s.world.w==12.){
            float t=s.frame.z;
            // Fine capillary highlights break up the reflection, with a
            // second expanding disturbance timed to the entrance of the bass.
            float2 pos=w.xz*float2(7.4,21.3);
            float grain=.68*smoothNoise(pos+t*float2(1.,2.5))+.32*smoothNoise(pos*1.86+t*float2(.77,2.9));
            float wake=pow(saturate(.5+.5*cos(15.*length(w.xz)-t*13.+dh.y*4.)),3.);
            float fire=cubic(.571,.851,grain)*exp(-sqr((uv.x-.51)*7.4));
            R*=.049+.321*grain+.579*wake;
            R+=float3(.967,.841,.75)*(.183*wake+3.87)*fire*max(.18,lum(R)*2.);
            glint*=.31;
            beneath*=float3(.237,.191,.161);
        }
        float3 water=mix(beneath,R,fres*.9+.12)+sunVis*glint;
        float3 fog=(s.fog.rgb*.84+pow(saturate(dot(D,L)),34.)*s.sunRGB.rgb*.42);
        water=mix(fog,water,exp(-d*s.fog.w*.46));
        col=mix(col,water,cubic(420.,200.,d));
        z=min(FAR,d*dot(D,s.aim.xyz));
    }
    // Focus the reflection nearer its virtual image. The depth buffer
    // still uses the intersection of the ray with the water surface.
    float focusZ=z;
    if((s.world.w==12.||s.world.w==15.)&&D.y<-.00001&&s.water.x>.5){
        float ratio=s.up.w/max(z,.001);
        focusZ=s.up.w/(1.+.97*tanh((ratio-1.)*.071));
    }
    Lit o;o.color=float4(min(col,float3(54.)),focusZ);o.z=saturate(dep(z)/z);return o;
}
inline float3 triplanar(texture2d<float> t,float3 p,float3 n,float mip){
    float3 w=sqr(sqr(n));w/=max(.0001,w.x+w.y+w.z);
    return t.sample(tile,p.zy,level(mip)).rgb*w.x+t.sample(tile,p.xz,level(mip)).rgb*w.y+t.sample(tile,p.xy,level(mip)).rgb*w.z;
}
inline float3 perturb(texture2d<float> t,float3 p,float3 n,float scale,float mip){
    float3 w=sqr(sqr(n));w/=max(.0001,w.x+w.y+w.z);
    float2 a=t.sample(tile,p.zy,level(mip)).xy-.5;
    float2 b=t.sample(tile,p.xz,level(mip)).xy-.5;
    float2 c=t.sample(tile,p.xy,level(mip)).xy-.5;
    return nrm(n+scale*(float3(0,-a.y,a.x)*w.x+float3(b.x,0,b.y)*w.y+float3(c.x,-c.y,0)*w.z));
}
inline float3 spectrum(float u){return .54+.46*cos(TAU*(u+float3(.0,-.333,.333)));}

// A local, parallax-correct light field for the crown of the organ.
// Reflection and transmission see the central crystal, both satellites,
// the tall soft box above and the slit lights at the rear of the hall.
inline float3 organRoom(float3 p,float3 d,float softness,constant State&s){
    float a=atan2(d.x,d.z)+s.shape.w*.16;
    float h=d.y,w=softness;
    float3 c=float3(.009,.011,.019)+float3(.021,.024,.032)*cubic(-.6,.66,h);
    float peak=.037+.16*cos(1.5*a+1.91);
    c+=float3(.18,.193,.239)*cubic(.19+w,.021,abs(peak-h))*(.58+.42*cos(a*2.));
    float panel=abs(sin(2.5*a+.37)+.041*h);
    c+=float3(.884,.861,.924)*1.78*cubic(.086+w,.021, panel)*cubic(.831,.21,abs(h-.21));
    c+=float3(.677,.723,1.)*.76*cubic(.041+w,.001,abs(.224*cos(a*2.5)-.38-h));
    c+=WHITE*.59*cubic(.64,1.,h);
    c+=WHITE*2.38*cubic(.348+w,.027,length(d-nrm(float3(.21,.68,.446))));
    float2 A=p.xz,D=d.xz;
    for(int j=0;j<3;j++){
        float2 mid=j==0?float2(0):j==1?float2(-1.023,.417):float2(.841,.61);
        float k=max(.001,dot(D,D));
        float dist=clamp(dot(mid-A,D)/k,0.,25.);
        float width=j==0?.313:.092;
        float delta=length(A+dist*D-mid);
        float y=p.y+d.y*dist;
        float v=(j==0?cubic(3.67,2.31,abs(y)):
            j==1?cubic(1.39,1.17,abs(y+.49)):cubic(1.48,1.21,abs(y-.637)));
        v*=cubic(.021,.137,dist);
        float lit=cubic(width+w,width*.61,delta);
        float stria=.57+.37*sin(y*6.9+delta*25.17)+.14*cos(delta*67.4+2.31*y);
        float3 hue=mix(float3(1.),spectrum(.261*y+delta*3.04)*1.52,.54);
        c+=v*lit*hue*(.711+2.143*stria);
    }
    return c;
}
inline float3 polishedFold(Pxl in,float3 P,float3 N,float3 V,constant State&s){
    float orientation=s.relic.z>0.?s.relic.y:s.water.y;
    float3 p=(P-float3(0,s.relic.x,0))/(s.relic.z>0.?s.relic.z:s.water.z);
    p.xz=rotate2(p.xz,orientation);
    float3 normal=N;
    float z=in.attr;
    if(z>=24.)return float3(.017,.019,.022)+.058*sqr(dot(N,V));
    float n=.313*cos(p.x*1.73-p.z*1.61+7*p.y+.5*z);
    normal=nrm(normal+float3(.014*sin(p.y*6.78+p.x*5.33),.027*cos(5.1*p.z+n+p.y*16.33),.016*n));
    // Fine flow marks compress towards the edges of the moving folds.
    float2 waves=float2(16.*p.x+2.4*p.z,64.7*p.y+12.31*p.x+1.4*p.z);
    float w0=smoothNoise(waves+float2(.81*z,-.23*s.frame.z));
    float w1=smoothNoise(waves*1.63+float2(.13*s.frame.z,7.98*z));
    normal=nrm(normal+float3(.023*(w0-.5),.052*(w1-.5),.016*(w0*w1-.25)));
    float3 R=reflect(-V,normal);
    R.xz=rotate2(R.xz,orientation);
    float fres=1.-saturate(dot(N,V));
    float3 env=organRoom(p,R,.026,s);
    float3 D=refract(-V,normal,.658);
    D.xz=rotate2(D.xz,orientation);
    float3 ray0=refract(-V,normal,.706),ray2=refract(-V,normal,.607);
    ray0.xz=rotate2(ray0.xz,orientation);
    ray2.xz=rotate2(ray2.xz,orientation);
    float3 refr=float3(organRoom(p,ray0,.0,s).r,organRoom(p,D,.0,s).g,organRoom(p,ray2,.0,s).b);
    float3 facing=float3(.82,.864,1.);
    float thin=cubic(.08,.66,fres);
    float partial=(.017+.071*thin)*cubic(.34,.51,p.y);
    float3 c=env*facing*(.161+.397*fres);
    c+=refr*partial;
    // A continuous broad highlight catches the lower rolled lip.
    float f=abs(R.y-.201-.19*R.x);
    c+=float3(.871,.908,1.241)*(.097*cubic(.141,.009,f)+1.08*cubic(.032,.0021,f))*cubic(.32,.92,abs(R.x));
    c+=float3(.201,.216,.344)*pow(fres,6.);
    float glint=pow(saturate(dot(R,nrm(float3(-.19,.667,.77)))),66.);
    c+=WHITE*glint*.73;
    float shard=cubic(.417,.81,p.y)*cubic(.571,.04,abs(p.x));
    float3 prismatic=spectrum(3.64*R.y+1.17*R.x+.065*p.y);
    c+=shard*prismatic*(.031+.718*cubic(.37,.019,abs(R.x))*cubic(.661,.241,abs(R.y)));
    float lip=cubic(.33,.96,R.z)*cubic(.56,.04,abs(R.y-.09));
    c+=lip*(WHITE+float3(.11,.05,.21))*(.057+.281*pow(saturate(1.-abs(p.x)),4.));
    float rc=exp(-10.71*p.x*p.x-49.1*sqr(p.y+.061));
    float mirror=cubic(.069,.001,abs(R.y-.571-.413*R.x));
    c+=rc*float3(.92,.913,1.)*(.016+3.641*mirror);
    c+=WHITE*(.11+1.79*cubic(.07,.007,abs(R.y-.37)))*rc;
    c*=.44+.756*cubic(.141,.39,abs(.41-R.y+.31*p.x));
    c+=.008;
    c*=.485+.341*cubic(.0,.47,abs(R.y-.052));
    float s0=.36+.64*cubic(-.91,.871,sin(4.36*p.x+2.201*R.z+2.14*p.z+2.04*s.frame.z));
    c*=.61+.39*s0;
    float3 field=float3(1.12,1.087,1.19);
    float3 B=nrm(R+.109*float3(cos(p.x*7.8+p.y*28.+R.y*.57),sin(12.41*p.x+6.73*R.y),0.));
    float shaft=abs(B.x+.317*B.z-.27*sin(B.y*5.39));
    float reflection=cubic(.231,.061,shaft)*cubic(.83,.21,abs(B.y+.19*B.z));
    float hot=cubic(.053,.008,abs(B.y-.13*sin(4.83*B.x)-.216));
    c+=field*reflection*(.112+.291*rc+.47*cubic(.14,.01,abs(dot(B,nrm(float3(-.29,.64,.71))))));
    c+=rc*field*(hot*2.43+1.476*reflection)*cubic(.221,.12,abs(p.y));
    c+=rc*(.003+.008*abs(R.y)+.072*pow(.5+.5*sin(p.x*31.-5.1*R.y),4.));
    c+=field*pow(fres,11.)*(.146+.67*cubic(.017,.872,cos(7.41*p.x+3.13*p.y)));
    float caustic=exp(-27.4*sqr(p.x+.119))*cubic(.30,.601,p.y);
    float bend=1.64*p.y+.426*p.x+R.y*.251+sin(6.2*p.x-1.71*p.z)*.022;
    float3 edgeLight=pow(.5+.5*cos(TAU*(bend*3.6+float3(.02,-.288,.303))),float3(1.76));
    c+=caustic*(.003+.696*edgeLight)*(.316+1.381*cubic(.324,.027,abs(R.y-.692)));
    float3 whiteSlit=float3(.913,.938,1.081)*pow(cubic(.11,.008,abs(B.y-.24+.33*B.x)),2.);
    c+=whiteSlit*(.239+3.83*caustic);
    float glaze=exp(-61.7*sqr(abs(p.x)-.658)-13.38*sqr(p.y+.26*p.x-.96));
    c+=glaze*field*(.024+3.811*cubic(.101,.007,abs(B.x-.027)));
    float3 planeDir=nrm(float3(.12,.228,1.));
    float spec=abs(dot(B,planeDir)-.471);
    c+=WHITE*(.031+2.37*cubic(.137,.009,spec))*(.051+rc)*cubic(.93,.41,abs(B.x));
    c+=field*.071*pow(.5+.5*cos(p.x*27.+19.*p.y+R.x*17.+B.z*3.71),12.)*(.173+fres);
    c+=rc*WHITE*2.84*cubic(.039,.004,abs(B.y-sin(6.17*B.x)*.274-.28));
    float probe=cubic(.91,.297,abs(p.y))*cubic(.187,.457,abs(p.x));
    c+=field*pow(cubic(.23,.012,abs(B.z-.661)),3.)*probe*(.144+fres*.157);
    c+=field*2.11*pow(saturate(dot(B,nrm(float3(.564,-.353,.611)))),95.);
    c+=.046*(1.-cubic(.01,.289,abs(p.y+.094)))*cubic(.59,.13,abs(p.x));
    float3 cloud=float3(.811,.857,1.086);
    float caustics=pow(.5+.5*sin(31.7*p.y+3.934*p.x+2.317*B.z+sin(p.x*21.07+3.7*B.x)),10.);
    c+=cloud*rc*caustics*(.71+3.71*cubic(.231,.011,abs(B.x-.34)));
    c*=mix(float3(1.),cloud,.511*rc);
    c+=float3(.019,.021,.028)*cubic(.11,.47,abs(p.x));
    c+=float3(.006,.005,.009);
    float under=cubic(-.471,-.82,p.y);
    float below=cubic(.171,.727,-p.y)*cubic(.651,.21,abs(p.x));
    float3 flare=pow(spectrum(.73*p.x+4.67*p.y+R.y*.43),float3(1.51));
    c+=below*flare*(.069+.38*cubic(.21,.03,abs(R.z-.201)));
    c+=.072*WHITE*exp(-1.913*sqr(p.x)-61.*sqr(p.y+.739))*(.47+R.x*R.x);
    c*=.571+.261*under+.428*cubic(.36,.73,abs(p.x));
    float chain=cubic(.062,.007,abs(R.y-.214+.324*R.x));
    c+=float3(.91,.961,1.237)*rc*(.67*chain);
    float3 sunRay=nrm(B+float3(.019*cos(24.5*p.x+6.71*p.y),.043*sin(91.3*p.y+6.21*B.x+23.*p.x),.0));
    float glintRay=dot(sunRay,nrm(float3(-.841,.187,.37)));
    float hotSpot=cubic(.086,.003,abs(glintRay-.09));
    c+=float3(.81,.913,1.22)*hotSpot*(.392+4.17*rc)*cubic(.43,.121,abs(p.y));
    c+=field*pow(fres,9.)*(.14+.113*under);
    c+=.081*exp(-3.741*p.x*p.x-3.217*sqr(p.y+.31))*cubic(.126,.492,abs(p.x));
    c*=1.-.524*under;
    if(z==6. || z==6.5)c*=.69;
    float column=exp(-21.21*sqr(p.x+.071));
    float top=cubic(.324,.81,p.y);
    float3 tintDispersion=float3(-.025,0.,.026);
    float pitch=p.y+(.154+.123*top)*p.x;
    float h0=mix(.541,.911,top);
    float direction=pitch-h0+.063*R.y+.041*(.37-R.z);
    float3 bendRay=direction+tintDispersion+.011*sin(p.x*8.67+B.x);
    float3 stripe=exp(-sqr(bendRay)*2691.)+.711*exp(-sqr(bendRay+.073)*5217.);
    c+=cubic(.21,.337,p.y)*column*stripe*(1.17+6.146*cubic(.226,.087,abs(p.x+.107)));
    c+=float3(1.)*column*exp(-sqr(direction)*4121.)*(.721+.601*B.x);
    c+=float3(.51,.476,.813)*exp(-sqr(pitch+.843)*531.)*column;
    float3 beam=pow(spectrum(3.593*direction+.047),float3(3.));
    c+=.316*beam*column*cubic(.361,.479,p.y);
    if(z<1.5)c*=.604+.433*cubic(.241,.11,abs(p.x+.104));
    // Fluted silver returns carry small, sharp images of the light panels.
    float metallic=exp(-6.43*sqr(p.x+.033)-73.*sqr(p.y+.058+.156*p.x));
    float glass=p.y+.179*p.x+.021*sin(p.x*12.1+2.4*B.z)+.021*B.y;
    float panelA=exp(-sqr(glass+.023)*3023.);
    float panelB=exp(-sqr(glass+.105+.037*B.x)*6623.);
    float jitter=smoothNoise(float2(p.x*76.+B.x*1.7,p.y*136.+B.y));
    float shape=cubic(.71,.26,abs(p.x));
    float f0=cubic(.234,.561,jitter);
    c*=1.-.556*cubic(.301,.146,abs(p.y))*cubic(.73,.18,abs(p.x));
    c+=float3(.877,.896,1.31)*metallic*(3.46*panelA+4.81*panelB)*(.107+1.13*f0)*shape;
    c+=.79*field*cubic(.061,.009,abs(B.x+.437*B.z))*cubic(.329,.04,abs(p.y))*f0;
    float3 margin=float3(.243,.156,.089)*cubic(.012,.351,p.y);
    c+=cubic(.31,.69,abs(p.x))*float3(.012,.016,.009)*margin;
    float inset=exp(-16.37*sqr(p.y+.743)-8.19*sqr(p.x+.051));
    c+=inset*pow(spectrum(7.11*p.y+1.781*p.x+.149*B.x),float3(3.2))*(.051+.477*cubic(.251,.071,abs(B.x)));
    c+=inset*float3(.291,.471,.586)*cubic(.151,.021,abs(B.y+.341*R.x-.153));
    c+=field*cubic(.043,.006,abs(B.y-.292+R.x*.381))*(.15+.51*f0);
    c*=1.-.463*cubic(.474,.18,abs(p.x))*cubic(.43,.261,abs(p.y));
    float spot=exp(-17.46*sqr(p.x-.046)-19.47*sqr(p.y+.054));
    c+=spot*float3(.923,.917,1.23)*(7.56*panelA+8.17*panelB+.11)*(.19+.81*f0);
    float sparkle=exp(-148.*sqr(p.x+.219)-184.*sqr(p.y+.116));
    c+=sparkle*float3(1.,1.09,1.29)*(.12+3.17*cubic(.223,.107,abs(B.y)));
    c+=float3(.89,.981,1.312)*cubic(.031,.003,abs(R.y-.43*R.x))*exp(-44.*sqr(p.y-.781)-6.87*sqr(p.x-.51))*4.17;
    c=mix(float3(lum(c)),c,.781+.38*top+.234*inset);
    c*=.811+.167*cubic(.231,.582,abs(p.y));
    float3 shaftTint=spectrum(.77+3.81*p.y+.969*p.x+.211*B.y);
    c+=float3(.021,.022,.024)*cubic(.38,.89,abs(p.x));
    c+=shaftTint*exp(-17.5*sqr(p.x+.071)-76.72*sqr(p.y+.173*p.x-.553))*(.29+1.67*cubic(.17,.026,abs(R.x-.34)));
    c+=.43*float3(.861,1.043,1.26)*pow(saturate(dot(R,nrm(float3(.137,.903,.34)))),61.);
    if(z>13.71)c*=.397;
    float directional=exp(-9.18*sqr(p.x+.05)-96.3*sqr(p.y+.214*p.x-.566));
    c+=pow(spectrum(7.46*p.y+1.342*p.x+.21*R.y),float3(2.61))*directional*1.147;
    c+=field*(.043+1.33*cubic(.033,.006,abs(B.x+.19*B.y)))*cubic(.851,1.12,abs(p.x));
    float iris=exp(-16.*sqr(p.x+.037)-85.*sqr(p.y+.111+.167*p.x));
    c+=float3(.84,.913,1.32)*iris*(.343+3.861*cubic(.27,.026,abs(B.y-.11*sin(B.z*8.74))))*f0;
    if(z>5.61&&z<5.9)c+=field*pow(spectrum(.714+4.7*glass+.21*B.z),float3(1.31))*(.82+1.117*abs(B.y));
    float extrude=cubic(.06,.88,abs(p.x));
    float edgeRim=cubic(.236,.069,abs(B.y+.73*B.x+.091*sin(B.z*4.71)));
    c*=.742+.062*extrude+.17*rc;
    c+=rc*float3(.912,.931,1.261)*pow(cubic(.06,.002,abs(B.y+.59*B.x-.432)),2.1)*2.43;
    c+=cubic(.67,1.16,abs(p.x))*edgeRim*field*.378;
    c+=float3(.86,.91,1.18)*rc*pow(cubic(.17,.011,abs(B.z-.71)),3.5)*1.81;
    float point=cubic(.713,.314,abs(p.x))*exp(-115.4*sqr(p.y+.11+.139*p.x));
    c+=point*field*pow(saturate(dot(B,nrm(float3(.174,.36,.842)))),11.7)*4.13;
    float lower=cubic(-.51,-.924,p.y);
    c+=float3(.038,.043,.056)*lower;
    if(z>13.71)c*=.69;
    float mid=exp(-114.*sqr(p.y+.054+.14*p.x)-11.31*sqr(p.x+.041));
    c+=float3(.93,.891,1.33)*mid*pow(saturate(cos(27.1*p.y+.786*R.y+13.73*B.x+.336)),14.)*1.497;
    c*=1.-.191*exp(-141.*sqr(p.y-.109+.086*p.x)-3.31*sqr(p.x));
    float gleam=pow(saturate(1.-abs(B.z-.427+B.y*.61)),37.)*cubic(.042,.638,w0);
    c+=float3(.97,.967,1.241)*(2.631*gleam+.037)*exp(-3.713*sqr(p.x))*cubic(.241,.013,abs(p.y));
    c+=float3(.783,.94,1.34)*rc*pow(cubic(.491,.121,abs(B.y-.443)),3.)*cubic(.523,.756,w1)*3.73;
    c+=float3(.742,.461,.42)*pow(saturate(dot(R,nrm(float3(.814,.322,.471)))),73.)*.334;
    c*=1.-.214*cubic(.71,1.131,abs(p.x))*cubic(.31,.15,abs(p.y));
    return c*in.tint*(.787-.281*rc+.044*cos(26.31*p.x+R.y*6.83));
}
// Caustic breakup on the cleaved facets of a clear prism. Three slightly
// different exit angles keep the dispersed colours attached to the glass.
inline float3 crystalPipe(Pxl in,float3 P,float3 N,float3 V,constant State&s){
    float u=in.uv.x,y=in.uv.y;
    float seed=in.attr;
    float orientation=s.relic.z>0.?s.relic.y:s.water.y;
    float3 p=(P-float3(0,s.relic.x,0))/(s.relic.z>0.?s.relic.z:s.water.z);
    float2 D=V.xz;
    float r=dot(N,V);
    float4 salt=sin(float4(.87,5.17,1.57,4.3)*seed);
    float2 x=float2(u*3.468,y*9.456)+salt.xz*57.4;
    float2 uv2=x*1.89;
    float off=.21*smoothNoise(x*.711)+.209*smoothNoise(x*3.82);
    off+=.063*h2(floor(uv2*.791))+.056*h2(floor(x*2.91));
    float2 v=x+float2(off*2.03,off*1.28);
    float slice=abs(sin(5.71*v.x+3.1*v.y+sin(v.x*3.17)*.81));
    float fracture=fnoise(v*1.53)+.08*slice;
    float fine=smoothNoise(x*float2(9.86,4.731));
    float height=.54+.72*cubic(-2.3,1.63,p.y);
    float gap=cubic(.247,.021,min(u,1.-u));
    float seedLight=cos(seed*16.85+.79*D.x+1.21*D.y);
    float3 ref=refract(-V,N,.679);
    float angle=fracture+.093*salt.z+.056*seedLight+.037*r+.013*ref.x+.043*fine;
    float facet=cubic(.386,.583,angle);
    float3 sColor=spectrum(.151*y+.57*sin(v.y*.573)+3.19*fracture+.61*ref.x+salt.w);
    float3 c;
    float3 phase=float3(-1.17,0,1.041)*(.366+.573*abs(.56-r));
    float3 beams=.71*cos(3.146*angle+phase+1.37*sin(v.x*2.91));
    float3 h=sin(7.1*v.x+2.7*v.y+.927*seed+phase*1.34+beams);
    float3 glare=sin(3.271*x.x-3.09*x.y+6.41*fracture+phase*1.19);
    float3 refraction=angle+.087*h+.086*glare+.073*phase;
    float3 white=smoothstep(float3(.548),float3(.621),refraction);
    float3 plane=.016+white*(.23+1.341*facet);
    plane*=.69+.41*seedLight+.491*slice;
    float3 edges=pow(saturate(1.-abs(h*.71+glare*.39)),float3(14.));
    float3 color=spectrum(3.614*fracture+.617*off+seed*.737)*cubic(.061,.439,gap);
    c=(.18*color+plane+edges*.448)*(.37+.91*cubic(.326,.66,fine+slice*.21));
    c+=.024*sColor+.008;
    c*=.086+.944*cubic(.268,.573,fracture+.067*slice+.027*glare.x);
    c*=.091+.975*cubic(.16,.41,abs(u-.446)+.17*fracture+.18*salt.y+.12);
    c*=.714+.53*cubic(.181,.711,fracture);
    c*=.17+1.221*height*height;
    c*=.201+.923*cubic(-2.218,-1.41,p.y);
    c*=1.-.67*gap;
    float vertical=cubic(-2.21,-.51,p.y);
    c*=1.131+1.47*vertical;
    c+=.023+.108*vertical+.241*cubic(.411,.658,fracture);
    c*=.32+.68*cubic(.002,.064,abs(u-.017));
    float3 stone=spectrum(x.y*.43+fracture+ref.x*.933);
    c*=mix(float3(1.04,1.,.936),stone*1.69,.357);
    c*=.17+.83*cubic(.071,.174,gap*.23+fine);
    if(in.tint.g>.5)c=mix(c,WHITE*(.031+1.28*cubic(.41,.541,fracture))*(.641+.36*r),.994);
    if(p.y<-.9)c=mix(c,lum(c)*float3(1.041,1.,.872),.617*cubic(-1.18,-1.62,p.y));
    c*=1.-.243*cubic(1.24,1.882,p.y);
    c+=WHITE*.139*exp(-8.72*sqr(p.y-.607));
    c*=1.+1.97*cubic(-1.86,-3.04,p.y);
    if(in.tint.g>.5)c=mix(.841*c,float3(.011+1.043*cubic(.413,.553,fracture)),.436);
    c*=1.+.451*cubic(-.35,-.71,p.y)*cubic(-1.67,-1.13,p.y);
    float slit=cubic(.139,.043,abs(u-.18-.051*sin(6.*y+seed*.14)));
    c*=1.-.803*slit*cubic(-1.09,-1.77,p.y);
    c*=1.-.29*cubic(1.13,2.15,p.y);
    float fineRays=sin(v.y*2.197+v.x+salt.x*3.43)+.4*cos(v.y+1.81*v.x);
    float glitter=pow(saturate(1.-abs(fineRays)*.85),4.);
    float dark=cubic(-.191,-.517,p.y)*cubic(-1.697,-1.17,p.y);
    c*=1.-.84*glitter*(.23+.77*dark);
    c+=c*.31*cubic(.47,1.06,p.y);
    c*=1.401-.541*cubic(.917,1.611,p.y)-.51*cubic(-.43,-.624,p.y);
    c*=1.-.93*cubic(.297,.081,abs(seedLight-.13+sin(v.x+v.y*.61)*.53));
    c*=1.-.931*cubic(.151,.017,abs(sin(2.09*v.x+v.y*.817+salt.y*6.01)));
    c*=cubic(-.31,.19,p.y)*.237+.848;
    c*=1.+1.036*cubic(-1.311,-2.043,p.y);
    c*=1.+.181*cubic(-.25,-.63,p.y)*cubic(-1.67,-1.32,p.y);
    float3 local=p;
    local.xz=rotate2(local.xz,orientation);
    float radius=abs(local.x+.018*sin(p.y*1.68));
    float channel=cubic(.009+.147*cubic(-1.47,-3.141,p.y),.003,radius);
    c*=1.-.967*cubic(-1.371,-1.831,p.y)*channel;
    c=mix(c,lum(c)*float3(1.,1.026,.912),.439*cubic(-1.32,-1.68,p.y));
    c+=.011*WHITE;
    float3 glassRay=pow(spectrum(.291*v.x+.434*fracture+.267*ref.x),float3(1.79));
    if(in.tint.g<.5)c*=mix(1.,.177+2.99*glassRay,.931*dark);
    c+=dark*pow(spectrum(.443*v.x+fracture+.02*salt.x),float3(2.9))*.301;
    if(in.tint.g>.5){
        float aperture=cubic(.041,.36,abs(u-.461));
        float base=.016+1.17*cubic(.331,.457,fracture+.043*glare.y);
        c=mix(c,float3(.989,.998,1.023)*base*(1.04-.86*aperture*gap),.833);
        c*=1.-.941*cubic(.164,.057,abs(v.x+.26*v.y-floor(v.x+.26*v.y)-.311))*cubic(-1.31,-.71,p.y);
        c*=1.-.912*cubic(-.831,-1.239,p.y)*cubic(.142,.038,abs(u-.431));
        c*=1.14+.286*cubic(-1.638,-.412,p.y);
        float window=.413+1.177*cubic(.081,.441,abs(u-.614));
        c=mix(c,float3(.618,.592,.487)*window,.55*cubic(-1.087,-1.357,p.y));
        c*=1.-.331*cubic(-.964,-1.21,p.y);
        c*=1.26+.964*cubic(.84,.31,abs(p.y));
    }
    // The cleavages line up across neighbouring facets but split the
    // transmitted image at different angles for each wavelength.
    float2 vein=float2(local.x*23.46,local.y*9.01);
    vein+=float2(.83,-.38)*fnoise(vein+float2(.83,local.z));
    float3 dif=float3(-.111,.034,.16)+vein.x+.54*vein.y+.171*sin(4.31*vein.y);
    float3 trench=pow(saturate(.5+.5*cos(dif*5.37)),float3(5.49));
    float mask=cubic(.41,.284,abs(local.x))*(.26+.69*cubic(.13,-.532,p.y));
    c*=1.-.921*mask*trench;
    float split=cubic(.127,.006,abs(fract(vein.x*.617+.253*vein.y)-.571));
    c*=1.-.971*split*(.67+.27*glitter);
    c*=1.046+.247*mask;
    float outer=cubic(.63,.873,abs(local.x));
    c=mix(c,float3(1.,.991,.921)*lum(c),outer*.69);
    c*=1.+outer*cubic(-.96,-.44,p.y)*.336;
    float notch=cubic(.091,.017,abs(fract(vein.x*.137+vein.y*.148+.47*fracture)-.719));
    c*=1.-.971*notch*outer;
    c*=float3(1.057,1.031,.993);
    c*=1.+.24*cubic(-.291,-.601,p.y)*cubic(-1.61,-1.217,p.y);
    float edgeShadow=exp(-108.*sqr(local.x+.061-.057*sin(4.67*p.y))-2.17*sqr(p.y-.131));
    c*=1.-.717*edgeShadow*cubic(.191,.472,off);
    c+=WHITE*(.021+.037*cubic(.411,.714,fracture));
    return c;
}


fragment float4 material(Pxl in[[stage_in]],constant State& s[[buffer(1)]],
          texture2d<float> july[[texture(0)]],texture2d<float> dusk[[texture(1)]],
          texture2d<float> timber[[texture(2)]],texture2d<float> timberN[[texture(3)]],
          texture2d<float> chalk[[texture(4)]],texture2d<float> chalkN[[texture(5)]],
          texture2d<float> basalt[[texture(6)]],texture2d<float> basaltN[[texture(7)]],
          texture2d<float> print[[texture(8)]],depth2d<float> shade[[texture(10)]],
          texture2d<float> skinMap[[texture(12)]]){
    if(s.water.x<0&&in.v.y<s.water.y-.008)discard_fragment();
    float3 eye=s.eye.xyz,P=in.v,A=in.op,V=nrm(eye-P),N=nrm(in.norm);
    if(dot(N,V)<0)N=-N;
    float3 L=s.sun.xyz,H=nrm(L+V),R=reflect(-V,N);
    float z=dot(s.aim.xyz,P-eye);
    float facing=saturate(dot(N,V)),edge=1.-facing,f5=edge*edge*edge*edge*edge;
    uint m=in.mat;
    float3 tint=in.tint,base=in.tint,c=0;
    float time=s.frame.z;
    float vis=m==CARVED?plasterShadow(P,N,shade,s):shadowing(P,N,shade,s);
    float3 key=s.sunRGB.rgb*s.sun.w;
    float h=saturate(dot(N,L)),sp=saturate(dot(N,H));
    float mip=clamp(log2(max(.001,z*2.*s.eye.w*1400./s.frame.y)),.0,7.);
    float coreDistance=length(P-s.center.xyz);
    float coreGlow=s.center.w/(1.6+coreDistance*coreDistance);
    if(m==GAZE){
        float2 tex=in.uv;
        float k=s.frame.w-40.;
        float border=max(max(-tex.x,tex.x-1.),max(-tex.y,tex.y-1.));
        float3 skin=skinMap.sample(viewS,tex,bias(6.61*cubic(-.037,.014,border))).rgb;
        float sky=cubic(.641,.811,tex.x)*cubic(.061,-.036,tex.y);
        skin=mix(skin,float3(.429,.482,.658),sky*.711);
        float2 o=(tex-float2(.644,.371))*float2(1.77778,1.);
        float2 f=float2(dot(o,float2(.726,.688)),dot(o,float2(-.688,.726)))/float2(.136,.061);
        float r=length(f);
        float lid=cubic(.311,.353,tex.y+.181*(tex.x-.642))*cubic(.479,.445,tex.y-.398*(tex.x-.642));
        float wet=cubic(1.085,.842,r)*lid;
        float3 normal=nrm(float3(o*4.47,1.-.26*r*r)+float3(.159,.289,0.));
        float3 ray=reflect(-V,normal);
        float3 daylightInEye=daylight(ray,1.69,s,july,dusk);
        float h=dot(ray,L);
        float2 horizon=float2(o.x*14.8,o.y*13.-.181*sin(k*.422));
        float drift=exp(-79.*sqr(horizon.y+.475-.21*horizon.x+.134*sin(horizon.x*4.+time*1.2)));
        float glint=pow(saturate(h),468.)+drift*.217;
        float spec=exp(-sqr((r-.846)*21.))*cubic(.421,.514,tex.y)*.47;
        float3 c=skin*float3(.956,1.071,1.36)*(.771+.53*saturate(dot(N,L)));
        c+=wet*(daylightInEye*float3(.081,.136,.193)+float3(.887,.931,1.)*(glint*.46+spec*.37));
        float thru=cubic(.27,.93,tex.x)*(.63+.25*cos(k*.71));
        c+=float3(.015,.018,.023)+.094*thru*float3(1.,.742,.511);
        c+=float3(.693,.836,1.)*exp(-sqr((tex.x-.961)*8.)-sqr((tex.y-.27)*4.));
        return float4(min(c,20.),z);
    }
    if(m==CINDER){
        float3 sky=studio(R,.18,s);
        float g=cubic(.39,.89,abs(R.y));
        float3 f=tint*(.861+.251*abs(dot(N,L))+.13*sky+.28*g);
        f+=float3(.217,.219,.542)*(.489+.566*h)*tint+.12*pow(edge,3.)*tint;
        c=f;
    }else if(m==FOLD){
        // The silver sheet has a pearly core and a very thin, broken rim
        // of iridescence. Broad sources stay legible in the small knot.
        float3 soft=studio(R,.22,s);
        float3 face=float3(.981,.946,.913)*(.12+.18*abs(N.y)+.18*vis*h);
        float sky=cubic(-.23,.29,R.y+.32*cos(atan2(R.x,R.z)*2.+s.shape.w));
        float spec=pow(saturate(dot(R,nrm(float3(-.48,.39,.69)))),4.1);
        float3 silver=(face+.397*soft+sky*.67+spec*2.48)*(.31+.69*vis);
        float3 fringe=spectrum(R.z*.7+R.x*.2+P.y*.43)*edge*.19;
        c=tint*(silver+fringe+key*(.12+.18*vis)*h+coreGlow*.189);
        c+=float3(.517,.613,.937)*pow(edge,3.);
    }else if(m==VEIL){
        float2 o=in.uv;
        float f=o.y*2.-1.;
        float feather=cubic(.52,.996,abs(f));
        float3 cream=float3(.792,.803,.894);
        float3 reflection=studio(R,.37,s);
        float3 sheen=.104*reflection+.144*pow(edge,2.);
        float broad=pow(abs(dot(N,L)),1.22);
        float turn=cubic(-.59,.83,R.y+.38*sin(6.*o.y));
        float fleck=smoothNoise(o*float2(140.,11.)+in.attr);
        float wash=.077+.417*broad*(.74+.26*vis)+.327*turn;
        c=tint*(cream*wash+sheen+key*vis*h*.103+float3(.153,.161,.273)*pow(sp,8.));
        c*=.814+.186*vis;
        c*=.977+.044*fleck;
        c+=.071*feather*float3(.72,.824,1.)+.089*coreGlow;
        if(s.world.w==15.||s.world.w==16.){
            float lit=.69+.23*broad+.27*turn;
            float3 pigment=float3(.102,.126,.172);
            float crease=.394+.592*cubic(-.49,.53,R.z+.123);
            c=tint*(pigment*lit*crease+.0041*reflection+.041*pow(sp,14.)+.011*pow(edge,2.));
            c*=in.attr>1.?float3(.47,.458,.394):float3(1.019,.956,1.04);
            if(s.edits.w>=0.&&in.attr<1.){
                float accent=cubic(.276,.561,o.x);
                c*=1.042-.548*accent+.542*accent*cubic(-.17,.651,R.y);
                c+=float3(.091,.107,.164)*pow(saturate(dot(N,normalize(float3(.41,.57,-.79)))),9.)*accent;
            }
        }
        if(s.world.w==12.){
            float crease=cubic(.61,.963,sin(o.y*14.+o.x*12.1+fleck*.533+in.attr));
            float3 polish=studio(R,.106,s);
            float3 a=tint*(.019+.164*wash+.232*crease*turn);
            c=.126*c+a+(.463+.267*crease)*polish*(.086+.553*f5+.099*abs(dot(N,L)));
            c+=float3(.93,.864,.88)*(.387*pow(feather,5.)+.13*crease);
        }
    }else if(m==SAPPHIRE){
        // A lapidary cut: reflected sky on the table, two refracted
        // families of dark and pale facets under the crown. Coordinates
        // stay with the jewel even when the bands turn independently.
        float3 d=refract(-V,N,.571);
        float3 world=reflectWorld(R,.043,s,july,dusk);
        float2 uv=in.uv;
        float p=in.attr;
        float x=uv.x+.421*uv.y+.19*d.x-.178*d.z+.31*sin(2.76*p);
        float y=uv.y-.387*uv.x+.06*V.y+.271*d.y;
        float a=abs(sin(3.14159*(x+.35*y+.29*R.x)));
        float b=abs(sin(4.771*(y-.56*x-.19*R.y)-p*7.14));
        float line=pow(1.-a,12.)+.62*pow(1.-b,7.);
        float refl=.5+.5*cos(p*13.74+2.5*d.z+4.75*R.y+1.61*x-1.27*y);
        float depth=.5+.5*sin(4.11*p+4.71*d.x+2.1*R.z);
        float3 ink=mix(float3(.002,.006,.042),float3(.009,.066,.36),depth);
        float3 pool=mix(ink,float3(.027,.534,1.87),refl*refl*(.31+.69*a));
        pool+=float3(.11,.871,1.89)*(.091+.98*depth)*line;
        pool+=float3(.62,1.,1.91)*pow(saturate(1.-abs(d.y+.556*d.x+.3*sin(p))),19.)*.42;
        float glint=pow(sp,231.)*vis*14.4+pow(saturate(dot(R,nrm(float3(-.71,.52,.375)))),76.)*2.7;
        c=pool*tint*(.713+.34*vis)+world*(.047+.81*f5)+key*glint;
        c+=float3(.076,.151,.456)*edge*edge;
    }else if(m==TUBE){
        float3 sky=studio(R,.098,s);
        float3 dim=float3(.012,.015,.021);
        float2 uv=in.uv;
        float bevel=cubic(.932,1.,abs(uv.y*2.-1.));
        c=tint*(dim+sky*(.064+.116*bevel+.331*f5)+.132*pow(edge,.53));
        c+=WHITE*pow(sp,371.)+.077*edge+bevel*float3(.11,.092,.084);
        if(s.world.w==15.){
            float strip=pow(1.-abs(R.x),87.)+.37*pow(saturate(1.-abs(R.x-.64)),32.);
            c*=tint*.27;
            c+=tint*(strip*float3(.099,.134,.143)+.033*pow(edge,3.));
            if(s.edits.w>=0.)c+=tint*float3(.276,.294,.353)*pow(saturate(1.-abs(R.x+.071)),41.);
        }
    }else if(m==QUARTZ){
        c=crystalPipe(in,P,N,V,s)*(s.relic.z>0.?s.relic.w:s.world.y);
    }else if(m==RHODIUM){
        c=polishedFold(in,P,N,V,s);
    }else if(m==FLUTE){
        float u=in.uv.x;
        float ridges=.181+.791*cubic(.006,.052,abs(fract(3.71*u+.13)-.5));
        ridges*=cubic(.0,.11,u)*cubic(1.,.77,u);
        float behind=dot(N,float3(0,0,1));
        float panel=1.;
        if(in.attr<.5){
            float dots=cubic(.025,.009,abs(u-.127))+.63*cubic(.016,.006,abs(u-.241))+.42*cubic(.011,.003,abs(u-.42));
            panel=.017+(1.-.996*saturate(dots))*cubic(.016,.093,u)*cubic(.941,.754,u);
        }
        c=float3(1.,.993,.981)*tint*(.17+ridges*.896)*cubic(.24,.88,abs(behind))*panel;
        if(in.attr<0)c=in.attr<(-1.5)?WHITE*.27:float3(.0026,.002,.00231);
        c*=.657+.524*cubic(-1.,2.11,P.y);
        if(in.attr>2.71)c*=cubic(.0,.316,u)*cubic(1.,.817,u)*(.71+.124*cos(u*9.71));
        if(in.attr>=.91&&in.attr<1.11)c+=.013;
        // Project the red orbit through the glass on the near side. Its
        // plane and basis vectors agree with orbitLights in the scene.
        if(in.attr>=.9 && in.attr<1.1 && P.z>4.1){
            float3 D=-V,O=float3(.012,-.2788,0.);
            float3 A=float3(3.894,2.245,1.041),B=float3(-.374,.6481,4.602);
            float3 axis=cross(A,B);
            float k=dot(axis,D);
            if(abs(k)>.05){
                float T=dot(O-eye,axis)/k;
                float3 hit=eye+D*T-O;
                float r=length(float2(dot(cross(hit,B),axis),dot(cross(A,hit),axis)))/dot(axis,axis);
                float arc=abs(r-1.)/clamp(length(float2(dfdx(r),dfdy(r))),.001,.015);
                c+=float3(.481,.035,.057)*exp(-.5*sqr(arc*212./s.frame.y))*cubic(.0,.061,T-length(P-eye));
            }
        }
    }else if(m==VERDIGRIS){
        float glint=pow(saturate(dot(N,H)),31.);
        float d=.107+.393*h;
        c=tint*(d+.233*abs(dot(N,L)))+float3(1.,.874,.331)*glint*.716;
    }else if(m==CLEARWATER){
        float3 ref=reflectWorld(R,.026,s,july,dusk);
        float3 D=refract(-V,N,.75);
        float3 F=nrm(R*.48+N*.27+D*.61);
        float3 v=reflectWorld(F,.045,s,july,dusk);
        float3 tint2=mix(tint,WHITE,.41);
        float rim=pow(1.-facing,2.);
        float band=abs(cos(R.x*2.36+R.z*2.74)*.33+R.y);
        float dispersion=.047f+.21f*rim;
        float3 zone=spectrum((band*6.+F.z*1.5)*.26+P.y*.14);
        float3 glint=(.23+zone*.6)*cubic(dispersion,0.,band);
        c=ref*(.18+.83*rim)*tint2+(v*.25+glint*1.88)*tint;
        c+=key*(pow(sp,938.)*6.27+.18*pow(sp,27.))*vis;
        c+=(.41+.61*zone)*rim*.72+coreGlow*tint*.421;
        c+=sqr(tint)*pow(saturate(1.-abs(F.y+.24)),5.)*.41;
    }else if(m==OCCULT){
        c=tint*(.0027+.17*f5+.0023*sqrt(h));
        c+=tint*pow(edge,22.f)*1.39;
    }else if(m==LAMP||m==FIRE||m==ICE||m==EMBER||m==STARDUST||m==NEEDLE){
        c=tint;
        if(m==FIRE)c*=s.accent.rgb;
        if(m==ICE)c*=s.second.rgb;
        if(m==LAMP)c*=s.air.w;
        if(m==NEEDLE)c*=.09+1.3*pow(.5+.5*cos(in.attr*TAU-s.frame.w*1.570796),4.);
        if(m==EMBER)c*=mix(s.accent.rgb,s.second.rgb,step(.5,in.attr));
        if(m==STARDUST)c*=.38+.62*pow(sin(in.attr+time*1.2),2.);
    }else if(m==SILVER||m==MIRROR||m==BRASS||m==BLACKGLASS||m==PRISM||m==GEM||m==LIQUID||m==CHIME||m==VOIDMETAL||m==OPAL||m==SKYGLASS||m==RUBY){
        float rough=m==SILVER?.19:(m==BRASS?.114:(m==VOIDMETAL?.26:.018));
        float3 sky=reflectWorld(R,rough,s,july,dusk);
        float3 glint=key*vis*(pow(sp,1200.)*7.+pow(sp,100.)*.4);
        float3 patina=m==BRASS?float3(1.,.614,.26):float3(.936,.953,1.);
        float3 fill=.041*key*h*vis+.004+coreGlow*.06;
        c=(sky*(.52+.5*f5)+fill+glint)*patina*tint;
        if(m==BLACKGLASS||m==VOIDMETAL){
            c=(c*(.046+f5*.53)+.005*tint);
        }
        if(m==SILVER){
            float h=R.y,a=atan2(R.x,R.z)+s.shape.w;
            float stripe=sin(a*1.5+.73*h);
            float high=cubic(.12,.71,h);
            float3 pearly=mix(float3(.022,.033,.053),float3(1.12,1.18,1.33),high);
            pearly+=float3(1.,.96,.91)*(1.97*cubic(.47,.071,abs(stripe))*cubic(.71,.31,abs(h))+
                    .69*cubic(.42,.0,abs(h+.44+.07*sin(a*3.))));
            pearly+=1.71*pow(saturate(dot(R,nrm(float3(1,-.3,.77)))),6.);
            pearly*=.26+.74*cubic(.04,.27,abs(h-.173*cos(a)));
            c=mix(c,(pearly+glint*.39)*tint,.91);
            float edgeLight=smoothstep(.91,1.,sin(28.*in.uv.x+43.*in.uv.y));
            c+=tint*float3(.14,.15,.17)*(.083+.29*N.y*N.y+.047*edgeLight);
        }
        if(m==OPAL||m==LIQUID){
            float3 irid=spectrum(N.y*.64+N.z*.4+.24*sin(P.y*2.+time)+edge*.8);
            c=mix(c,c*irid*1.59,m==OPAL?.57:.24);
            c+=irid*edge*edge*.11;
        }
        if(m==PRISM||m==GEM||m==CHIME||m==SKYGLASS||m==RUBY){
            float3 t=refract(-V,N,.665);
            float r=sin(A.y*5.43+in.attr*4.2);
            t.xz=rotate2(t.xz,.8*sin(in.attr*14.7)+.28*r);
            float3 refr=studio(t,.0,s);
            float3 caustic=spectrum(1.23*R.y+N.x+.19*r+in.attr*.17);
            float f=.132+.8*f5;
            float3 body=refr*.31*mix(float3(.84,.93,1.),caustic*1.4,.42);
            body+=pow(saturate(dot(V,L)),26.)*key;
            body+=coreGlow*(caustic*.27+.09)*(.48+.45*r);
            body*=.36+1.61*pow(abs(sin(A.y*31.+A.x*13.+in.attr*148.)),6.);
            c=mix(body*tint,sky*tint,f)+glint;
            if(m==GEM)c*=.56;
            if(m==RUBY)c=tint*(.11+sky*.5+edge*1.5)+.15*sky*f5;
            if(m==SKYGLASS)c=mix(c,daylight(R,1.,s,july,dusk),.39);
            if(m==CHIME)c+=tint*max(0.,.91-abs(in.uv.x-.5)*5.)*.3;
        }
    }else{
        float rough=.6,occlusion=1.;
        float wrap=.04,transmit=0.;
        if(m==WOOD){
            float2 uv=in.uv+in.attr*float2(3.013,.712);
            float3 al=timber.sample(tile,uv).rgb;
            float3 tn=timberN.sample(tile,uv).rgb*2.-1.;
            float3 tang=nrm(dfdx(P)*dfdy(uv).y-dfdy(P)*dfdx(uv).y);
            N=nrm(N+.48*(tang*tn.x+cross(N,tang)*tn.y));
            base*=al*1.34;rough=.48;
            if(s.world.w==8.){
                float damp=cubic(.169,.034,P.y+.021*smoothNoise(P.xz*86.));
                base*=1.-.4*damp;
                c+=(float3(.029,.021,.018)+float3(.036,.021,.008)*smoothNoise(P.zy*81.))*damp;
                c+=float3(.183,.169,.141)*damp*pow(saturate(1.-dot(N,V)),3.1)*(.31+tn.x*tn.x);
            }
        }
        if(m==PRINT){
            float2 st=in.uv;float border=min(min(st.x,1.-st.x)*.667,min(st.y,1.-st.y));
            float noise=fnoise(st*93.8);
            float3 ink=print.sample(viewS,st).rgb;
            float3 gold=float3(.71,.44,.146);
            if(border<.005+noise*.011)discard_fragment();
            float rim=1.-cubic(.011,.016,border-.009*noise);
            base=mix(ink*1.25+float3(.026,.016,.001),gold,rim*.82)*tint;
            base=mix(base,float3(.54,.36,.124),.94*cubic(.016,.017,border)*cubic(.018,.017,border));
            base*=.81+.46*noise;rough=.51;wrap=.14;
            if(s.world.w==21.){
                float2 corner=max(abs(st-.5)-float2(.425,.452),0.)*float2(.667,1.);
                if(length(corner)>.045-.005*fnoise(st*291.))discard_fragment();
                float chip=smoothNoise(st*41.7)*smoothNoise(st*92.6);
                float grain=fnoise(st*212.+fnoise(st*55.)*3.);
                base*=.79+.24*grain+.18*chip;
                base=mix(base,base*float3(.63,.717,.434),.43*cubic(.4,.0,st.y));
            }
            if(in.flags.z>0)base+=ink*in.flags.z;
        }
        if(m==CARVED||m==IVORY||m==PEARL){
            float plane=m==CARVED?cubic(.506,.323,abs(A.x+.037))*cubic(.49,.68,A.z)*cubic(-.89,-.65,A.y)*cubic(.28,.146,A.y):0.;
            float3 coord=A*(m==CARVED?.761:.53);
            float3 albedo=triplanar(chalk,coord,N,mip);
            float grain=triplanar(chalk,coord*3.+.61,N,mip+1.).g;
            N=perturb(chalkN,coord,N,m==PEARL?.12:(m==CARVED?.458-.251*plane:.76),mip);
            N=perturb(chalkN,coord*3.,N,m==CARVED?.162-.071*plane:.23,mip+1.);
            occlusion=m==CARVED?mix(.16,1.,pow(saturate(in.attr),3.5)):.96;
            base*=float3(.72,.706,.69)*(.48+.91*albedo+.38*grain);
            rough=.59;wrap=.093;
            if(m==CARVED){
                if(in.flags.y>.5){
                    float zc=dot(s.center.xyz-s.eye.xyz,s.aim.xyz);
                    float3 onPlane=eye-V*(zc/max(.001,dot(-V,s.aim.xyz)));
                    float r=length(onPlane-s.center.xyz);
                    if(r>1.134)discard_fragment();
                    float rim=cubic(1.019,1.134,r);
                    base*=1.-rim*.83;
                    c+=float3(1.,.081,.026)*cubic(1.103,1.136,r)*1.37;
                }
                base*=float3(1.087,1.007,1.044);
                occlusion=mix(.163,1.,pow(saturate(in.attr),2.03+.59*plane));
                wrap=.167;
                float stains=smoothNoise(A.xy*5.+A.z*2.41)*.61+.39*smoothNoise(A.zy*9.72-A.x*3.);
                float stone=triplanar(chalk,coord*1.906+.029,N,mip+.8).g;
                base*=.88+.241*grain;
                base=mix(base,mix(base,float3(.72,.698,.734)*in.tint,.28),plane);
                base*=1.-.34*cubic(.52,.87,stains)*cubic(.51,.147,stone);
                N=perturb(chalkN,coord*4.97,N,.321*stains*(1.-.64*plane),mip+1.4);
                if(s.world.w==0.&&s.shape.x==1.){
                    float pocks=smoothNoise(A.xz*41.+A.y*17.)*.44+.56*smoothNoise(A.xy*16.+A.z*11.);
                    base*=1.-.31*cubic(.68,.86,pocks);
                    N=perturb(chalkN,coord*3.48,N,.34-.186*plane,mip+1.);
                }
                rough=.74;
            }
            if(m==CARVED&&in.flags.z>.5){
                float r=releaseBeat(A)-in.flags.x;
                // The last band of limestone lights up before the
                // individual fragments leave the surface.
                r+=.081*(grain-.5)+.043*(smoothNoise(68.*A.xz+11.*A.y)-.5);
                if(r<0.)discard_fragment();
                float3 vein=mix(float3(.34,.617,1.07),float3(1.11,.456,.143),
                                cubic(-.534,.631,A.x+sin(A.y*1.413)*.191));
                c+=vein*(cubic(.147,0.,r)*.381+2.34*cubic(.049,.007,r));
            }else if(in.flags.x>0.){
                float pat=fnoise(A.xy*3.33+A.zz*1.34)*.38+.62*albedo.r;
                // Keep the long seated figure intact at the reveal. The
                // dissolving front moves up from the plinth to the crown.
                float rest=.51*pat+.046*A.y+.014*A.z+.421-in.flags.x;
                if(rest<-.01)discard_fragment();
                c+=float3(1.,.52,.17)*cubic(.064,0.,rest)*2.3;
            }
        }
        if(m==CLIFF||m==DARKROCK){
            float3 q=A*.25;
            float3 tex=triplanar(basalt,q,N,mip);
            float3 tex2=triplanar(chalk,q*.287,N,mip+1.);
            base*=tex*1.4*(.4+tex2);
            base*=.68+.66*in.attr;
            N=perturb(basaltN,q,N,1.12,mip);
            N=perturb(chalkN,q*.287,N,.75,mip);
            if(m==DARKROCK)base*=.42;
            rough=.65;
        }
        if(m==LEAF||m==PETAL||m==SAIL||m==SILK){
            float2 st=in.uv;
            float mid=abs(st.x-.5);
            float v=1.-cubic(.001,.03,mid);
            float vein=pow(.5+.5*cos(44.*st.y-mid*22.),16.);
            base*=.83+.32*st.y+.11*vein+.26*v+.1*pow(edge,3.f);
            transmit=m==LEAF?.66:.89;rough=.48;wrap=.26;
            if(m==LEAF&&s.stock.w<-.5){
                float network=sin(451.*st.y-68.*mid+7.*smoothNoise(st*39.));
                float cells=fnoise(st*float2(147.,219.));
                float flecks=fnoise(st*float2(18.,39.)+cells*.43);
                float pools=cubic(.36,.69,smoothNoise(st*float2(1.9,3.4)+float2(.164*time,0.)));
                float micro=cubic(.72,.97,network);
                base*=float3(.68+.44*pools,.84,.87)*(.41+.61*pools+.32*flecks+.49*cells+.12*micro);
                base+=float3(.109,.143,.041)*cubic(.35,.51,mid)*flecks;
                rough=.36;transmit=.51;
            }
            if(m==LEAF&&s.world.w==4){
                float canopy=cubic(.13,.87,smoothNoise(P.xz*.447+P.y*.19));
                base*=mix(.68,1.67,canopy);
                transmit=.391;rough=.59;wrap=.19;
                occlusion=.55+.45*cubic(-12.,.159,P.y);
            }
            if(m==SAIL||m==SILK){
                base*=.83+.08*cos(st.x*98.)+.25*smoothstep(.82,1.,st.y);
                c+=reflectWorld(R,.23,s,july,dusk)*.1*edge*tint;
            }
        }
        if(m==PLUME){
            float2 uv=in.uv;
            float f=uv.x*2.-1.;
            float vein=abs(f);
            float line=cos(uv.y*301.+vein*13.+3.*vein*uv.y);
            float flute=.46+.54*cos(uv.y*62.+1.77*vein);
            float3 shell=reflectWorld(R,.17,s,july,dusk);
            float3 hue=spectrum(R.y*.26+N.x*.127+uv.y*.14);
            base*=.52+.49*uv.y+.036*line+.079*flute;
            base*=.81+.34*pow(vein,4.);
            c+=shell*tint*(.141+.679*f5)*(.83+hue*.37);
            c+=.087*pow(abs(N.y),3.f)*hue;
            c+=WHITE*.39*cubic(.031,.0,vein)*cubic(.91,.773,uv.y);
            rough=.37;wrap=.23;transmit=.31;
            occlusion=.48+.52*cubic(.04,.64,uv.y);
        }
        if(m==BLOSSOM){
            float2 uv=in.uv;
            float edgeA=abs(uv.x-.5);
            float line=cos(89.*uv.x+2.7*sin(17.*uv.x+2.*uv.y)-edgeA*11.*uv.y);
            float rib=pow(.5+.5*line,8.);
            float dust=smoothNoise(uv*float2(119,53));
            base*=mix(float3(.98,.32,.38),float3(.933,.914,.929),cubic(.03,.97,uv.y));
            base*=.67+.23*uv.y+.081*line+.08*rib+.116*dust;
            N=nrm(N+.039*float3(rib,line,(dust-.5)));
            transmit=.497;rough=.68;wrap=.351;
            vis=.281+.719*vis;occlusion=.48+.52*cubic(.08,.75,uv.y);
        }
        if(m==STEM)base*=.61+.36*fnoise(A.xy*37.+A.z);
        if(m==HILL){
            float n=fnoise(P.xz*.045+P.y*.22);
            base*=.6+.87*n;
        }
        if(m==PAPER){base*=.9+.22*smoothNoise(in.uv*64.);transmit=.21;}
        float lambert=saturate((dot(N,L)+wrap)/(1.+wrap));
        float gloss=pow(saturate(dot(N,H)),2./(rough*rough*rough*rough))*.11;
        float sky=.25+.75*(N.y*.5+.5);
        float3 light=mix(float3(.72,.65,.61),float3(.62,.76,1.),sky)*s.sunRGB.w*sky;
        light+=float3(.98,.76,.61)*(.10+.16*s.shape.z)*max(0.f,-N.y);
        light+=max(.0,dot(N,nrm(s.center.xyz-P)))*coreGlow;
        if(m==CARVED&&s.world.w==2.){
            float ultra=pow(1.-saturate(dot(N,V)),2.1);
            light+=float3(.019,.041,.082)+float3(.011,.11,.266)*ultra*(.56+.44*N.x);
            light+=float3(.145,.053,.04)*pow(saturate(dot(N,float3(-.919,.163,.351))),2.);
        }
        if(m==CARVED&&s.world.w==4){
            light*=float3(.844,.878,1.269);
            light+=float3(.032,.029,.063);
        }
        if(s.world.w==12.){
            if(m==CARVED){
                light+=float3(.251,.271,.318)*pow(edge,1.8)*(.56+.48*N.x);
                base*=.46+.419*cubic(.7,8.,P.y);
                light+=float3(.281,.174,.136)*cubic(.42,.7,dot(N,L))*cubic(2.,11.,P.y);
            }
            if(m==LEAF)base*=float3(.767,.766,.823);
        }
        if(s.world.w==15.){
            if(m==LEAF){base*=float3(.764,.753,.213);light+=float3(.201,.143,.082);}
            if(m==CARVED){
                light+=float3(.62,.59,.34)*pow(edge,1.3);
                base*=float3(1.01,1.,.857)*(.531+.438*cubic(.7,8.,P.y));
            }
        }
        if(s.world.w==11.){
            if(m==LEAF){light+=float3(.291,.271,.103);base*=float3(1.122,.973,.917);}
            if(m==CARVED){light*=float3(.573,.621,.833);base*=1.+.666*(smoothNoise(P.xy*16.)-.5);}
        }
        if(m==LEAF&&s.world.w==4){
            float clear=cubic(-12.,-.5,P.y);
            float underside=pow(saturate(-dot(N,L)),1.6);
            base=mix(base,float3(.739,.815,.58),(.227+.63*clear)*underside);
            light+=float3(.051,.181,.303)*(.37+.63*abs(N.z));
        }
        light+=key*vis*lambert;
        light+=key*transmit*(saturate(-dot(N,L))+.28)*(.3+.7*vis);
        if(s.shape.z<1.)light+=.04*s.air.z*(s.accent.rgb*saturate(N.x)+s.second.rgb*saturate(-N.x));
        c+=base*light*occlusion+gloss*vis*key*.39;
        if(m==ENAMEL||m==SCALE||m==PEARL)c+=reflectWorld(R,.23,s,july,dusk)*(.034+.45*f5);
    }
    if(s.world.w==3){
        float2 point=P.xz+(s.water.y-P.y)*L.xz/L.y;
        float a=fnoise(point*2.71+time*.21);
        float b=fnoise(point.yx*2.14-float2(.17,.29)*time);
        float veil=pow(saturate(1.-abs(a-b)*7.8),4.);
        c*=float3(.54,.81,.96)*(.81+1.54*veil);
        c+=float3(.031,.129,.24)*(veil*.29+edge*edge*.236);
        if(m==CARVED && s.frame.w>=320 && s.frame.w<384){
            float broad=saturate(dot(N,normalize(float3(.26,.8,.57))));
            float rim=.184+.77*broad+.89*edge*edge;
            c+=float3(.096,.223,.39)*rim*(1.-.71*smoothstep(329.,342.,s.frame.w))*mix(.47,1.,pow(saturate(in.attr),3.5));
        }
    }
    if(s.world.w==5){
        // Final macro lens. A thin domed crystal over the movement is
        // intersected in world space, independent of the tooth underneath.
        float3 c0=s.center.xyz;
        float scale=s.edits.w;
        if(in.flags.y>1.5){
            float3 up=s.water.yzw;
            float3 r=(P-c0)/scale;
            float3 pt=r+V*((.53-dot(r,up))/max(.171,dot(V,up)));
            float3 radial=pt-up*dot(pt,up);
            float radius=length(radial);
            float3 tangent=nrm(radial+.0001);
            float bezel=cubic(2.08,2.19,radius);
            if(m==SILVER){
                // Small, warm gold-silver pinions. Save the brightest
                // reflection for a worn edge or a change in normal.
                float3 shine=reflectWorld(R,.211,s,july,dusk);
                float3 brass=shine*float3(.86,.681,.469)+float3(.077,.053,.039);
                c=mix(c*float3(.581,.439,.341),brass,.556)+key*vis*pow(sp,191.)*.761;
            }
            if(m==BRASS||m==IVORY||m==VOIDMETAL){
                float patina=fnoise(r.xy*62.+r.z*3.6);
                c*=.877+.197*patina;
            }
            if(radius<2.64){
                float3 normal=nrm(up+.147*radial+.282*cubic(2.34,2.79,radius)*tangent);
                float3 ray=reflect(-V,normal);
                float3 world=daylight(ray,2.8,s,july,dusk);
                float f=.041+.874*pow(1.-saturate(dot(normal,V)),5.);
                float bright=pow(saturate(dot(ray,L)),115.)*.81;
                float cut=cubic(.01,.0,abs(dot(ray,nrm(float3(.44,-.28,.57)))-.43))*.061;
                // The dark inner edge of the case casts a narrow contact shadow.
                c*=1.-.419*cubic(.087,.009,abs(radius-2.112))-.113*(1.-bezel);
                float rim=cubic(2.31,2.64,radius);
                float trace=.571*exp(-sqr((radius-2.562)*53.));
                float3 glare=world*(f+.19*rim)+key*(bright+cut)+trace*float3(.753,.591,.466);
                c=c*(1.-f)+glare;
            }
        }else if(m==WOOD){
            float d=length(P-c0)/scale-2.75;
            c*=.49+.29*cubic(-.17,.377,d)+.22*cubic(.041,.989,d);
            c*=float3(.941,.839,.781);
        }
    }
    if(s.world.w==15.){
        if(m==CARVED){
            float hood=cubic(8.51,9.73,P.y)*cubic(10.67,10.03,P.y)*cubic(1.41,.63,abs(P.x+.09));
            float occluded=1.-.819*hood;
            c*=float3(.836,.854,.666)*occluded*(.28+.581*cubic(5.,8.,P.y));
            if(s.edits.w>=0.){
                float shade=cubic(2.164,6.43,P.y);
                c=c*(1.481-.397*shade)+float3(.069,.067,.043)*occluded*(.276+shade);
                c*=1.-.383*hood;
            }
        }
        if(m==LEAF||m==STEM)c*=.438+.236*cubic(.3,2.,P.y);
    }
    if(s.world.w==16.){
        if(m==CARVED){
            c*=.39+.53*cubic(2.31,10.,P.y);
            c+=float3(.157,.177,.286)*pow(edge,2.3)*(.41+.57*N.x);
            if(s.frame.w>=640.&&s.frame.w<648.){
                float ahead=cubic(640.,648.,s.frame.w);
                float spot=A.x+A.y*.39+.94-1.84*ahead;
                float v=exp(-spot*spot*31.)+exp(-sqr(spot-.19)*439.)*.29;
                c+=float3(.49,.308,.168)*v*(.49+.51*saturate(dot(N,L)));
            }
        }
        if(m==LEAF||m==STEM)c*=float3(.761,.879,.437);
        if(m==TUBE)c*=.46;
    }
    c=haze(c,P,s);
    if(s.world.w==6&&(m==FIRE||m==ICE))z=mix(s.up.w,z,.118);
    if(s.world.w==6&&m==FLUTE)z=mix(s.up.w,z,in.attr>2.7?.876:.604);
    if(s.world.w==21.&&m==WOOD){
        c=mix(c,float3(lum(c)),.44)*.69;
        c=c*float3(1.08,1.04,.97)+float3(.033,.031,.028)+float3(.066,.064,.057)*cubic(.301,.342,P.y);
    }
    if(s.world.w==22.&&(m==LEAF||m==STEM)){
        float trans=cubic(-.34,.67,P.y);
        c*=float3(.183,.261,.089)*(.446+.617*trans);
    }
    if(m==HILL&&s.world.w==4)c=mix(c,float3(.636,.693,.879),.48+.41*cubic(96.,490.,z));
    return float4(clamp(c,0.,60.),in.flags.w<0.?1.:z);
}
fragment float4 motes(Pxl in[[stage_in]],constant State& s[[buffer(1)]]){
    float2 q=in.uv*2.-1.;
    float r=length(q);if(r>1.)discard_fragment();
    float w=exp(-r*r*9.)*.93+.1*(1.-r);
    if(in.attr>.5)w+=.67*exp(-abs(q.x*q.y)*149.)*(1.-r)*(1.-r);
    if(in.attr>1.5)w=exp(-r*r*4.)*(.59+.36*cos(4.*r));
    if(in.attr>2.5){
        float a=dot(q,normalize(float2(-.71,-.94)));
        float t=.5+.5*a;
        float rim=exp(-sqr((r-.83)*9.));
        float glint=exp(-dot(q+float2(.38,.53),q+float2(.38,.53))*34.);
        w=(.033+.53*rim)*(.21+t*t)+1.5*glint+.171*exp(-sqr(6.*(a+.62)));
    }
    float d=dot(s.aim.xyz,in.v-s.eye.xyz);
    float rcp=abs(1.-s.up.w/max(.02,d));
    float fade=cubic(.03,.19,d)*exp(-d*s.fog.w*.69);
    return float4(in.tint*(w*fade*s.air.y)/(1.+rcp*.62),0.);
}
