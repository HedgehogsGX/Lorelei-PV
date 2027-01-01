#pragma once
// Point samples of the finished carving. The texture edge and each chip
// use the same release time, so the release travels over the real relief.
namespace farewell {
struct Chip {V p,n; float birth; int seed; };
inline const vector<Chip>& chips(){
    static const vector<Chip> field=[]{
        Mesh g;carving(g);
        vector<Chip> list;
        // Uniform area sampling across the fine face grid and the
        // much larger triangles of the plinth. The event uses the very
        // same point in local space as the eroding surface in the shader.
        list.reserve(22200);
        for(size_t i=0;i<g.i.size();i+=3){
            const Vertex &a=g.v[g.i[i]],&b=g.v[g.i[i+1]],&c=g.v[g.i[i+2]];
            V u=b.p-a.p,v=c.p-a.p;
            float area=length(cross(u,v))*.5f;
            int k=int(i)*203+348;
            float density=23.f+54.f*fade(-10.f,-.341f,a.p.y);
            int count=int(area*density+rnd(k));
            for(int j=0;j<count;j++){
                int h=k+j*791;
                float x=rnd(h+4),y=rnd(h+6);
                if(x+y>1.f){x=1.f-x;y=1.f-y;}
                V p=a.p+u*x+v*y;
                V n=norm(a.n*(1-x-y)+b.n*x+c.n*y);
                list.push_back({p,n,releaseBeat(p),h+13});
            }
        }
        return list;
    }();
    return field;
}
inline void dissolve(Shot&q,float x,V target){
    Mesh&g=q.g;
    for(const auto &d:chips()){
        int k=d.seed;
        float t=x-d.birth+.074f;
        float life=2.041f+1.647f*rnd(k+1);
        if(t<=0.f||t>=life||d.birth<.171f)continue;
        float strength=fade(.0f,.184f,t)*fade(life,.61f*life,t);
        float mass=rnd(k+8);
        float velocity=1.79f+3.88f*rnd(k+17);
        // One circling current carries the stone up into the key.
        // Early fragments describe the outside of the spiral. The last
        // grains strike its blue centre as the camera catches the bow.
        float a=t*t/(t+.787f);
        float drag=1.f-expf(-1.63f*t);
        float source=d.p.y*.394f+.347f*noise(d.p.x*1.74f)+1.043f;
        float curve=source+1.314f*a+.121f*velocity*drag+.276f*mass;
        V drift=circle(curve)*(.461f+.163f*mass)+Y*(.683f+.167f*sinf(source));
        V p=d.p+d.n*(.47f*drag+.33f*a)+ball(k+19)*(.037f*drag+a*.317f);
        p+=drift*(a*velocity*(.814f+.239f*a));
        p.y-=.214f*mass*t*t;
        float collect=motion::gate(4.819f,8.031f,x)*motion::gate(.04f,1.721f,t);
        float distance=(1.f-collect)*(2.71f+mass*1.73f);
        V corkscrew=target+(circle(2.74f*curve+.71f*x)*distance+Y*(.547f*distance*sinf(2.313f*curve)));
        p=lerp(p,corkscrew,collect);
        float side=cosf(source);
        float r=(.022f+.069f*sq(mass))*strength*(.69f+.671f*drag);
        r*=1.f-.793f*collect;
        r*=fade(.17f,.699f,length(p-q.s.eye.xyz));
        if(r<.00026f)continue;
        V u=norm(cross(d.n,ball(k+7)));
        V axis=rotate3(d.n,u,.717f*signedR(k+9)+t*6.21f*signedR(k+6));
        V right=rotate3(u,axis,3.763f*rnd(k+15)+t*1.719f);
        V col=side<0?V{.389,.616,1}:V{1,.619,.237};
        col=lerp(col,V{.942f,.919f,1.f},.9f*rnd(k+22));
        float gain=(.549f+.468f*rnd(k+24))*(.594f+.576f*drag+1.34f*peak(t,.174f,.173f));
        if(k%17==3){
            g.crystal(p,right*r*.863f,axis*r*1.862f,cross(axis,right)*r*.68f,PRISM,col,mass,4);
        }else{
            // Octahedra with different lengths in each axis.
            unsigned base=g.v.size();
            for(V n:{right,axis,cross(right,axis),-right,-axis,-cross(right,axis)}){
                g.vert(p+n*r*(.68f+.614f*abs(dot(n,axis))),n,col*gain,CINDER,{0,0},mass);
            }
            for(int j:{0,3})for(int l:{1,4})for(int h:{2,5})g.tri(base+j,base+l,base+h);
        }
        if(k%9==0)q.speck(p,r*(3.14f+1.91f*mass),col*gain*strength,.51f);
    }
}
inline void suspended(Shot&q,float x){
    auto&s=q.s;
    float t=q.t,m=drum::tempo(x,.643f),v=m*.125f;
    // Rise with the disintegration. The short final turn clears the
    // golden stream and leaves the winding key on the same diagonal.
    float release=fade(1.97f,7.413f,m);
    float path=drum::sweep(v,.339f);
    float y=lerp(-6.351f,6.844f,path);
    float turn=-.987f+1.642f*path+.537f*sq(release);
    float radius=33.714f-16.93f*easeOut(path)+10.816f*sq(release);
    V aim=V{-.346f+.477f*release,-7.63f+5.541f*release,1.039f-.618f*release};
    // A gilt key follows the last stream of dust. Swing round the
    // shaft on the chimes before following the tip back to the dial.
    float catchUp=fade(5.973f,8.174f,m);
    float fly=fade(6.074f,8.163f,m),fall=fade(8.067f,15.716f,m);
    float chime=metallicHit(x-8,1);
    V keyCenter=V{.131f+1.247f*sinf(5.37f*fall),-2.197f+.841f*fly-3.34f*sq(fall),
                .41f+2.11f*fly-2.639f*sq(fall)};
    float u=ramp(7.1f,15.9f,m);
    V d=norm(V{.877f-.293f*fall,.169f+.68f*u,.44f*cosf(5.66f*u)-.11f});
    float size=fly*(.73f+.27f*easeOut(u*3.47f));
    V hub=keyCenter+d*(.867f*size);
    auto track=phrase::rail(phrase::Key,m,x,{
        {5.97, {.516,21.167,4.714,-.591},{0,0,0,42.457}},
        {7.41, {1.033,10.28,3.19,-.914},{.171,-.291,0,40.47}},
        {9.1,  {.23,4.071,.661,.117},{-.069,.157,.17,39.32}},
        {10.61,{-.516,4.891,-.61,.767},{-.083,.16,.06,37.67}},
        {12.14,{.183,5.081,1.917,-.13},{.134,.119,0,37.97}},
        {13.84,{.831,4.41,-.836,-.91},{.14,.21,.024,38.67}},
        {15.27,{-.051,8.19,-2.47,.449},{.586,.081,-.946,37.73}},
        {16,   {-.413,11.21,-3.619,.376},{.7,.016,-1.173,36.31}}
    });
    turn=lerp(turn,track.eye.x,catchUp);
    y=lerp(y,track.eye.z,catchUp);
    radius=lerp(radius,track.eye.y,catchUp);
    aim=lerp(aim,keyCenter+track.aim.xyz,catchUp);
    float firstRoll=.317f-.429f*path-.827f*sq(release)-.399f*motion::gate(3.861f,0.f,m);
    firstRoll+=motion::slope(x,2.416f,-.28f+.429f*1.339f*(1.f+.643f*PI*.103f)/8.f);
    V eye=aim+circle(turn)*radius+Y*y;
    float bank=lerp(firstRoll,track.eye.w,catchUp),lens=lerp(39.316f+3.16f*release,track.aim.w,catchUp);
    // Converge on the small blue cabochon before the red watch jewel
    // takes its place. Neither the slider nor the bank stops at the cut.
    aim=lerp(aim,hub,motion::gate(13.046f,15.716f,m));
    q.camera(eye,aim,lens,bank);
    plainStudio(q,t*.77f,.21f);
    q.movingShadows=false;
    s.fog={.014,.005,.027,.0071f};
    s.sun=pack(norm(V{-.916f,.556f,.284f}),1.977f);
    s.sunRGB={1,.542,.327,.269f};
    s.shadow=pack(V{0,-6.7f,.87f},12.61f);
    s.center=pack(V{.93f,-3.27f,3.461f},1.21f);
    s.air={.031f,1,.221f,.964f};
    s.aim.w=.801f-.211f*release;
    s.world.w=2;
    s.look.z=1.371f;
    s.lens={20.617f,38,.111f,.00214f};
    rack(q,aim,8.31f-3.614f*fade(2.52f,5.11f,x),34);
    if(x<6.53f)q.instance("cast",Identity,V4{x,0,1,1});
    if(x<10.4f)dissolve(q,x,hub);
    auto accents=score::read(q);
    score::pins(q,V{0,-4.763f,-3.28f},X,Y,6.87f,t*.901f,warmWhite,1.04f-fly*.93f);
    V origin={0,-4.763f,-3.57f};
    q.instance("rose",trs(V{0,-4.74f,-5.21f},8.87f,0,.11f,-t*.497f));
    corona(q,origin,X,Y,6.984f+.93f*release,t*.901f,warmWhite,.91f,true);
    q.instance("lanterns",trs(V{0,-4.71f,-6},2.73f,-.531f));
    // A bright edge travels from the base to the crown of the figure.
    drum::splinters(q,origin,X,Y,x,10.417f,427,1.037f,419,iceWhite,warmWhite);
    drum::splinters(q,origin+Y*3.69f,X,Y,x-5.51f,9.916f,726,1.361f,310,gild,iceWhite);
    floatDust(q,1154,13.711f,.053f,1.67f,12,origin);
    float glint=motion::arch(x,6.05f,7.63f,8.671f)+.83f*motion::arch(x,15.27f,15.92f,16.61f);
    if(glint>.006f)seedLight(q,hub+.157f*(q.s.eye.xyz-hub)/length(q.s.eye.xyz-hub),.113f*glint,
                              iceWhite,6.47f*glint);
    if(fly>.003f){
        float recoil=score::torsion(q)*fade(15.91f,15.11f,x);
        V n=rotate3(norm(cross(d,Y)),d,-.341f+1.16f*fall+.216f*sinf(7.21f*u)+.083f*chime+.059f*accents.bass+.143f*recoil);
        // Pivot the shaft around the blue centre. The bow stays locked
        // to the same point of interest as the jewel on the next shot.
        d=rotate3(d,n,.088f*recoil);
        keyCenter=hub-d*(.867f*size);

        observatory::winding(q,keyCenter-d*(1.43f*size),keyCenter+d*(1.43f*size),n);
        V T=norm(cross(d,n));
        float tone=accents.accent+.51f*accents.bright;
        V front=dot(n,eye-hub)>0.f?n:-n;
        if(tone>.009f){
            V face=hub+front*(.157f*size);
            float start=.638f*accents.turn+1.61f*t;
            for(int j:{0,1}){
                float a=start+j*PI;
                V radial=T*cosf(a)+d*sinf(a);
                V spark=face+.517f*size*radial;
                seedLight(q,spark,.051f*tone*size,j?iceWhite:gild,4.67f*tone);
                q.g.ring(face,.519f*size*T,.519f*size*d,.013f*tone*size,LAMP,
                         (j?iceWhite:gild)*tone*3.81f,39,6,a-1.86f,1.86f);
            }
            seedLight(q,face,.066f*tone*size,iceWhite,3.16f*tone);
        }
        for(int j=0;j<2;j++){
            auto line=[&](float f){
                float a=j*PI+13.91f*u-6.18f*f;
                float r=(.813f-.41f*f)*(.94f+.161f*sinf(2.21f*a));
                float along=1.421f*sinf(6.287f*(u-.21f*f)-1.334f);
                return keyCenter+size*(d*along+(n*cosf(a)+T*sinf(a))*r);
            };
            q.g.tube(136,6,line,(.0091f+.011f*tone)*size,j?ICE:FIRE,vc(3.064f+1.71f*tone),0,.027f);
            seedLight(q,line(0),.0264f*size,j?s.second.xyz:s.accent.xyz,4.56f+1.57f*chime);
        }
        corona(q,keyCenter-Z*.931f,X,Y,1.594f*size,t*1.63f,gild,.57f+chime*.217f,true);
        score::pins(q,keyCenter-Z*.916f,X,Y,1.594f*size,t*1.63f,gild,.93f);
        drum::splinters(q,keyCenter,X,Y,x-8.f,3.57f,91,.79f,173,gild,pale);
        s.sun=lerp(s.sun,pack(norm(V{-.114,.491,.716}),1.813f),fly);
        s.aim.w+=fly*(.164f+.097f*chime+.053f*accents.accent);
        s.lens.x+=8.11f*fly;
        s.center=lerp(s.center,pack(keyCenter,.37f),fly);
    }
    s.fx.x=.093f*q.bar+.131f*release-.088f*fly+.079f*chime+.061f*accents.accent;
    s.edits.x=.137f*q.impact+.26f*peak(x,5.31f,.071f);
    s.lens.w+=.00141f*q.bar;
    s.fx.y=.079f*pulse(x,4.91f);
    float power,hit=drum::lastStrike(x,{{0,.983f},{.75f,.394f},{1.5f,.437f},{2.77f,.414f},
                {3.49f,.479f},{4,.81f},{4.75f,.61f},{5.5f,1.187f},{6.24f,.64f},{7.27f,.627f}},power);
    s.print.y=.653f*peak(x,.112f,.168f);
    s.print.w=.096f;
    s.fx.z=1.f-.46f*fade(15.51f,15.97f,x);
    s.edits.x+=.297f*chime+.361f*peak(x,12.017f,.093f);
    s.lens.w+=.00361f*chime;
    s.print.x=.24f*peak(x,9.11f,.186f)-.376f*peak(x,12.61f,.233f);
    s.print.y+=.539f*peak(x,11.827f,.146f);
    if(x>=8)hit=drum::lastStrike(x-8,{{0,.891f},{1,.631f},{1.5f,.716f},{2.5f,.648f},
        {3,.538f},{4,.988f},{4.5f,.61f},{5.25f,.767f},{6,.691f},{6.25f,.471f}},power);
    drum::pressure(q,hit,power,x<4?-1.f:1.f,x<4?.174f:(x<8?.951f:.51f));
    drum::pickup(q,8.f-x,.546f);
}
}
