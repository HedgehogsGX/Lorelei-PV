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
// Keep the exposure of a cut entirely within the incoming or outgoing take.
float shutterTime(float t,float dt){
    constexpr float edges[]={
        16,32,40,48,64,76,84,90,96,106,114,118,122,128,136,
        143.25f,144,145,146,148,148.75f,150,150.75f,152,156,160,176,
        192,208,224,256,272,288,304,320,336,352,368,384,396,408,
        416,436,448,464,480,488,496,504,512,520,532,544,560,576,584,600,608,624,640,
        648,656,672,688,720
    };
    if(t>=219.99f)return t; // numbered portrait setup, not score time
    float b=(t-1.533333333f)*215/60,end=(t+dt-1.533333333f)*215/60;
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
    if(q.t>=219.99f)study(q,int(roundf(q.t-220)));
    else if(q.b<96)waterline::opening(q);
    else if(q.b<118)openingStair(q);
    else if(q.b<128)spiral(q);
    else if(q.b<136)rift(q,q.b-128.f);
    else if(q.b<143.25f)spray::passage(q,q.b-136.f);
    else if(q.b<152)threshold::overture(q);
    else if(q.b<156)shoal::pool(q,q.b-152.f);
    else if(q.b<160)threshold::name(q,q.b-156);
    else if(q.b<176)rapids::gallery(q);
    else if(q.b<256)sanctuary::wake(q);
    else if(q.b<288)sanctuary::drifting(q);
    else if(q.b<320)sanctuary::current(q);
    else if(q.b<352)rapids::narrows(q);
    else if(q.b<384)sanctuary::drowned(q);
    else if(q.b<448)sanctuary::line(q);
    else if(q.b<480)sanctuary::grove(q);
    else if(q.b<488)inSunlight(q,q.b-480);
    else if(q.b<496)blossoming(q,q.b-488);
    else if(q.b<512)wreath(q,q.b-496);
    else if(q.b<520)gust(q,q.b-512);
    else if(q.b<544)sanctuary::driftwood(q);
    else if(q.b<584)sanctuary::climb(q);
    else if(q.b<608)rapids::sky(q);
    else if(q.b<640)sanctuary::refrain(q);
    else if(q.b<656)sanctuary::exchange(q);
    else if(q.b<720)sanctuary::farewell(q);
    else sanctuary::keepsake(q);
}
