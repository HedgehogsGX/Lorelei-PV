#pragma once
// The folds in the centre of the spiral are viewed through a line store.
// Reuse the rig in the final build with the slit opening from the other side.
inline void rift(Shot&q,float x,int take=0){
    auto& s=q.s;float t=x*BeatSeconds;
    plainStudio(q,.7f+.17f*t,0);
    s.world.w=10;
    s.air={0,0,.016f,.9f};
    s.fog={0,0,0,0};
    s.sun=pack(norm(V{-.54f,.861f,.31f}),1.84f);
    s.sunRGB={1,.813,.684,.238f};
    s.shadow=pack(ZERO,1.97f);
    s.center=pack(ZERO,.291f);
    s.lens={6.82f,14,.192f,.0044f};
    s.look={0,0,.414f,0};
    s.edits={0,0,float(take),x};
    s.aim.w=.371f+.061f*q.impact;
    // A long lens first finds the tip of the folded sheet through the
    // aperture. The pupil blinks and the silver approaches almost head on.
    if(!take){
        float blow=fade(6.58f,7.17f,x), through=powf(ramp(7.62f,8.04f,x),3.f);
        float align=fade(3.61f,5.64f,x);
        float lift=fade(4.64f,7.011f,x);
        float distance=18.74f-1.39f*(x<3.29f?x:x>3.53f?3.41f:x-sq(x-3.29f)/.48f)
            -.662f*fade(3.41f,4.85f,x)-10.482f*powf(lift,2.381f)+.41f*blow-3.162f*through;
        float turn=-.117f+.037f*x-.114f*lift-.094f*blow+.126f*motion::reply(x,3.611f,2.973f,1.13f);
        float roll=.021f*sin(1.13f*x)-.051f*lift+.087f*blow-.266f*through;
        q.camera(circle(turn)*distance+Y*(.294f-.07f*x+.162f*blow),
            Y*(-.013f+.013f*lift),36.41f-.161f*lift,roll);
        float size=.811f-.037f*lift;
        float shapeTime=.198f*t+.21f+.176f*align+.158f*lift+.084f*blow;
        nacre(q.g,ZERO,size,shapeTime,.227f*(t-1.039f)-.374f*lift,
              -.217f+.19f*t-.209f*lift,-.147f+.188f*cosf(x*.613f)+.22f*blow,.067f,.467f);
        for(auto& v:q.g.v){
            V p=v.p;
            float wing=fade(.146f,.691f,fabsf(p.x))*fade(.237f,.014f,fabsf(p.y));
            v.p.y*=1.f-.158f*fade(.0f,-.41f,p.y);
            v.p.x*=1.f+(.239f+.113f*lift)*wing;
            float facet=1.f-fade(3.98f,5.87f,x);
            v.p.x+=(.007f+.066f*facet)*fade(.06f,.824f,p.y);
            v.p.x-=(.016f-.133f*facet)*fade(0.f,-.61f,p.y);
            v.p.y+=facet*.112f*fade(.136f,.691f,p.y);
            v.p.x+=facet*.063f*fade(.0f,-.461f,p.x);
            v.p.y+=.046f*wing*fade(.1f,-.571f,v.p.x);
        }
        // Twist the central spine to a hard planar edge opposite the folds.
        q.g.patch(71,6,[&](float a,float v){
            float h=2.f*a-1.f,span=1.-fabsf(h);
            return V{h*(1.01f-.068f*lift),.049f*span*(v*2.f-1.f)+.005f-.008f*h+.014f*lift,
                     .703f+.032f*span-.107f*sq(h)+(.041f*abs(v-.5f)+.022f*sinf(h*7.f))*(.67f*span+.33f)};
        },FOLD,vc(.741f));
        s.aim.w=.303f+.039f*q.impact+.078f*lift;
        s.lens={5.81f,14.f,.144f-.113f*blow,.00221f+.0065f*through};
        s.fx.x=.123f*peak(x,6.33f,.412f)+.783f*through;
        return;
    }
    float size=.811f+.031f*cosf(x*PI)+powf(fade(5.51f,6.04f,x),2.f)*.417f;
    q.camera(circle(.056f*sinf(t*.83f))*14.12f+Y*(.21f*sin(t)),
         Y*(-.018f),36.41f,.02f*sinf(t*2.68f));
    nacre(q.g,ZERO,size,t*.473f,.356f*(t-1.039f),-.27f+.218f*t,-.147f+.28f*cosf(x*.613f),.076f,.508f);
    for(auto& v:q.g.v){
        v.p.y*=1.f-.167f*fade(.0f,-.41f,v.p.y);
        v.p.x*=1.f+.261f*fade(.211f,.73f,fabsf(v.p.x))*fade(.29f,.013f,fabsf(v.p.y));
        v.p.x-=.209f*fade(.118f,.662f,v.p.y);
        v.p.x+=.043f*fade(0.f,-.47f,v.p.y);
    }
}
