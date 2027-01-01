#pragma once
#include "Motion.h"
#include "CameraMoves.h"
#include "Chamber.h"
#include "Rhine.h"
#include "Grove.h"
#include "Story.h"
#include "Pressure.h"
#include "Phrasing.h"
#include "Score/Aperture.h"
#include "Nave.h"
#include "Tide.h"
#include "Heirloom.h"
#include "Eclipse.h"
#include "Return.h"
#include "Vespers.h"
#include "Ascent.h"
#include "Blossom.h"
#include "Arcade.h"
#include "Score/Perform.h"
#include "Clock.h"
#include "Meridian.h"
#include "Zenith.h"
#include "ReturnToWater.h"
#include "LastBars.h"
#include "Coda.h"
#include "Portrait.h"
#include "Spiral.h"
#include "Rift.h"
#include "Apparition.h"
#include "Threshold.h"
#include "Waterside.h"
#include "Cadenza.h"
#include "Refrain.h"
#include "Waterline.h"
#include "Rapids.h"
#include "Crossing.h"
#include "Narrows.h"
#include "Current.h"
#include "Flood.h"
#include "ReturnLight.h"
#include "SunCourt.h"
#include "SecondFlight.h"
#include "LastLight.h"
#include "Afterglow.h"
#include "Rain.h"
#include "Refraction.h"
#include "Resonance.h"
// Keep the exposure of a cut entirely within the incoming or outgoing take.
float shutterTime(float t,float dt){
    constexpr float edges[]={
        96,112,120,128,136,144,152,160,176,
        192,208,224,232,248,256,272,288,304,320,336,352,368,384,400,408,
        416,448,464,476,480,496,512,520,527.25f,528,529,530,532,532.75f,
        534,534.75f,536,540,544,552,556,560,568,570,572,574,580,584,600,608,624,640,
        648,656,672,688,720
    };
    if(resonance::lens(resonance::count(t))!=resonance::lens(resonance::count(t+dt)))return t;
    if(t>=236.25f)return t;
    using namespace filmF;
    for(float edge:{bench,detail,top,grass,glance,again,hand,tree,profile,broad,tower,lamp,back,reflection,ivory,turn,line,name,rapid}){
        if((t<edge)!=(t+dt<edge))return t;
    }
    if(t>81 && t<108){
        for(int f:filmF::cuts)if((t<f/30.f)!=(t+dt<f/30.f))return t;
    }
    float b=scoreBeat(t),end=scoreBeat(t+dt);
    auto next=upper_bound(begin(edges),std::end(edges),min(b,end));
    if(next!=std::end(edges)&&*next<=max(b,end))return t;
    return max(0.f,t+dt);
}
void makeAsset(string k,Mesh& g){
    if(k=="reef"){rapids::reef(g);return;}
    if(k=="stone"){sanctuary::stone(g);return;}
    if(k=="walls"){sanctuary::walls(g);return;}
    if(riverAssets(k,g)||naveAsset(k,g)||observatory::asset(k,g))return;
    if(k=="boatman")eyeRelief(g);
    if(k=="aspen")catkin(g,ZERO,norm(V{.28,1,.18}),1.57f,3,361,.06f);
    if(k=="summit")pathToStone(g);
    if(k=="verge")wayside(g);
    if(k=="pendant")pendant(g);
    if(k=="wheel")wheel(g,48,8,BRASS);
    if(k=="pinion")wheel(g,24,6,SILVER);
    if(k=="bezel")bezel(g);
    if(k=="pocket")keepsake(g);
    if(k=="long")filigree(g,0);
    if(k=="short")filigree(g,1);
    if(k=="schist")schist(g);
    if(k=="arch")daylightArch(g);
    if(k=="promontory")promontory(g);
    if(k=="comb")barrette(g);
    if(k=="broken")brokenColonnade(g);
    if(k=="immersed")immersedHull(g);
    if(k=="lanterns")hallLights(g);
    if(k=="halls")hallPillars(g);
}
void compose(Shot &q){
    float r=resonance::count(q.clockF);
    if(r>=0&&r<48){resonance::petalsInFlight(q,r);return;}
    if(r>=144&&r<192){resonance::runToWater(q,r);return;}
    if(q.clockF<filmF::tree)filmF::preludeShot(q);
    else if(q.clockF<filmF::ivory)filmF::firstDrop(q);
    else if(q.clockF<3211.f/30)filmF::reprise(q);
    else if(q.t>=219.99f)study(q,int(roundf(q.t-220)));
    else if(q.b<96)afterglow::beginning(q);
    else if(q.b<160)afterglow::bloom(q);
    else if(q.b<176)rapids::gallery(q);
    else if(q.b<224)sanctuary::wake(q);
    else if(q.b<248)afterglow::fingertips(q);
    else if(q.b<256)afterglow::impact(q);
    else if(q.b<288)sanctuary::drifting(q);
    else if(q.b<320)sanctuary::current(q);
    else if(q.b<352)rapids::narrows(q);
    else if(q.b<384)sanctuary::drowned(q);
    else if(q.b<416)afterglow::hillside(q);
    else if(q.b<608)afterglow::ascent(q);
    else if(q.b<640)sanctuary::refrain(q);
    else if(q.b<656)sanctuary::exchange(q);
    else if(q.b<720)sanctuary::farewell(q);
    else sanctuary::keepsake(q);
}
