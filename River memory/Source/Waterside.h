#pragma once
// The plinth and the stair share the same pool. The reflected pass uses
// the same moving fabric, columns, sparks and foliage as the direct view.
namespace shoal {
constexpr float level=4.53f, mark=1.58f, radius=47.f, vf=.29148f;
inline V sight(float u,float v,float depth){
    float span=(radius-depth)*2*vf;
    return V{(u-.5f)*span*(16.f/9.f),1.16f+(level-1.16f)*(1.f-depth/radius)+(.5f-v)*span,depth};
}
inline void steps(Shot&q,float time){
    auto& g=q.g;
    // The steps fan out as the outer stringer turns back toward us.
    for(int j=0;j<(q.s.edits.w<0?20:19);++j){
        float t=j/18.f;
        float z=-11.3f+22.4f*sq(2*t-1)+5.04f*t;
        float u=.214f+.817f*t-.076f*powf(t,7.f);
        float v=.647f-.371f*t-.028f*t*t-.201f*powf(t,6.f);
        float theta=.133f-.417f*t-.233f*sq(t);
        V a=circle(PI/2+theta),d=cross(a,Y);
        float ty=fade(.107f,1.13f,t);
        V b=rotate3(d,a,.014f+.649f*powf(t,1.71f));
        V n=norm(cross(b,a));
        bool surface=q.s.edits.w>=0;
        if(surface){
            u+=.006f*(1-ty)-.003f*fade(.611f,.933f,t)-.006f*sq(sinf(t*PI))-.017f*powf(t,9.f);
            v+=.0074f+.0071f*sinf(5.8f*t)+.029f*powf(t,8.f);
        }
        V center=sight(u,v,z);
        center+=Y*(.091f*sinf(time*2.391f-3.78f*t));
        float strength=.761f+.097f*cosf(6.393f*t-.61f*time)-.467f*powf(t,9.f);
        V A=a*(1.127f+.256f*ty),H=n*.09f,D=b*1.172f-a*(.433f*ty*ty);
        if(surface){ A*=1.128f-.059f*ty; H*=1.44f; D*=1.126f-.131f*powf(t,7.f); }
        g.bevel(center,A,H,D,.049f,SILVER,vc(.443f),BRASS,gild*.58f);
        g.box(center+H*1.021f,A*.994f,H*.021f,D*.984f,LAMP,V{1.071f,.941f,.842f}*strength);
        g.box(center+D+H*.31f,A*.995f,H*.37f,D*.006f,LAMP,V{1,.911,.837}*strength*.911f);
        g.box(center-D+H*.31f,A*.995f,H*.37f,D*.006f,LAMP,V{1,.911,.837}*strength*.692f);
        g.box(center+D*1.013f-H*.58f,A*.861f,H*.268f,D*.009f,BRASS,gild*.434f);
    }
}
inline void embankment(Shot&q,float time){
    auto& g=q.g;
    bool surface=q.s.edits.w>=0;
    M cast=surface?trs(Y*10.18f,.583f,-.069f):trs(Y*10.37f,.593f,-.157f);
    q.instance("cast",cast);
    for(int j=0;j<53;++j){
        int k=j*143+3721;
        float a=tau*j/53.f,r=2.48f+1.046f*rnd(k+4);
        float reach=.311f+.497f*rnd(k+8)+(.26f+.26f*rnd(k+9))*(1.f-fade(.31f,1.f,cosf(a)));
        V p=circle(a)*r+Y*(.573f+1.23f*rnd(k+2));
        q.instance(j%4?"summer":"aspen",trs(p,reach,a+1.79f*rnd(k+1),.247f*signedR(k+7),.29f*signedR(k+3)),unit4,j%3==0);
    }
    // Ivy rooted in a shaded crack on the windward side of the hair.
    for(int j=0;j<14;j++){
        float y=3.1f+j*.532f;
        V p={-1.83f+.819f*fade(3,9,y),y,.19f-1.13f*fade(5,6,y)};
        q.instance("summer",trs(p,.24f+.25f*rnd(248+j),.715f*j,.179f,-.21f),unit4,false);
    }
    for(int j=0;j<13;j++){
        int k=29651+j*751;
        float a=.463f*signedR(k)*2;
        V p=circle(a)*3.23f+Y*(.807f+.67f*rnd(k+1));
        q.instance("summer",trs(p,.648f+.288f*rnd(k+4),.44f+j*1.126f,.451f,-.086f),unit4,false);
    }
    if(surface){
        // Dark runners fall down the shoulder and gather at the plinth.
        for(int i=0;i<21;i++){
            float u=i/20.f;
            V v=V{-2.28f+1.46f*u+.197f*sinf(i*4.9f),2.41f+7.56f*u,1.19f-1.24f*u};
            q.instance("summer",trs(v,.411f+.173f*rnd(i+535),i*.73f,-.291f,.141f),unit4,false);
        }
    }
    V stem={-.159f,9.9f,-1.326f};
    for(int j=0;j<11;j++){
        float height=1.18f+.751f*rnd(357+j);
        V p=stem+X*(.412f*signedR(389+j));
        if(surface){
            height+=.217f+.723f*powf(rnd(38+j),3.f);
            p.x-=.031f;
            for(int n=0;n<12;n++){
                V pix=p+Y*(height+.83f*rnd(n+412+j*7))+ball(n+j*29)*.29f;
                q.speck(pix,.036f+.042f*rnd(n*j),V{.51f,.686f,1}*1.69f);
            }
        }
        g.rod(p,p+Y*height,surface?.062f:.044f,LAMP,vc((surface?.79f:1.f)*(1.62f+3.8f*rnd(514+j))),4);
    }
    g.rod(-Y*.14f,Y*.713f,4.74f,TUBE,vc(.054f),124);
    g.rod(Y*.673f,Y*.851f,4.83f,IVORY,bone*.358f,124);
    g.ring(Y*.826f,X*4.798f,Z*4.798f,.031f,LAMP,V{1.74f,1.45f,.89f},180,6);
    for(int j=0;j<276;++j){
        int k=291*j+51;
        float th=tau*rnd(k),len=.14f+.817f*rnd(k+11);
        if(surface){
            len*=.71f+.31f*sinf(11.f*th+.11f)+.34f*cosf(17.f*th);
            if(len<.123f)continue;
        }
        V r=circle(th),n=cross(Y,r);
        V p=r*(4.87f+.16f*rnd(k+4))+Y*.939f;
        V bend=n*(.04f*signedR(k+1)+.016f*sinf(time*2.9f+k))+.023f*r;
        if(surface)bend+=n*(.186f*sinf(12.11f*th)+.057f*signedR(k+18));
        g.rod(p,p-Y*len+bend,.0071f+.013f*rnd(k+38),STEM,vc(.681f),4,0,.12f);
        for(int i=0;i<6;i++){
            float v=(i+rnd(k+52+i))/6;
            V h=p+v*(bend-Y*len),d=n*(i%2?.062f:-.062f);
            g.crystal(h,d,(d-Y*.081f)*.77f,r*.028f,LEAF,V{.082,.124,.033}*(.447f+.43f*rnd(k+69+i)),.32f,3);
        }
    }
    q.movingShadows=false;q.s.shadow=pack(V{0,5.02f,0},8.97f);
}
inline void thread(Shot&q,float t,float brightness){
    auto& g=q.g;
    const V posts[]={{-7.38f,1.42f,-.86f},{-4.751f,8.618f,.19f},{1.792f,12.11f,.177f},{7.17f,2.69f,-.21f},
        {-.277f,1.167f,6.1f},{-.94f,4.122f,3.36f},{1.306f,6.319f,-4.29f},{-5.686f,4.883f,-1.22f},{4.151f,4.74f,1.541f}};
    auto anchor=[&](int i){return ry(posts[i],.314f*t);};
    int segments[][2]={{0,1},{1,2},{2,3},{0,4},{4,3},{4,2},{1,5},{5,0},{3,8},{8,2},{1,6},{6,3},{7,8},{1,8}};
    for(auto& s:segments){
        V p=anchor(s[0]),v=anchor(s[1]);
        g.rod(p,v,.0151f,LAMP,V{1,.889,.717}*(brightness*(.321f+.433f*rnd(331*s[1]+s[0]))),5);
    }
    for(int j=0;j<9;++j)q.speck(anchor(j),.128f,ONE*brightness*1.58f,1);
    g.ring(V{.071f,7.84f,.638f},X*6.32f,ry(V{0,9.53f,3.14f},.216f*t),.0124f,LAMP,ONE*.52f,216,4,-.47f,1.29f);
}
// Fine, individually lit points curl around several tilted, incomplete
// paths. The second thread slips under and behind the body.
inline void eddies(Shot&q,float t,float energy=1){
    auto&g=q.g;
    for(int j=0;j<8;j++){
        int seed=1331*j+891;
        constexpr float heads[8]={-1.74f,-.31f,.61f,-2.53f,-1.98f,.83f,-1.93f,-.24f};
        float a0=t*(j%3?.891f:-.91f)+heads[j];
        float size=j>=6?2.32f:4.91f+.916f*cosf(j*2.63f);
        float arc=1.76f+.691f*rnd(seed+114);
        int steps=j<6?648:401;
        for(int i=0;i<steps;i++){
            int k=i*37+seed*3;
            float u=(i+.361f*rnd(k+2))/steps;
            float phase=u+t*.087f*(rnd(k+2)-.47f);
            float a=a0+arc*phase;
            V n=circle(a),d=cross(Y,n);
            const float height[8]={5.37f,5.11f,4.261f,7.21f,3.931f,4.573f,9.547f,10.18f};
            float h=height[j]+(j>5?.477f:.961f)*sinf(a*1.79f+j*3.419f+t);
            float bend=.569f*sinf(3.812f*a+j*.743f-t)+.346f*cosf(3*a+1.147f*t);
            float f=fade(.0f,.266f,u)*fade(1.f,.684f,u);
            V p=n*(size+bend)+Y*(h+.581f*cosf(j*2.073f));
            if(j==4||j==3||j==0)p-=X*(2.33f-2.16f*phase);
            if(j==1||j==0)p+=Z*(.71f+1.39f*phase);
            if(j==6||j==7)p+=Y*(1.22f*phase-.293f);
            if(q.s.edits.w>=0.f){
                if(j==1)p+=V{-.28f,-.29f,.74f};
                if(j==2)p+=V{1.29f,.174f,.041f};
                if(j==4)p+=V{-.29f,.63f,.347f};
                if(j>5)p.y-=.54f;
                if(j==3)p.y-=1.671f*(1.f-phase);
                if(j==5)p+=V{-1.64f,.293f,1.36f};
            }
            float scatter=.037f+.226f*sq(rnd(k+7))+1.57f*powf(rnd(k+13),4.71f);
            if(rnd(k+6)>.773f&&j%2)continue;
            p+=ball(k+8)*(scatter*(1.92f-f));
            p+=Y*((.037f+.164f*rnd(k))*sin(19.f*phase+3.14f*t+j));
            float l=.005f+.031f*sq(rnd(k+9));
            float glint=.317f+.633f*sq(sinf(6.13f*phase+.51f*t+2.89f*j))+.224f*rnd(k+3);
            V lum=lerp(V{.179f,.317f,1.14f},V{.98f,.73f,1.f},.396f*rnd(k+31))*(energy*glint*f);
            g.rod(p,p+d*(l*(1.f+2.417f*rnd(k+6))),l*.471f,LAMP,lum*(2.37f+4.11f*rnd(k+33)),4);
            if(i%4==2)q.speck(p,l*(q.s.edits.w>=0?4.493f:5.88f),lum*.597f);
            if(q.s.edits.w>=0.f&&i%11==2)q.speck(p+ball(k+11)*(.921f*scatter+.173f),l*4.71f,lum*.847f);
        }
    }
}
// A bias-cut panel caught on the lip of the pool. The water holds the
// lower end in place. A travelling wave opens the free end into pleats.
inline void silk(Mesh&g,float t,float shine,bool pool=false){
    const V rails[]={
        {.611f,.778f,21.f},{.628f,.68f,20.4f},{.683f,.603f,19.3f},
        {.748f,.486f,20.72f},{.804f,.402f,17.16f},{.777f,.309f,14.26f},
        {.764f,.241f,13.4f},{.696f,.202f,7.1f},{.611f,.159f,3.17f},{.545f,.128f,-1.17f}};
    const float wide[]={.059f,.069f,.056f,.047f,.097f,.064f,.062f,.025f,.023f,.001f};
    auto path=[&](float u,float v){
        float j=u*9;int k=min(8,int(j));float a=j-k;
        auto c=[&](int d){return rails[max(0,min(9,k+d))];};
        V mid=lerp(c(0),c(1),smooth(a))+a*(1-a)*(.5f*((1-a)*(c(1)-c(-1))-a*(c(2)-c(0))));
        float f=2*v-1.f,turn=(.03f+.387f*sinf(7*u-1.22f*t+.51f)+.298f*cosf(12.38f*u+.91f*t))*PI;
        float anchor=fade(.03f,.464f,u);
        float a0=anchor*(.76f+.24f*sinf(u*12.49f+t*2.23f));
        mid.x+=.036f*a0*sinf(9.7f*u-2.43f*t+.14f)+.029f*u;
        mid.y+=.036f*a0*sinf(u*14.41f-3.19f*t)+.005f*cosf(9.6f*u-t);
        if(pool){
            mid.x+=.012f*sinf(14.f*u-.83f)+.012f*fade(.051f,.27f,u)-.025f*fade(.641f,.861f,u);
            mid.x+=.023f*fade(.31f,.49f,u)*fade(.68f,.5f,u)-.027f*fade(.476f,.634f,u)*fade(.764f,.64f,u);
            mid.y+=.019f*fade(.581f,.741f,u)-.011f*sinf(13.6f*u+.41f);
            turn+=.331f*sinf(u*11.36f-t*2.41f)*fade(.27f,.54f,u);
            mid.x-=.021f*fade(.414f,.506f,u)*fade(.678f,.521f,u);
            mid.y+=.026f*fade(.374f,.447f,u)*fade(.64f,.489f,u);
            turn-=.16f*sinf(21.311f*u+3.51f*f-t)*fade(.287f,.59f,u);
        }
        V target=sight(mid.x,mid.y,mid.z);
        float w=lerp(wide[k],wide[k+1],smooth(a))*2*vf*(radius-mid.z)*1.77778f;
        if(pool)w*=.86f+.191f*fade(.263f,.483f,u)-.376f*fade(.677f,.821f,u);
        float phi=15.36f*u-2.92f*t;
        float rip=(.43f*sinf(3.671f*phi+4.02f*f)+.183f*cosf(5.144f*phi-2.47f*f)+.083f*sinf(8.709f*phi-6.63f*f))*(.49f+.52f*sq(f))*(.37f+.63f*a0);
        if(pool)rip*=.63f+.826f*fade(.247f,.54f,u);
        float twist=-.567f+.763f*fade(.11f,.354f,u)+.057f*fade(.37f,.45f,u)+.379f*fade(.472f,.642f,u)+1.038f*fade(.62f,.817f,u)+.179f*sinf(12.3f*u-t);
        if(pool){
            twist-=.714f*fade(.47f,.592f,u)*fade(.79f,.641f,u);
            twist+=.117f*cosf(14.31f*u-1.18f*t);
        }
        V along=X*cosf(twist)+Y*sinf(twist);
        V lobe=rotate3(along,cross(along,Z),turn*.49f);
        V fold=norm(cross(lobe,cross(along,Z)));
        float wave=.071f*sinf(31.07f*u+.86f*f-4.61f*t)+.083f*cosf(phi*3+4.f*f);
        return target+w*((f+wave)*lobe+fold*rip*(.67f+.791f*fade(.41f,.736f,u)))+Z*(.437f*sinf(u*31.41f+t*4.7f+f)+.716f*sq(f))+
            Y*(a0*(.227f*sinf(7.1f*f-2.417f*t+1.471f*phi)+.17f*sinf(phi*2.144f)));
    };
    g.patch(224,56,path,VEIL,vc(shine),true,.857f);
    g.patch(62,24,[&](float u,float v){
        float a=2*v-1;
        V p=sight(.372f-.041f*sinf(4.03f*u+.21f+t*.83f),.38f-.46f*u,-18.36f);
        p+=V{2.04f*a+.474f*cosf(11.3f*u+v+t),.081f*sinf(a*4+u*15.f),1.223f*sinf(9.64f*u+5.619f*v-t)};
        return p+X*(.44f*sinf(39.3f*u+t+3.14f*v))*(.3f+.7f*u);
    },VEIL,vc(pool?.257f:.117f),true,2.f);
}
inline void pipes(Shot&q,float t){
    auto& g=q.g;
    auto pipe=[&](V p,float width,float len,float light){
        if(q.s.edits.w<0 || light<.49f)
            g.rod(p,p+Y*len,width,TUBE,vc(light),23);
        else{
            // A hollow, fluted shell. Light from the steps passes between the reeds.
            for(int i=0;i<26;i++){
                V a=p+circle(tau*float(i)/26.f)*width;
                float flare=.217f+.93f*powf(rnd(413+i*7),5.7f);
                g.rod(a,a+Y*len,.019f*width,TUBE,vc(.291f+flare*light),5);
                if(i%5==2){
                    float u=.23f+.67f*rnd(416+i*7);
                    g.rod(a+.007f*Z+Y*(len*u),a+.007f*Z+Y*(len*(u+.043f)),.017f*width,LAMP,pale*(.431f*light),4);
                }
            }
        }
        g.ring(p,X*width,Z*width,.027f*width,LAMP,vc(light)*.386f,30,5);
        g.ring(p+Y*len,X*width,Z*width,.017f*width,LAMP,pale*light*.7f,19,5);
    };
    // Foreground exits frame left. Two long, suspended prisms hang behind.
    bool surface=q.s.edits.w>=0.f;
    if(surface)pipe(V{-3.811f,-.25f,24.9f},.299f,1.659f,1.171f);
    else pipe(V{-3.811f,-.25f,24.9f},.32f,1.392f,.766f);
    pipe(V{3.28f,3.681f,3.927f},.547f,9.44f,.74f);
    for(int j:{-1,1})g.rod(V{3.28f+.316f*j,3.681f,4.361f},V{3.28f+.316f*j,12.84f,4.361f},.0127f,LAMP,vc(.524f),4);
    pipe(V{6.781f,6.923f,-.614f},.327f,2.847f,.434f);
    pipe(V{-2.61f,.492f,-4.59f},.393f,11.34f,.76f);
    pipe(V{-9.51f,-.163f,8.64f},surface?.357f:.466f,2.913f,surface?.917f:.267f);
    pipe(V{-9.1f,7.583f,-22.46f},.872f,9.82f,.211f);
    pipe(V{-13.76f,14.87f,-2.99f},.771f,8.61f,surface?.616f:.217f);
    for(int j=0;j<23;j++){
        int k=491+j*91;
        float a=PI+.791f*signedR(k);
        V p=circle(a)*(18.f+31.f*rnd(k+1))+Y*(3.33f+17.f*rnd(k+5));
        pipe(p,.18f+.832f*rnd(k+9),3.9f+12.17f*rnd(k+2),.161f*rnd(k+35));
    }
    for(int j=0;j<112;j++){
        int k=j*61+357;
        V p=ball(k+71)*(23.869f+6.16f*signedR(k))+Y*6.13f;
        p.y+=t*(.721f+1.391f*rnd(k+1));
        float size=(.033f+.109f*sq(rnd(k+31)))*(surface?.747f:1.f);
        float a=k*.461f+.73f*t;
        V x=upright(a)*size,h=cross(x,Z)*(.71f+.21f*cosf(t+a));
        V lum=vc((.384f+1.726f*sq(cosf(4.1f*t+k)))*1.41f);
        for(int j:{1,-1}){
            g.rod(p+j*x-h,p+j*x+h,.208f*size,LAMP,lum,4);
            g.rod(p-x+j*h,p+x+j*h,.173f*size,LAMP,lum,4);
        }
    }
}
inline void pool(Shot&q,float x){
    auto&s=q.s;
    float dt=x-mark,t=dt*BeatSeconds;
    float push=powf(ramp(2.04f,4.f,x),3.061f);
    float plunge=fade(2.776f,3.916f,x);
    float release=fade(3.316f,3.901f,x);
    float a=.119f*dt+.098f*push;
    float dist=radius-4.326f*dt-32.2f*push;
    float h=1.16f+.116f*sq(dt)+2.63f*push;
    V eye=circle(a)*dist+Y*h;
    V aim=Y*(level+.086f*dt+1.31f*push)+X*(.466f*min(0.f,dt));
    plainStudio(q,.15f+.34f*t,.043f);
    q.camera(eye,aim,32.50f-.49f*dt-3.163f*push,.029f*dt-.173f*push);
    rack(q,V{0,5.386f,1.71f},9.44f,27);
    s.world={2.97f,.073f,1,15};
    s.air={.104f,1,.009f,.81f};
    s.sun=pack(norm(V{.334f,.823f,.401f}),4.16f+.379f*q.kick);
    s.sunRGB={1,.952f,.786f,.69f};
    s.fog={.011f,.012f,.013f,.0049f};
    s.center=pack(V{0,5.81f,0},.301f);
    s.water={1,0,.383f,1};
    s.lens.z=.137f+.083f*plunge;s.lens.w=.0014f+.009f*plunge;
    s.edits={.97f*fade(.72f,.081f,x),.071f,0,x};
    s.look={.073f,.0016f,1.11f,0};
    s.accent={1,.037,.079,.902f};
    s.second={.104,.248,1,.367f};
    s.aim.w=.762f+.971f*plunge;
    embankment(q,t);
    steps(q,t);
    thread(q,t,1.f);
    eddies(q,t,2.038f);
    pipes(q,t);
    silk(q.g,t,1.037f,true);
    floatDust(q,461,28.17f,.057f,.56f,591,V{0,8,0});
    s.fx.x=.049f+push*.68f;
    s.fx.y=.044f*plunge+.271f*sq(release);
}

// Three fronts leave the plinth as the first kick breaks the armature.
inline void shock(Shot&q,V mid,float x,float scale){
    if(x<0||x>3.49f)return;
    drum::splinters(q,mid,X,Y,x,6.83f*scale,651,1.93f,714,V{.868,.513,.211},pale);
    for(int j=0;j<3;j++){
        float d=x-.081f-.147f*j;
        float light=fade(-.062f,.102f,d)*fade(1.88f,.871f,d);
        V col=j==1?V{1,.13,.079}:pale;
        if(d>0&&light>.001f){
            float r=scale*(2.43f+d*(13.43f-.831f*j));
            q.g.ring(V{mid.x,j*.071f+.116f,mid.z},X*r,Z*r,.0042f*r,LAMP,col*(1.8f*light),196,5);
        }
    }
    if(x>.22f&&x<2.61f)burst(q,mid,(x-.22f)*.483f,13.54f*scale,528,.93f*fade(2.61,2.03,x),1.132f,4769);
}
}
