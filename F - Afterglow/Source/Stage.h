// Layouts shared by the host and by the Metal shaders.
#ifdef __METAL_VERSION__
#include <metal_stdlib>
using namespace metal;
typedef float2 V2;
typedef float3 V;
typedef float4 V4;
typedef float4x4 M;
#else
#include <simd/simd.h>
typedef simd_float2 V2;
typedef simd_float3 V;
typedef simd_float4 V4;
typedef simd_float4x4 M;
#endif
enum Surface : unsigned {
    ENAMEL=0, MIRROR, SILVER, BRASS, LAMP, FIRE, ICE, PRISM, BLACKGLASS, PEARL,
    MOON, WOOD, PRINT, CARVED, CLIFF, LEAF, PETAL, STEM, HILL, DUST, GEM, LIQUID,
    STARDUST, SAIL, ABYSS, EMBER, CABLE, CHIME, PAPER, VOIDMETAL, OPAL, SCALE,
    DARKROCK, IVORY, RUBY, SKYGLASS, NEBULA, SILK, NEEDLE, CLEARWATER, OCCULT, BLOSSOM, PLUME, QUARTZ, RHODIUM, FLUTE, VERDIGRIS, GAZE, FOLD, VEIL, TUBE, CINDER, SAPPHIRE
};
struct Vertex {
    V p,n,c;
    V2 uv;
    unsigned mat;
    float attribute;
};
struct Instance {
    M transform;
    V4 data;
};
struct State {
    V4 frame;     // width, height, seconds, quarter-note index
    V4 eye;       // xyz, tan(vertical fov/2)
    V4 aim;       // forward and exposure
    V4 right;     // camera right and aspect
    V4 up;        // camera up and focal plane
    V4 shadow;    // orthographic light-space center and half size
    V4 sun;       // key light direction and strength
    V4 sunRGB;    // key color, ambient strength
    V4 shape;     // daylight mix, sun azimuth, outdoor, env rotation
    V4 fog;       // scattering color and atmospheric extinction
    V4 water;     // enabled, level, wave amplitude, reflection
    V4 lens;      // circle of confusion, max radius, bloom, dispersion
    V4 fx;        // streak, flash, fade, filter
    V4 air;       // glow cone, dust, current, backlight
    V4 music;     // kick, onset, low band, string band
    V4 song;      // lead, high band, drive, RMS
    V4 accent;    // color A + saturation
    V4 second;    // color B + environment
    V4 center;    // focus of the sculptural field + intensity
    V4 score;     // plate id, opacity, width, vertical position
    V4 timing;    // shutter sample xy, index, total
    V4 look;      // temperature, lift, vignette, defocus radius of the foreground
    V4 edits;     // stutter/slices, highlight spread, sign, extra 
    V4 world;     // shaft radius, position, dimming, mode
    V4 wave;      // travel, strength and optical centre of the impact
    V4 print;     // ember / cyan, silver, negative, exposure contrast
    V4 stock;     // warm key, matte, signed side light, ripple age
    V4 relic;     // height, angle, scale and radiance for the flooded column
};

// A shared release time for the entire sculpture. t is the point in the
// eight-beat phrase at which the chip at a given position is released.
#ifndef __METAL_VERSION__
#include <cmath>
#endif
inline float releaseBeat(V p){
#ifndef __METAL_VERSION__
    using std::sin;
#endif
    return 5.193f+.273f*p.y+.051f*p.z-.071f*p.x
        +.167f*sin(1.637f*p.x+.831f*p.y-.896f*p.z)
        +.176f*sin(11.86f*p.x+7.17f*p.y-5.76f*p.z)
        +.083f*sin(26.83f*p.y+14.163f*p.z+15.477f*p.x)
        +.057f*sin(63.49f*p.x-41.8f*p.z)*sin(79.71f*p.y+31.3f*p.x);
}
