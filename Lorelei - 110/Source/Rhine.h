#pragma once
// Riverbank, skiff, carved cliff, flowers, and paper miniature.
inline V hullPoint(float t,float y,float side=1){
    float z=t*2.37f;
    float width=.748f*(1-.63f*t*t-.354f*t*t*t*t)*(1-.069f*t);
    float x=width*(.18f+.82f*powf(max(0.f,sinf(y*1.41f)),.59f));
    float h=-.341f+.738f*y+t*t*(.199f-.073f*t);
    return V{side*x,h,z};
}
inline void rowboat(Mesh&g){
    for(float side:{1.f,-1.f}){
        for(int k=0;k<9;k++){
            unsigned first=g.v.size();
            g.patch(91,4,[&](float u,float v){
                float t=u*2-1;V a=hullPoint(t,(k+v)/9.f,side);
                a.x+=side*(.012f*(1-v)+.003f*sinf(v*PI));return a;
            },WOOD,vc(.48f+.29f*rnd(k*79+3)),true,rnd(k+6));
            for(unsigned i=first;i<g.v.size();i++){
                auto& vert=g.v[i];vert.uv=V2{vert.uv.y*.061f+.11f*k,vert.uv.x*2.77f};}
            g.tube(98,6,[&](float x){return hullPoint(2*x-1,(k+.031f)/9.f,side)+X*(side*.007f);},.0065f,WOOD,vc(.235f),.6f);
        }
        g.tube(128,10,[&](float t){return hullPoint(2*t-1,1,side);},.044f,WOOD,vc(.79f));
        g.tube(128,7,[&](float t){return hullPoint(2*t-1,.977f,side)+X*(side*.042f);},.0072f,BRASS,vc(.51f));
        for(int j=-9;j<=9;j++){
            float u=j*.099f;V a=hullPoint(u,1,side);
            g.tube(12,6,[&](float t){return hullPoint(u,t,side)-X*(side*.021f);},.023f,WOOD,vc(.522f),.131f*j);
            for(int i=0;i<5;i++){
                V p=hullPoint(u,.46f+.12f*i,side)+X*(side*.01f);
                g.sphere(p,.0101f,BRASS,vc(.57f),8,5);
            }
        }
        // The near rowlock is removed for the deck camera.
        if(side>0)continue;
        V base=hullPoint(.21f,1,side);
        g.rod(base-Y*.037f,base+Y*.064f,.018f,BRASS,gild*.46f,32);
        V eye=base+Y*.12f;
        // Close the oarlock with an analytic frame so that the highlight
        // passes uninterrupted over the seam as the camera crosses it.
        unsigned start=g.v.size();
        int divisions=148,round=28;
        for(int j=0;j<=round;j++)for(int k=0;k<=divisions;k++){
            float a=tau*k/divisions,b=tau*j/round;
            V center=eye+Z*(.056f*cosf(a))+Y*(.051f*sinf(a));
            V n=X*cosf(b)+norm(Z*(.051f*cosf(a))+Y*(.056f*sinf(a)))*sinf(b);
            float wear=1.f+.057f*sinf(23.f*a+b)*cosf(7.f*b-a)+.046f*cosf(67.f*a-3.f*b);
            g.vert(center+.012f*n,n,gild*(.574f*wear),BRASS,{a,b});
        }
        g.link(start,divisions,round);
        g.rod(base+Y*.034f,base+Y*.041f,.0223f,BRASS,gild*.617f,52,0,.894f);
        g.rod(base+Y*.058f,base+Y*.065f,.0199f,BRASS,gild*.522f,52,0,.864f);
    }
    // Raised floorboards follow the hull contour, above the moving waterline.
    for(int j=0;j<9;j++){
        int first=g.v.size();
        g.patch(3,64,[&](float u,float v){
            V loc=hullPoint(2*v-1,.54f);
            return V{loc.x*.993f*((j+u)/4.5f-1),loc.y+.012f*(sinf(PI*u)),loc.z};
        },WOOD,vc(.52f+.048f*signedR(j)),true,j*.427f);
        for(int n=first;n<g.v.size();n++)g.v[n].uv*=V2{.12f,2.76f};
    }
    for(int j=-4;j<=4;j++){
        V a=hullPoint(.196f*j,.54f);a.y+=.021f;
        g.bevel(V{0,a.y,a.z},X*a.x*.98f,Y*.021f,Z*.039f,.007f,WOOD,vc(.33f),WOOD,vc(.44f),j);
    }
    for(int k=-1;k<=1;k++){
        V p=V{0,.307f,k*1.11f};
        float span=k==0?.708f:.582f;
        g.bevel(p,X*span,Y*.024f,Z*(k==0?.25f:.178f),.008f,WOOD,vc(.963f),WOOD,vc(.88f),k*.413f);
        for(float side:{-1.f,1.f}){
            V a=p+X*(side*(span-.05f));
            // Rake the support inboard and land it on the raised
            // floorboard, clear of the outside of the hull.
            float along=p.z/2.37f;
            V foot=hullPoint(along,.54f,side);
            foot.x-=side*.09f;
            g.rod(foot,a-Y*.022f-X*(side*.037f),.031f,WOOD,vc(.42f),12);
            for(float z:{-.11f,.11f}){
                V u=a+Y*.0253f+Z*z;
                g.ellipsoid(u,.011f*X,.0021f*Y,.011f*Z,BRASS,gild*.5f,12,6);
            }
        }
    }
    for(float k:{-1.f,1.f}){
        V v=hullPoint(k,1,1);
        g.rod(v-Y*.71f,v+Y*.158f,.053f,WOOD,vc(.412f),12);
        g.rod(v+Y*.102f,v+Y*.172f,.056f,BRASS,gild*.38f,14);
        for(int i=0;i<6;i++)g.ring(v+Y*(.025f*i-.08f),X*.058f,Z*.058f,.015f,STEM,V{.55,.34,.154},21);
    }
    // Coiled mooring line with a loose end resting against the stern.
    for(int k=0;k<3;k++)g.tube(500,5,[=](float t){
        float a=t*53.f,phi=2.0944f*k+220*t;
        return V{.21,.34f+.112f*t,1.13f}+circle(a)*(.091f+.025f*sinf(a*1.38f))+.006f*(Y*sinf(phi)+circle(a)*cosf(phi));
    },.0062f,STEM,V{.73,.55,.36});
    V a=V{-.37,.399,1.5},b=V{-.81,.52,-1.66},dir=norm(b-a);
    g.rod(a,b,.024f,WOOD,vc(.86f),12);
    g.ellipsoid(b,X*.116f,Y*.018f,dir*.44f,WOOD,vc(.64f),24,19);
}
inline void picture(Mesh& g){
    g.patch(62,88,[&](float u,float v){
        float dx=(u-.5f),dy=(v-.5f);
        float x=.196f*dx+.0009f*noise(v*61+u*23);
        float z=.294f*dy+.0007f*noise(u*50+v*19);
        float y=.00073f+.004f*sinf(u*3.f)*cosf(v*4.f)+.0018f*sinf(v*6.f)
             +.0017f*powf(2*dx,4)+.0083f*powf(2*dy,6)+.002f*dy;
        return V{x,max(.00037f,y),z};
    },PRINT,ONE);
}
inline M hullTransform(float t,V off,float yaw,float swell=1){
    V p=off+Y*(.012f*sinf(t*1.96f)+.011f*cosf(t*.83f));
    return trs(lerp(off,p,swell),1,yaw,swell*.021f*sinf(t*1.37f+.36f),swell*.034f*sinf(t*1.19f));
}
inline void mountains(Mesh& g){
    for(int k=0;k<6;k++){
        int count=541;
        unsigned first=g.v.size();
        float r=27+float(k)*18;
        g.patch(count,19,[&](float u,float v){
            float a=u*tau;V d=circle(a);
            float field=fbm(d.x*3.1f+55*k,d.z*3.81f+12.f*k,7);
            float gap=1.f-.66f*expf(-sq((d.x+.19f)*2.77f))*fade(.51f,.99f,-d.z);
            float h=(.098f+.036f*k+.18f*field)*r*gap;
            float crag=fbm(d.x*7.82f+v*1.17f+37*k,d.z*7.95f+1.86f*v+41*k,6);
            V p=d*(r*(.88f+.19f*v)+r*.18f*crag)+Y*(v*(max(.061f,h)+.54f)-.54f);
            return p;
        },HILL,V{.035,.061,.06});
        for(unsigned j=first;j<g.v.size();j++){
            Vertex& x=g.v[j];V p=x.p;
            float dry=fbm(p.x*.24f,p.z*.33f);
            x.c=lerp(V{.024,.034,.049},V{.094,.16,.079},sat(dry+.39f));
        }
    }
    // The ruined keep on the far bank.
    for(int j=0;j<9;j++){
        V o={-17.6f+signedR(153*j+1)*2.1f,1.87f,-32.3f+signedR(41*j+8)*2.3f};
        float r=.23f+.32f*rnd(j+2),h=2.9f+signedR(j*4+8)*1.37f;
        g.box(o,X*r,Y*h,Z*r,HILL,vc(.046f));
        if(j%2==0)g.rod(o+h*Y,o+(h+1.3f)*Y,r*1.54f,HILL,vc(.022f),5,0,0);
        else for(int k=0;k<4;k++)g.box(o+Y*h+X*(r*(.666f*k-1)),X*.062f,Y*.113f,Z*r,HILL,vc(.054f));
    }
}
inline void rockface(Mesh& g,int seed,V pos,V scale,int nx,int ny,float skew,Surface material,V col){
    int start=g.v.size();
    g.patch(nx,ny,[&](float u,float v){
        float a=u*tau;V d=circle(a);
        float s=d.x*1.71f+seed*5.27f+v*.6f,t=d.z*1.72f+seed*3.45f+.64f*v;
        float noise=fbm(s,t+v*1.21f,5)*.41f+fbm(s*3.91f+v*1.23f,t*3.72f+v*2.24f,5)*.15f;
        float side=powf(max(.0001f,sinf(v*PI)),.31f);
        float radius=(1.f+noise)*side*(1.31f-.51f*v);
        float height=(2*v-1)+.12f*noise+.031f*fbm(s*4,t*3);
        V vtx=V{d.x*radius+skew*(v-.6f),height,d.z*radius};
        return pos+vtx*scale;
    },material,col);
    for(size_t j=start;j<g.v.size();j++)g.v[j].attribute=fade(-.91f,-.39f,(g.v[j].p.y-pos.y)/scale.y);
}
inline void bluff(Mesh& g){
    rockface(g,59,V{-1.47f,-4.29f,-.82f},V{1.79f,2.65f,1.66f},70,38,.32f,CLIFF,vc(.8));
    rockface(g,22,V{1.71f,-4.33f,-.68f},V{1.69f,2.43f,1.46f},68,38,-.41f,CLIFF,vc(.75));
    rockface(g,11,V{0,-4.34f,-.6f},V{1.93f,3.1f,1.78f},145,62,.27f,CLIFF,V{.73,.65,.61});
    for(int j=0;j<22;j++){
        int k=j*291+44;V d=circle(j*2.3999632);
        float y=-4.15+signedR(k)*.86f;
        V p=V{0,y,-.5f}+d*(1.29f+.78f*rnd(k+1));float size=.57f+.59f*rnd(k+2);
        rockface(g,j+92,p,V{size,1.37f+.62f*rnd(k+5),size*.84f},29,19,-.46f*d.x,CLIFF,vc(.61+.31*rnd(k+7)));
    }
    for(int j=0;j<52;j++){
        int k=j*131+97;V d=circle(j*2.3999632);
        V p=d*(2.3f+3.9f*rnd(k))+V{0,-6.216f,-.51f};float size=.18f+.74f*sq(rnd(k+2));
        rockface(g,j+77,p,V{size,.29f+.81f*size,size*.84f},18,12,-.41f*d.x,DARKROCK,vc(.96));
    }
}
inline void carving(Mesh& g){
    FILE *f=fopen("Art/Monument.mesh","rb");if(!f){perror("Art/Monument.mesh");exit(1);}
    unsigned head[2];fread(head,4,2,f);
    for(unsigned j=0;j<head[0];j++){
        float x[7];fread(x,4,7,f);
        V a=V{x[0],x[1],x[2]},n=norm(V{x[3],x[4],x[5]});
        g.vert(a,n,vc(1.f),CARVED,{0,0},x[6]);
    }
    g.i.resize(head[1]*3);fread(g.i.data(),4,g.i.size(),f);fclose(f);
}
inline void twig(Mesh& g,V start,V direction,int depth,int k,float scale,float breeze,int blossom){
    float w=scale*.0114f*depth;
    V end=start+direction*scale;
    V bend=ball(k+517)*.115f*scale;
    auto stem=[&](float t){return lerp(start,end,t)+bend*sinf(PI*t);};
    if(depth>0)g.tube(5,6,stem,w,STEM,V{.151,.079,.039},breeze,.19f);
    if(depth>1){
        int count=depth>3?5:4;
        for(int j=0;j<count;j++){
            int seed=k*19+29*j+115;
            float x=(j+.35f+.51f*rnd(seed))/count;
            V d=norm(direction*.61f+ball(seed+3)*.732f+Y*.12f);
            twig(g,stem(x),d,depth-1,seed,scale*(.41f+.37f*rnd(seed+5)),breeze+.34f,blossom);
        }
    }
    if(depth<=2){
        int count=depth==1?20:7;
        for(int j=0;j<count;j++){
            int seed=k*29+j*113;
            V pos=stem((j+.28f)/count),dir=norm(ball(seed+4)+direction*.36f);
            float len=.073f+.141f*rnd(seed);
            V wing=norm(cross(dir,ball(seed+3)))*len*(.18f+.14f*rnd(seed+1));
            V mid=norm(cross(dir,wing));
            V tint=lerp(V{.031,.082,.006},V{.318,.47,.053},sq(rnd(seed+6)));
            if(blossom==2)tint=lerp(V{.56,.23,.012},V{.966,.65,.083},rnd(seed+6));
            g.patch(2,4,[&](float u,float v){
                float width=powf(sinf(PI*v)*.9998f+.0002f,.73f);
                return pos+dir*(v*len)+wing*(width*(2*u-1))+mid*(.137f*len*(v*v+.53f*abs(2*u-1)));
            },LEAF,tint,true,breeze);
            if(blossom==1&&j%4==0)for(int a=0;a<5;a++){
                V origin=pos+dir*len,axis=rotate3(dir,mid,a*tau/5),span=cross(axis,mid);
                float length=.066f+.031f*rnd(seed+a);
                g.patch(2,4,[&](float u,float v){
                    return origin+length*(axis*v+.44f*span*(2*u-1)*sqrtf(.001f+sinf(v*PI))+.36f*v*v*mid);
                },PETAL,lerp(V{1,.41,.33},V{1,.895,.826},rnd(seed+a)),true,breeze);
            }
        }
    }
}
inline void petals(Shot& q,V origin,float range,int count,float speed,float intensity,float scale,int type=0,float portrait=0){
    for(int i=0;i<count;i++){
        int j=i*43+121;
        float t=q.t*speed,random=rnd(j),fall=fract(random+t*(.063f+.078f*rnd(j+1)));
        float a=t*(.38f+.41f*rnd(j+3))+tau*rnd(j+2);
        V p=origin+V{(signedR(j+7)+.21f*sinf(a*1.75f)+fall*.291f)*range,(.5f-fall)*1.7f*range,signedR(j+8)*range+.72f*cosf(a*1.63f)};
        float len=(.024f+.097f*sq(rnd(j+14)))*scale;
        if(portrait>0){
            // The current parts in front of the stone and closes behind it.
            V pivot={.006f,-.181f,.745f};
            V sight=pivot-q.s.eye.xyz;
            float w=dot(p-q.s.eye.xyz,sight)/dot(sight,sight);
            V from=p-(q.s.eye.xyz+sight*w);
            float r=length(from);
            float radius=.586f*max(.3f,w);
            float near=fade(1.44f,.958f,w)*fade(-.16f,.24f,w);
            float v=1.f-expf(-r*3.61f);
            p+=norm(from)*(portrait*near*radius*fade(radius*1.49f,.0f,r)*(.811f+.261f*v));
            len*=1.f-portrait*near*fade(radius*.356f,.03f,r);
        }
        // A petal passing the lens moves out of the focus cone.
        float gap=length(p-q.s.eye.xyz);
        len*=fade(.257f,.941f,gap);
        if(len<.0001f)continue;
        V n=rx(ry(X,a*2.3f),a*1.72f),d=rotate3(norm(cross(n,Y)),n,2.73f*a),up=cross(n,d);
        V col=lerp(type?V{.69,.31,.024}:V{1,.37,.42},type?V{1,.78,.24}:V{.97,.938,.872},rnd(j+12));
        if(type==2)col=lerp(ONE,V{.46,.64,1},rnd(j+9));
        col*=intensity;
        q.g.patch(2,5,[&](float u,float v){
            return p+len*(n*(v-.44f)+d*(.41f*(2*u-1)*sqrtf(.001f+sinf(v*PI)))+up*(.39f*v*v+.11f*fabsf(2*u-1)));
        },PETAL,col);
    }
}
inline void reeds(Mesh& g,bool green=false){
    for(int i=0;i<862;i++){
        int k=i*87+39;float width=(.014f+.035f*rnd(k))*1.3f;
        V origin={3.2f*signedR(k+1),-1.42f,1.8f*signedR(k+3)};
        float lean=.22f+.66f*rnd(k+2),h=.67f+1.34f*rnd(k+5);
        V span=norm(circle(rnd(k+7)*tau))*width;
        V bend=V{lean,h,.27f*signedR(k+8)};
        V hue=lerp(V{.19,.055,.005},V{1,.624,.053},rnd(k+9));
        if(green)hue=lerp(V{.027,.05,.009},V{.213,.24,.061},rnd(k+9));
        auto a=[&](float v){return origin+bend*v+X*(lean*v*(v-1));};
        g.patch(1,8,[&](float u,float v){
            return a(v)+span*(2*u-1)*(.003f+1-v);
        },LEAF,hue,true,1.3);
        if(!green&&i%7==0)for(int j=0;j<11;j++){
            V p=a(.81f+.0181f*j);V d=norm(bend+X*(.37f*signedR(j+k+3)))*.036f;
            g.ellipsoid(p,X*.0067f,d,Z*.009f,LEAF,gild,5,5,1.32);
        }
    }
}
inline bool riverAssets(const string& k,Mesh& g){
    if(k=="hull")rowboat(g);
    else if(k=="card")picture(g);
    else if(k=="rhine")mountains(g);
    else if(k=="cliff")bluff(g);
    else if(k=="cast")carving(g);
    else if(k=="reeds")reeds(g);
    else if(k=="blades")reeds(g,true);
    else if(k=="spring")twig(g,ZERO,norm(V{1,.83,-.16}),4,431,1.82f,.03f,1);
    else if(k=="autumn")twig(g,ZERO,norm(V{1,.75,.13}),4,209,1.65f,.03f,2);
    else if(k=="summer")twig(g,ZERO,norm(V{1,.59,-.26}),4,73,1.73f,.03f,0);
    else return false;
    return true;
}
inline void exterior(Shot& q,float noon,float azimuth,float exposure=1){
    auto& s=q.s;
    s.shape={noon,azimuth,1,0};
    float altitude=lerp(.116f,.834f,noon);
    s.sun=pack(circle(azimuth)*cosf(altitude)+Y*sinf(altitude),lerp(2.73f,1.77f,noon));
    s.sunRGB=pack(lerp(V{1,.62,.327},V{1,.849,.786},noon),lerp(.48f,.586f,noon));
    s.fog=pack(lerp(V{.527,.267,.158},V{.351,.467,.719},noon),.0143f);
    s.water={1,0,.79f,1};
    s.lens={15,29,.117f,.00103f};s.aim.w=exposure;
    s.center.w=.0f;s.air.x=0;
    s.look={-.27f,.0057f,1,0};s.world.z=.78f;
}
inline void skiff(Shot&q,V pos,float yaw,bool card=true,bool far=true,float swell=1){
    M tr=hullTransform(q.t,pos,yaw,swell);
    if(far)q.instance("rhine",Identity,unit4,false);
    q.instance("hull",tr);
    if(card)q.instance("card",simd_mul(tr,trs(V{.034f,.332f,.008f},1,.502f)));
    q.s.shadow=pack(pos,2.95f);
}
inline void monument(Shot&q,M model=Identity,float erode=0,int season=0,bool cliff=true){
    q.instance("cast",model,{erode,0,0,1});
    if(cliff)q.instance("cliff",model);
    V p=applyP(model,ZERO);
    q.s.shadow=pack(p,3.09f*length(applyD(model,X)));
    if(season>=0){
        q.instance("summer",simd_mul(model,trs(V{-1.44f,-2.06f,-.36f},.694f,4.59f,.22f,.57f)));
        q.instance("summer",simd_mul(model,trs(V{1.59f,-2.26f,-.27f},.78f,-.421f,-.003f,.515f)));
        const string tree=season==0?"summer":(season==1?"spring":"autumn");
        q.instance(tree,simd_mul(model,trs(V{-1.63f,-2.48f,-.71f},.92f,3.51f,.03f,.12f)));
        q.instance(tree,simd_mul(model,trs(V{1.96f,-2.66f,-1.11f},.86f,-.09f,-.29f,.39f)));
        q.instance("summer",simd_mul(model,trs(V{-2.14f,-2.16f,.29f},.81f,3.84f,-.04f,-.13f)));
    }
}
