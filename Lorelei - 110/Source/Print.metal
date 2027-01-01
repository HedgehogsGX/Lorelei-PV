// The two narrative exposures share the same negative, including the
// depth of the original surface. The lamp volume is evaluated along the
// view ray in metres before the film curve. Near objects mask the shaft.
inline float3 illumination(float3 c,float2 uv,float z,float3 bloom,constant State& s){
    float t=s.frame.z;
    float3 rayD=ray(uv,s);
    float3 origin=s.eye.xyz;
    float warm=s.stock.x;
    bool openAir=s.shape.z>.93||s.world.w==7;
    float water=s.world.w==3?1.:0.;
    if(warm<.5){
        // Window light in the cutscene. Neutral lamps, colder silver and
        // hard separation in the dark wood and the walls.
        float3 tint=mix(float3(.861,.928,1.058),float3(1.038,1.,.991),cubic(.011,.53,lum(c)));
        if(openAir) tint=mix(tint,float3(.947,.98,1.02),.65);
        c=c*tint*(openAir?.91:1.);
        if(!openAir&&water<.5&&s.world.w!=14)
            c+=float3(.071,.081,.1)*pow(1.-uv.y,4.)*cubic(.6,15.,z);
        return max(0.,c);
    }
    if(s.world.w==14)return c;
    float l=lum(c);
    float2 centered=(uv-.5)*float2(1.7,1.);
    float radius=dot(centered,centered);
    float plane=cubic(.68,.04,uv.y);
    float spot=exp(-sqr(1.43*(centered.x+.063+.18*centered.y)));
    // Golden key, cool bounce from the water. The crests of white stone
    // retain their texture. Blue shadow colour falls away near the key.
    float3 low=float3(.625,.577,.974);
    float3 high=float3(1.335,.963,.681);
    float lift=.62*plane+.25*spot+.25*cubic(.029,.76,l);
    float3 key=mix(low,high,saturate(lift));
    if(openAir){
        float back=cubic(.89,.02,uv.y)*cubic(.38,3.2,z);
        c=mix(c,lum(c)*float3(1.16,.909,.823),.237);
        c*=mix(key,float3(1.062,.916,.862),.49)*(.618+.227*spot);
        c+=float3(.224,.102,.046)*back*spot;
        c+=float3(.018,.007,.021)*spot;
        c+=float3(.136,.066,.031)*saturate(bloom*.93);
    }else{
        c*=key*(.583+.316*spot+.109*plane);
        float3 axis=normalize(float3(-.133,1.,-.096));
        float3 A=origin-s.center.xyz;
        float3 d=rayD-axis*dot(rayD,axis),a=A-axis*dot(A,axis);
        float focus=clamp(-dot(d,a)/max(dot(d,d),.0001),0.,85.);
        float s0=max(.05,z/max(.04,dot(s.aim.xyz,rayD)));
        float closest=min(focus,s0);
        float3 p=a+d*closest;
        float width=clamp(3.46+.073*focus,2.8,6.5);
        float beam=exp(-dot(p,p)/(width*width));
        float extent=cubic(.0,5.7,s0)*(.33+.67*cubic(-3.71,3.71,s0-focus));
        float u=(p.x*.69+p.z*.42)+rayD.x*.51+.091*t;
        float beams=.57+.29*smoothNoise(float2(u*2.43,.031*t))+.14*smoothNoise(float2(u*7.77,.06*t));
        float power=(.061+.214*plane+.075*s.music.z)*(1.-water*.8);
        c+=float3(1.,.589,.328)*beam*extent*beams*power;
        c+=float3(.159,.072,.041)*plane*spot*(1.-.77*water);
        c+=float3(.022,.016,.063)*spot*cubic(.17,.85,uv.y)*cubic(.6,6.,z);
        c+=float3(.156,.069,.023)*min(bloom,1.);
    }
    return max(c*(1.-.318*radius),0.);
}
