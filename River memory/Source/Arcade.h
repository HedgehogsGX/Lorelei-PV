#pragma once
// A single vaulted bay. The same voussoirs and carved piers also build the
// open, circular court that surmounts the river in the last movement.
inline void daylightArch(Mesh&g){
    const V alabaster={.863f,.866f,.937f},bronze={.86f,.812f,.684f};
    const float rise=6.34f,span=5.134f;
    for(float sign:{1.f,-1.f}){
        V P=X*(span*sign);
        g.rod(P-Y*1.54f,P+Y*rise,.503f,IVORY,alabaster,30);
        for(int j=0;j<19;j++){
            V d=circle(j*tau/19);
            V p=P+d*.502f;
            g.rod(p+Y*.711f,p+Y*(rise-.801f),.042f,j%5==0?BRASS:IVORY,j%5==0?bronze:alabaster,7);
        }
        for(int j=0;j<6;j++){
            float w=(j==3||j==0)?.676f:.594f;
            V c=P+Y*(.19f+.11f*j);
            g.rod(c-Y*.089f,c+Y*.063f,w,j%3?IVORY:BRASS,bone,28);
            c=P+Y*(rise-.109f*j);
            g.rod(c-Y*.08f,c+Y*.109f,w*(1.23f-.063f*j),j%3?IVORY:BRASS,bone,28);
        }
        g.bevel(P+Y*(rise-.032f),X*.789f,Y*.121f,Z*.778f,.064f,IVORY,bone,BRASS,bronze);
        g.bevel(P-Y*.282f,X*.781f,Y*.431f,Z*.774f,.071f,IVORY,bone,BRASS,gild);
        for(float f:{1.f,-1.f}){
            V d=P+Z*(f*.604f);
            g.rod(d+Y*2.17f,d+Y*4.36f,.0237f,LAMP,gild*3.46f,8);
            g.crystal(d+Y*1.91f,X*.084f,Y*.293f,Z*.087f,BRASS,gild,0,6);
            g.crystal(d+Y*4.61f,X*.084f,Y*.291f,Z*.087f,BRASS,gild,0,6);
        }
    }
    V O=Y*rise;
    for(int j=0;j<43;j++){
        float angle=PI*(j+.5f)/43;
        V d=upright(angle),U=cross(d,Z);
        float half=j==21?.861f:(.49f+.086f*sq(sinf(3.f*angle)));
        V p=O+d*span;
        g.bevel(p,U*.188f,d*half,Z*.497f,.019f,IVORY,j==21?bone:alabaster,BRASS,bronze*.65f);
        if(j%3==0)g.rod(p+Z*.509f-d*.32f,p+Z*.511f+d*.31f,.0091f,BRASS,bronze,4);
        if(j%6==3){
            V o=p+d*.93f;
            g.crystal(o,U*.071f,d*.419f,Z*.113f,BRASS,gild,min(31,j),7);
            g.sphere(o-d*.22f,.128f,PEARL,bone,14,10);
        }
    }
    for(float f:{-1.f,1.f}){
        for(float r:{4.63f,4.71f,5.611f,5.716f}){
            g.ring(O+Z*(.501f*f),X*r,Y*r,r<5?.046f:.063f,BRASS,gild,92,7,0,PI);
        }
        g.ring(O+Z*(.493f*f),X*4.514f,Y*4.514f,.029f,LAMP,gild*2.14f,90,7,0,PI);
        V P=O+Y*span+Z*(f*.647f);
        g.ring(P,X*.495f,Y*.491f,.078f,BRASS,gild,64,8);
        g.ellipsoid(P,X*.261f,Y*.461f,Z*.191f,RUBY,V{.016,.346,.416},21,12);
        for(int j=0;j<23;j++){
            V p=P+upright(j*tau/23)*.507f+Z*.088f*f;
            g.sphere(p,.033f,PEARL,ONE,7,5);
        }
    }
    // Suspended filigree in the two spandrels.
    for(float dir:{1.f,-1.f}){
        for(int j=0;j<6;j++){
            float a=.497f+.146f*j;
            V p=O+upright(a)*V{4.56f*dir,4.56f,0};
            V end=p-Y*(.653f+.371f*sinf(2.31f*j));
            g.rod(p,end,.009f,BRASS,bronze,6);
            g.crystal(end,X*.077f,Y*.267f,Z*.077f,SKYGLASS,iceWhite,j,6);
        }
    }
}
inline void promontory(Mesh&g){
    // A circular pool with a sunken, stepped rim and gold inlay.
    for(int j=0;j<8;j++){
        float r=3.18f+.169f*j;
        V p=Y*(.51f-.086f*j);
        g.rod(p-Y*.117f,p,r,j%3?IVORY:PEARL,bone,160);
        g.ring(p,X*r,Z*r,.0317f,BRASS,gild,164,7);
        g.patch(168,2,[&](float u,float v){
            return p+circle(u*tau)*(r-v*.186f);
        },IVORY,bone);
    }
    for(int j=0;j<72;j++){
        V D=circle(j*tau/72),T=cross(Y,D);
        g.box(D*3.51f+Y*.363f,T*.101f,Y*.012f,D*.23f,BRASS,gild*.74f);
    }
}
inline void aerialLight(Shot&q,float noon,float wave,float gilded=0,bool wet=true){
    State&s=q.s;
    exterior(q,noon,2.94f-.371f*gilded,.741f);
    s.sun=pack(norm(V{-.541f,.771f,.357f}),1.83f);
    s.sunRGB=pack(lerp(V{1,.904,.811},warmWhite,.79f*gilded),.482f);
    s.world.z=.68f;
    s.center.w=.179f;
    s.lens={8.7f,33,.131f,.0018f};
    s.fog=pack(lerp(V{.258,.343,.614},V{.487,.236,.169},gilded),.024f);
    s.air={.12f,1,.34f,.891f};
    s.look={-.334f+.23f*gilded,.0026f,1.29f,0};
    s.water={wet?1.f:0.f,0,.35f+.36f*wave,1};
    s.accent={1,.037,.108,1.108f};s.second={.042,.32,1,1};
    s.edits.w=.198f;
}
inline void rotunda(Shot&q,float radius,float angle,int count,int missing,float lower=0){
    float scale=radius*tanf(PI/count)/5.134f;
    for(int j=0;j<count;j++){
        int dist=min(j,count-j);
        if(dist<missing)continue;
        float phi=j*tau/count+angle;
        q.instance("arch",trs(circle(phi)*radius+Y*lower,scale,phi));
    }
}
inline void flag(Shot&q,V root,V across,V down,float wind,V color,float phase){
    V n=norm(cross(across,down));
    auto cloth=[&](float x,float y){
        float u=x-.5f;
        float a=phase+wind*3.4f-4.3f*y+.43f*cosf(y*11.f+wind);
        float f=.484f*sinf(a+u*5.7f)+.197f*sinf(a*1.7f-u*12.1f);
        float flutter=.058f*sinf(u*19.6f+1.34f*a)+.014f*cosf(u*44.7f-y*5.1f+phase);
        float cut=.091f*fabsf(x-.5f)*2+.019f*sq(sinf(x*14.f+phase));
        float r=y*(1.f-cut*powf(y,7.f));
        return root+across*(u+.343f*y*y*sinf(a*.71f))+down*r+n*(f*y*y+.287f*y+.031f+flutter);
    };
    q.g.patch(21,33,cloth,SILK,color);
    for(float x:{.027f,.064f,.936f,.973f}){
        q.g.tube(33,4,[&](float u){return cloth(x,u);},.0064f,BRASS,gild);
    }
    q.g.rod(root-across*.56f,root+across*.56f,.031f,BRASS,gild,7);
    q.g.tube(64,5,[&](float u){return cloth(u,.98f);},.0091f,BRASS,gild);
}
// A crag of broken slate with staggered faults and overhanging ferns.
inline void schist(Mesh&g){
    // Only the natural rocks break the surface at the base of the monument.
    for(int j=0;j<206;j++){
        int k=71*j+414;
        V d=circle(2.399963f*j);
        float l=sqrtf(j/205.f);
        float r=l*(3.817f+.41f*signedR(k+2));
        V bottom=V{0,-6.94f,-.47f}+d*r;
        float top=4.2f-l*2.77f+.53f*signedR(k+6)+.51f*cosf(3*atan2f(d.z,d.x)+.172f*j);
        V drift=d*(-.669f*l-.13f)+X*(-.419f+.44f*signedR(k+7));
        float radius=.317f+.393f*(1-l)+.28f*rnd(k+4);
        if(j>155)top-=.561f;
        V scale=V{1.12f,1,.67f};
        float pitch=.21f+.34f*signedR(k+8);
        V color=V{.631f,.748f,.946f}*(.54f+.39f*rnd(k+3));
        int n=5+j%4;
        auto p=[&](int s,int b){
            int i=s%n;
            float v=b==4?1.f:(b*.23f+.094f*signedR(k+13*b));
            float a=i*tau/n+.12f*signedR(k+35+i)+j*.128f;
            V E=circle(a);
            float wear=1.f+.174f*signedR(k+21*b+i*171)-.157f*v;
            float y=top*v+v*(.143f*signedR(k+i*3+b*97)+pitch*E.x);
            return bottom+Y*y+drift*v+E*radius*wear*scale;
        };
        auto triangle=[&](V a,V b,V c,float light){
            V N=norm(cross(b-a,c-a));
            int start=g.v.size();
            for(V h:{a,b,c})g.vert(h,N,color*light,CLIFF,{0,0},.28f+.72f*fade(-5.93f,-3.26f,h.y));
            g.tri(start,start+1,start+2);
        };
        for(int i=0;i<n;i++){
            for(int h=0;h<4;h++){
                V a=p(i,h),b=p(i+1,h),c=p(i+1,h+1),d=p(i,h+1);
                float gain=.75f+.26f*rnd(j*97+i*4+h);
                triangle(a,b,c,gain);triangle(a,c,d,gain*.94f);
            }
            triangle(p(i,4),p(i+1,4),bottom+Y*top+drift,1.27f);
        }
        if(j%4==2&&l>.45f){
            V anchor=p(0,4);
            for(int i=0;i<18;i++){
                int seed=j*418+i*37;
                V ray=circle(rnd(seed)*tau),side=cross(Y,ray);
                float len=.073f+.374f*rnd(seed+1);
                g.patch(2,4,[&](float w,float v){
                    return anchor+len*(ray*v+Y*(.7f*v-1.21f*v*v)+side*((w-.5f)*.42f*sinf(PI*v)));
                },LEAF,lerp(V{.019,.072,.016},V{.318,.378,.037},rnd(seed+2)));
            }
        }
    }
    for(int j=0;j<48;j++){
        int k=j*51+137;V d=circle(j*2.39996f);
        V p=d*(3.41f+2.17f*rnd(k))+V{0,-6.25f,-.419f};
        float r=.21f+.68f*sq(rnd(k+2));
        rockface(g,j+79,p,V{r,.211f+.53f*r,r*.67f},13,9,.23f,DARKROCK,V{.631,.81,1});
    }
}
