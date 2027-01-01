#pragma once
// The bank of the Rhine is reflected in the wet surface of the eye.
// An oblique projection on the orbit, brow, nasal bridge and cheek keeps
// the skin fixed in space when the close-focus lens passes underneath it.
inline V eyeProfile(float u,float v){
    auto rise=[&](float a,float b,float sx,float sy,float angle=0.f){
        float x=(u-a)*1.77778f,y=v-b;
        return expf(-sq((x*cosf(angle)+y*sinf(angle))/sx)-sq((y*cosf(angle)-x*sinf(angle))/sy));
    };
    float z=.219f*rise(.375f,.83f,.633f,.49f,.17f)
            +.151f*rise(.425f,.061f,.66f,.15f,-.28f)
            -.154f*rise(.607f,.285f,.43f,.251f,.193f)
            +.133f*rise(.518f,.528f,.356f,.067f,.248f)
            +.137f*rise(.583f,.344f,.212f,.15f,.281f)
            +.052f*rise(.643f,.369f,.127f,.092f,.672f)
            +.048f*rise(.543f,.246f,.261f,.059f,-.369f)
            +.197f*rise(.918f,.76f,.143f,.48f,-.536f)
            -.315f*fade(.821f,1.08f,u)+.11f*(.57f-u);
    return V{(u-.5f)*1.77778f,.5f-v,z};
}
inline void eyeRelief(Mesh& g){
    g.patch(296,211,[](float x,float y){return eyeProfile(x*1.16f-.08f,y*1.28f-.14f);},GAZE);
    for(auto& v:g.v)v.uv=V2{v.uv.x*1.16f-.08f,v.uv.y*1.28f-.14f};
}
inline void lookUp(Shot&q){
    auto&s=q.s;
    float k=q.b-40.f,u=k/8.f,v=ease(u);
    exterior(q,.694f,3.04f,1.11f);
    s.water={};s.shadow={};s.world.w=7;s.shape.w=0;
    s.fog={.19,.12,.137,.0026};
    s.lens={251,56,.236f,.00101f};
    s.look={-.166f,.0181f,.64f,0};
    V eye=eyeProfile(.646f,.359f);
    float yaw=-.156f+.27f*v;
    V target=eye-X*(.159f-.021f*v)-Y*(.078f-.025f*v);
    q.camera(target+circle(yaw)*(2.71f-.19f*v)-Y*(.264f-.227f*v),target,14.76f-.67f*v,-.261f-.058f*v);
    rack(q,eye,304,54);
    s.up.w+=.317f*(1.-fade(.25f,3.68f,k))-.069f*fade(7.25f,8,k);
    s.sun=pack(norm(V{.557f,.742f,.36f}),1);
    s.shape.y+=u*.32f;
    s.aim.w=1.016f+.36f*peak(k,.43f,1.6f);
    s.fx.w=.17f*peak(k,5.498f,1.34f);
    s.edits.y=.248f*peak(k,2.76f,.54f);
    s.accent.w=.715f;
    q.instance("boatman");
}
