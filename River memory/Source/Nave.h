#pragma once
// The second setting extends the lights and the floating stair into a flooded nave.
// All distances are metric. +Z faces the viewer and Y is up.
const V warmWhite={1,.863,.64},iceWhite={.563,.804,1};
inline void ribs(Mesh&g){
    // One repeating vaulted bay. The six offset ribs meet over the middle aisle.
    for(float sign:{1.f,-1.f}){
        V p=X*(sign*6.57f);
        for(int j=0;j<8;j++){
            float angle=j*PI/4;
            V n=circle(angle),v=cross(Y,n),a=p+.328f*n;
            g.rod(a-Y*.77f,a+Y*7.16f,.152f,VOIDMETAL,vc(.58),9);
            g.rod(a+.152f*n-Y*.052f,a+.152f*n+Y*7.22f,.011f,BRASS,gild*.67f,6);
            for(float b:{.51f,6.94f,7.18f})g.rod(a+Y*(b-.038f),a+Y*(b+.039f),.201f,BRASS,gild*.67f,9);
        }
        for(int j=0;j<4;j++){
            float h=.062f+j*.119f;
            g.bevel(p+Y*h,X*(.73f-.064f*j),Y*.07f,Z*(.73f-.064f*j),.019f,BLACKGLASS,vc(.47),BRASS,vc(.51));
        }
        for(int n=-1;n<=1;n++)for(int trim=0;trim<3;trim++){
            auto arch=[=](float t){
                float a=t*1.33f;
                return p+V{-sign*(1-cosf(a))*8.66f,7.1f+sinf(a)*8.49f,3.36f*n*t}+Z*((trim-1)*.139f);
            };
            g.tube(46,8,arch,trim==1?.168f:.069f,trim==1?VOIDMETAL:BRASS,vc(.43f));
            if(trim==1)g.tube(46,5,[=](float u){return arch(u)-V{sign*.112f,.121f,0};},.014f,LAMP,warmWhite*.87f);
        }
        for(int t=0;t<2;t++){
            V a=p+X*sign*(.37f+.48f*t);
            g.tube(45,8,[=](float u){return a+V{0,7.0f+sinf(PI*u)*4.42f,u*6.72f};},.143f,BRASS,gild*.353f);
            g.tube(45,7,[=](float u){return a+V{-.13f*sign,6.97f+sinf(PI*u)*4.42f,u*6.72f};},.023f,LAMP,iceWhite*.74f);
        }
        // Slender organ pipes within each side aisle.
        for(int j=0;j<19;j++){
            float f=(j+.5f)/19.f,r=.112f,h=9.61f+3.76f*(.53f+.47f*cosf(f*6*PI));
            V x=p+V{sign*(2.78f+1.32f*sinf(f*PI)),0,f*6.72f};
            g.rod(x-Y*.39f,x+Y*h,r,BLACKGLASS,vc(.72),10);
            g.rod(x-X*sign*r+Y*.4f,x-X*sign*r+Y*(h-.036f),.026f,MIRROR,gild*.75f,6);
            g.rod(x+Y*(h-.18f),x+Y*h,r*1.21f,BRASS,gild*.51f,9);
            if(j%3==1)g.rod(x-X*sign*r*1.42f+Y*(.5f+2*rnd(j)),x-X*sign*r*1.42f+Y*(h-3.74f*rnd(j+26)),.047f,LAMP,lerp(warmWhite,iceWhite,rnd(j+97))*3.04f,9);
        }
        // The hanging lantern in each vault has two thin ceramic end caps.
        V pos=p+V{-sign*1.39f,4.21f,3.36f};
        g.rod(pos+Y*.56f,pos+Y*8.7f,.024f,BRASS,gild,6);
        g.rod(pos-Y*1.47f,pos+Y*1.47f,.063f,LAMP,warmWhite*5.f,10);
        for(float a:{1.f,-1.f})g.crystal(pos+Y*(1.53f*a),X*.155f,Y*.38f,Z*.155f,BRASS,gild*.61f,0,6);
    }
}
inline void aisle(Mesh&g){
    for(int j=0;j<14;j++){
        float z=j*.48f;
        for(float k:{-1.f,1.f}){
            V a=V{k*(3.51f+sin(z*1.06f)*.31f),.047f,z};
            g.bevel(a,X*.71f,Y*.031f,Z*.198f,.017f,VOIDMETAL,vc(.463f),BRASS,vc(.49f));
            g.box(a-X*k*.62f+Y*.033f,X*.014f,Y*.004f,Z*.164f,LAMP,warmWhite*1.27f);
        }
    }
}
inline void roseFrame(Mesh&g){
    // Double rings of tracery, cusps and glass cinquefoils.
    for(int j=0;j<4;j++)g.ring(Z*(j*.042f),X*(1-j*.068f),Y*(1-j*.068f),.011f+.012f*(j%2),j%2?VOIDMETAL:BRASS,gild*.84f,192,9);
    for(int j=0;j<24;j++){
        V n=upright(tau*j/24),T=cross(Z,n);
        V p=n*.9f;
        g.rod(n*.78f,n*1.08f,.0071f,BRASS,gild*.87f,7);
        for(int k=0;k<2;k++){
            V a=k?T:-T;
            g.tube(32,6,[&](float u){return Z*.05f+n*(.34f+u*.494f)+a*(.089f*sinf(u*PI));},.0084f,k==0?BRASS:BLACKGLASS,gild);
        }
        if(j%2==0){
            g.ring(n*.724f+Z*.048f,n*.043f,T*.041f,.005f,LAMP,warmWhite*.92f,22);
            g.crystal(p+Z*.106f,T*.017f,n*.115f,Z*.031f,GEM,warmWhite,j*.4f,5);
        }
        g.rod(n*.346f,n*.181f,.0081f,BRASS,gild*.79f,6);
        g.rod(n*.344f+Z*.012f,n*.181f+Z*.012f,.0028f,LAMP,warmWhite,4);
    }
    for(float r:{.188f,.326f,.356f})g.ring(Z*.012f,X*r,Y*r,.007f,BRASS,ONE,110);
}
inline bool naveAsset(const string& k,Mesh&g){
    if(k=="rib")ribs(g);
    else if(k=="aisle")aisle(g);
    else if(k=="rose")roseFrame(g);
    else return false;
    return true;
}
inline void nave(Shot&q,float z0,float sun,float current,float flood=1,int count=8,bool platform=true){
    State& s=q.s;
    for(int k=0;k<count;k++){
        V origin={0,0,z0-6.72f*k};q.instance("rib",trs(origin));
        if(platform)q.instance("aisle",trs(origin));
    }
    s.shape={.87f,2.68f,sun,q.t*.51f};
    s.water={flood,-.078f,.42f+current*.25f,.87f};
    s.look={-.46f+.76f*sun,.001f,1.23f,0};
    s.aim.w=.739f+.071f*q.impact;
    s.sun=pack(norm(V{-1.29f,1.8f,-.79f}),1.7f+sun*1.3f);
    s.sunRGB=pack(lerp(iceWhite,warmWhite,sun),.57f);
    s.air={.18f,1,current,.74f+.13f*q.kick};
    s.fog=pack(lerp(V{.011f,.019f,.045f},V{.221f,.276f,.43f},sun),.038f);
    s.center={0,3,0,1};
    s.lens={9,29,.168f,.0029f};s.edits.y=.19f;
    s.world.x=.48f;
}
inline void starDial(Shot&q,V O,V a,V y,float size,float theta,float phase,float open,int blades,int tone=0,const aperture::Reply*sound=nullptr){
    // Slotted facets within the rose rotate about radial hinges.
    Mesh&g=q.g;V front=norm(cross(a,y));
    V A=a*cosf(theta)+y*sinf(theta),B=y*cosf(theta)-a*sinf(theta);
    q.instance("rose",matrix4(size*A,size*B,size*front,O));
    for(int j=0;j<blades;j++){
        float angle=j*tau/blades+theta*.41f;
        V u=a*cosf(angle)+y*sinf(angle),v=y*cosf(angle)-a*sinf(angle);
        float off=phase+.55f*sinf(angle*4+1.5f*phase)+.77f*(j%2);
        float ring=sound?sound->bend[j%8]:0,edge=sound?sound->edge[j%8]:0;
        float f=1.-open+.067f*ring,spread=.69f+.071f*sinf(phase*3+angle*6)-.123f*(j%2);
        V axis=norm(u*(.91f-.47f*f)+front*(f*1.29f+.122f*sinf(off*2)));
        V N=cross(axis,v);
        float tilt=.42f*sinf(off+angle*3)+f*PI*.43f+ring*(j%2?-.173f:.173f);
        V span=v*cosf(tilt)+N*sinf(tilt);
        V normal=cross(axis,span);
        V o=O+(.119f*u+front*.167f)*size;
        auto blade=[&](float x,float t){
            float envelope=powf(abs(sinf(t*PI))+.000001f,.746f);
            float r=(x*2-1);
            float w=(.82f+.71f*t)*1.34f/blades;
            float swell=.062f*sinf(PI*t)+.04f*r*r*envelope;
            return o+size*(axis*(t*spread)+span*((w*r+.025f)*envelope)+normal*(swell+.032f*sinf(t*tau+off)*r));
        };
        V tint=tone==1?V{1,.851,.633}:lerp(pale,ONE,rnd(j+17));
        Surface mat=tone==2?BLACKGLASS:((j%2==0)?SILVER:(tone==1?BRASS:OPAL));
        g.patch(5,28,blade,mat,tint*(.84f+.27f*edge),true,j);
        g.tube(24,4,[&](float t){return blade(.48,t)+size*normal*.003f;},.0028f*size,BRASS,gild*.78f);
        g.tube(24,5,[&](float t){return blade(.994f,t);},.0035f*size,(j%2==0)?FIRE:ICE,vc(.96f+q.p*1.74f+edge*4.11f));
        if(j%2==0)g.crystal(blade(.49f,.986f),span*.019f*size,axis*.076f*size,normal*.031f*size,PRISM,tint,j,5);
    }
    g.sphere(O+front*.152f*size,.127f*size,LIQUID,ONE,48,28);
    for(int j=0;j<2;j++){
        float phi=phase*(j==0?1.f:-1.3f);
        V ra=A*cosf(phi)+front*sinf(phi);
        V rb=rotate3(B,ra,.6f*j+.11f);
        g.ring(O+front*.21f*size,ra*.205f*size,rb*.205f*size,.0091f*size,BRASS,gild);
    }
    seedLight(q,O+front*(.302f*size),size*.035f,lerp(pale,ONE,.43f),2.71f+1.8f*q.kick);
}
inline void burst(Shot&q,V center,float time,float radius,int count,float size,float glow,int seed=0,int hue=0){
    // Deterministic ballistic fragments. Radiating streams cool and curve down under gravity.
    auto &g=q.g;
    float u=sat(time);
    for(int j=0;j<count;j++){
        int id=j*19+seed*1087+49;
        float d=rnd(id),phi=tau*rnd(id+5);
        float t=sat((u-rnd(id+4)*.132f)*1.071f);
        V axis=norm(ball(id+6)*V{1.f,.79f,.637f});
        float speed=(.13f+.93f*d)*radius;
        V pos=center+axis*speed*(t*(1.8f-.80f*t))+Y*(radius*(.12f*t-.41f*t*t)*rnd(id+9));
        float r=(.0034f+.104f*powf(rnd(id+12),4))*size*(.05f+.95f*fade(0,.113,t));
        V b=rotate3(axis,ball(id+2),phi+t*signedR(id+8)*8),a=norm(cross(b,ball(id+7))),n=cross(a,b);
        if(j%5!=0){
            g.crystal(pos,a*r,b*r*(1.93f+2.51f*rnd(id+4)),n*r*.522f,j%7==0?BRASS:(j%3?PRISM:MIRROR),lerp(pale,gild,rnd(id+3)),j*.24f,4);
        }
        V col=hue==1?gild:(hue==2?iceWhite:lerp(q.s.accent.xyz,q.s.second.xyz,(rnd(id+12)>.5f?1.f:0.f)));
        if(j%4==0)q.speck(pos,(r+.034f)*1.29f,col*glow*(1.-t),1);
        if(glow>.2f&&j%14==0)g.rod(pos-axis*radius*.04f*(1.f-t),pos,.0041f*size,LAMP,col*glow*2.9f,4,0,.03f);
    }
}
inline void current(Shot&q,V point,float turn,float loops,float width,float distance,float y,float glow,float start=0){
    // Each light leaves a tapered history sampled along its three-dimensional flight.
    auto&g=q.g;
    for(int j=0;j<2;j++){
        float side=j?1:-1;V tint=j?q.s.second.xyz:q.s.accent.xyz;
        auto path=[&](float u){
            float phi=turn-u*loops*tau+PI*j;
            V v=V{cosf(phi)*width,sinf(phi)*y,distance*u};
            v.x+=.59f*sinf(u*5.f+turn*.18f);
            v.y+=.41f*cosf(u*5.f+turn*.31f);
            return point+v;
        };
        V p=path(start);float size=.071f;
        for(int k=0;k<7;k++){
            float f=k==0?0:.064f+.34f*rnd(k+83);
            auto strand=[&](float v){
                float u=start+(1-start)*v;
                float phi=tau*k/7+u*6.81f+turn*.39;
                return path(u)+f*upright(phi)*(1-expf(-9.1f*v));
            };
            g.tube(126,5,strand,k==0?.031f:.007f,j?ICE:FIRE,vc((k==0?3.96f:1.28f)*glow),0,.09f);
        }
        seedLight(q,p,size,tint,8.1f*glow);
        for(int i=0;i<211;i++){
            float v=fract(rnd(i*83+34)+q.t*.324f);
            V x=path(start+(1-start)*v)+ball(i*7+913)*(.061f+.72f*v);
            q.speck(x,.043f+.014f*signedR(i+641),tint*glow*(.17f+4.f*sq(1.f-v)));
        }
    }
}
