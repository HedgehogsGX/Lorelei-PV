// Linear-light shutter, depth-dependent lens, optical diffusion and color timing.
kernel void combine(texture2d<half,access::read> frame[[texture(0)]],
                    texture2d<half,access::read_write> mixbuf[[texture(1)]],
                    constant State& s[[buffer(0)]],uint2 p[[thread_position_in_grid]]){
    if(p.x>=frame.get_width()||p.y>=frame.get_height())return;
    float4 col=float4(frame.read(p));
    if(s.timing.z>.01){
        float4 a=float4(mixbuf.read(p));
        col.rgb=mix(a.rgb,col.rgb,1.f/(1.f+s.timing.z));
        if(s.timing.z>floor(s.timing.w*.5))col.a=a.a;
    }
    mixbuf.write(half4(col),p);
}
inline float coc(float z,constant State& s){
    float r=(1.-s.up.w/max(.001,z))*s.lens.x;
    return clamp(r,-s.lens.y,s.lens.y)*s.frame.y/1080.;
}
kernel void aperture(texture2d<float,access::sample> src[[texture(0)]],
                     texture2d<float,access::sample> nearImage[[texture(1)]],
                     texture2d<half,access::write> dst[[texture(2)]],
                     constant State& s[[buffer(0)]],uint2 p[[thread_position_in_grid]]){
    if(p.x>=src.get_width()||p.y>=src.get_height())return;
    float2 uv=(float2(p)+.5)/s.frame.xy;
    float4 A=src.read(p);
    float radius=coc(A.a,s);
    float rad=abs(radius);
    float3 color=A.rgb;
    if(rad>.56){
        const int n=QUALITY>1?63:(QUALITY==1?35:16);
        float theta=h2(float2(p))*TAU;
        float2 a=float2(cos(theta),sin(theta));
        float w=1.;
        for(int i=0;i<n;i++){
            float d=sqrt((float(i)+.52)/float(n));
            float2 off=rad*d*a;
            float2 q=uv+off/s.frame.xy;
            float4 x=src.sample(viewS,q,level(max(.0,log2(rad*(QUALITY>1?.167:.208)))));
            float r=coc(x.a,s);
            float amount=(radius>0.?cubic(-.5,.6,r):.92);
            if(radius>0.)amount*=cubic(-1.5,1.,abs(r)-d*rad+.56);
            float wc=amount*(1.+min(1.1,lum(x.rgb)*.22));
            color+=x.rgb*wc;w+=wc;
            a=float2(-.73736888*a.x-.67549029*a.y,.67549029*a.x-.73736888*a.y);
        }
        color=mix(A.rgb,color/w,cubic(.56,1.43,rad));
    }
    if(s.look.w>.001){
        // Resolve the premultiplied foreground through a round aperture.
        float r=s.look.w*s.frame.y/1080.;
        float lod=max(0.,log2(r*.157));
        float4 fog=0;
        const int rays=QUALITY>1?87:(QUALITY?41:23);
        float2 d=float2(.713,.701);
        for(int i=0;i<rays;i++){
            float2 v=uv+r*d*sqrt((float(i)+.5)/float(rays))/s.frame.xy;
            fog+=nearImage.sample(viewS,v,level(lod));
            d=float2(-.73736888*d.x-.67549029*d.y,.67549029*d.x-.73736888*d.y);
        }
        fog/=float(rays);
        color=color*(1.-fog.a)+fog.rgb;
    }
    dst.write(half4(half3(color),half(A.a)),p);
}
kernel void soften(texture2d<float,access::sample> src[[texture(0)]],
                   texture2d<half,access::write> dst[[texture(1)]],
                   constant int& pass[[buffer(1)]],uint2 p[[thread_position_in_grid]]){
    if(p.x>=dst.get_width()||p.y>=dst.get_height())return;
    float2 uv=(float2(p)+.5)/float2(dst.get_width(),dst.get_height());
    float2 dx=float2(1.36/src.get_width(),0),dy=float2(0,1.36/src.get_height());
    float3 sum=0;
    for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){
        float3 a=src.sample(viewS,uv+dx*float(k)+dy*float(j),level(0)).rgb;
        if(!pass)a*=.075+.925*cubic(.14,1.45,lum(a));
        sum+=a*((k==0?.49:.255)*(j==0?.49:.255));
    }
    dst.write(half4(half3(sum),1),p);
}
inline float3 grade(float3 x){
    float3 a=x*(2.51*x+.03),b=x*(2.43*x+.59)+.14;
    return saturate(a/b);
}
inline float3 srgb(float3 x){
    return select(1.055*pow(max(x,0.),float3(1./2.4))-.055,x*12.92,x<.0031308);
}
kernel void film(texture2d<float,access::sample> img[[texture(0)]],
            texture2d<float,access::sample> g0[[texture(1)]],texture2d<float,access::sample> g1[[texture(2)]],
            texture2d<float,access::sample> g2[[texture(3)]],texture2d<float,access::sample> g3[[texture(4)]],
            texture2d<float,access::sample> g4[[texture(5)]],texture2d<float,access::sample> g5[[texture(6)]],
            texture2d<float,access::sample> lettering[[texture(7)]],
            texture2d<float,access::write> output[[texture(8)]],
            constant State& s[[buffer(0)]],uint2 p[[thread_position_in_grid]]){
    if(p.x>=output.get_width()||p.y>=output.get_height())return;
    float2 uv=(float2(p)+.5)/s.frame.xy;
    float2 r=uv-.5;float z2=dot(r,r);
    float seconds=s.frame.z;
    float beat=s.frame.w;
    // Keep the luminous response. On the moving shots let far less
    // displacement travel through the image on each drum strike.
    bool flight=(beat>=160. && beat<384.)||(beat>=408. && beat<480.)||(beat>=520. && beat<720.);
    float shift=flight?.21:1.;
    float grain=h2(float2(p)+floor(seconds*59.)*float2(73.34,14.2));
    float start=grain-.5;
    if(s.edits.x>.0001){
        float sel=floor(uv.y*float(37)+.27);
        float n=h2(float2(sel,floor(beat*4.)));
        uv.x+=s.edits.x*cubic(.59,.96,n)*(h2(float2(sel,2.))-.5)*.076*shift;
        if(s.world.w==13.){
            float group=h2(float2(floor(uv.y*54.),floor(seconds*17.)));
            float scan=h2(float2(floor(uv.y*633.),floor(seconds*32.)));
            uv.x+=s.edits.x*(group-.5)*(.086+.36*scan)*cubic(.33,.93,n+.16*scan);
        }
        if(s.world.w==15.){
            float row=h2(float2(floor(uv.y*113.),floor(seconds*30.)));
            float comb=h2(float2(floor(uv.y*349.),floor(seconds*23.)));
            uv.x+=s.edits.x*((row-.5)*.187+(comb-.5)*.069)*cubic(.246,.934,n+.24*row);
            uv.y=mix(uv.y,floor(uv.y*59.)/59.,s.edits.x*n);
        }
    }
    float snow=0.,rainbow=0.,noiseBand=0.;
    if(s.world.w==11.){
        float x=s.edits.w,t=seconds;
        float2 local=(uv-float2(.579-.021*(x-2.),.591));
        float y=floor(uv.y*1023.);
        float line=h2(float2(y,floor(53.*t)));
        float chunk=h2(float2(floor(y*.171),floor(t*17.)));
        float rip=sin(uv.y*27.4+t*5.31+sin(uv.y*13.-3.*t));
        float m=gaussian2(local*float2(6.13,2.41))+.75*gaussian2((local+float2(.257,.13))*float2(7.,4.13));
        float flow=.053+.57*cubic(-.62,.846,rip)+.51*cubic(.27,.83,chunk);
        noiseBand=(line-.5)*m;
        snow=(.152+.687*cubic(.436,.89,chunk))*flow*m*.811;
        rainbow=.747*exp(-sqr((uv.x-.597+.012*(x-2.))*16.97))+.121*m;
        if(beat<144.){
            float flash=cubic(1.33,2.186,x)*cubic(3.27,2.46,x);
            float strip=gaussian2((local-float2(.081,.108))*float2(9.38,3.41));
            snow+=flash*(.139*m+.283*strip)*(.873+.57*(line-.48));
            rainbow+=flash*(.031+.543*gaussian2((local-float2(.069,-.411))*float2(15.21,2.43)));
        }
        float shift=(chunk-.5)*.021+line*.0098-.005;
        uv.x+=shift*snow+.021*cubic(.971,.999,chunk)*snow;
    }
    // Model a curved caustic passing through the aperture. Two caustics
    // part and leave the frame on the decay of an accent.
    float optical=0.,halo=0.;
    if(s.wave.y>.001){
        float2 d=uv-s.wave.zw;
        float2 polar=d*float2(1.48,1.);
        float radius=length(polar);
        float t=s.wave.x;
        float theta=atan2(polar.y,polar.x);
        float front=.057+1.34*t+.021*cos(theta*4.+t*9.)+.014*sin(theta*7.+2.7*t);
        float skin=radius-front;
        float width=.042+.099*t;
        float dent=exp(-sqr(skin/width));
        float tail=exp(-sqr((skin+.117)/(.081+.166*t)));
        optical=shift*s.wave.y*(dent-.316*tail);
        halo=s.wave.y*(exp(-sqr(skin/(.009+.052*t)))+.184*tail);
        uv-=d*(.035*optical);
    }
    float2 nd=uv-r*dot(r,r)*.021;
    float2 spread=r*s.lens.w*(.77+z2*2.);
    spread+=optical*(uv-s.wave.zw)*.0091;
    spread+=rainbow*float2(.00391+.0023*cos(seconds*5.),.0146-.0025*sin(r.x*8.));
    float3 c=img.sample(viewS,nd,level(0)).rgb;
    c.r=img.sample(viewS,nd+spread,level(0)).r;
    c.b=img.sample(viewS,nd-spread,level(0)).b;
    if(snow>.025){
        float3 shear=c;
        for(int i=-4;i<=4;i++){
            float t=float(i);
            float2 pos=nd+float2((.0051*t+noiseBand*.014)*snow,0.);
            shear=max(shear,img.sample(viewS,pos,level(0)).rgb*(1.-.143*abs(t)));
        }
        c=mix(c,shear,min(.91,snow*1.331));
        c*=1.+noiseBand*.19;
        if(beat<144.)c=mix(c,c*float3(.783,.87,1.031)+shear*.076,saturate(snow*.643));
    }
    if(s.fx.x>.0005){
        float3 sm=0;float len=(flight?.089:.14)*s.fx.x;
        for(int i=0;i<13;i++){
            // Symmetric radial streak: the centre of an edge stays put.
            float f=flight?(i-6.)/13.:(i+grain)/13.;
            float2 pt=nd-len*r*f;
            sm+=img.sample(viewS,pt,level(0)).rgb;
        }
        c=mix(c,sm/13.,min(.86,s.fx.x*1.15));
    }
    if(s.world.w==9.&&beat>126.19){
        // An accelerating, dispersive exposure through the last turn.
        float drive=cubic(126.52,127.982,beat);
        float3 sweep=0.;
        for(int j=0;j<36;j++){
            float v=(float(j)+grain)/36.;
            float2 step=r*drive*.027;
            float2 samplePos=nd-r*(.23+.741*drive)*v+step.yx*float2(1.2,-1.2)*v;
            sweep+=float3(img.sample(viewS,samplePos+step,level(0.)).r,
                          img.sample(viewS,samplePos,level(0.)).g,
                          img.sample(viewS,samplePos-step,level(0.)).b)*(.57+v*v*1.52);
        }
        c=mix(c,(1.+1.7*drive)*sweep/36.,sqr(drive));
    }
    if(s.world.w==15.){
        float time=s.edits.w;
        float slam=cubic(2.36,3.888,time);
        if(slam>.01){
            float3 fast=0.;
            float2 axis=nd-float2(.498,.471);
            for(int i=0;i<32;i++){
                float u=(float(i)+grain)/32.;
                float2 pt=nd-axis*u*(.121+.862*slam);
                fast+=img.sample(viewS,pt,level(0.)).rgb*(.62+u*u*1.42);
            }
            c=mix(c,fast*(1.+1.49*slam)/32.,slam);
        }
        float shaft=exp(-13.9*sqr(uv.x-.511)-2.45*sqr(uv.y+.137));
        c+=float3(.167,.159,.156)*shaft;
        if(time>=0.){
            float pool=gaussian2((uv-float2(.494,.467))*float2(5.97,4.1));
            float beam=exp(-sqr((uv.x-.517-.084*(.53-uv.y))*9.2)-3.27*sqr(uv.y-.163));
            c+=float3(.041,.042,.027)*pool+.034*beam;
            c+=.034*g3.sample(viewS,nd,level(.0)).rgb;
        }
        float k=exp(-sqr((uv.y-.664)*103.));
        c+=.004*k*exp(-sqr(uv.x*7.))+.005*gaussian2(r*float2(1.71,1.24));
        c+=.029*g2.sample(viewS,nd,level(0.)).rgb+.052*g4.sample(viewS,nd,level(0.)).rgb;
        c=mix(c,g0.sample(viewS,nd,level(0.)).rgb,.092);
        if(time<0.)c*=mix(float3(1.11,.506,.271),float3(.891,.981,1.22),cubic(-1.,-2.69,time));
    }
    float3 bloom=.21*g0.sample(viewS,nd,level(0)).rgb+.36*g1.sample(viewS,nd,level(0)).rgb+
                 .38*g2.sample(viewS,nd,level(0)).rgb+.45*g3.sample(viewS,nd,level(0)).rgb+
                 .56*g4.sample(viewS,nd,level(0)).rgb+.64*g5.sample(viewS,nd,level(0)).rgb;
    c+=s.lens.z*(bloom*float3(1.,.946,1.051));
    if(s.edits.y>0){
        float3 streak=float3(0.);
        for(int j=-6;j<=6;j++){
            float2 o=float2(float(j)*.021,0);
            streak+=g3.sample(viewS,nd+o,level(0)).rgb*(1.-float(abs(j))*.13);
        }
        c+=streak*float3(.044,.057,.08)*s.edits.y;
    }
    c*=1.-s.look.z*(.24*z2+.89*z2*z2);
    c*=s.aim.w*float3(1.+.19*s.look.x,1.+.013*s.look.x,1.-.15*s.look.x);
    float amount=abs(s.fx.w);
    if(amount>.001){
        float2 origin=s.fx.w>0?float2(.874,.119):float2(.135,.72);
        float dist=length((uv-origin)*float2(1.43,1.));
        c+=amount*(float3(1.,.316,.114)*pow(saturate(1.-.98*dist),3.)+float3(.57,.104,.13)*pow(saturate(1.-dist*.75),1.4));
        c+=float3(.62,.17,.2)*amount*.26*cubic(.016,.0,abs(dist-.551));
    }
    if(s.world.w==6){
        float closeup=s.edits.w;
        float x=uv.x-.516;
        float y=uv.y;
        float gauss=exp(-5.25*x*x);
        float cloud=.886+.114*cos(19.*x+3.*y)+.163*smoothNoise(float2(x*14.+seconds*.049,5.*y));
        float light=.208*exp(-y*7.29)*gauss*cloud;
        light+=.036*exp(-37.*x*x)*cubic(.742,.271,y)+.014*exp(-39.*x*x);
        light+=.049*exp(-19.*sqr(x-.28)-57.*sqr(y-.027));
        float fringe=(.001014+.00214*tanh(c.g))*closeup;
        float3 spectral=float3(img.sample(viewS,nd+float2(fringe,-fringe*.19),level(0)).r,c.g,img.sample(viewS,nd+float2(-fringe,fringe*.19),level(0)).b);
        float m=exp(-14.*x*x);
        float stem=exp(-357.*sqr(x+.017));
        c=mix(c,spectral,(.071+.401*m+.246*stem)*closeup);
        float col=.001+.187*pow(.5+.5*cos(47.*x+seconds*.151),3.)+.511*pow(.5+.5*cos(34.51*x-.8),6.);
        float pillars=.52+.21*cos(34.*x-.147*seconds)+.13*cos(71.*x-.66)+.24*cos(18.1*x+.9);
        c*=1.-.273*closeup;
        c=max(c-float3(.011,.012,.014)*closeup,0.);
        c+=closeup*(col*.0127+.0091*pillars)*float3(1.,.915,.697);
        c+=closeup*float3(1.,.989,.944)*light;
        float bright=lum(c);
        float3 soft=g0.sample(viewS,nd,level(0)).rgb;
        c=mix(c,soft,.086*saturate(bright)*closeup);
        // Diffusion on the exposed faces of the metal even at the focal plane.
        float3 blurCol=float3(0.);
        for(int i=0;i<8;i++){
            float a=float(i)*PII/4.;
            float2 o=float2(.5625*cos(a),sin(a))*.00236;
            blurCol+=img.sample(viewS,nd+o,level(0)).rgb;
        }
        float diffuser=cubic(.34,.13,abs(x));
        c+=closeup*(blurCol*(1./8.)-img.sample(viewS,nd,level(0)).rgb)*(.113+.272*diffuser)*(.438-.236*stem);
        c=max(c,0.);
        c+=closeup*(.023*exp(-171.*x*x-151.*sqr(y-.411)))*float3(1.,.912,.846);
        c+=closeup*(.009*exp(-49.*x*x-51.*sqr(y-.54)))*float3(.878,.912,1.);
        c*=1.-.156*closeup*cubic(.53,.931,y);
        c*=1.-.136*closeup*cubic(.41,.23,abs(x))*cubic(.36,.51,y)*cubic(.81,.637,y);
        // A faint spectral skirt around the most intense reflections.
        float3 glare=g1.sample(viewS,nd,level(0)).rgb;
        c+=closeup*.044*glare*float3(.96,.854,1.);
        c+=closeup*.004*exp(-47.*x*x-11.*sqr(y-.472))*float3(.96,.973,.84);
        c+=closeup*.010*exp(-108.*x*x-29.*sqr(y-.636))*float3(.921,.962,1.);
        c+=closeup*.009*exp(-313.*sqr(x+.156)-12.*sqr(y-.38))*float3(1.,.941,.749);
        float band=cubic(.105,.211,abs(x));
        c=max(c-.0097*closeup*band*cubic(.221,.533,y),0.);
        float columnL=exp(-173.*sqr(x+.451-.004*(seconds-34.47)));
        float columnR=exp(-218.*sqr(x-.355+.009*sin(seconds)));
        c+=float3(.018,.017,.014)*closeup*(columnL+columnR)*cubic(.011,.39,y);
        c+=closeup*float3(.014,.016,.013)*exp(-61.*sqr(x+.116)-17.*sqr(y-.424));
        float warm=exp(-37.*sqr(x+.461)-43.*sqr(y-.809));
        c+=closeup*float3(.009,.0021,.001)*warm;
        float shaft=exp(-291.*sqr(x-.107)-31.*sqr(y-.434));
        c+=closeup*float3(.006,.007,.004)*shaft;
        c+=closeup*.005*exp(-112.*sqr(x-.056)-32.*sqr(y-.681))*float3(.951,.948,.847);
        c+=closeup*(.0031+.0087*exp(-121.*sqr(x-.119)-67.*sqr(y-.533)))*cubic(.27,.119,abs(x));
    }
    if(abs(s.print.w)>.001||abs(s.print.x)>.001||s.wave.y>.001||s.print.y>.001){
        float ember=s.print.x;
        float3 tint=ember>0?float3(1.,.227,.106):float3(.088,.354,1.);
        float intensity=abs(ember);
        float a=lum(c);
        float3 silver=float3(.916,.949,1.)*(a*(.72+.263*cubic(.012,.269,a)));
        c=mix(c,silver,saturate(s.print.y));
        c=mix(c,c*(.349+1.173*tint)+(.136+.539*a)*tint*sqrt(max(.0,a)),saturate(intensity));
        c*=1.+s.print.w*(.31+.52*cubic(.021,.43,a)-1.43*cubic(.091,.002,a));
        c+=halo*(.015+.063*min(2.,a))*mix(float3(.739,.819,1.),tint,intensity*.41);
    }
    c=illumination(c,nd,img.sample(viewS,nd,level(0)).a,bloom,s);
    c+=s.fx.y*float3(1.,.925,.879);
    c=mix(float3(lum(c)),c,s.accent.w);
    c=grade(max(float3(0),c));
    c+=s.look.y*float3(.76,.83,1.)*(1.-c);
    c=srgb(c);
    if(s.world.w==10.)c=slitScan(uv,c,s,img,g3);
    if(s.world.w==9.){
        float near=cubic(124.71,121.93,beat);
        float ink=exp(-sqr(r.x*7.2)-sqr(r.y*18.))*s.score.y;
        float cone=exp(-sqr((r.x+.21)*4.)-.26*sqr(r.y*2.));
        c*=1.-.734*ink;
        c+=.047*cone*near*float3(.962,.916,.853);
        float theta=.143+.397*(beat-118.);
        float2 a=r*float2(s.right.w,1.);
        float2 b=abs(float2(a.x*cos(theta)-a.y*sin(theta),a.y*cos(theta)+a.x*sin(theta)));
        float rad=.209+.023*near+.094*cubic(122.86,124.7,beat);
        float border=max(b.x,b.y)-rad;
        float corner=cubic(rad-.074,rad-.008,min(b.x,b.y));
        c+=float3(.937,.867,.763)*s.score.y*((.038+.161*corner)*exp(-sqr(border*s.frame.y*.941))
            +.38*exp(-dot(b-rad,b-rad)*85119.));
        c+=float3(.661,.372,.232)*exp(-sqr((beat-121.96)/.252))*exp(-sqr((uv.y-.309)*1.76));
        c+=float3(.317,.472,.938)*cubic(127.46,127.99,beat);
    }
    if(s.score.x>.5&&s.score.y>0.){
        float2 A=float2((uv.x-.5)/s.score.z,(uv.y-s.score.w)/s.score.z/s.right.w*float(lettering.get_width())/float(lettering.get_height()))+.5;
        if(s.world.w==9.&&beat>123.48){
            // Track each glyph separately as the credit opens up.
            float f=cubic(123.48,125.97,beat);
            float mid[8]={.15,.28,.422,.561,.653,.72,.789,.88};
            float edge[9]={.08,.221,.33,.512,.617,.687,.755,.824,.941};
            if(A.y>=.356){
                float src=2.;
                for(int j=0;j<8;j++){
                    float a=A.x-f*(mid[j]-.5)*1.061;
                    if(a>edge[j]&&a<=edge[j+1])src=a;
                }
                A.x=src;
            }else A.x=(A.x-.5)/(1.+.91*f)+.5;
        }
        if(s.world.w==13.){
            int index=int(s.edits.w);
            float left[3]={.061,.337,.597};
            float right[3]={.333,.596,.937};
            // The image slips further in the gate than the letters.
            A.x-=.839*(uv.x-r.x-.5)/s.score.z;
            A.x+=index==0?-.304:index==1?-.033:.262;
            float scan=h2(float2(floor(uv.y*102.),floor(seconds*51.)));
            A.x+=.005*s.edits.x*(scan-.5);
            if(A.x<left[index]||A.x>right[index]||A.y>.652)A=float2(0.);
            float line=h2(float2(floor(uv.y*851.),floor(seconds*34.)));
            float flick=h2(float2(floor(uv.y*72.),floor(seconds*25.)));
            c=c*float3(.827,.701,.621)+float3(.142,.127,.117);
            c+=.13*(flick-.37)*cubic(.64,.933,scan)*line;
            c*=.841+.286*line*s.edits.x;
        }
        if(s.world.w==14.){
            c*=.013;
            float iris=.961+.79*s.edits.w;
            A.y=(A.y-.42)*iris+.42;
        }
        float lv=max(0.f,log2(float(lettering.get_width())/(s.score.z*s.frame.x)));
        float l=lettering.sample(viewS,A,level(lv)).r;
        float blur=lettering.sample(viewS,A,level(lv+3.2)).r;
        float3 ink=s.edits.z>0?float3(.04,.042,.05):float3(.999,.979,.928);
        if(s.world.w==14.){
            float3 glint=float3(.911,.874,.883);
            float g=0.;
            for(int i=-6;i<=6;i++){
                float t=float(i)/6.;
                g+=lettering.sample(viewS,A+float2(t*(.12+.293*s.edits.w),0.),level(lv+1.4)).r*(1.-.871*abs(t));
            }
            c+=glint*s.score.y*(.122*g+.24*blur+.096*exp(-sqr(r.y*94.)-sqr(r.x*6.5)));
        }
        c=mix(c,ink,saturate(l+.11*blur)*s.score.y);
    }
    if(s.world.w==14.&&beat>=156.&&beat<160.){
        float u=beat-156.;
        float race=exp(-sqr((u-.418)/.212));
        c+=float3(.849,.832,.88)*race*(.064+1.017*exp(-sqr(41.*r.y)-sqr(2.36*r.x)));
        c+=float3(1.,.417,.161)*cubic(3.454,4.062,u)*(.34+.694*exp(-sqr(uv.x*1.79)-sqr((uv.y-.284)*1.27)));
    }
    if(s.print.z>.001){
        float3 negative=float3(1.014,.977,.93)-c.gbr*.984;
        c=mix(c,negative,saturate(s.print.z));
    }
    c+=start*(.011+.016*(1.-lum(c)));
    // Light from the river enters on the paper, broadens in the eye
    // and trails across the water. No image displacement on the attacks.
    if(beat>=32.&&beat<64.&&s.frame.z>44.5){
        float flash=exp(-sqr((beat-40.)/1.16))+.65*exp(-sqr((beat-47.9)/.84));
        float sail=cubic(32.,39.,beat)*cubic(49.,44.,beat);
        float l=exp(-1.5*sqr(uv.y-.69)-4.*sqr(uv.x-.17-.56*sail));
        c+=float3(.351,.144,.071)*l*(.57*sail+.82*flash);
        if(beat>=48.){
            float r=beat-48.;
            float cyan=exp(-sqr((r-3.9)/1.16))+.69*exp(-sqr((r-11.89)/1.39));
            float honey=exp(-sqr((r-7.92)/1.46))+.76*cubic(12.,16.,r);
            c=mix(c,c*float3(.76,1.03,1.1)+float3(.049,.217,.251),cyan*.89);
            c+=float3(.28,.137,.083)*honey*(.36+.64*l);
        }
    }
    c=clamp(c,0.,1.);
    float light=lum(c);
    float3 tint=mix(float3(.83,.89,1.19),float3(1.065,1.017,.94),cubic(.13,.82,light));
    float3 printColor=c*tint+float3(.005,.006,.014)*(1.-light);
    c=mix(c,printColor,s.stock.x>.5?.81:.21);
    // Two gelled side lights. Let distance from the edge and the
    // density of each print shape the colour of the reflection.
    if(abs(s.stock.z)>.0001){
        float amt=abs(s.stock.z)*(s.stock.x>.5?.72:1.);
        float2 source=s.stock.z>0.?float2(.97,.39):float2(.07,.62);
        float2 p=(uv-source)*float2(1.54,.84);
        float f=exp(-dot(p,p)*1.42);
        float3 lamp=s.stock.z>0.?float3(1.,.14,.036):float3(.019,.93,.731);
        c+=lamp*(.16+.84*f)*amt*(.46+1.19*lum(c));
        c=mix(c,c*sqrt(lamp),saturate(.51*amt*(.52+.65*f)));
    }
    if(s.stock.y>.001){
        float border=min(uv.y,1.-uv.y);
        c*=mix(cubic(s.stock.y-.001,s.stock.y+.001,border),1.,saturate(s.fx.y*1.16));
    }
    c*=s.fx.z;
    output.write(float4(saturate(c),1),p);
}

