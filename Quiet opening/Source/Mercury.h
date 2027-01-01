#pragma once
// The silver and quartz arrangement, viewed through the revolving lamps.
// All local dimensions are relative to the central axis. The glass and
// the liquid metal share that axis with their reflected light sources.
inline void crystalBundle(Mesh& g,float scale,float angle,float t,float split){
    auto prism=[&](V p,float bottom,float top,float width,float depth,float turn,int k,float outer){
        V u=ry(X,turn),v=ry(Z,turn);
        float move=split*sq(rnd(k+172));
        V axis=rotate3(Y,u,move*(.77f+1.26f*signedR(k+622)));
        v=norm(cross(u,axis));
        p+=move*(norm(p+X*.018f)*(1.76f+2.91f*rnd(k+326))+Y*5.4f*signedR(k+532));
        // Chamfered, parallel sides, with unequal, cleaved ends.
        V rim[8];float angles[8]={-.87f,.83f,1,1,.861f,-.77f,-1,-1};
        float levels[8]={1,1,.841f,-.77f,-1,-1,-.88f,.873f};
        for(int j=0;j<8;j++)rim[j]=u*width*angles[j]+v*depth*levels[j];
        auto point=[&](int j,float h){
            return ry((p+rim[j%8]+axis*h)*scale,angle);
        };
        for(int j=0;j<8;j++){
            int seed=k*571+j*7;
            V a=point(j,bottom+width*.68f*signedR(seed+187));
            V b=point(j+1,bottom+width*.68f*signedR(k*571+((j+1)%8)*7+187));
            V c=point(j+1,top+width*.77f*signedR(k*571+((j+1)%8)*7+65));
            V d=point(j,top+width*.77f*signedR(seed+65));
            V n=norm(cross(b-a,d-a));
            unsigned l=g.v.size();
            float attr=float(k)+.11f*j;
            V tint={.91f+.161f*rnd(seed),outer,abs(j%2)==0?1.f:.0f};
            g.vert(a,n,tint,QUARTZ,{0,bottom},attr);
            g.vert(b,n,tint,QUARTZ,{1,bottom},attr);
            g.vert(c,n,tint,QUARTZ,{1,top},attr);
            g.vert(d,n,tint,QUARTZ,{0,top},attr);
            g.quad(l,l+1,l+2,l+3);
            for(int topSide=0;topSide<2;topSide++){
                V e=topSide?d:a,f=topSide?c:b;
                V h=ry((p+axis*(topSide?top+width*(outer>.1f?.27f:1.6f):bottom-width*(outer>.1f?.18f:1.35f)))*scale,angle);
                V normal=norm(cross(f-e,h-e));
                unsigned x=g.v.size();
                g.vert(e,normal,tint,QUARTZ,{0,0},attr);
                g.vert(f,normal,tint,QUARTZ,{1,0},attr);
                g.vert(h,normal,tint,QUARTZ,{.51f,width},attr);
                g.tri(x,x+1,x+2);
            }
        }
    };
    // A cluster of water-clear crystals surrounds a compact, brilliant shaft.
    for(int k=0;k<11;k++){
        float a=2.39996f*k+.116f*t;
        float r=.223f*sqrtf(k/11.f);
        float size=.099f+.054f*rnd(14+k);
        float L=3.63f-.49f*r/.294f;
        float low=-(L-.61f*rnd(42+k)),high=L-.71f*rnd(138+k);
        if(k==0){low=-4.53f;high=4.14f;}
        if(k==1)high=4.37f;
        if(k==2)low=-4.17f;
        prism(circle(a)*r,low,high,size*(1.227f-.49f*r/.294f),size*.87f,a*.71f+.093f*t,k,0);
    }
    // The smaller two pipes run in opposite directions through the coils.
    for(int side=0;side<2;side++){
        float x=side?.841f:-1.023f;
        V p=X*x+Z*(side?.61f:.417f);
        for(int j=0;j<4;j++){
            int k=side*4+j+30;
            V d=circle(j*2.39996f)*.058f;
            prism(p+d,(side?-.731f:-1.674f)+.146f*rnd(k+11),
                  (side?1.916f-(j==2?.0f:.269f):.917f)-.137f*rnd(k+2),
                  .034f,.046f,float(j)*1.71f+.26f,k,1.f);
        }
    }
}
inline void mercury(Mesh&g,float scale,float yaw,float t,float spread,float opening){
    // Each fold is a tapered solid with a twisted, asymmetric section.
    // The varying pitch leaves short windows into the column behind it.
    struct Loop{float height,r,slant,thick,depth,lean,lead,end,rise,curl;};
    const Loop fold[]={
        {.977f,.949f,-.238f,.071f,.146f,.19f,-2.98f,2.16f,.151f,-.311f},
        {.578f,1.024f,-.114f,.046f,.099f,-.35f,-2.87f,1.72f,.157f,-.22f},
        {.164f,1.073f,-.196f,.143f,.239f,.31f,-2.31f,2.67f,.321f,.606f},
        {-.166f,1.141f,-.116f,.098f,.213f,-.23f,-2.073f,2.36f,-.31f,.467f},
        {-.587f,1.063f,-.147f,.059f,.179f,-.213f,-2.911f,1.93f,.246f,.161f},
        {-1.017f,.961f,-.183f,.118f,.227f,.14f,-2.061f,2.96f,-.143f,.081f},
    };
    for(int k=0;k<6;k++){
        Loop m=fold[k];
        float sign=k%2?1.f:-1.f,alp=1.839f*k+2.31f;
        float phase=t*(.41f+.091f*k);
        auto shape=[&](float u,float v){
            float a=lerp(m.lead,m.end,u)+.18f*sinf(phase+.63f*k)-.18f*sinf(.63f*k);
            float roll=yaw+.097f*sinf(t*.62f+alp)+sign*opening*.23f;
            float x=sinf(a),z=cosf(a);
            float near=fade(.61f,1.91f,a);
            float back=fade(-.68f,-2.09f,a);
            float rad=m.r*(1+.039f*sinf(2*a+alp-phase)+.043f*cosf(3*a+.56f*phase+k*2.653f));
            rad+=opening*(.091f+.49f*sq(2*u-1))+.39f*spread;
            float h=m.height+m.slant*x+.046f*sinf(a*2.21f+alp+phase*.53f)+.063f*(1-z)*sign;
            h+=near*m.curl+back*m.rise+.086f*sinf(phase*1.4f+alp)*sinf(a)*sinf(a);
            h+=.076f*sinf(t*.879f+alp)*(.63f+x*.244f);
            h+=opening*(.38f*m.height-.31f*sinf(2*a+alp));
            float fadeTip=powf(max(.0001f,sinf(PI*u)),.543f);
            float turn=v*tau;
            float twist=m.lean+.597f*sinf(a*2.37f+alp+phase*.77f)+.351f*cosf(3.37f*a-phase*.421f+k);
            twist+=.42f*near+.37f*opening;
            float wave=1+.088f*sinf(3*turn+3*a+phase)+.069f*sinf(2*turn-6*a-alp);
            float w=fadeTip*wave*(1+.209f*sinf(3*a+alp+phase));
            float dx=m.depth*w*cosf(turn),dy=m.thick*w*sinf(turn);
            V p=circle(a)*(rad+dx*cosf(twist)-dy*sinf(twist))+Y*(h+dy*cosf(twist)+dx*sinf(twist));
            p.x+=.041f*sign;
            p.y+=.026f*sinf(a*5.11f+alp+phase)*cosf(3.f*turn)+.008f*cosf(9.13f*a+phase)*sinf(4*turn);
            p.y+=.083f*sinf(a*3.8f+phase+alp)*x*x;
            if(k==2)p+=X*(.026f*x)+Y*(.037f*cosf(a*4.7f+phase*.3f));
            if(k==3)p+=Y*(.08f*sinf(a*3.73f+.29f+.4f*t));
            if(k==5)p+=Y*(.083f*cosf(a*3.1f+1.471f+phase));
            if(k==4)p+=X*(.067f+near*.041f);
            p.x+=.07f*cosf(a*1.53f+alp);
            if(k==1)p.y+=.081f*sq(x);
            if(k==2)p.y-=.032f*cosf(a*2.1f+phase*.21f);
            if(k==3)p.y-=.043f*x;
            if(k==0){
                p.x+=.147f*sq(cosf(a));
                p.y-=.047f+.094f*sq(x);
                p.y+=.03f*x;
                p.y-=.11f*fade(-.14f,-.73f,x);
            }
            if(k==1)p.y+=.034f*sq(z)-.027f*x;
            if(k==2)p.y+=.038f*sq(cosf(a));
            if(k==4){
                p.x+=.021f;
                p.y-=.079f+.097f*sq(sinf(a-.26f+.31f*t));
            }
            if(k==5){
                p.x-=.09f;
                p.y+=.079f*sinf(a*2.7f-.51f*phase)*abs(x)+.221f*near;
            }
            p.z*=.856f;
            p.x*=.963f;
            if(k==0){
                p.x+=.021f*sq(z);
                p.y+=.124f*back;
                p.y+=.07f*fade(-.46f,-1.53f,a);
            }
            if(k==3)p.y-=.039f*sq(cosf(a));
            if(k==5)p.x-=.107f*x;
            if(k==5)p.y+=.093f*cosf(a)+.043f*x*x;
            if(k==4){
                p.z-=.342f*fade(.85f,.24f,abs(p.x));
                p.y+=.055f*(1-x);
            }
            if(k==2||k==3)p+=X*(.079f*near);
            // Surface tension across the front of each fold pulls the long
            // span almost straight, keeping the roll and the tip free to turn.
            const float height[]={.946f,.51f,.144f,-.117f,-.588f,-1.008f};
            const float rake[]={-.329f,-.182f,-.204f,-.162f,-.124f,-.231f};
            const float weight[]={.789f,.671f,.913f,.877f,.536f,.916f};
            float ridge=height[k]+rake[k]*p.x;
            ridge+=.033f*sinf(3.f*a+.471f*k+phase)*(.343f+.67f*abs(x));
            ridge+=.071f*sinf(phase)*(1-.38f*x)+opening*(.379f*m.height-.29f*sinf(2*a+alp));
            ridge+=k==0?-.059f*x*x:(k==5?.183f*x*x:.0f);
            float arc=(dy*cosf(twist)+dx*sinf(twist))*(weight[k]+.047f*cosf(phase+.61f));
            float tension=fade(-.111f,.69f,z)*(k==0?.89f:(k==2||k==3?.693f:.709f)+.071f*cosf(.76f*phase));
            p.y=lerp(p.y,ridge+arc+.014f*sinf(a*6.71f+phase)*cosf(3.f*turn),tension);
            if(k==2||k==3)p.z+=.197f*fade(.417f,.79f,x)*fade(.131f,.734f,z);
            if(k==0){
                p.z+=.52f*fade(.519f,.786f,x)*fade(.124f,.612f,z);
                p.x+=.078f*fade(.041f,.707f,-x);
            }
            if(k==5){
                p.x-=.051f+.033f*x;
                p.y-=.127f*fade(-.203f,-.841f,x);
            }
            p=rz(rx(p,.12f*spread*sign),spread*sign*(.47f+signedR(k+333)*.39f));
            p+=spread*(circle(alp+phase*.039f)*(.36f+.523f*rnd(79+k))+Y*(m.height*1.4f));
            return ry(p*scale,roll);
        };
        int start=g.v.size();
        g.patch(162,28,shape,RHODIUM,ONE,true,float(k));
        for(int j=0;j<=162;j++){
            auto &a=g.v[start+j],&b=g.v[start+28*163+j];
            a.n=b.n=norm(a.n+b.n);
        }
    }
    // Narrow oblique returns catch the light behind the lips of the broad
    // folds. Leave the spine visible through irregular gaps.
    for(int k=0;k<5;k++){
        float side=(k%2==0)?1.f:-1.f;
        g.patch(97,18,[&](float u,float v){
            float a=u*tau*.93f+1.62f+.183f*k;
            float s=sinf(2*a+k*1.99f+.31f*t),h=cosf(3*a+1.321f*k+.33f*t);
            float r=(.646f+.127f*s+.096f*h)*(.946f+.161f*sinf(k*5.2f));
            V p=circle(a)*r;
            p.y=-1.04f+.463f*k+.224f*side*cosf(a+.47f*k+.474f*t);
            float taper=powf(max(.00004f,sinf(PI*u)),.342f);
            V v0=Y*cosf(v*tau),v1=circle(a)*sinf(v*tau);
            p+=(v0*(.201f+.083f*s)+v1*.123f)*taper;
            p.z-=.791f+.47f*fade(.79f,.26f,abs(p.x));
            p.x+=.126f*side;
            if(k>=2){
                p.x+=side*.134f;
                p.y+=.037f*sinf(12.2f*a+t*.98f);
            }
            return ry((p+circle(k*2.12f)*spread*(.79f+.71f*u))*scale,yaw);
        },RHODIUM,V{.237,.277,.286},true,7.f+.49f*k);
    }
    // The inner rim makes a continuous, irregular silver reflection.
    g.patch(129,20,[&](float u,float v){
        float a=(u-.5f)*4.92f;
        float r=1.164f+.084f*sinf(4.047f*a+t*.76f);
        V p=circle(a)*r;
        p.y=-.058f-.117f*sinf(a)+.064f*sinf(2*a+.383f*t);
        p+=circle(a)*(.053f*sinf(tau*v))+Y*(.033f*cosf(tau*v));
        p+=Y*(sq(a)*.068f);
        return ry((p+X*spread)*scale,yaw);
    },RHODIUM,V{.65,.64,.659},true,6);
    g.patch(114,18,[&](float u,float v){
        float a=(u-.51f)*4.836f;
        float r=.916f+.106f*sinf(3.729f*a-t*.76f);
        V p=circle(a)*r;
        p.y=-.301f-.188f*sinf(a)+.044f*cosf(2*a+.714f*t);
        p+=circle(a)*(.077f*sinf(tau*v))+Y*(.036f*cosf(tau*v));
        p-=Y*(sq(a)*.073f);
        return ry((p-X*spread)*scale,yaw);
    },RHODIUM,V{.81,.79,.838},true,6.5f);
    for(int k=0;k<2;k++){
        float side=k?1.f:-1.f;
        g.patch(93,22,[&](float u,float v){
            float ph=2.414f*k+.673f*t;
            float y=lerp(-1.064f,1.18f,u);
            float rad=.707f+.112f*sinf(u*15.1f+ph)+.063f*sinf(u*8.31f+ph*.79f);
            float size=powf(max(.0001f,sinf(PI*u)),.521f);
            V dir=circle(side*(.82f+.39f*sinf(5.82f*u+ph)));
            V p=X*(rad*side)+Z*(.166f+.37f*sinf(9.71f*u+ph*.61f))+Y*y;
            p+=dir*(.273f*size*cosf(tau*v))+cross(Y,dir)*(.459f*size*sinf(tau*v));
            p+=X*(side*.326f*spread);
            return ry(p*scale,yaw);
        },RHODIUM,V{.477,.477,.507},true,11+k);
    }
    // Viscous lands pool in the narrower part of each return.
    for(int k=0;k<4;k++){
        float side=k%2?1.f:-1.f;
        float layer=k/2;
        float ph=k*2.317f+.631f*t;
        g.patch(104,24,[&](float u,float v){
            float a=lerp(-1.411f,1.528f,u)+.18f*sinf(ph);
            float x=.764f+.141f*layer+.087f*cosf(3.81f*a+ph);
            x-=.21f*sq(sinf(a))+.037f*layer*(1-side);
            float h=.829f*sinf(a)+.083f*cosf(3.31f*a-ph*.764f)-.108f*layer;
            float z=.241f+.053f*layer+.181f*cosf(3.721f*a+ph);
            V radial=circle(.4f*ph+1.349f*a);
            V binormal=cross(Y,radial);
            float w=.214f*(1.19f-.231f*layer+.217f*cosf(4.73f*a+.31f*t));
            float taper=powf(max(.0001f,sinf(PI*u)),.63f);
            V p=V{x*side,h,z}+taper*w*(radial*sinf(tau*v)+.81f*binormal*cosf(tau*v));
            p.x+=side*.537f*spread;
            p.y+=spread*signedR(710+k)*.973f;
            return ry(p*scale,yaw);
        },RHODIUM,V{.432,.461,.463},true,11.3f+.141f*k);
    }
    // The underside doubles back onto itself and reflects the lower shaft.
    g.patch(126,26,[&](float u,float v){
        float a=lerp(-1.413f,1.159f,u);
        float curl=cosf(a*3.71f+.81f*t);
        float r=1.016f+.072f*curl;
        float taper=powf(max(.0001f,sinf(u*PI)),.47f);
        float turn=tau*v;
        V p=circle(a)*(r+.143f*cosf(turn)*taper);
        p.y=-1.118f-.158f*p.x+.128f*sq(p.x)+.049f*curl;
        p.y+=taper*(.143f*sinf(turn)+.031f*cosf(turn*2.1f+3.7f*a+.91f*t));
        p.y-=.976f*spread;
        p.z*=.893f;
        p.x*=.883f;
        return ry(p*scale,yaw-.176f*sinf(t*.716f));
    },RHODIUM,V{.41,.447,.49},true,13.42f);
    // A pair of hairline rolls face the marble floor, catching thin white
    // reflections in the shadow of the two lower bands.
    for(int j=0;j<2;j++){
        g.patch(88,15,[&](float u,float v){
            float a=lerp(-.846f,1.071f,u);
            float ph=t*.43f+j*.47f;
            float h=-(.663f+.117f*j)-.183f*sinf(a)+.046f*cosf(3.07f*a+ph);
            V p=circle(a)*(.841f+.056f*cosf(a*5.21f+ph));
            p.y=h;
            float k=sinf(u*PI)*(.054f+.041f*sinf(5.173f*a+ph));
            p+=k*(Y*(.23f*cosf(v*tau))+circle(a)*sinf(v*tau));
            p+=V{.273f,-.711f,.331f}*spread;
            return ry(p*scale,yaw-.139f*sinf(ph));
        },RHODIUM,V{.71,.791,.91},true,5.647f+.167f*j);
    }
    // A few slender returns break free of the main coils near the rim.
    auto tendril=[&](V A,V B,V C,V D,float r,int k){
        g.tube(81,12,[&](float u){
            float v=1-u;
            V a=v*v*v*A+3.f*u*v*v*B+3.f*u*u*v*C+u*u*u*D;
            a+=Y*(.049f*sinf(u*6+t*1.31f+k)*u*u);
            return ry(a*scale*(1+spread*.711f),yaw+.174f*sinf(t*.516f+k*.127f));
        },r*scale,RHODIUM,ONE,8+k,.032f);
    };
    tendril(V{.837f,-.242f,.692f},V{1.493f,.063f,.337f},V{.885f,1.057f,.227f},V{1.021f,.209f,.327f},.039f,0);
    tendril(V{1.163f,-.312f,.079f},V{1.171f,.477f,.077f},V{1.617f,.589f,.098f},V{1.32f,-.266f,.317f},.056f,1);
    tendril(V{-.713f,-.063f,.62f},V{-1.036f,-.327f,.461f},V{-1.44f,.09f,.206f},V{-1.137f,.541f,.175f},.048f,2);
    tendril(V{-.757f,.52f,.53f},V{-1.34f,.36f,.14f},V{-1.59f,-.263f,.014f},V{-1.122f,.487f,.153f},.039f,3);
    tendril(V{.588f,-.45f,.61f},V{1.439f,.177f,.436f},V{1.31f,-.049f,.64f},V{1.096f,-.872f,.316f},.185f,9);
    tendril(V{-.523f,-.612f,.447f},V{-.736f,-.067f,.271f},V{-.963f,.427f,.41f},V{-.859f,.283f,.317f},.172f,10);
    tendril(V{-.478f,-.041f,.911f},V{-1.241f,-.411f,.891f},V{-1.142f,.183f,.534f},V{-1.394f,.146f,.34f},.051f,5);
    tendril(V{1.018f,.012f,.616f},V{1.322f,-.012f,.701f},V{1.065f,-.784f,.554f},V{.829f,-.612f,.679f},.137f,8);
    tendril(V{-.571f,-.957f,.482f},V{-1.181f,-.729f,.831f},V{-.992f,-.236f,.278f},V{-.654f,-.21f,.647f},.187f,6);
    tendril(V{.762f,.49f,.627f},V{1.221f,.922f,.782f},V{.376f,1.089f,.697f},V{.02f,1.154f,.537f},.068f,7);
    tendril(V{-.37f,-.873f,.482f},V{-.882f,-1.239f,.657f},V{-1.014f,-.322f,.626f},V{-.797f,-.21f,.649f},.177f,11);
    tendril(V{.77f,-.84f,.37f},V{1.27f,-.767f,.244f},V{1.61f,-.82f,.07f},V{1.055f,-.595f,-.001f},.032f,4);
}

