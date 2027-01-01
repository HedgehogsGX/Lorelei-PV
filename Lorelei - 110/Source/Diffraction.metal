inline float3 grade(float3 x);
inline float3 srgb(float3 x);
// A line buffer runs at a different rate to the shutter. The rows repeat
// and fan sideways at the lip. Keep the fine rows locked to the raster
// when the camera and aperture change size.
inline float gaussian2(float2 q){ return exp(-dot(q,q)); }
inline float wideBox(float v,float a,float b,float px){
    return cubic(a-px,a+px,v)*cubic(b+px,b-px,v);
}
inline float3 slitScan(float2 p,float3 star,constant State& s,texture2d<float> img,texture2d<float> soft){
    float x=s.edits.w;
    float2 res=s.frame.xy;
    float variant=s.edits.z;
    if(variant>.5)p.x=1.-p.x;
    float u=p.x,v=p.y;
    float line=1./res.y,pixel=1./res.x;
    float t=x*.27906977;
    float k=floor(s.frame.z*60.+.255);
    float high=cubic(.11,1.1,x),warm=cubic(.861,2.73,x)*cubic(5.741,4.014,x);
    float flutter=(.41+.59*exp(-sqr((fract(x*.5)-.072)*6.)))*cubic(.65,2.,x);
    float opening=.0021+.021*cubic(.047,.688,x)+.161*cubic(.886,2.361,x)
        +.181*cubic(2.15,3.56,x)+.113*cubic(3.82,5.26,x);
    float mid=.506+.009*sin(2.271*t);
    float blink=0.,release=0.,sweep=0.;
    if(variant<.5){
        // Narrow letter box, pause, rip down and across, black shutter.
        opening=.0012+.055*cubic(.031,.641,x)+.027*cubic(.41,1.965,x)
             +.1196*cubic(1.786,2.487,x)+.269*cubic(2.361,4.36,x)+.121*cubic(4.22,5.13,x);
        mid=.504+.012*sin(2.47*t);
        warm=cubic(2.436,3.39,x)*cubic(4.17,3.64,x);
        blink=cubic(4.11,4.554,x)*cubic(5.276,4.781,x);
        release=cubic(4.79,5.657,x);
        sweep=.486*pow(cubic(4.541,5.774,x),2.);
    }
    float z=(v-mid)/max(.0001,opening);
    float zone=wideBox(v,mid-opening,mid+opening,line*.691);
    float breath=.021*sin(5.317*t)+.016*sin(t*3.9+1.26);
    float jitter=sin(x*3.14159)*.03;
    float n=floor(v*1037.);
    float r=h2(float2(n,61.27+floor(k/4.)));
    float group=floor(v*88.+.19*t);
    float channel=h2(float2(group,41.99+floor(k*.103)));
    float voice=smoothNoise(float2(group*1.04,t*3.53));
    float delay=floor(v*268.+.5*h2(float2(n,9.7)));
    float edge=h2(float2(delay,9.63+floor(k*.1429)));
    float pull=cubic(.28,.83,channel);
    float bell=cubic(.981,.293,abs(z));
    float side=1.-min(1.,abs(z));
    float push=pow(saturate(1.-z*z),.604);
    float jump=.26*(.63-tanh(1.29*x))*cubic(2.738,.66,x)+breath;
    float base=.498+.152*push+jump+.014*sin(v*24.+t*4.);
    float tide=.19*(1.-high)+.011*sin(2.8*x);
    float clear=cubic(2.71,3.53,x)*cubic(5.17,4.037,x);
    float spread=bell*(.67+.26*flutter);
    float balk=base+(.81*voice-.26)*.029-spread*(.123*pull*(.879+.251*edge)+.029*edge)
         +(.83-r)*(.003+.079*flutter*bell*cubic(.54,.91,edge));
    balk+=clear*(.019+.072*pull)*exp(-sqr(z*2.416));
    float back=.76+.019*sin(17.*v+1.62*t)+jump+.033*sin(6.14*v+t);
    back+=.061*(channel-.55)*(.313+bell)+.012*(r-.48)+.023*edge*bell;
    back-=.064*clear*cubic(.41,.89,z);
    float edgeEnd=.867+.083*sin(3.146*t-.054)+.011*tide;
    if(variant<.5){
        float settle=cubic(2.572,3.36,x)*cubic(4.097,3.61,x);
        float lean=.082*cubic(1.121,2.156,x)*cubic(3.398,2.214,x)-.067*cubic(2.14,1.15,x);
        float anchor=.461+.156*push+.014*sin(9.61*z)-.026*exp(-sqr(z*2.7));
        float groupEdge=h2(float2(floor(v*36.+.21),17.8+floor(k/5.)));
        // At the copper flash, read out broad held strips in packets. A
        // finer comb wipes across their shoulders and throws a second echo.
        float comb=exp(-sqr((z+.516)*8.4))+.63*exp(-sqr((z-.219)*10.7));
        float row=floor(v*79.+.029);
        float cut=h2(float2(row,13.23+floor(k/6.)));
        float split=mix(cut,mix(edge,r,.343),saturate(comb*1.14));
        float stepL=bell*(.103*split+.042*groupEdge-.021)+.006*edge;
        float raw=anchor-stepL+.004*r*edge+.083*exp(-sqr(z*3.49))-.049*exp(-sqr((z-.28)*6.21));
        raw+=.033*exp(-sqr((z-.715)*5.89))+.021*exp(-sqr((z+.731)*9.13));
        raw+=.0073*edge*comb+.035*(r-.63)*comb;
        balk=mix(balk,raw,settle)-lean+sweep+.011*blink;
        float rimCut=.731-.039*z-.021*sqr(z)-.108*pow(saturate(z),5.1);
        rimCut+=.019*exp(-sqr((z-.571)*6.63))-.017*exp(-sqr((z-.242)*11.4));
        rimCut-=.048*exp(-sqr((z+.734)*6.13));
        rimCut+=(.044*groupEdge-.041*edge)*(bell+.06)+.043*comb*(.64-r);
        rimCut+=.006*(channel-.53)+.002*(.51-r);
        back=mix(back,rimCut,settle)-lean+sweep;
        base=mix(base,anchor,settle)-lean+sweep;
        edgeEnd=mix(edgeEnd,.858,settle)+sweep;
        balk=mix(balk,.549+.032*(groupEdge-.5)*bell+.004*r+sweep,blink);
        back=mix(back,.729+.014*edge+.129*(1.-bell)+sweep,blink);
    }
    float stepEdge=mid-opening*(.728+.047*sin(t*3.2));
    float shelf=wideBox(v,stepEdge,mid+opening*1.233,line);
    float wing=wideBox(u,balk,back,pixel*1.2)*zone;
    float wingAfter=wideBox(u,base+.077,back+.072*edge,pixel*1.1)*zone;
    float right=cubic(edgeEnd-pixel,edgeEnd+pixel,u+.00073*r)*shelf;
    if(variant<.5)right*=cubic(2.25,2.997,x);
    float bloom=gaussian2((p-float2(.491,.511))*float2(4.13,2.51));
    float haze=gaussian2((p-float2(.501,.49))*float2(2.05,1.267));
    float rim=gaussian2((p-float2(.496,.495))*float2(7.78,5.62));
    float3 sky=float3(.292,.286,.297)+.269*haze+.106*bloom+.056*rim;
    float3 copper=float3(.298,.222,.184)+float3(.156,.177,.192)*haze
        +float3(.135,.151,.184)*bloom+float3(.069,.061,.062)*rim;
    copper+=float3(.102,.106,.118)*u*(1.-v);
    float desat=cubic(3.59,5.61,x);
    float3 chrome=sky*float3(.833,.917,1.)*(.826+.11*bloom);
    float3 field=mix(mix(sky,chrome,desat),copper,warm);
    float pan=smoothNoise(float2(u*6.2+.23*t,v*4.7))-.5;
    field+=float3(-.023,-.005,.015)*warm*rim;
    field+=.053*pan+.006*cos(41.*u+1.516*t)+.007*sin(v*10.+t*5.);
    if(variant<.5){
        float green=cubic(.974,1.826,x)*cubic(2.83,2.122,x);
        float dusk=cubic(.929,2.413,x)*cubic(3.38,2.471,x)+cubic(3.647,4.18,x);
        field=mix(field,field*float3(1.181,1.039,.923),cubic(.323,1.047,x)*cubic(1.87,1.26,x)*.718);
        field=mix(field,field*float3(.619,.694,.576),green);
        field*=1.-dusk*(.848-.712*bloom-.073*haze);
        field+=float3(.039,.011,.01)*exp(-sqr((x-2.942)/.286));
        field-=.032*bloom*warm;
    }
    float3 black=mix(float3(.149,.138,.143),float3(.329,.247,.229),warm)+haze*.037;
    if(variant<.5)black=mix(sky*.82,black*(.098+.902*warm+.139*cubic(2.017,1.631,x)),cubic(.45,1.839,x));
    if(variant<.5)field+=.152*cubic(1.69,.367,x)*float3(1.,.983,1.06);
    float3 slit=field+mix(float3(.013,.009,.011),float3(.071,.044,.058),warm);
    slit+=.017*h2(float2(floor(u*6.7),floor(v*6.41)))-.015+.006*(r-.5);
    slit-=.046*cubic(.642,.926,u)*haze;
    slit+=.009*smoothNoise(float2(floor(u*33.71),1.+.22*t))+.013*smoothNoise(float2(v*13.617,u*9.7));
    float left=wideBox(u,.125+breath,.214+jitter,pixel);
    field=mix(field,slit,zone*(.73+.153*left));
    field=mix(field,black,.254*wingAfter);
    field+=.019*wideBox(u,.071,.237,.004)*wideBox(v,mid-opening*.81,mid+opening*.4,.021);
    float echo=wideBox(u,base+.051,back+jitter+.012,pixel)*zone;
    field=mix(field,black,echo*(.33+.47*voice));
    field=mix(field,black*(1.+.041*(channel-.4)),wing*(.941+.059*edge));
    field=mix(field,black*(.892+.11*u),right*.983);
    if(variant<.5){
        float burn=cubic(2.7,3.39,x)*cubic(4.14,3.68,x);
        float ridge=exp(-sqr((z+.517)*8.06))+.68*exp(-sqr((z-.186)*10.1));
        float cap=wideBox(v,mid-opening,stepEdge+line,line*.783);
        float capEnd=mix(.747,.854,cubic(-.987,-.717,z))+.007*(r-.5);
        field=mix(field,black*.937,cap*wideBox(u,balk+.015,capEnd,.023)*.611*burn);
        float halo=wideBox(u,back-.018,back+.07+.022*(channel-.5),.029)*zone;
        field+=burn*halo*(.57-r)*.054;
        field=mix(field,black*.831,burn*.813*right);
        field+=.039*burn*right*smoothNoise(float2(u*34.,v*2.67+.19*t));
        field+=burn*float3(.024,.018,.015)*saturate((.4-u)*4.)*(.32+pan*1.36);
        field-=burn*(.071+.063*cubic(.497,.874,r))*ridge*wideBox(u,balk-.042*edge,.829,.013)*(.06+.94*edge);
        field+=burn*.043*wideBox(v,.802,.955,.114)*wideBox(u,.119,.31,.29);
    }
    float lineAt=exp(-sqr((u-edgeEnd+.00047*r)*422.))*shelf*(variant>.5?1.:cubic(2.17,2.791,x));
    field+=.021*gaussian2((p-float2(.853,.27))*float2(18.,3.))*shelf*(1.-right);
    field+=mix(float3(.342,.291,.267),float3(.191,.137,.132),warm)*lineAt;
    float aperture=exp(-sqr((abs(v-mid)-opening)*345.));
    field-=.086*aperture*(.73+.26*r);
    // Rectangular slices appear in the echo of the aperture a few
    // frames later. The star itself is never replaced with a still.
    float trace=wideBox(u,.117+jitter,.924,pixel)*wideBox(v,mid+opening,mid+opening*1.239,line);
    field+=.031*trace;
    for(int i=0;i<6;i++){
        float f=float(i);
        float yy=mid+opening*(.25+.73*sin(f*4.03+t*(.6+f*.197)));
        float a=exp(-sqr((v-yy)*((i==2?162.:387.)+59.*r)));
        field-=a*(.047+.033*sin(4.14*f+t))*wideBox(u,.69*sin(2.43*f),.483+.47*cos(f+t),.14)*(.76+r*.47);
    }
    float2 q=p;
    if(variant>.5)q.x=1.-q.x;
    float3 g=soft.sample(viewS,q,level(0)).rgb;
    float smear=.051*spread*edge*pull*flutter;
    float3 echoStar=img.sample(viewS,q+float2(smear+.012,0.),level(0)).rgb;
    float3 white=mix(float3(.931,.973,1.),float3(1.,.928,.869),warm);
    if(variant<.5)white=mix(white,float3(1.,.846,.636),warm*.643);
    float3 softened=mix(star,srgb(grade(max(g,.0))),.266);
    float3 flare=pow(saturate(softened-.061),float3(1.527))*white;
    flare+=.069*g+.112*echoStar*pull*bell*edge;
    float reveal=zone*cubic(.221,.739,x)*(1.-.873*wing);
    field+=flare*(.718-.036*warm)*reveal;
    if(variant<.5){
        field-=.047*warm*pow(saturate(softened),float3(.49))*reveal;
        field+=warm*(.419*flare-.319*softened)*reveal;
        field+=warm*.014*rim*float3(1.,.62,.083);
    }
    field+=g*(.039+.004*warm)*cubic(.214,1.31,x);
    field+=.062*gaussian2((p-float2(.495,.505))*float2(14.,9.))*zone*white;
    field+=white*.119*rim*cubic(.0,.633,x)*cubic(1.996,.642,x);
    if(variant<.5){
        float scan=wideBox(u,.398-sweep-.004*edge,.484-sweep+.008*r+.009*channel,pixel);
        float shade=wideBox(u,.548+sweep,.76+sweep,pixel);
        float shutter=max(scan,shade)*blink;
        field=mix(field,float3(.016,.019,.02),shutter*.983);
        field=mix(field,field*float3(.786,.864,.801),blink);
        float curtain=wideBox(v,mid-opening,mid+opening,line);
        float blinkSide=cubic(3.71,4.286,x)*cubic(4.956,4.468,x);
        field*=1.-.851*blinkSide*(1.-curtain);
        field+=white*gaussian2((p-.5)*float2(7.41,7.81))*.057*cubic(1.817,2.244,x)*cubic(3.391,2.6,x)*zone;
        field=mix(float3(.948,.942,.963),field,cubic(.0,.602,x));
        if(release>.001){
            float2 lens=p-float2(.502,.497);
            float blinkWhite=exp(-sqr((x-6.891)/.046))*.481;
            float snap=cubic(6.99,7.042,x);
            float reach=cubic(5.686,6.918,x);
            float3 metal=srgb(grade(max(img.sample(viewS,q,level(0.)).rgb*.41,0.)));
            float3 light=softened*float3(1.,.973,1.1);
            float3 free=float3(.142,.142,.157)+haze*.061+float3(.324,.339,.428)*bloom+.083*rim;
            free+=.466*light+.061*g;
            free*=1.-.256*reach*(1.-bloom);
            float3 reverse=float3(.096,.099,.108)+.053*haze+.041*bloom;
            reverse+=pow(max(metal-.042,0.),float3(2.43))*float3(.841,.911,1.09)+.047*metal+.021*g;
            float cut=gaussian2(lens*float2(3.74,4.14));
            float green=cubic(6.312,6.89,x);
            free=mix(free,free*float3(.722,1.223,.947)+cut*float3(.249,.402,.243),green);
            free=mix(free,reverse,snap);
            free+=float3(.708,1.,.872)*blinkWhite*(.53+.781*cut);
            float dash=cubic(7.59,8.,x);
            if(dash>.001){
                float3 smear=0.;
                for(int j=0;j<28;j++){
                    float v=(float(j)+r)/28.;
                    float2 pt=q-lens*v*(.16+.76*dash);
                    smear+=img.sample(viewS,pt,level(.61)).rgb;
                }
                free=mix(free,.054+srgb(grade(smear/28.*(.681+.896*dash))),dash);
            }
            field=mix(field,free,release);
        }
    }else field=mix(float3(.944,.941,.962),field,cubic(.0,.43,x));
    field=mix(field,field*float3(.78,.91,1.19),variant*.77);
    return field+.006*(r-.5);
}
