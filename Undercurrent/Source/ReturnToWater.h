#pragma once
// A watch on two scales. The last two shots use the same movement, the
// same winding crown, and the same two pointers at the instant of the cut.
// Lines engraved on the enamel dial. Widths here are fractions of a unit
// radius. The strokes are real bevelled pieces so the type holds at macro scale.
inline void numerals(Mesh&g){
    const char* dial[]={"XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"};
    for(int i=0;i<12;i++){
        float a=PI*.5f-i*tau/12;
        V d=upright(a),T=cross(d,Z);
        V o=d*2.321f+Z*.191f;
        string letters=dial[i];
        auto size=[](char c){return c=='I'?.073f:.139f;};
        float space=0.f;
        for(char c:letters)space-=.5f*size(c);
        for(char c:letters){
            float width=size(c);V p=o+T*(space+width*.5f);
            auto line=[&](float ax,float ay,float bx,float by,float r){
                V A=p+T*ax+d*ay,B=p+T*bx+d*by,D=(B-A)*.5f;
                g.bevel((A+B)*.5f,D,norm(cross(D,Z))*r,Z*.0053f,.0023f,VOIDMETAL,ONE,BLACKGLASS,ONE);
            };
            float w=.051f,h=.087f;
            if(c=='I'){
                line(0,-h,0,h,.0117f);
                for(float y:{-h,h})line(-.024f,y,.024f,y,.0056f);
            }else if(c=='V'){
                line(-w,h,0,-h,.0127f);line(0,-h,w,h,.0067f);
                for(float x:{-w,w})line(x-.013f,h,x+.013f,h,.0051f);
            }else{
                line(-w,h,w,-h,.012f);line(w,h,-w,-h,.0063f);
                for(float y:{-h,h})for(float x:{-w,w})line(x-.014f,y,x+.014f,y,.0051f);
            }
            space+=width;
        }
    }
}
inline void keepsake(Mesh& g){
    bezel(g,true);
    numerals(g);
    washer(g,-Z*.351f,X,Y,.031f,2.644f,.067f,VOIDMETAL,ONE,180);
    washer(g,-Z*.261f,X,Y,2.151f,2.749f,.112f,BRASS,gild*.921f,240);
    for(int j=0;j<5;j++){
        float z=-.354f+j*.097f;
        g.ring(Z*z,X*2.732f,Y*2.732f,.069f,BRASS,gild,192,9);
    }
    for(int i=0;i<60;i++){
        V d=upright(i*tau/60), T=cross(d,Z);
        V p=d*2.121f-Z*.203f;
        g.bevel(p,T*.0066f,d*.166f,Z*.021f,.0038f,BRASS,gild*.76f,BRASS,gild);
        if(i%5==0)g.sphere(d*2.41f+Z*.197f,.0181f,PEARL,ONE,12,8);
    }
    // A chased bridge behind the train, visible through the six openings.
    for(int i=0;i<6;i++){
        V d=upright((i+.5f)*tau/6);V T=cross(d,Z);
        V p=d*1.271f-Z*.257f;
        g.ring(p,d*.62f,T*.217f,.047f,BRASS,gild,62,7);
        g.ring(p,d*.561f,T*.163f,.009f,SILVER,gild,45,5);
        g.rod(p-d*.72f,p+d*.86f,.017f,BRASS,gild*.88f,6);
        g.ellipsoid(p,d*.074f,T*.074f,Z*.053f,RUBY,V{.41,.028,.031},21,12);
    }
    g.rod(-Z*.342f,Z*.319f,.087f,BRASS,gild,24);
    g.ring(Z*.339f,X*.19f,Y*.19f,.031f,BRASS,gild,37,8);
    g.ellipsoid(Z*.343f,X*.166f,Y*.166f,Z*.081f,BLACKGLASS,ONE,38,16);
    g.ellipsoid(Z*.391f,X*.136f,Y*.136f,Z*.071f,RUBY,V{.793,.014,.022},38,16);
}
inline void filigree(Mesh&g,int index){
    float len=index?1.864f:2.414f;
    V stone=index?V{.046,.49,1}:V{.88,.07,.041};
    V back=-X*.396f,front=X*(len-.096f);
    g.bevel(X*(len*.39f),X*(len*.587f),Y*.061f,Z*.021f,.008f,BLACKGLASS,ONE,BRASS,gild);
    for(float a:{-1.f,1.f}){
        g.tube(42,6,[&](float v){
            float shoulder=.124f*sq(sinf(PI*v));
            return lerp(back,front,v)+Y*a*(.033f+shoulder*(.864f+.361f*cosf(tau*v)))+Z*.0091f;
        },.016f,BRASS,gild,0,.627f);
    }
    g.ring(back,X*.103f,Y*.098f,.027f,BRASS,gild,38,7);
    g.ellipsoid(back,X*.079f,Y*.079f,Z*.033f,RUBY,stone,29,9);
    V ink=index?V{.024,.131,.361}:V{.437,.011,.026};
    g.bevel((back+front)*.5f+Z*.033f,(front-back)*.49f,Y*.048f,Z*.011f,.007f,ENAMEL,ink,BRASS,gild);
    g.rod(back+Z*.047f,front+Z*.047f,.009f,index?ICE:FIRE,vc(.731f),7);
    g.crystal(front,Y*.093f,X*.239f,Z*.037f,BRASS,gild,0,4);
    g.crystal(front+Z*.031f,Y*.051f,X*.161f,Z*.026f,RUBY,stone,9,4);
    for(int i=0;i<5;i++)g.sphere(X*(len*(.35f+.089f*i))+Z*.047f,.016f,PEARL,pale,10,6);
}
inline void movement(Shot&q,const M& tr,float gear,float rewind){
    auto part=[&](string tag,V p,float scale,float turn){
        q.instance(tag,simd_mul(tr,trs(p,scale,0,0,turn)),V4{0,2,0,1});
    };
    q.instance("pocket",tr,V4{0,2,0,1});
    part("wheel",-Z*.116f,1.042f,-gear);
    for(int j=0;j<6;j++){
        V p=upright(j*tau/6)*1.562f-Z*.117f;
        part("pinion",p,.521f,2*gear+PI/24);
    }
    // Opposing currents come to rest on the rose and the sapphire.
    part("long",Z*.13f,1,.71f+rewind);
    part("short",Z*.253f,1,2.719f-rewind*.431f);
}
// One loose stretch of linked gold on the seat. Parameterize by arc
// length, so turning through the two bends doesn't stretch the links.
inline void watchChain(Mesh&g,M boat,V start){
    const float step=.00551f;
    V end=start;
    auto line=[&](float u){
        float x=.229f*u+.013f*sinf(3.13f*PI*u);
        float z=-.043f*sinf(PI*u*2.09f)+.147f*u*u;
        V p=start+V{x,0,z};
        p.y=lerp(start.y,.3337f,fade(0,.083f,u));
        return p;
    };
    float at=0;
    for(int j=0;j<110;j++){
        float l=at,h=at+.11f;
        for(int i=0;i<10;i++){
            float next=(l+h)*.5f;
            if(length(line(next)-end)>step)h=next;else l=next;
        }
        if(l>1.f)break;
        V until=line(l),p=(end+until)*.5f;
        V d=norm(until-end),T=norm(cross(Y,d));
        T=rotate3(T,d,(j%2?.79f:-.781f)+.141f*sinf(j*1.94f));
        g.ring(applyP(boat,p),applyD(boat,d*.00387f),applyD(boat,T*.00231f),.000671f,BRASS,gild,18,6);
        end=until;at=l;
    }
    V last=applyP(boat,end);
    g.ring(last,applyD(boat,X*.009f),applyD(boat,Z*.009f),.00161f,BRASS,gild,34,7);
    g.rod(last-applyD(boat,X*.008f),last+applyD(boat,X*.008f),.00101f,BRASS,gild,7);
}
const float finalAzimuth=-.636f;
inline void landing(Shot&q,float x){
    State&s=q.s;
    float t=q.t;
    float u=ramp(0,12.63f,x);
    float r=.691f*easeOut(ramp(0,6.91f,x))+.309f*easeOut(u),w=ease(u);
    // Continue the scale change and bank from the large clock.
    // Carry it across the cut, then lose speed over the paper.
    r+=motion::slope(x,2.96f,.111f-.691f*3.f/6.91f-.309f*3.f/12.63f);
    float snap=pulse(x,2.44f),rest=fade(.861f,1.667f,x);
    exterior(q,.061f,2.78f,.83f);
    skiff(q,ZERO,0,false,false);
    M boat=hullTransform(t,ZERO,0);
    auto pt=[&](V a){return applyP(boat,a);};
    auto dir=[&](V a){return applyD(boat,a);};
    V at={.205f,.3396f,.003f};
    M local=trs(at,.019f,finalAzimuth,-PI*.5f);
    M watch=simd_mul(boat,local);
    float cog=.146f*expf(-2.37f*x)*sinf(7.67f*x);
    float catchUp=.106f*(1-rest)+.082f*expf(-2.93f*x)*sinf(5.94f*x);
    movement(q,watch,cog,catchUp);
    watchChain(q.g,boat,applyP(local,Y*3.832f));
    q.instance("card",simd_mul(boat,trs(V{.034f,.332f,.008f},1,.16f)));
    // A small brass winding key was left on the same plank.
    V foot=pt(V{.296f,.338f,.087f}),tip=pt(V{.151f,.339f,.114f});
    observatory::winding(q,foot,tip,dir(Y));
    // Push the edge of the painting through the focal plane as the sound stops.
    float arc=4.f*r*(1.f-r);
    V eye=lerp(at+V{0,.146f,.052f},V{.217f,.751f,.214f},r)+V{-.126f*w+.037f*arc,.058f*w,.014f*w};
    V aim=lerp(at+Y*.003f,V{.11f,.337f,.008f},.58f*r+.42f*w);
    q.camera(pt(eye),pt(aim),39.4f-4.29f*w,.032f-.16f*ease(u)+.147f*arc
             +motion::slope(x,2.19f,.069f+.16f*.41f/12.63f-.147f*4.f*.111f));
    V focus=lerp(at+Y*.0041f,V{.069f,.337f,-.029f},fade(.21f,.826f,u));
    rack(q,pt(focus),25.73f+2.196f*w,43);
    s.sun=pack(norm(V{.419f,.367f,-.873f}),2.781f);
    s.sunRGB={1,.647,.417,.451f};
    s.shadow=pack(pt(V{.161f,.33f,0}),.783f);
    V up=dir(Y);
    s.water={0,up.x,up.y,up.z};
    s.world.w=5;
    s.center=pack(pt(at),0);
    s.accent={.919f,.043f,.029f,1};
    s.second={.011f,.171f,.43f,1};
    s.edits.w=.019f;
    s.lens.z=.139f;s.lens.w=.00082f+.0021f*snap;
    s.fx.w=.081f*r+.051f*peak(x,7.3f,2.7f);
    s.fx.y=.716f*expf(-3.71f*x);
    s.fx.x=.28f*expf(-2.76f*x);
    s.fx.z=fade(206.479f,205.116f,t);
    s.aim.w=.827f-.103f*w;
    s.look.z=.91f;
    V glint=applyP(watch,X*.029f+Z*.457f);
    q.speck(glint,.023f,warmWhite*(.345f+.54f*snap)*fade(1.711f,.133f,x),1);
    for(int k=0;k<12;k++){
        float f=k*tau/12;
        V p=applyP(watch,upright(f)*2.729f+Z*.236f);
        float b=peak(x,.42f+k*.46f,.37f);
        q.speck(p,.013f,warmWhite*(1.16f*b),1,.791f,.71f);
    }
}