// Tiny climbing shoots bridge the warm exterior and the cold clock interior.
inline void saxifrage(Mesh&g,float scale,float yaw,float t,float collapse){
    const V roots[]={{-.99f,.297f,.37f},{-.819f,.877f,.121f},{.564f,.443f,.26f},
                     {.763f,.171f,.31f},{-.842f,-.742f,.271f},{.498f,1.217f,.094f}};
    const V ends[]={{-.296f,1.467f,.102f},{-.236f,1.532f,-.317f},{.753f,1.642f,-.044f},
                    {.987f,1.18f,-.189f},{-.988f,.519f,.178f},{.319f,1.783f,.156f}};
    for(int j=0;j<16;j++){
        int h=j%6,k=j*247+82;
        if(j>=12)h=j==12?5:(j==15?2:0);
        auto transform=[&](V v){
            v+=ball(k+2)*(.153f+collapse*.61f)+circle(.61f*t+j)*.034f;
            if(j>=12)v+=X*((j==12||j==15)?-.161f:-.146f);
            if(h==2||h==5)v+=X*(-.077f)+Y*.028f-Z*.261f;
            if(h==0||h==1||h==4)v+=Z*.292f-Y*.024f;
            if(j==14)v+=V{-.122f,-.131f,.136f};
            if(h==5)v+=X*.121f;
            return ry(v*scale*(1+collapse),yaw+(j<6||j>=12?0:PI));
        };
        auto twig=[&](float a){
            V p=lerp(roots[h],ends[h],a);
            p+=circle(7.91f*a+k)*.177f+X*(.16f*sinf(a*PI)*(h%2?1.f:-1.f));
            return p;
        };
        g.tube(38,6,[&](float a){return transform(twig(a));},.019f*scale,VERDIGRIS,V{.164f,.116f,.044f},0,.093f);
        for(int z=0;z<61;z++){
            int id=k+z*179;
            V at=twig(rnd(id+97));
            V axis=norm(ball(id+83)+Y*.331f)*(.032f+.106f*rnd(id+77));
            V side=norm(cross(axis,ball(id+102)))*length(axis)*.429f;
            V color=lerp(V{.017f,.028f,.008f},V{.336f,.411f,.131f},sq(rnd(id+76)));
            g.patch(2,4,[&](float a,float b){
                return transform(at+axis*b+side*((2*a-1)*sinf(b*PI))+Y*(.056f*sq(b)+.024f*abs(a-.5f)));
            },VERDIGRIS,color);
        }
    }
}
inline void organStop(Mesh&g,V center,float r,float half,float power,float turn=0,float phase=0){
    // Lanterns with thick silver shoulders and a split luminous face.
    V T=ry(X,turn),F=ry(Z,turn);
    g.box(center,T*r,Y*half,F*r*.44f,FLUTE,vc(power),phase);
    V p=center+F*(r*.443f);
    g.face(p-T*r-Y*half,p+T*r-Y*half,p+T*r+Y*half,p-T*r+Y*half,F,FLUTE,vc(power),1,1,phase);
    for(float dir:{1.f,-1.f}){
        g.box(center+T*r*.986f*dir,T*(r*.079f),Y*half,F*(r*.481f),RHODIUM,vc(.53),27);
        V e=center+Y*dir*half;
        g.box(e+Y*dir*r*.215f,T*r*1.047f,Y*(r*.268f),F*r*.517f,FLUTE,vc(.011),-1);
        g.box(e+Y*dir*r*.491f,T*r*1.017f,Y*(r*.029f),F*r*.535f,FLUTE,vc(.43),-2);
    }
}
inline void orbitLights(Shot&q,float t,float power,float active){
    for(int j=0;j<2;j++){
        auto path=[&](float a){
            // Inclined ellipses solved in camera space, in world units.
            float r=j?4.645f:4.495f;
            V p={sinf(a)*r,(j?.141f:.7482f)*cosf(a),
                 (j?4.714f:4.7186f)*cosf(a+(j?.029f:-.2224f))};
            V v=rz(p,j?-.257f:.52305f)+X*.012f+Y*(j?.164f:-.2788f);
            if(j)v=Z*8.6f+(v-Z*8.6f)*1.223f;
            return v;
        };
        auto &g=q.g;
        Surface mat=j?ICE:FIRE;
        V rgb=j?q.s.second.xyz:q.s.accent.xyz;
        float a=1.127f+(j?1:-1)*t*1.423f;
        float light=(j?.126f:.444f)*power;
        size_t first=g.v.size();
        g.tube(378,6,[&](float u){return path(u*tau);},j?.00471f:.0075f,mat,vc(light));
        for(size_t i=first;i<g.v.size();i++){
            float z=g.v[i].p.z;
            if(j)g.v[i].c*=.036f+.964f*fade(-.72f,2.74f,z);
        }
        g.tube(169,7,[&](float u){return path(a-u*(j?1:-1)*1.127f);},j?.0066f:.0091f,mat,vc(.257f*power),0,.013f);
        V head=path(a);
        g.sphere(head,.043f+.015f*active,LAMP,(rgb+.073f)*12.f,24,15);
        q.speck(head-q.s.aim.xyz*.092f,.658f,rgb*1.33f,1);
        q.speck(head-q.s.aim.xyz*.092f,.206f,rgb*4.81f,0);
        for(int i=0;i<79;i++){
            float d=fract(rnd(i+367)-t*.417f);
            V p=path(a-d*(j?1:-1)*.913f)+ball(i+227)*(.091f*d);
            q.speck(p,.007f+.021f*rnd(27+i),rgb*(1-d)*1.86f);
        }
    }
}
inline void reliquary(Shot&q,float scale,float hostAngle,float time,float spread,float open){
    auto&g=q.g;
    q.s.world.w=6;
    q.s.water={0,hostAngle,scale,spread};
    crystalBundle(g,scale,hostAngle,time,spread);
    mercury(g,scale,hostAngle,time,spread,open);
    saxifrage(g,scale,hostAngle,time,spread);
}
// When the same object rises from the flood its transform is independent
// of wave amplitude, reflection strength and the live water plane.
inline void floodedColumn(Shot&q,float height,float scale,float yaw,float phase,float gap,float twist,float gain){
    q.s.relic={height,yaw,scale,gain};
    size_t start=q.g.v.size();
    crystalBundle(q.g,scale,yaw,phase,gap);
    mercury(q.g,scale,yaw,phase,gap,twist);
    saxifrage(q.g,scale,yaw,phase,gap);
    for(size_t i=start;i<q.g.v.size();i++)q.g.v[i].p.y+=height;
}
inline void closeChamber(Shot&q,float seconds,bool stair=false){
    auto&s=q.s;
    float slide=(q.b-118.f)/6.f,near=1.f-powf(fabsf(slide),3.f);
    float t=seconds;
    // The first foreground lamp grazes the spire. Pick it up again in
    // the return arc as the lens crosses its plane and pulls away.
    float cam=.494f*slide-.086f*sq(max(.0f,slide))-.936f*powf(max(0.f,slide),3.f);
    float distance=8.6f+1.037f*sq(min(slide,0.f))-1.074f*slide+.801f*sq(slide);
    float height=-.146f*slide-.674f*powf(slide,3.f)+.14f*sinf(3.91f*slide);
    float pre=-.825f*motion::arch(slide,-.996f,-.602f,-.009f);
    float post=-.814f*motion::arch(slide,.022f,.46f,.983f);
    cam+=.057f*pre-.076f*post;
    height-=.291f*pre+.387f*post;distance+=.421f*pre-.461f*post;
    float vfov=29.314f-.812f*slide,bank=.098f*slide+.086f*pre-.139f*post;
    if(stair){
        // The wide camera is running at 3x local time as it arrives.
        // Interpolate in score time to avoid a step, then a tiny reversal,
        // on the close camera. Keep the centre of the pass untouched.
        float b=4.f*(slide+1.f);
        constexpr float edge=1.592f;
        if(b<edge){
            float v=sat(b/edge),z=1.f-v;
            float tail=(16.f-13.44f)/(16.18f-13.44f);
            float speed=18.f*tail*(1.f-tail)/(16.18f-13.44f);
            float push=smooth(tail);
            auto bridge=[=](float a,float p,float c,float d){
                return lerp(a,c,smooth(v))+edge*v*z*(z*p-v*d);
            };
            bank=bridge(.129f-.223f*push,-.223f*speed,-.098f*.602f-.086f*.825f,.098f*.25f);
            vfov=bridge(26.21f+3.11f*push,3.11f*speed,29.314f+.812f*.602f,-.812f*.25f);
        }
        float exit=motion::gate(6.08f,8.f,b);
        vfov=lerp(vfov,30.18f,exit);
        bank=lerp(bank,.107f,motion::gate(6.77f,8.f,b));
    }
    q.camera(circle(cam)*distance+Y*height,Y*(.09f*sinf(t*1.77f)),vfov,bank);
    float turn=-.362f*slide;
    s.fog={.005,.0046,.005,.0031};
    s.air={.111f,.71f,.017f,1.09f};
    s.sun=pack(norm(V{-.416f,.849f,.254f}),1.43f);
    s.sunRGB={1,.966,.903,.831};
    s.lens={10.26f,29,.092f,.0032f};
    s.aim.w=.82f+.043f*q.kick;
    s.world.x=2.03f;
    s.look={.067f,.0067f,.83f,0};
    s.accent={1,.041f,.12f,1};
    s.second={.364f,.494f,.861f,1};
    s.center.w=.317f;
    s.shape.w=.371f*t;
    s.edits.w=.54f+.46f*near;
    s.world.y=1;

    // Two planes of out-of-focus organ lamps supply the moving foreground.
    organStop(q.g,V{-1.108f,1.712f,3.917f},.248f,1.447f,2.576f,.073f,0);
    // Slits, black collars and the slender bridge above the near lamp.
    V left=V{-1.108f,1.712f,3.917f}+ry(Z,.073f)*.118f,T=ry(X,.073f),F=ry(Z,.073f);
    for(int j=0;j<3;j++){
        float dx=j==0?-.171f:j==1?-.067f:.216f;
        float thick=j==0?.016f:j==1?.009f:.062f;
        q.g.box(left+T*dx,T*thick,Y*1.451f,F*.013f,FLUTE,vc(.153f),j==0?-2.f:2.f);
    }
    q.g.box(V{-1.581f,.908f,4.579f},X*.291f,Y*.024f,Z*.072f,FLUTE,vc(.187),3);
    q.g.box(V{-.847f,1.77f,3.989f},X*.077f,Y*1.519f,Z*.069f,FLUTE,vc(.047),1);
    q.g.box(V{-1.067f,.195f,3.933f},X*.23f,Y*.057f,Z*.121f,FLUTE,vc(.017),-1);
    organStop(q.g,V{-1.398f,.56f,4.367f},.109f,1.028f,.49f,-.037f,1);
    organStop(q.g,V{-1.384f,-1.281f,4.372f},.098f,.776f,.41f,.076f,1);
    q.g.box({-1.448f,-.079f,4.431f},X*.011f,Y*1.91f,Z*.013f,FLUTE,vc(.025f),-1);
    q.g.box({-1.461f,-.499f,4.441f},X*.038f,Y*.044f,Z*.011f,FLUTE,vc(.027f),-1);
    q.g.box({-1.275f,1.646f,4.013f},X*.008f,Y*1.243f,Z*.031f,FLUTE,vc(.014f),-1);
    q.g.box({-.831f,1.771f,4.023f},X*.027f,Y*1.513f,Z*.023f,FLUTE,vc(.014f),-1);
    organStop(q.g,V{4.079f,1.632f,-.242f},.123f,1.873f,.331f,.279f,2);
    organStop(q.g,V{6.171f,-1.36f,2.847f},.147f,1.67f,1.76f,-.3f,2);
    organStop(q.g,V{-6.79f,1.73f,-2.21f},.086f,3.479f,1.413f);
    q.g.rod(V{-2.37f,5.291f,-1.47f},V{-.331f,-.27f,-1.51f},.0052f,FLUTE,vc(.671),6,2);
    reliquary(q,1,turn,t,.0f,.024f*q.kick);
    orbitLights(q,t,1.f+.07f*q.kick,q.impact);
    floatDust(q,417,6.36f,.0157f,.947f,4481);
    for(int j=0;j<45;j++){
        int id=33*j+63;
        float a=signedR(id+1)*1.31f+t*.181f;
        V p=circle(a)*(.67f+.91f*rnd(id+11))+Y*(1.321f*signedR(id));
        p+=ball(id+6)*sinf(2.34f*t+id)*.051f;
        float r=.002f+.023f*sq(rnd(id+5));
        V u=norm(ball(id+2)),v=norm(cross(u,ball(id+49)));
        V d=rotate3(v,u,t*.64f+id);
        q.g.box(p,u*r,d*r*.63f,cross(u,d)*r*.63f,RHODIUM,pale*.806f,13);
    }
    s.fx.y=.088f*expf((112.f-q.b)*4.f);
    s.fx.x=(slide>0?.429f:.26f)*sq(sq(slide));
}
