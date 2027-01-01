#pragma once
// The brass meridian follows the river. The nested rings are independent
// gimbals. Their axes and the long outline of the jewel echo the pendant.
// All geometry, including the rose engine engraving, lives in object space.
namespace observatory {
const V midnight={.008f,.043f,.139f}, lapis={.024f,.143f,.461f};
inline void sapphire(Mesh& g){
    // Offset courses, with the long facets split like a rose cut. Allow the
    // crystal to reflect the columns as it turns against the clock hands.
    const float levels[]={-1.085f,-.968f,-.668f,-.303f,.041f,.518f,1.167f};
    const float radii[]={.046f,.316f,.543f,.616f,.541f,.307f,.013f};
    constexpr int sides=12;
    auto at=[](int i,int j){
        const float h[]={-1.085f,-.968f,-.668f,-.303f,.041f,.518f,1.167f};
        const float r[]={.046f,.316f,.543f,.616f,.541f,.307f,.013f};
        float a=tau*(i+.5f*(j%2))/sides;
        return circle(a)*r[j]+Y*h[j];
    };
    for(int j=0;j<6;j++)for(int i=0;i<sides;i++){
        V a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
        auto tri=[&](V x,V y,V z,int k){
            V n=norm(cross(y-x,z-x));float index=17.13f*i+.478f*j+.314f*k;
            unsigned u=g.vert(x,n,ONE,SAPPHIRE,{0,0},index);
            g.vert(y,n,ONE,SAPPHIRE,{1,0},index);g.vert(z,n,ONE,SAPPHIRE,{.5,1},index);
            g.tri(u,u+1,u+2);
        };
        if(j%2==0){tri(a,b,d,0);tri(b,c,d,1);}
        else{tri(a,b,c,0);tri(a,c,d,1);}
    }
    for(int i:{1,5}){
        V center=Y*levels[i];float r=radii[i]+.006f;
        g.ring(center,X*r,Z*r,.021f,BRASS,gild,72,8);
        for(int k=0;k<6;k++){
            V d=circle(k*tau/6.f);
            g.sphere(center+d*r,.029f,PEARL,ONE,10,7);
        }
    }
    // A gilt cap, two narrow guard wires and a suspended pearl.
    g.rod(Y*1.016f,Y*1.196f,.102f,BRASS,gild,18,0,.51f);
    g.rod(-Y*1.047f,-Y*1.193f,.133f,BRASS,gild,18,0,.39f);
    g.sphere(-Y*1.237f,.103f,PEARL,ONE,18,12);
    g.ring(Y*1.283f,X*.101f,Y*.133f,.024f,BRASS,gild,42,9);
    for(int i:{0,1})for(float s:{-1.f,1.f}){
        float an=s*(PI*.5f+.056f);
        g.tube(54,6,[&](float u){
            float y=lerp(-.981f,1.041f,u);int j=0;
            while(j<5&&y>levels[j+1])j++;
            float rr=lerp(radii[j],radii[j+1],ramp(levels[j],levels[j+1],y));
            return circle(an+(i?1.f:-1.f)*(.09f+.41f*sinf(PI*u)))*(rr+.02f)+Y*y;
        },.009f,BRASS,gild);
    }
}
inline void band(Mesh&g,int layer){
    float w=layer==0?.098f:(layer==1?.058f:.043f),z=layer?.017f:.024f;
    washer(g,ZERO,X,Y,1.f-w,1,z,BRASS,gild,192);
    washer(g,ZERO,X,Y,1.f-.814f*w,1.f-.158f*w,z+.0012f,layer==1?SILVER:ENAMEL,
           layer==1?pale:midnight,192);
    for(float side:{-1.f,1.f}){
        V p=Z*(side*z);
        for(float r:{1.f,1.f-w}){
            g.ring(p,r*X,r*Y,.0067f,BRASS,gild,192,7);
        }
        if(layer==0){
            g.ring(p+Z*.002f*side,.883f*X,.883f*Y,.0036f,BRASS,gild,192,6);
            g.ring(p,.873f*X,.873f*Y,.00186f,LAMP,gild*1.38f,192,5);
        }
    }
    if(layer==0){
        // Tiny engraved graduations on both faces, with four longer
        // bearings and twelve ivory bosses. No flat decal on these rings.
        for(int j=0;j<144;j++){
            float a=j*tau/144;
            V d=upright(a),T=cross(Z,d);
            float size=(j%12==0?.074f:(j%3==0?.034f:.017f));
            V o=(.982f-.5f*size)*d;
            for(float side:{-1.f,1.f}){
                V here=o+Z*((z+.002f)*side);
                g.box(here,d*(size*.5f),T*(j%3==0?.0036f:.0019f),Z*.0019f,
                      j%3==0?LAMP:BRASS,j%3==0?gild*1.24f:gild);
            }
            if(j%12==0){
                V p=d*.914f;
                g.rod(p-Z*.043f,p+Z*.043f,.035f,BRASS,gild,12);
                for(float side:{-1.f,1.f})g.sphere(p+Z*(.047f*side),.021f,PEARL,ONE,13,9);
                if(j%36==0){
                    g.crystal(.83f*d,d*.127f,T*.036f,Z*.029f,BRASS,gild,j,4);
                    g.crystal(1.072f*d,d*.111f,T*.03f,Z*.031f,BRASS,gild,j,4);
                }
            }
        }
        for(int j=0;j<48;j++){
            float h=tau/48.f;
            g.tube(14,5,[&](float u){
                return upright(h*(j+u))*(.898f-.047f*sinf(PI*u));
            },.0034f,BRASS,gild);
        }
    }else{
        for(int i=0;i<48;i++){
            V d=upright(tau*(i+.5f)/48);
            g.box(d*(1-.5f*w),d*.013f,cross(Z,d)*.005f,Z*(z+.003f),layer==1?ENAMEL:BRASS,
                  layer==1?midnight:gild);
            if(i%8==0)g.sphere(1.003f*d,.029f,BRASS,gild,12,8);
        }
    }
}
inline void key(Mesh&g){
    // Along local Y. Positive end = bow. Negative end = hollow square
    // socket. Nested loops, blue enamel, pins and a turned brass stem.
    V bow=Y*.94f;
    washer(g,bow,X,Y,.491f,.608f,.057f,BRASS,gild,96);
    washer(g,bow,X,Y,.518f,.583f,.061f,ENAMEL,midnight,96);
    for(float side:{1.f,-1.f}){
        for(float r:{.493f,.602f})g.ring(bow+Z*.057f*side,X*r,Y*r,.021f,BRASS,gild,96,8);
        g.ring(bow+Z*.091f*side,X*.196f,Y*.196f,.033f,BRASS,gild,48,7);
    }
    for(int j=0;j<24;j++){
        V d=upright(j*tau/24);
        for(float side:{-1.f,1.f})g.sphere(bow+d*.551f+Z*.064f*side,j%3?.012f:.025f,
                                            j%3?BRASS:PEARL,j%3?gild:ONE,10,7);
        if(j%3==0){
            V T=cross(Z,d);
            g.ring(bow+d*.336f,d*.162f,T*.091f,.027f,BRASS,gild,34,8);
            g.crystal(bow+d*.31f,d*.129f,T*.056f,Z*.043f,BRASS,gild,j,4);
        }
    }
    g.rod(bow-Z*.09f,bow+Z*.09f,.201f,BRASS,gild,36);
    for(float side:{1.f,-1.f})g.ellipsoid(bow+Z*.073f*side,X*.169f,Y*.169f,Z*.092f,SAPPHIRE,ONE,16,8,.63f);
    g.rod(-Y*1.301f,Y*.447f,.084f,BRASS,gild,24);
    for(float h:{.309f,.121f,-.921f,-1.104f}){
        g.rod(Y*(h-.053f),Y*(h+.053f),.136f,BRASS,gild,22);
        g.ring(Y*h,X*.129f,Z*.129f,.019f,BRASS,gild,29,7);
    }
    for(float h:{.21f,-1.014f})g.ellipsoid(Y*h,.118f*X,.12f*Y,.118f*Z,ENAMEL,lapis,18,12);
    for(int j=0;j<6;j++)g.tube(37,6,[&](float u){
        return Y*(.13f-1.031f*u)+circle(j*tau/6+4.631f*u)*.086f;
    },.009f,BRASS,gild);
    for(int j=0;j<4;j++){
        V d=circle(PI*.5f*j),t=cross(Y,d);
        g.bevel(-1.332f*Y+.083f*d,t*.108f,Y*.217f,d*.027f,.009f,BRASS,gild);
    }
    g.ring(-1.165f*Y,.135f*X,.135f*Z,.021f,BRASS,gild,24,6);
}
inline bool asset(const string& tag,Mesh&g){
    if(tag=="ecliptic")band(g,0);
    else if(tag=="horizon")band(g,1);
    else if(tag=="equator")band(g,2);
    else if(tag=="sapphire")sapphire(g);
    else if(tag=="winder")key(g);
    else return false;
    return true;
}
inline void winding(Shot&q,V foot,V tip,V normal){
    V b=norm(tip-foot),a=norm(cross(b,normal)),n=cross(a,b);
    float rate=length(tip-foot)/3.1f;
    q.instance("winder",matrix4(a*rate,b*rate,n*rate,(tip+foot)*.5f));
}


inline void instrument(Shot&q,V h,float scale,float time,float opening,float gain,bool stone=true){
    auto v=score::read(q);
    // Inner ring moves first. The heavier engraved circle catches up
    // behind it. Score turn is the integral of distinct upper attacks.
    float yaw=.287f*sinf(.374f*time-.631f)+.102f*sinf(.78f*time);
    float tilt=-.236f+.21f*sinf(.481f*time-.83f);
    float phase=.061f*time+.039f*v.advance;
    auto basis=[&](V d){return ry(rx(rz(d,phase),tilt),yaw);};
    V a=basis(X),b=basis(Y),n=cross(a,b);
    float outer=3.12f*scale;
    float damp=.167f*sinf(.94f*time);
    float obliquity=opening*(.412f+.76f*sinf(.394f*time-.56f))+damp;
    float passage=opening*(.761f+1.147f*sinf(.516f*time))-.37f;
    V c=rotate3(a,b,obliquity);
    V f=rotate3(b,c,passage);
    auto band=[&](const char*tag,V u,V w,float r){
        q.instance(tag,matrix4(u*r,w*r,cross(u,w)*r,h));
    };
    band("ecliptic",a,b,outer);
    band("horizon",c,b,outer*.815f);
    band("equator",c,f,outer*.672f);
    // Bearings turn about the actual shared axes of the two hoops.
    for(float side:{1.f,-1.f}){
        for(int j:{0,1}){
            V radial=side*(j?c:b);
            float r=j?.645f:.784f;
            V p=h+radial*r*outer,m=p+radial*outer*(j?.15f:.141f);
            q.g.rod(p,m,.069f*scale,BRASS,gild,12);
            q.g.sphere((p+m)*.5f,scale*.117f,BRASS,gild,14,8);
        }
    }
    V polar=norm(lerp(Y,b,.223f));
    V meridian=norm(cross(polar,n));
    V forward=cross(meridian,polar);
    float turn=.27f*time+.057f*v.turn;
    V horizontal=rotate3(meridian,polar,turn);
    float jewel=scale*(1.13f+.083f*v.bass+.028f*v.beat);
    if(stone){
        q.instance("sapphire",matrix4(horizontal*jewel,polar*jewel,cross(horizontal,polar)*jewel,h));
        for(float s:{1.f,-1.f}){
            V p=h+polar*(s*(s>0?1.387f:1.317f)*jewel);
            V e=h+polar*(s*1.99f*scale);
            q.g.rod(p,e,scale*.017f,BRASS,gild,8);
            q.g.sphere(e,.046f*scale,PEARL,ONE,12,8);
        }
        float angle=turn*1.316f+.142f*v.turn;
        for(int j=0;j<4;j++){
            float k=angle+PI*.5f*j;
            V d=meridian*cosf(k)+forward*sinf(k);
            V p=h+(d*1.23f+polar*(.371f*sinf(k*2+.33f*time)))*scale;
            q.g.sphere(p,(j==0?.131f:.076f)*scale,PEARL,ONE,15,10);
            seedLight(q,p,.046f*scale,iceWhite,(.741f+3.16f*v.accent+1.75f*v.bright)*gain);
        }
    }
    score::pins(q,h+n*(.055f*outer),a,b,outer*.94f,0,warmWhite,gain);
    score::pins(q,h,c,f,outer*.652f,0,iceWhite,gain*.71f);
    // A comet intersects the little pins. Separate radial stroke for
    // downbeats, short fast tail for the interleaved treble notes.
    auto track=[&](float u){
        float a0=-time*.457f-.097f*v.turn+.997f*u;
        return h+(a*cosf(a0)+b*sinf(a0))*outer*(1.099f+.05f*v.beat)+n*scale*.12f;
    };
    q.g.tube(43,6,track,.018f*scale,LAMP,warmWhite*(1.26f+2.71f*v.accent)*gain,0,.041f);
    seedLight(q,track(0),(.052f+.044f*v.beat)*scale,warmWhite,(3.81f+8.7f*v.beat)*gain);
    if(v.bass>.006f){
        float r=outer*(1.071f+.233f*(1.f-min(1.f,v.bass)));
        q.g.ring(h,a*r,b*r,scale*.011f,LAMP,iceWhite*(gain*v.bass*2.44f),149,4);
    }
}
}

