#pragma once
// Cue times are musical quarters. A note here represents a physical accent:
// glass, light, dispersed colour and water peak at different instants.
namespace drum {
struct Strike{ float at,power; };
inline float lastStrike(float x,initializer_list<Strike> notes,float &power){
    float distance=80.f;
    power=0;
    for(Strike note:notes){
        if(x>=note.at&&x-note.at<distance){
            distance=x-note.at;
            power=note.power;
        }
    }
    return distance;
}
// One uninterrupted move over a musical phrase. The velocity is continuous
// at the bar lines and the integral over every two quarters is unchanged.
// The landing points are fixed, even if the camera is entering a turn.
inline float tempo(float b,float strength=1){
    return b+strength*(.152f*sinf(b*PI*.5f)+.027f*sinf(b*PI));
}
// Cross a cut with momentum, ease along its subject, then launch out.
// Unlike tempo(), this operates on a whole shot, in normalised time.
inline float sweep(float u,float bend=.84f){
    u=sat(u);
    return u+bend*u*(1.f-u)*(1.f-2.f*u);
}
// One long pass that gathers speed towards the far end.
inline float gather(float u,float thrust=.52f){
    u=sat(u);
    return u*(1.f-thrust)+thrust*u*u*u;
}
inline void pressure(Shot&q,float age,float power,float side=1,float wave=1,float u=.5f,float v=.51f){
    if(age<0||age>1.63f||power<=0)return;
    State&s=q.s;
    float kick=power*(.89f+.11f*q.kick);
    float weight=fade(.57f,1.21f,power);
    float first=pulse(age,6.1f),light=peak(age,.103f,.165f);
    float spill=peak(age,.28f,.236f),trails=peak(age,.51f,.256f);
    // Light catches the metal on the attack. Smaller notes live in the
    // highlights, with a corona and dispersive front only for major hits.
    // No step in camera position, aim, roll, focal length or focus.
    s.aim.w*=1.f+kick*((.194f+.328f*weight)*light-.096f*spill);
    s.fx.x=min(1.013f,s.fx.x+kick*(.136f*first+.118f*spill+.153f*weight*light));
    s.edits.y+=kick*(.125f*spill+.112f*trails);
    s.lens.w+=kick*(.0018f*first+.0021f*spill)*(.43f+.57f*weight);
    s.lens.z+=kick*.021f*light;
    s.print.w+=kick*(.101f*first+.267f*spill+.122f*trails);
    float travel=1.f-powf(1.f-sat(age*.937f),1.551f);
    float field=wave*kick*weight*fade(1.04f,.531f,age);
    if(field>s.wave.y)s.wave={travel,field,u+.057f*side*(1.f-travel),v};
}
inline void pickup(Shot&q,float remaining,float weight=1){
    if(remaining<0||remaining>1.42f)return;
    float pull=weight*fade(1.269f,.076f,remaining);
    q.s.fx.x+=.053f*pull;
    q.s.aim.w*=max(.11f,1.f-.557f*pull);
    q.s.print.y+=.472f*pull;
}
// A ring of real wedges. Glancing surfaces project long streaks in the
// shutter as the sheet ruptures, leaving the centre readable.
inline void splinters(Shot&q,V origin,V axis,V up,float age,float radius,int N,float power,int seed,V hot,V cold){
    if(age<.044f||age>3.49f)return;
    auto& g=q.g;
    for(int i=0;i<N;i++){
        int k=i*183+seed*6941;
        float t=age-(.064f+.263f*sq(rnd(k+1)));
        if(t<=0)continue;
        float life=1.823f+rnd(k+2)*1.241f;
        if(t>life)continue;
        float lit=fade(.0f,.213f,t)*fade(life,life*.473f,t);
        float mass=.221f+.779f*sq(rnd(k+3));
        float v=.754f+.91f*rnd(k+8);
        float a=tau*(float(i%23)+.148f*signedR(k+4))/23.f+t*(.16f+.24f*v)+.11f*seed;
        V radial=axis*cosf(a)+up*sinf(a);
        V front=norm(cross(axis,up)), tangent=cross(front,radial);
        float reach=.12f+(1.7f-expf(-1.66f*t)*1.7f)*v;
        float near=rnd(k+5);
        V p=origin+radius*(reach*radial+front*(.914f*t*(.416f+near)-.129f)+tangent*(.042f*signedR(k+7)*t));
        p.y-=radius*.263f*sq(t)*(.46f+.74f*near);
        float size=lit*(.0061f+.0371f*mass)*radius;
        V n=rotate3(tangent,radial,5.064f*rnd(k+27)+t*signedR(k+9)*7.417f);
        V l=rotate3(radial,n,t*(1.311f+signedR(k+7)*4.724f));
        V color=lerp(hot,cold,rnd(k+13));
        if(i%4==1){
            V to=norm(radial+front*.671f);
            g.rod(p,p-to*(size*6.84f+.047f*radius*lit),size*.11f,LAMP,color*power*(.51f+1.331f*lit),4,0,.071f);
        }else{
            Surface mat=i%7==0?BRASS:(i%3?MIRROR:PRISM);
            g.crystal(p,l*size*.299f,n*size*(1.11f+1.87f*mass),cross(l,n)*size*.19f,mat,lerp(pale,ONE,rnd(k+74)),i*.121f,4);
            if(i%6==0)q.speck(p,size*1.65f,color*lit*power,.81f);
        }
    }
}
}
