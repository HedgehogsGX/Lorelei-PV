#pragma once
namespace glassprint {
constexpr size_t bands=80;
// Fixed composition. Bake the static surfaces, their world depth and
// reflected view once per shot. The river, air and lights stay live.
inline void still(Shot&q){
    auto&s=q.s;
    sanctuary::Sound v(q,true);
    sanctuary::air(q,v,.02f);
    q.camera({-3.83f,2.41f,32.39f},{0,7.36f,0},35.57f);
    s.sun=pack(norm(V{.431f,.773f,.412f}),2.81f);
    s.sunRGB={1,.84f,.681f,.381f};
    s.fog={.004f,.005f,.009f,.0137f};
    s.lens={6.7f,26,.139f,.00081f};
    s.stock={1,1,0,0};
    s.water.z=.143f;
    s.shadow.w=7.82f;
    q.instance("walls",Identity,unit4,false);
    sanctuary::island(q,1.f,true);
    sanctuary::flight(q,v,.217f,.04f,.733f);
    sanctuary::lamps(q,v,0);
    floodedColumn(q,14.72f,.689f,-.376f,4.34f,.0234f,.219f,.926f);
    sanctuary::silk(q,.174f,.961f,-3.721f,12.73f,1.64f,6.32f);
    s.aim.w=.846f;
}
inline void dust(Shot&q){
    auto&s=q.s;
    float t=q.t;
    float heat=.29f+.71f*q.e;
    shoal::eddies(q,t*.192f,(.72f+.631f*s.song.y+.49f*s.music.y)*heat);
    for(int j=0;j<1832;j++){
        int k=127*j+2197;
        float h=fract(rnd(k+10)+t*(.0136f+.029f*rnd(k+1)));
        float spin=t*(.13f+.063f*signedR(k+4))+rnd(k+13)*tau;
        float radius=2.71f+8.463f*rnd(k+16);
        V pos=circle(spin)*radius+Y*(h*21.96f);
        float bright=(.173f+.493f*sq(rnd(k+5)))*fade(0,.16f,h)*fade(1,.87f,h);
        V col=lerp(V{.212f,.416f,1.f},gild,fade(.34f,.81f,h));
        q.speck(pos,.023f+.076f*sq(rnd(k+8)),col*bright*(1.1f+.72f*q.impact),j%8==1?1:0,1.f,spin);
    }
    // Light falls on a few treads at once. The centre of each short
    // wave follows the melody, running around the helix in opposite pairs.
    for(int j=0;j<84;j++){
        V pos=sanctuary::stairPoint(j,0,.217f)+Y*.086f;
        float a=.187f*j-t*1.33f;
        float light=powf(.5f+.5f*cosf(a),19.f)*(.49f+.99f*q.kick);
        q.speck(pos,.846f,lerp(gild,pale,.5f+.5f*sinf(.6f*a))*light*.61f,0,.342f);
    }
}
}
