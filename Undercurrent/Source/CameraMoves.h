#pragma once
// Interpolate distance, not the lens. Each gesture has separate counts
// for departure, peak speed and arrival. Timing in score beats at 215 BPM.
namespace travel {
// Integral of smoothstep on both sides of the accent. Position, speed
// and acceleration are continuous, with exact rests at both ends.
inline float step(float start,float accent,float stop,float b){
    if(b<=start)return 0.f;
    if(b>=stop)return 1.f;
    bool early=b<accent;
    float span=early?accent-start:stop-accent;
    float x=(early?b-start:stop-b)/span;
    float d=x*x*x*(2.f-x)*span/(stop-start);
    return early?d:1.f-d;
}
// All distances are in scene units. The pivot is a real landmark.
// Short arcs can cross a foreground object without rotating the horizon.
inline V arc(V eye,V pivot,float u,float degrees,float advance=0,float height=0){
    V radius=eye-pivot;
    return pivot+ry(radius-norm(radius)*(advance*u),degrees*rad*u)+Y*(height*u);
}
}
