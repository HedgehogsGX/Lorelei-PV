#pragma once
// Motion revision | spatial motion is in the set's own units. Time units here
// are score beats, except at the entry/exit of the physical shutter.
namespace motion {
inline float fifth(float x){ x=sat(x);return x*x*x*(10.f+x*(-15.f+6.f*x)); }
inline float gate(float a,float b,float x){return fifth((x-a)/(b-a));}
// Single broad change of direction for a slow shot.
inline float arch(float x,float launch,float turn,float settle){
    return gate(launch,turn,x)*gate(settle,turn,x);
}
// Derivative of the correction is exactly dv through the key. Both seams
// have zero second derivative. Use on the last/first leg of an edit.
inline float slope(float distance,float width,float dv) {
    float u=abs(distance)/width;
    return u>=1?0:dv*distance*(1.f-u)*(1.f-u)*(1.f-u)*(1+3*u);
}
struct Accent { float at,left,right,gain; };
// Steal time from the two shoulders to hit the central beat at speed.
// Integral of each speed change is zero. Negative gain delays the crest.
inline float cadence(float x,initializer_list<Accent> accents) {
    float t=x;
    for(auto a:accents){
        float d=x-a.at,r=d/(d<0?a.left:a.right);
        if(abs(r)<1){float k=1-r*r;t+=d*a.gain*k*k*k;}
    }
    return t;
}
inline float bez(float u,float a,float b){return u*(3*(1-u)*((1-u)*a+u*b)+u*u);}
inline float timeCubic(float t,float x1,float y1,float x2,float y2){
    if(t<=0||t>=1)return sat(t);
    float a=0,b=1;
    for(int j=0;j<20;j++){
        float u=(a+b)*.5f;
        if(bez(u,x1,x2)<t)a=u;else b=u;
    }
    return bez((a+b)*.5f,y1,y2);
}
// Timing study J012, two actual time cubics. The direction turns well
// BEFORE the middle pose. Both derivatives there are positive. Ease only
// the entry to the gesture, then let the offset settle back into the rail.
inline float reply(float x,float start,float span,float tail=1.1f){
    float u=(x-start)/span;
    if(u<=0||x>=start+span+tail)return 0.f;
    if(u>=1)return .36214112f*gate(start+span+tail,start+span,x);
    if(u<.24f)u*=smooth(u/.24f);
    constexpr float mid=15.f/23.f;
    if(u<mid)return -.63785888f*timeCubic(u/mid,.21364623f,1.76636226f,.64083111f,1.73573490f);
    return -.63785888f+timeCubic((u-mid)/(1-mid),.43260513f,.30146552f,.81258482f,1);
}
// Project a moving subject to the specified image coordinate by rotating
// the lens in 3D. No post transform. s.x and s.y are in [0,1], y down.
inline V sight(V eye,V subject,V2 s,float bank,float fov,float aspect){
    V ray=norm(subject-eye);
    float z=tanf(.5f*fov*rad),a=(2*s.x-1)*aspect*z,b=(1-2*s.y)*z;
    float x=a*cosf(bank)+b*sinf(bank),y=-a*sinf(bank)+b*cosf(bank);
    float h=asinf(clamp(ray.y*sqrtf((1+x*x+y*y)/(1+y*y)),-1.f,1.f))-atanf(y);
    float yaw=atan2f(ray.x,-ray.z)-atan2f(x,cosf(h)-y*sinf(h));
    return eye+V{sinf(yaw)*cosf(h),sinf(h),-cosf(yaw)*cosf(h)}*length(subject-eye);
}
}

