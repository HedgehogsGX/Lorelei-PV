#pragma once
// Powder from the plinth hangs in the air in the shape of the folds
// before breaking into individual chips. Each filament starts in a
// different plane and has its own angular speed and release time.
namespace spray {
inline V cubic(V a,V b,V c,V d,float x){
    float y=1-x;
    return a*y*y*y+b*(3*y*y*x)+c*(3*x*x*y)+d*x*x*x;
}
inline V glass(V uv){
    // Composition on a notional plane, then project each mark out to
    // its physical depth, in front of or behind the wires.
    return V{(.057f+uv.x*.84f-.5f)*6.4f*(1.f-uv.z/6.f),(.5f-uv.y)*3.6f*(1.f-uv.z/6.f),uv.z};
}
struct Thread {V p,a,b,q;float scatter,density;int count;};
inline void splinter(Mesh&g,V p,V d,float size,float t,int seed,float gain,bool high){
    float speed=signedR(seed+11)*2.69f;
    V axis=rotate3(X,d,speed*t+seed*.712f);
    V r=norm(cross(d,axis)),z=cross(r,d);
    float rough=rnd(seed+2);
    V lum=lerp(V{.768f,.699f,1.f},V{.476f,.612f,1.f},rnd(seed+7))*gain;
    if(high){
        float k=(.761f+.64f*rough);
        g.crystal(p,r*size,d*size*(.91f+1.16f*rnd(seed)),z*size*k,CINDER,lum,rough,4);
    }else{
        unsigned i=(unsigned)g.v.size();
        for(auto v:{r,d,z,-r,-d,-z})g.vert(p+v*size,v,lum,CINDER,{0,0},rough);
        for(int j:{0,3})for(int u:{1,4})for(int v:{2,5})g.tri(i+j,i+u,i+v);
    }
}
inline void rivers(Shot&q,float t,float release,float force){
    static const Thread currents[]={
      {{.049,.466,-.8},{.124,.364,-.1},{.338,.124,-.81},{.455,.354,.04},.166f,1,304},
      {{.004,.511,-.22},{.133,.334,-.37},{.322,.671,.43},{.484,.485,.28},.189f,1.12f,371},
      {{.144,.423,.66},{.336,.566,.96},{.544,.443,.38},{.444,.666,.761},.060f,1.23f,191},
      {{.247,1.041,.887},{.429,.931,-.5},{.537,.417,1.367},{.388,.286,-.036},.126f,1.16f,272},
      {{.338,1.14,1.449},{.391,.727,.149},{.25,.337,-.384},{.127,.437,.412},.276f,.83f,156},
      {{.206,1.044,2.033},{.335,.877,2.17},{.581,.697,.489},{.612,.396,.351},.134f,1.27f,281},
      {{.262,1.281,-.616},{.331,.733,-1.2},{.841,.986,.711},{.739,.682,1.27},.091f,1.29f,376},
      {{.49,.902,.194},{.514,.721,.89},{.772,.754,-.462},{.682,.407,-1.51},.151f,1.07f,274},
      {{.458,.796,-1.06},{.604,.709,.663},{.644,.356,.831},{.882,.628,-1.4},.103f,1.48f,233},
      {{.447,-.121,-.833},{.412,.319,-.477},{.578,.393,.31},{.683,.455,.826},.177f,.96f,245},
      {{.452,-.213,1.816},{.579,.391,2.186},{.914,.014,-.331},{.495,.087,-.36},.127f,1.08f,218},
      {{.482,.031,-.181},{.65,.04,.86},{.708,.291,.616},{.553,.622,-.251},.151f,1.19f,307},
      {{.366,-.036,2.111},{.412,.225,1.694},{.681,.09,-1.416},{.722,.003,-.86},.213f,1.06f,159}
    };
    int j=0;
    auto&g=q.g;
    for(auto &w:currents){
        for(int i=0;i<w.count;i++){
            int seed=1313+127*i+26791*j;
            bool close=q.b<144.f;
            if(rnd(seed+963)>(close?.552f:.629f))continue;
            float u=(i+.89f*rnd(seed+11))/w.count;
            float r=rnd(seed+3),v=powf(r,.626f);
            float drift=(.201f+.057f*j)*t;
            float th=5.483f*rnd(seed+2)+drift*4.76f+u*8.6f;
            float torque=sin(7.1f*u+j*3.6f+.73f*t);
            float gap=.046f+.954f*sq(cosf(8.361f*u+j-t*.49f));
            float gate=fade(-.19f,.16f,gap+.54f*torque+signedR(seed+6)*.57f);
            if(gate<.013f)continue;
            float d=u+.036f*sinf(th*.131f+u*11.37f+t*.97f)*t;
            V trace=cubic(w.p,w.a,w.b,w.q,d);
            // Two loose edges leave space for the wire at the heart of the whirl.
            if(j==3||j==5)trace.x-=.036f*fade(.215f,.681f,u);
            if(j==7||j==8||j==11)trace.x+=.057f*fade(.812f,.431f,trace.y);
            if(close){
                float edge=fade(.36f,.72f,trace.y);
                if(j==3||j==5)trace.x-=.033f*fade(.15f,.77f,u);
                if(j==7||j==8||j==11)trace.x+=.034f*edge;
                if(j==2)trace.y-=.032f*sinf(u*PI);
                if(j==9)trace.x+=.054f*fade(.067f,.267f,u);
            }
            V p=glass(trace);
            V scatter=ball(seed+43)*w.scatter*(.137f+.93f*v+2.16f*powf(r,5.34f));
            scatter+=V{cosf(th),.71f*sinf(th),sinf(th-.46f)}*(.037f+.226f*r*w.scatter);
            if(close){scatter.x*=.866f;scatter.y*=.797f;}
            scatter.z*=1.56f;
            p+=scatter;
            V center={.351f,.187f,0};
            p=center+ry(rz(p-center,t*(j%2?.153f:-.149f)),t*(.19f+.051f*torque));
            p.y+=.142f*sin(6.3f*u+2.177f*t+j)+t*.163f;
            float breakaway=powf(sat(release*1.41f-.54f*rnd(seed+12)),1.52f);
            V outward=norm(p-center+ball(seed+15)*.79f);
            p+=outward*breakaway*(1.91f+4.46f*rnd(seed+14));
            p.y-=.382f*sq(t)*breakaway;
            p+=Z*breakaway*(.31f+1.167f*r);
            V axis=norm(ball(seed+13)+Z*.081f);
            float size=(.0077f+.0398f*sq(rnd(seed+81))+.0101f*gap)*(1.f-.384f*r)*(.61f+.39f*gate);
            size*=.749f+.411f*w.density+.044f*force;
            float gain=(.29f+1.059f*sq(rnd(seed+38)))*(.69f+.411f*sin(th+.681f*t)+.391f*gate)*w.density;
            if(close){
                size*=.954f+.101f*rnd(seed+27);
                gain=.272f+.826f*gain;
            }
            splinter(g,p,axis,size,t,seed,gain,size>.018f);
        }
        ++j;
    }
    // A much nearer group passes out of focus in the aperture.
    for(int i=0;i<133;++i){
        int n=264061+i*41;
        V p=glass(V{.417f+.226f*signedR(n+1),.5f+.69f*signedR(n+2),2.4f+.61f*rnd(n+3)});
        p+=V{.22f*float(i%3),.336f*t,.061f*cosf(i+t)};
        p.x+=t*(.419f+.357f*rnd(n+4));
        p+=ball(n+44)*release*2.14f;
        float size=.0021f+.0341f*powf(rnd(n+27),2.73f);
        splinter(g,p,norm(ball(n+6)),size,t,n,.081f+.973f*rnd(n+7),true);
    }
}
inline void cage(Shot&q,float t){
    auto& g=q.g;
    auto corner=[&](V v){return ry(rz(glass(v),t*.13f),-.19f*t);};
    auto wire=[&](V a,V b,float r,float c){
        g.rod(corner(a),corner(b),r,LAMP,V{1,.89,.751}*c,8);
    };
    V anchor={.464f,.482f,-.262f};
    wire(anchor,V{-.113,.413,-.43},.0096f,.928f);
    wire(anchor,V{.231,-.19,-2.16},.0127f,.63f);
    wire(anchor,V{.02,1.147,-.47},.0101f,.59f);
    wire(anchor,V{.436,1.36,-.83},.0119f,.56f);
    wire(anchor,V{.927,1.267,1.07},.0092f,1.29f);
    wire(V{.311,-.416,-.347},V{1.079,1.124,-.54},.0104f,1.14f);
    wire(V{.616,-.51,-.37},V{.541,.255,-.693},.007f,.79f);
    V mid=corner(V{-.81,.84,-1.52});
    g.ring(mid,X*11.31f,ry(Y,.16f)*9.53f,.013f,BRASS,gild*.891f,256,5);
    V a=corner(V{.771,.313,-1.53});
    g.rod(a-Y*2.99f,a+Y*2.11f,.031f,LAMP,pale*.967f,12);
    g.rod(a-Y*1.94f-X*.063f,a+Y*2.159f-X*.063f,.026f,TUBE,pale,12);
    V w=corner(V{.91,.392,-.739});
    g.tube(63,6,[&](float z){
        return w+X*(.912f*z-.367f+.229f*sq(z-.5f))+Y*(5.54f*(.5f-z));
    },.0094f,LAMP,gild*.214f);
}
// For the first entrance a full-height, rippling sheet goes by the
// lens as the camera emerges among the particles.
inline void hem(Shot&q,float b){
    if(b>2.23f)return;
    q.g.patch(71,61,[&](float u,float v){
        float f=2*u-1.f,k=v*2-1;
        float a=2.528f+1.227f*b+.134f*sq(b);
        float wave=.379f*sinf(4.57f*k+1.731f*f+1.413f*b)+.143f*cosf(k*7.39f-3.67f*f+b);
        float turn=2.271f*k-2.831f*b+2.417f*f;
        V p={a+1.142f*f-.532f*k+.341f*wave,1.549f*k+.139f*sinf(3.63f*f+3.f*k),3.466f-.283f*f};
        return p+Z*(.294f*sinf(turn)+.35f*wave+.27f*sinf(3.2f*k+7.93f*f-b*4.f));
    },VEIL,vc(.861f),true,1.39f);
}
inline void apparition(Shot&q,float x,int take=0,float b=-1){
    float t=(x-2.24f)*BeatSeconds;
    auto& s=q.s;
    plainStudio(q,.381f*t,.011f);
    q.movingShadows=false;
    s.world.w=11;
    s.air={.0f,.931f,.016f,1.076f};
    s.fog={.0027,.0032,.0067,.017f};
    float force=peak(x,.136f,.31f)+.83f*peak(x,2.063f,.29f);
    float launch=fade(3.52f,5.01f,x);
    float distance=6.f-.641f*t+.286f*force-.82f*sq(launch);
    V look={.616f*t,.187f*t,0};
    if(b>=0){
        float delta=b-5.18f;
        float bank=delta*.056f+.199f*launch+.109f*motion::reply(b,.31f,3.44f,1.34f);
        V point={-.371f*delta-.193f*sq(max(0.f,delta)),.19f*t+.489f*launch,0};
        float gap=6.f-.241f*delta+.13f*force-.621f*sq(launch);
        q.camera(point+circle(-.088f*delta)*gap+Y*(.139f*delta),point,33.41f-2.1f*force,bank);
        hem(q,b);
    }else q.camera(look+circle(.103f*t)*distance+Y*(.231f*t),look,33.41f-2.71f*force,.067f*t+.117f*launch);
    rack(q,V{.063f,.316f,.774f},b>=0?24.751f:19.61f,31);
    s.up.w+=.913f*fade(1.87f,.016f,x)-.23f*fade(2.43f,4.f,x);
    s.sun=pack(norm(V{.619f,.34f,.398f}),1.03f);
    s.sunRGB={1,.878,.739,.507};
    s.center=pack(V{-1.831f,.287f,1.52f},.341f);
    s.lens.z=b>=0?.048f:.0671f;s.lens.w=b>=0?.0021f:.0041f;
    s.look={.01f,.0017f,.598f,0};
    s.aim.w=.791f+.034f*q.impact;
    s.accent.w=.873f;
    s.edits.w=x;s.edits.z=take;
    M tr=trs(V{b>=0?-5.417f:-5.551f,2.414f,-1.046f},1.055f,-.181f);
    q.instance("cast",tr);
    s.shadow=pack(V{-2.13f,.371f,.096f},3.31f);
    q.instance("summer",trs(V{-3.991f,-1.117f,-.511f},.64f,.073f,.291f,.531f),unit4,false);
    q.instance("summer",trs(V{-3.391f,-1.776f,.124f},.598f,.131f,.047f,.216f),unit4,false);
    q.instance("summer",trs(V{-3.768f,.109f,.191f},.572f,.031f,.32f,.086f),unit4,false);
    if(b>=0){
        q.instance("summer",trs(V{-3.211f,-1.301f,.114f},.581f,.111f,.335f,.17f),unit4,false);
        q.instance("summer",trs(V{-3.721f,.382f,.282f},.692f,-.178f,.56f,.084f),unit4,false);
    }
    cage(q,t);
    rivers(q,t,launch,force);
    s.fx.y=.394f*peak(x,0,.161f);
    s.fx.x=.122f*force+.314f*sq(launch);
    s.edits.y=.034f+.091f*force;
    floatDust(q,346,4.3,.017f,.41f);
}
inline void passage(Shot&q,float b){
    float x=2.24f/5.18f*b+.4351f*sq(max(0.f,b-5.18f));
    apparition(q,x,0,b);
}
}
