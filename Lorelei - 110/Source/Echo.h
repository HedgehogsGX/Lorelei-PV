#pragma once
namespace echo {
// The etched steps sit in front of the pillar at the bottom of the frame.
// Only a single turn is present in the upper half of the chamber.
inline void spiralFlight(Shot&q,float alpha,float radius,float pitch,float brightness){
    auto&g=q.g;
    for(int j=-87;j<=88;j++){
        float theta=j*(tau/82.f),a=alpha-theta;
        V n=circle(a),side=cross(Y,n);
        V center=n*radius+Y*(theta*pitch/tau-.14f);
        V x=side*(radius*.0271f),y=Y*.033f,z=n*.641f;
        float e=brightness*(.78f+.18f*sinf(float(j)*.36f));
        g.bevel(center,x,y,z,.014f,ENAMEL,vc(e),BRASS,vc(.135f));
        g.box(center+y*.973f,x*.911f,y*.064f,z*.972f,LAMP,V{1,.981,.967}*(e*1.22f));
        g.box(center-x*1.01f,x*.019f,y*.647f,z*.997f,VOIDMETAL,vc(.073f));
    }
}
inline void hanging(Shot&q,float power){
    q.instance("halls",trs(ZERO,1,-.12f));
    auto rod=[&](V p,float w,float h){
        q.g.rod(p-Y*h,p+Y*h,w,LAMP,vc(3.2f*power),14);
        q.g.rod(p+Y*h,p+Y*28,.0066f,VOIDMETAL,vc(.074f),5);
        for(float k:{-1.f,1.f}){
            V edge=p+Y*h*k;
            q.g.rod(edge-Y*.04f,edge+Y*.04f,w*1.18f,BLACKGLASS,vc(.16f),14);
            q.g.rod(edge-Y*.007f,edge+Y*.007f,w*1.23f,MIRROR,vc(.782f),14);
        }
    };
    for(auto p:{V{-14.77f,.21f,-9.f},V{-10.92f,3.11f,1.04f},V{-9.18f,1.73f,-2.08f},V{-.57f,-5.96f,-8.71f},V{-7.9f,-4.61f,8.4f},V{11.46f,-.26f,1.34f},V{8.24f,-4.17f,7.16f},V{6.84f,3.67f,6.39f},V{2.78f,5.21f,-3.12f},V{-.31f,6.72f,-8.64f},V{12.4f,.877f,-10.6f},V{14.67f,8.08f,-4.01f},V{-4.54f,5.68f,-8.4f}}){
        rod(p,.069f,2.13f+.68f*sinf(p.x));
    }
    // The pipe is deliberately close to the lens. Its base clips the upper right.
    rod(V{3.59f,3.21f,11.48f},.11f,2.91f);
}
inline void rings(Shot&q,float k,float yaw,bool leave){
    for(int j=0;j<2;++j){
        float t=k*BeatSeconds;
        float u=(t+.164f)*.579f;
        float band=j?-.215f*cosf(u-.28f):.412f*sinf(1.69f-u);
        float tilt=j?-.248f*sinf(u-.06f):.417f*sinf(u-.26f);
        float rad=j?5.64f:4.97f;
        float raise=0;
        if(leave){
            float g=fade(1.5f,10.41f,k);
            band=j?-.39f+.53f*g:.258f-.62f*g;
            tilt=j?.34f-.3f*g:.27f+.47f*g;
            rad=(j?5.81f:4.56f)+.4f*g;raise=j?.96f:.18f;
        }
        float offset=j?.17f:PI+.76f;
        float phase=offset+(j?-1.f:1.f)*t*1.371f;
        auto point=[&](float a){return ry(rz(rx(circle(a)*rad,tilt),band),yaw)+Y*raise;};
        auto material=j?ICE:FIRE;
        float energy=j?1.27f:1.29f;
        V tone=j?V{.53,.678,1}:V{1,.318,.341};
        q.g.tube(360,6,[&](float v){return point(phase+v*tau);},.0109f,material,vc(energy));
        q.g.tube(128,5,[&](float v){return point(phase+(j?1:-1)*v*1.96f);},.0183f,material,vc(.49f*energy),0,.12f);
        V p=point(phase);
        q.g.sphere(p,.027f,LAMP,tone*5.87f,12,7);
        q.speck(p-q.s.aim.xyz*.092f,.42f,tone*.81f);
    }
}
}