// Resolve fine scatter after the sensor clips. A small focused core and a
// softer outer lobe leave the hairline glints legible through the veil.
kernel void mist(texture2d<float,access::sample> image[[texture(0)]],
                 texture2d<float,access::write> result[[texture(1)]],
                 constant State& s[[buffer(0)]],uint2 p[[thread_position_in_grid]]){
    if(p.x>=result.get_width()||p.y>=result.get_height())return;
    float2 uv=(float2(p)+.5)/s.frame.xy;
    float3 original=image.read(p).rgb;
    float proximity=s.edits.w;
    float critical=cubic(.256,.13,abs(uv.x-.507));
    float amount=cubic(.29,.97,proximity);
    float clear=exp(-377.*sqr(uv.x-.497));
    float edge=cubic(.361,.517,abs(uv.x-.506));
    float2 sigma=float2(.5625,1.)*(.00041+.00096*amount+.00018*critical-.000479*amount*clear+.00113*edge*amount);
    float3 sum=original;float wt=1.;
    float2 a=float2(.8185,.57452);
    const int count=QUALITY>1?39:19;
    for(int i=0;i<count;i++){
        float f=(i+.5)/count;
        float2 offset=a*sigma*(2.467*sqrt(f));
        float3 c=image.sample(viewS,uv+offset,level(0)).rgb;
        float power=exp(-3.*f);
        sum+=power*c;wt+=power;
        a=float2(-.73736888*a.x-.67549029*a.y,.67549029*a.x-.73736888*a.y);
    }
    float3 color=mix(original,sum/wt,(.249+.571*amount)*(.851+.149*critical-.233*clear+.211*edge));
    color+=(h2(float2(p)+floor(s.frame.z*60.)*19.)-.5)*(.012*amount);
    result.write(float4(saturate(color),1.),p);
}
