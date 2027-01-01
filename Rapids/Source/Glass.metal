// The artwork and the background see the same set through two lenses.
// Trace the moving flutes at the back separately so the title stays still.
inline float2 rollGlass(float2 v,float a){
    float c=cos(a),s=sin(a);return float2(c*v.x-s*v.y,s*v.x+c*v.y);
}
inline float3 backGlass(float2 xy,constant State& s,texture2d<float> plate){
    float t=s.frame.z;
    float3 d=normalize(float3(xy,1.29));
    float spin=.11*t+.23*sin(.091*t)+.127;
    // A rotating group of plano-convex glass rods. Find the nearest
    // intersection in the local cross section of the array.
    float3 v=float3(rollGlass(d.xy,spin),d.z);
    float2 p=v.xy/v.z;
    float pitch=.291+.037*sin(.137*t);
    float shift=.132*t+.093*sin(.27*t)+.08;
    float cell=floor((p.x+shift)/pitch+.5);
    float cx=pitch*cell-shift;
    float radius=.241+.061*cos(cell*1.79+t*.051);
    float2 center=float2(cx,1.+sqrt(max(.00001,radius*radius-.25*pitch*pitch)));
    float2 proj=normalize(v.xz);
    float z=dot(proj,center);
    float h=dot(center,center)-z*z;
    float l=z-sqrt(max(.0001,radius*radius-h));
    float2 n=normalize(proj*l-center);
    float3 N=normalize(float3(n.x,.071*sin(6.*p.y+.163*t+cell),n.y));
    float3 R=reflect(v,N);
    float3 T=refract(v,N,.659);
    float2 ruv=rollGlass(R.xy,-spin)*.463+.5;
    float2 tuv=rollGlass(T.xy,-spin)*.809+.5;
    float2 ca=rollGlass(N.xy,-spin)*(.0083+.009*s.music.w);
    float3 base=plate.sample(viewS,tuv,level(5.13)).rgb;
    float3 bounce=plate.sample(viewS,ruv,level(3.746)).rgb;
    bounce.r=plate.sample(viewS,ruv+ca,level(3.746)).r;
    bounce.b=plate.sample(viewS,ruv-ca,level(3.746)).b;
    float fres=pow(1.-saturate(-dot(N,v)),3.);
    float3 light=normalize(float3(.517,-.413,-.71));
    float angle=dot(R,light);
    float shine=pow(saturate(angle),48.)+.54*pow(saturate(angle),361.);
    float facet=.5-abs((p.x-cx)/pitch);
    float seam=exp(-abs(facet)*132.);
    float sheen=exp(-sqr((R.x-.133)*7.4))+.67*exp(-sqr((R.y+.32)*12.4));
    float3 tint=mix(float3(.94,.479,.202),float3(.286,.473,1.),cubic(-.459,.374,xy.y+.14*N.x));
    float3 c=(.157+.47*fres)*base+(.357+.516*fres)*bounce;
    float sliver=exp(-sqr((R.x+.29*sin(t*.11)-.27)*63.));
    float spark=exp(-sqr((R.y+.071)*19.));
    c+=tint*(.081+.58*shine+.122*sheen+.184*seam+.079*sliver+.074*spark);
    c+=float3(.024,.011,.019)*cubic(.5,-.42,xy.y);
    return c;
}
kernel void prismPrint(texture2d<float> img[[texture(0)]],
                       texture2d<float> small[[texture(1)]],texture2d<float> mid[[texture(2)]],
                       texture2d<float> big[[texture(3)]],texture2d<float> river[[texture(4)]],
                       texture2d<float> words[[texture(5)]],texture2d<float> points[[texture(6)]],
                       texture2d<float> plate[[texture(7)]],texture2d<half,access::write> dst[[texture(8)]],
                       constant State& s[[buffer(0)]],constant float* bands[[buffer(2)]],uint2 p[[thread_position_in_grid]]){
    if(p.x>=dst.get_width()||p.y>=dst.get_height())return;
    float2 uv=(float2(p)+.5)/s.frame.xy;
    float a=s.right.w;
    float2 xy=(uv-.5)*float2(a,1.);
    float t=s.frame.z;
    float beat=s.frame.w;
    float amp=.51*s.music.x+.293*s.song.w+.197*s.music.y;
    float side=.653;
    float2 offset=xy+float2(.414,0.);
    float2 box=abs(offset)-side*.5;
    float dist=max(box.x,box.y);
    float3 c=0;
    if(dist<0.){
        float2 st=offset/side/float2(a,1.)+.5;
        float4 raw=img.sample(viewS,st,level(0));
        float3 D=ray(st,s);
        float3 bloom=small.sample(viewS,st,level(0)).rgb*.431+mid.sample(viewS,st,level(0)).rgb*.371+big.sample(viewS,st,level(0)).rgb*.393;
        float3 dust=points.sample(viewS,st,level(0)).rgb;
        c=raw.rgb;
        if(D.y<-.001){
            float hit=-s.eye.y/D.y;
            float3 w=s.eye.xyz+D*hit;
            float cover=cubic(1.4,-.1,hit*dot(D,s.aim.xyz)-raw.a);
            float3 ripple=waveData(w.xz,t*.416,hit*s.eye.w*2./s.frame.y,.314+.171*amp,.061);
            float flow=smoothNoise(w.xz*float2(.931,7.814)+float2(.36,1.216)*t)-.5;
            float2 mirror=st+float2(.029*flow+.171*ripple.y,.091*flow+.196*ripple.z);
            float3 pool=river.sample(viewS,mirror,level(1.+abs(flow)*2.)).rgb;
            c=mix(c,pool*float3(.61,.637,.891)*(.441+.49*flow)+float3(.009,.008,.021),.87*cover);
        }
        c=c*(.706+.239*amp)+dust*1.94+bloom*(.176+.167*amp);
        c=illumination(c,st,raw.a,bloom,s);
        float2 loc=offset/side;
        float beam=exp(-sqr((loc.x-.134*loc.y+.017)*5.73))*cubic(.211,-.47,loc.y);
        c+=float3(.273,.148,.024)*beam*(.49+.41*s.song.x);
        c*=.97-.83*dot(loc,loc);
        c=srgb(grade(c));
        float ink=exp(-abs(dist)*s.frame.y*1.4);
        c+=float3(.93,.87,.691)*.43*ink;
    }else{
        float3 back=backGlass(xy,s,plate);
        float shadow=exp(-max(0.,dist)*17.)*.73;
        float depth=exp(-sqr((xy.x-.394)*2.84)-sqr(xy.y*3.47));
        float strength=.203+.087*amp;
        c=srgb(grade(back*strength*(1.-.71*depth)*(1.-shadow)*(1.-.53*dot(xy,xy))));
        float2 group=xy-float2(.369,-.034);
        float width=.824;
        float2 at=group/float2(width,width*.375)+.5;
        float mip=max(.0,log2(float(words.get_width())/(width*s.frame.y)));
        float l=words.sample(viewS,at,level(mip)).r;
        float soft=words.sample(viewS,at,level(mip+3.)).r;
        c+=soft*(.162+.131*s.music.z)*float3(1.,.817,.721);
        c=mix(c,float3(.998,.981,.938),saturate(1.08*l));
        float u=group.x/.689+.5;
        if(u>=0.&&u<1.){
            float b=u*80.;
            float x=abs(fract(b)-.5);
            float h=bands[int(b)];
            float top=.193-h*.063;
            float line=.193-group.y;
            float thin=1./s.frame.y;
            float mask=cubic(.193+thin,.193-thin,group.y)*cubic(top-2.*thin,top+thin,group.y+2.2*thin);
            mask*=cubic(.371,.181,x);
            float3 tone=mix(float3(.629,.731,.988),float3(1.,.883,.749),cubic(.14,.78,h));
            c=mix(c,tone,mask*(.649+.217*h));
            c+=tone*exp(-abs(line)*41.)*(.023+.067*h)*cubic(0.,.06,min(u,1.-u));
        }
    }
    float fade=cubic(.017,1.38,t)*cubic(206.39,203.,t);
    c+=.0091*(h2(float2(p)+floor(t*24.)*float2(17.,93.))-.5);
    dst.write(half4(half3(saturate(c)*fade),1),p);
}
