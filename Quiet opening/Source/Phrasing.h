#pragma once
// Camera marks live on the score. Between marks each channel has one
// tangent shared by both sides. Longer intervals travel further without
// introducing a stop or restarting the camera on every fourth beat.
namespace phrase {
struct Mark {
    float at;
    V4 eye;   // x,y,z or yaw,radius,height for a circular track, plus roll
    V4 aim;   // point of interest, vertical field of view
};
inline Mark sample(float x,initializer_list<Mark> marks){
    const Mark* first=marks.begin(), *last=marks.end()-1;
    if(x<=first->at)return *first;
    if(x>=last->at)return *last;
    const Mark* k=first;
    while(k[1].at<x)++k;
    float span=k[1].at-k[0].at;
    float u=(x-k->at)/span;
    auto channel=[&](V4 Mark::*value){
        auto slope=[&](const Mark* p){
            return (p[1].*value-p[0].*value)/(p[1].at-p[0].at);
        };
        auto tangent=[&](const Mark* p){
            if(p==last)return slope(p-1);
            if(p==first)return slope(p);
            V4 lo=slope(p-1),hi=slope(p);
            V4 m={};
            // The harmonic mean prevents overshoot near a wall or the water.
            for(int i=0;i<4;i++){
                if(lo[i]*hi[i]>0)m[i]=2.f*lo[i]*hi[i]/(lo[i]+hi[i]);
            }
            return m;
        };
        V4 a=k[0].*value,b=k[1].*value;
        return lerp(a,b,smooth(u))+span*u*(1.f-u)*((1.f-u)*tangent(k)-u*tangent(k+1));
    };
    return {x,channel(&Mark::eye),channel(&Mark::aim)};
}
// A mark is a station on a moving rig. Truck, lift, dolly, bank, aim and
// lens can arrive at different times. Do not remove the original handles
// at a cut. They set the velocity for passing into the next setup.
enum Path { Rose, Aisle, Well, Pendant, LowPool, Mask, HighPool, Drain, Skiff,
            Lyre, Stair, Silk, Meridian, Zenith, Daylight, Watch, Ruby, Blue, Key, Fall };
struct Timing {
    V4 eye;     // offset in beats: xyz (or arc/radius/height), roll
    float aim, lens, width; // positive = anticipate. width = half aperture
};
inline Timing cues(Path path,float& t){
    using motion::cadence;
    switch(path){
    case Rose:
        t=cadence(t,{{4,2.4,2.7,.29},{8,1.7,1.65,.22},{12,2.6,1.84,.33},{16,2.15,2.4,.25},
                     {20,1.6,1.65,.13},{24,2.1,1.8,.29},{28,1.9,1.96,.31},{30.82,.75,.95,-.18}});
        return {{.095,-.09,-.34,.285},.094,-.21,.365};
    case Aisle:
        t=cadence(t,{{3.1,2.7,2.35,.21},{8,2.72,2.4,.24},{12,1.56,1.9,.24},{16,2.1,2.31,.36},
                     {20,1.67,1.74,.23},{24,2.24,2.76,.24},{28,1.19,1.8,.13}});
        return {{.11,-.145,0,.255},.231,-.161,.395};
    case Well:
        t=cadence(t,{{4,3,2,.31},{8,1.98,2.37,.23},{12,1.63,2.8,.23}});
        return {{.12,-.125,-.255,.315},.165,-.175,.348};
    case Pendant:
        t=cadence(t,{{2,1.5,1.5,.18},{5,1.4,1.75,.19},{8,1.4,1.8,.33},{12.2,1.53,1.63,-.26}});
        return {{.03,-.121,-.105,.214},.097,-.172,.31};
    case LowPool:
        t=cadence(t,{{3,2.8,2.1,.27},{7.16,1.41,1.14,-.33},{10,1.37,1.6,.27},{14,1.86,1.69,.29}});
        return {{.082,-.088,-.051,.21},-.037,-.112,.312};
    case Mask:
        t=cadence(t,{{3,2.4,2.5,.22},{7.87,2.4,1.97,.26},{12,1.9,2.5,.22}});
        return {{.09,.203,-.206,.238},.092,-.18,.345};
    case HighPool:
        t=cadence(t,{{4,2.83,1.96,.33},{7.81,1.2,1.35,-.22},{11.56,1.83,1.95,.24}});
        return {{.058,-.089,-.131,.21},-.035,-.161,.326};
    case Drain:
        t=cadence(t,{{4,3.26,2.45,.3},{8.2,1.9,2.59,.31},{12,1.32,2.1,.19}});
        return {{.12,-.093,-.197,.27},.121,-.185,.353};
    case Skiff:
        t=cadence(t,{{5,4.78,4.31,.206},{13.67,4.07,3.9,.26},{20,2.4,3.31,.182}});
        return {{.184,-.135,-.36,.355},.114,-.4,.59};
    case Lyre:
        t=cadence(t,{{5,4.7,3.86,.236},{11.82,2.54,2.66,.33},{15.81,1.32,1.36,-.28},
                     {20,2.68,2.52,.22},{24,1.45,2.85,.28},{29,1.86,2.5,.197}});
        return {{.113,-.175,0,.255},.072,-.175,.428};
    case Stair:
        t=cadence(t,{{4,3.48,2.65,.21},{8,1.26,3.28,.33},{12,1.42,1.89,.122},{16,2.11,1.8,.22},
                     {20,2.18,2.41,.29},{24,1.53,2.64,.18},{28,1.34,2.38,.31}});
        return {{.065,-.079,-.166,.308},.098,-.156,.384};
    case Silk:
        t=cadence(t,{{4,2.52,2.21,.247},{8,1.77,2,.18},{12,1.96,2.31,.24},{15.71,1.36,1.38,-.19}});
        return {{.108,-.094,-.163,.238},.093,-.138,.374};
    case Meridian:
        t=cadence(t,{{1.48,1.27,1.42,.24},{4,1.72,2.19,.18},{7.53,2.61,1.74,.322},{11.52,2.3,1.91,.243},{14.48,1.54,1.23,-.22}});
        return {{.113,-.183,-.169,.278},.075,-.148,.357};
    case Zenith:
        t=cadence(t,{{3.82,2.24,1.86,.31},{6.42,1.13,1.55,-.24},{8.31,1.56,1.88,.22},{12.1,2.1,1.74,.31},{14.61,1.32,1.21,-.192}});
        return {{.127,-.202,-.107,.297},.116,-.162,.366};
    case Daylight:
        t=cadence(t,{{4.07,3.49,3,.24},{8.38,1.37,2,.24},{12,1.86,2.71,.26}});
        return {{.136,-.264,-.114,.325},.152,-.176,.467};
    case Watch:
        t=cadence(t,{{4.77,1.2,1.87,.216},{8,1.31,1.62,-.263},{12,1.72,1.73,.237},
                     {16,1.68,1.67,.136},{20,2.21,1.97,.317},{24,1.67,2.06,.311},{28,1.93,2.41,.267}});
        return {{.106,-.252,-.073,.265},.061,-.148,.398};
    case Ruby:
        t=cadence(t,{{4,2.12,2.1,.196},{8,1.74,1.86,.201},{12,1.96,1.92,.15}});
        return {{.085,-.09,-.203,.207},.068,-.145,.361};
    case Blue:
        t=cadence(t,{{4,2.41,2.37,.266},{8,1.57,1.73,.171},{12,1.73,1.97,.249}});
        return {{.098,-.079,-.217,.23},.098,-.188,.357};
    case Key:
        t=cadence(t,{{9.33,1.28,1.17,-.19},{12,1.36,1.57,.21}});
        return {{.046,-.083,-.144,.208},.095,-.106,.32};
    case Fall:
        t=cadence(t,{{-4.5,2.35,1.78,.21},{-.366,1.32,1.15,-.21}});
        return {{.047,-.125,-.054,.194},.005,-.137,.298};
    }
    return {{0,0,0,0},0,0,.15};
}
// Integrate the Hermite path, not rendered images. Split exactly at keys.
// Two-point Gauss quadrature is exact for each cubic. A moving interval
// across a C1 rail gives C2 motion. Width vanishes smoothly at both cuts.
inline Mark rail(Path path,float x,float score,initializer_list<Mark> keys){
    const Mark *first=keys.begin(),*last=keys.end()-1;
    if(x<=first->at)return *first;
    if(x>=last->at)return *last;
    // Objects keep their full, syncopated timing. Between the cut handles
    // the lens travels closer to score time, especially during drum runs.
    float margin=min(x-first->at,last->at-x);
    float release=motion::gate(.24f,2.47f,margin);
    x+=.73f*release*(score-x);
    float t=x; auto c=cues(path,t);
    t+=.74f*release*(x-t);
    float space=min(x-first->at,last->at-x);
    float env=.74f*motion::gate(0,1.93f,space);
    float aperture=min(.82f,2.18f*c.width)*motion::gate(0,1.98f,space);
    if(path==Skiff){ // unaltered piano interlude
        t=x;c=cues(path,t);env=motion::gate(0,1.83f,space);
        aperture=c.width*motion::gate(0,1.28f,space);
    }
    // Stay with the ruby and the pendant in the two extreme macro shots.
    if(path==Watch)env*=1.f-.41f*motion::gate(6.4f,8.82f,x)*motion::gate(15.92f,13.1f,x);
    if(path==LowPool)env*=1.f-.38f*motion::gate(5.11f,6.79f,x)*motion::gate(9.77f,8.21f,x);
    if(path==Aisle){
        env*=motion::gate(31.73f,28.71f,x);
        aperture*=motion::gate(31.62f,30.31f,x);
    }
    auto read=[&](float advance){
        float center=t+env*advance;
        if(aperture<.005f)return sample(center,keys);
        float lo=center-aperture,hi=center+aperture;
        float width=hi-lo; Mark r={x,{},{}};
        auto add=[&](float b){
            float mid=(lo+b)*.5f,delta=(b-lo)*.2886751346f;
            float weight=(b-lo)*.5f/width;
            Mark a=sample(mid-delta,keys),z=sample(mid+delta,keys);
            r.eye+=(a.eye+z.eye)*weight;r.aim+=(a.aim+z.aim)*weight;
            lo=b;
        };
        for(auto &k:keys)if(k.at>lo&&k.at<hi)add(k.at);
        add(hi);return r;
    };
    Mark result={x,{},{}};
    for(int i=0;i<3;i++)result.eye[i]=read(c.eye[i]).eye[i];
    result.aim=read(c.aim).aim;result.aim.w=read(c.lens).aim.w;
    if(path!=Skiff)aperture*=1.25f;
    result.eye.w=read(c.eye.w).eye.w;
    // Match the signed roll SPEED in score time across selected cuts.
    // Track derivatives live in local time. tempo() is faster through
    // multiples of four, so remove that gain before setting each handle.
    auto bank=[&](float speed,float width,float tempoStrength,bool incoming){
        auto k=incoming?first:last-1;
        float slope=(k[1].eye.w-k[0].eye.w)/(k[1].at-k[0].at);
        float rate=1+tempoStrength*PI*(.152f*.5f+.027f);
        result.eye.w+=motion::slope(x-(incoming?first:last)->at,width,speed/rate-slope);
    };
    switch(path){
    case Rose:
        result.eye.w+=0.04554f*motion::reply(x,6.77f,4.87f,2.11f)-0.04983f*motion::reply(x,18.53f,4.48f,1.61f);
        bank(-.438f,1.061f,.67f,false);break;
    case Aisle:
        bank(-.438f,2.171f,.64f,true);
        result.eye.w-=0.04521f*motion::reply(x,13.64f,4.381f,1.84f);
        break;
    case Well: bank(.244f,1.76f,.667f,false);break;
    case Pendant: bank(-.25f,2.46f,.721f,true);bank(-.137f,1.81f,.721f,false);break;
    case LowPool: bank(-.137f,1.69f,.672f,true);break;
    case Mask: bank(.322f,1.21f,.672f,false);break;
    case HighPool: bank(.322f,1.86f,.672f,true);bank(.338f,1.67f,.672f,false);break;
    case Drain: bank(.338f,1.31f,.53f,true);break;
    case Skiff:result.eye.w+=.068f*motion::reply(x,8.28f,9.74f,2.6f);break;
    case Lyre:
        bank(-.135f,2.39f,.357f,true);bank(-.204f,2.21f,.357f,false);
        result.eye.w+=0.03399f*motion::reply(x,4.86f,6.38f,1.96f);break;
    case Stair:
        bank(-.204f,2.49f,.487f,true);bank(.081f/.63f,2.41f,.487f,false);
        result.eye.w-=0.04554f*motion::reply(x,6.123f,6.13f,2.31f);
        result.eye.w+=0.05676f*motion::reply(x,21.27f,5.26f,1.96f);break;
    case Silk:bank(-.118f,2.39f,.56f,true);break;
    case Meridian:
        result.eye.w+=0.04323f*motion::reply(x,4.46f,4.39f,2.11f);
        bank(.353f,1.91f,.727f,false);break;
    case Zenith:
        bank(.353f,2.11f,.659f,true);bank(-.305f,1.79f,.659f,false);
        result.eye.w-=0.03729f*motion::reply(x,6.63f,5.04f,2.38f);
        break;
    case Daylight:
        bank(-.305f,2.16f,.497f,true);bank(-.241f,1.37f,.497f,false);break;
    case Watch:
        bank(.241f,1.63f,.811f,true);
        bank(-1.291f*1.484f*(1.f+.664f*PI*.103f)/8.f,1.84f,.811f,false);
        result.eye.w-=0.03102f*motion::reply(x,2.41f,3.34f,1.8f);
        result.eye.w+=0.03531f*motion::reply(x,11.31f,4.46f,2.11f);break;
    case Ruby:bank(-.4362552f,2.52f,.73f,true);bank(-.63f,1.68f,.73f,false);break;
    case Blue:bank(-.63f,1.5f,.73f,true);bank(-.28f,2.21f,.73f,false);break;
    case Key:bank(-.311f,1.18f,.643f,false);break;
    case Fall:bank(-.311f,1.75f,.561f,true);break;
    default:break;
    }
    return result;
}

inline V orbital(Mark m,V axis=ZERO){
    return axis+circle(m.eye.x)*m.eye.y+Y*m.eye.z;
}
inline void follow(Shot&q,Mark m,bool orbit=true,V axis=ZERO,float focus=-1){
    V eye=orbit?orbital(m,axis):m.eye.xyz;
    q.camera(eye,m.aim.xyz,m.aim.w,m.eye.w,focus);
}
}
