#pragma once
#include "Motion.h"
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
// A shutter stays open over a beat inside a take. Only actual changes
// of set or title isolate samples. Use the same beat arithmetic as Shot.
// Beat 272 is intentionally absent: the camera is still above the river.
float shutterTime(float t,float dt){
    constexpr float edges[]={
        16,32,48,64,76,96,106,114,118,122,128,136,
        143.25f,144,145,146,148,148.75f,150,150.75f,152,156,160,
        192,224,240,256,284,288,304,316,320,336,352,368,384,408,
        416,448,480,488,496,512,520,541,544,560,576,592,608,640,
        648,651,656,672,688,704,720
    };
    if(t>=219.99f)return t; // numbered portrait setup, not score time
    float b=(t-1.533333333f)*215/60,end=(t+dt-1.533333333f)*215/60;
    auto next=upper_bound(begin(edges),std::end(edges),min(b,end));
    if(next!=std::end(edges)&&*next<=max(b,end))return t;
    return max(0.f,t+dt);
}
void makeAsset(string k,Mesh& g){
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
    else if(q.b<96)inTheBeginning(q);
    else if(q.b<118)openingStair(q);
    else if(q.b<128)spiral(q);
    else if(q.b<136)rift(q,q.b-128.f);
    else if(q.b<143.25f)spray::passage(q,q.b-136.f);
    else if(q.b<152)threshold::overture(q);
    else if(q.b<156)shoal::pool(q,q.b-152.f);
    else if(q.b<160)threshold::name(q,q.b-156);
    else if(q.b<192)volley::window(q);
    else if(q.b<224)volley::aisleRun(q);
    else if(q.b<288)descent(q);
    else if(q.b<304)windowOfLight(q);
    else if(q.b<320)refrain::second(q);
    else if(q.b<384)secondDrop(q);
    else if(q.b<416)homecoming(q);
    else if(q.b<448)pendulums(q,q.b-416);
    else if(q.b<480)modulate(q,q.b-448);
    else if(q.b<488)inSunlight(q,q.b-480);
    else if(q.b<496)blossoming(q,q.b-488);
    else if(q.b<512)wreath(q,q.b-496);
    else if(q.b<520)gust(q,q.b-512);
    else if(q.b<544)refrain::third(q);
    else if(q.b<576)meridian(q,q.b-544);
    else if(q.b<592)passageOfTheSun(q,q.b-576);
    else if(q.b<608)skyBridge(q,q.b-592);
    else if(q.b<640)clockwork(q,q.b-608);
    else if(q.b<656)lastName(q,q.b-640);
    else finalDrop(q);
}
