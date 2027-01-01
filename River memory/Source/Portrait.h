#pragma once
// Fixed portrait lenses for the sculpture's key views, independent of the edit.
// Access them in still mode at 220 to 235 seconds.
inline void study(Shot&q,int id){
    State&s=q.s;
    exterior(q,1,1.09f,1.027f);s.water.x=0;s.world.w=4;
    q.instance("cast");
    s.shadow=pack(V{.02f,-.41f,.086f},2.46f);
    s.sun=pack(norm(V{.92f,.487f,.168f}),2.316f);
    s.sunRGB=pack(V{1,.79,.731},.751f);
    s.look.x=.031f;s.look.y=.028f;s.look.z=.48f;s.fx.w=.042f;
    s.lens={4.96f,34,.143f,.00061f};
    if(id==0){
        q.camera(V{-.41f,.02f,5.21f},V{-.06f,-.021f,.39f},26.14f);
    }else if(id==1){
        q.camera(V{-2.23f,-3.63f,5.21f},V{-.272f,-1.097f,.23f},32.97f,-.267f);
        rack(q,V{0,-.16f,.774f},38);
    }else if(id==2){
        q.camera(V{3.96f,-2.28f,4.6f},V{-.03f,-.52f,.24f},35.41f,-.06f);
        rack(q,V{0,-.16f,.774f},14);
    }else if(id==3){
        q.camera(V{-.578f,.056f,1.79f},V{-.14f,-.211f,.79f},37.41f,-.016f);
    }else if(id==4){
        q.camera(V{-4.56f,-.95f,1.15f},V{-.071f,-.21f,.24f},31.41f);
    }else if(id==5){
        q.camera(V{-.73f,-3.8f,15.6f},V{-.01f,-3.51f,.43f},37.86f);
        s.shadow=pack(V{0,-3.71f,.561f},7.65f);
    }else if(id==6){
        q.camera(V{-9.5f,-8.3f,12.47f},V{-.09f,-4.61f,.61f},46.51f);
        s.shadow=pack(V{0,-4.71f,.561f},8.65f);
    }else if(id==7){
        q.camera(V{-.316f,-4.77f,6.41f},V{-.56f,-4.961f,3.42f},29.67f);
        s.shadow=pack(V{-.46f,-4.61f,3.31f},2.43f);
    }else if(id==8){
        q.camera(V{4.97f,-10.73f,29.4f},V{0,-8.043f,.9f},43.09f);
        s.shadow=pack(V{0,-7.3f,1.271f},11.78f);
    }else if(id>=12&&id<=15){
        // Inspection lenses matched to four field photographs. The crop is
        // square inside the film gate. Only the stone is drawn in these views.
        int j=id-12;
        float pan[]={.237f,.439f,.455f,-.664f},pitch[]={-.09f,-.096f,-.022f,-.245f};
        float gate[]={3.05f,3.05f,2.996f,3.538f},dist[]={34.f,26.31f,15.77f,19.43f};
        V center[]={{-.319f,-.196f,.38f},{-.365f,-.019f,.38f},{-.212f,-.149f,.443f},{-.79f,-.411f,.141f}};
        V light[]={{.402,1.147,.521},{-.121,1.72,.858},{.829,1.47,.751},{.246,1.512,.514}};
        V target=center[j];
        q.camera(target+(cosf(pitch[j])*circle(pan[j])+Y*sinf(pitch[j]))*dist[j],
                 target,2.f/rad*atanf(gate[j]*.5f/dist[j]),j==3?-.084f:0.f);
        s.lens={1.2f,0,.041f,.00012f};
        s.shadow=pack(V{-.29f,-.26f,.14f},2.22f);
        s.sun=pack(norm(light[j]),j==0?1.138f:(j==3?2.934f:1.56f));
        s.sunRGB=pack(V{1,.961,.846},.592f);s.aim.w=.829f;
        s.look.x=.006f;s.look.y=.007f;
        s.fog.w=0.f;s.world.w=1.f;s.air.z=0;
    }else{
        float a=(id-9)*.35f;
        q.camera(circle(a)*16.7f+Y*(-6.41f),V{.02f,-4.24f,.93f},46.4f);
        s.shadow=pack(V{0,-4.f,.8f},7.67f);
    }
}
