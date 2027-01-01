#pragma once
// The last vocal arrives four beats earlier than the first three.
// The falling metal coil and the iris close against the actual vocal cut.
inline void lastName(Shot&q,float x){
    State&s=q.s;float t=q.t;
    if(x<8){
        // The growl is a sequence of short rolls separated by half-beat
        // gaps. A different group of splinters docks on each roll.
        float m=drum::tempo(x,.664f),v=m*.125f;
        float cycle=max(0.f,x-.9375f)/1.5f;
        float group=floorf(cycle);
        float slot=fract(cycle)*1.5f;
        float buzz=fade(.968f,.836f,slot)*fade(.914f,1.11f,x);
        float shutter=peak(fract(slot*4.f),.289f,.217f);
        float seal=.12f*ease(v)+.88f*fade(.261f,7.641f,m);
        float w=drum::sweep(v,.484f);
        float turn=1.572f-2.947f*w;
        float dist=5.23f+6.19f*easeOut(v)-7.178f*sq(v);
        V aim=Y*(-.161f+.46f*ease(v));
        q.camera(circle(turn)*dist+Y*(-3.117f+5.772f*w),aim,
                 33.84f+5.66f*ease(v),-.811f-1.291f*w+.183f*sq(v)+1.132f*motion::gate(.711f,6.37f,m));
        plainStudio(q,1.47f*t,.031f);
        s.fog={.009,.014,.021,.039f};
        s.air={.116f,1,.04f,.737f};
        s.sun=pack(norm(V{.881f,.767f,.379f}),1.437f);
        s.sunRGB={1,.839,.713,.51};
        s.aim.w=.684f+.09f*q.kick;
        s.accent={1,.028,.121,1};
        s.second={.069,.476,1,1};
        s.lens={12.81f,31,.147f,.00274f};
        float yaw=2.67f*seal+v*.53f;
        // The metal draws back through the same watchcase. Rows of
        // teeth respond to the rolls before the singer interrupts.
        V hub=-Z*(1.67f+.716f*seal);
        score::pins(q,hub+Z*.34f,X,Y,2.77f,-.384f-.41f*yaw,gild,.953f);
        q.instance("bezel",trs(hub,1.13f,0,0,-.384f-.41f*yaw));
        q.instance("rose",trs(hub-Z*1.21f,5.667f,0,0,-t*.387f));
        q.instance("wheel",trs(hub-Z*.391f,1.1f,0,0,.37f*yaw));
        for(int j=0;j<6;j++){
            V p=upright(j*tau/6.f)*1.647f;
            q.instance("pinion",trs(hub+p-Z*.391f,.553f,0,0,-.74f*yaw+PI/24));
        }
        for(int j=0;j<2;j++){
            float th=(j?1.f:-1.f)*(.47f*(group+easeOut(slot))+.711f*v);
            secondHand(q,hub+Z*(.24f+.11f*j),X,Y,th,j?1.86f:2.34f,j,.77f+.74f*buzz);
        }
        floodedColumn(q,0,1.167f-.221f*seal,yaw,1.37f+2.661f*v,
                      1.317f*(1-seal),.61f*(1-seal)+.133f*buzz*shutter,.553f+.313f*sq(v));
        burst(q,ZERO,1.f-v,6.41f,391,.867f,1.36f,301,2);
        corona(q,ZERO,s.right.xyz,s.up.xyz,3.131f-1.321f*v,t*.43f,pale,.57f,true,1);
        traces(q,ZERO,3.247f-1.69f*v,t*4.81f,.88f,1.13f,.87f+v*.38f,t*1.41f);
        floatDust(q,734,4.61f,.028f,1.59f);
        s.look.z=1.541f;
        s.edits.x=.119f*q.impact+.461f*buzz*shutter+.31f*peak(x,6.716f,.184f);
        s.fx.x=.113f+.47f*powf(v,4)+.071f*buzz;
        s.fx.z=fade(7.91f,7.537f,x);
        s.lens.w+=.0037f*buzz;
        s.print.x=.34f*(int(group)%2?1.f:-1.f)*buzz;
        s.print.y=.317f+.217f*shutter;
        s.aim.w*=.617f+buzz*(.361f+.317f*shutter)+.27f*pulse(x,2.f);
        drum::pressure(q,x<.9375f?x:slot,x<.9375f?1.141f:.741f,int(group)%2?-1.f:1.f,.543f);
    }else if(x<11){
        float u=ramp(8,11,x);
        q.camera(V{0,0,9.81f},ZERO,31.29f);
        plainStudio(q,.13f,0);
        s.fog={.001,.001,.002,.017};
        s.air.x=.017f;
        s.fx.y=.781f+.146f*peak(u,.12f,.12f)+.084f*u;
        s.score={2,fade(.053f,.116f,u)*fade(.997f,.904f,u),
                 .719f-.191f*easeOut(u)+.17f*sq(fade(.784f,1.f,u)),.5f};
        s.edits.z=1;
        s.fx.z=fade(.0f,.041f,u)*fade(.996f,.939f,u);
        floatDust(q,674,4.1f,.026f,.29f);
    }else{
        // The snare interrupts the title with two eighths and a triplet run.
        const float starts[]={11.f,11.49f,11.97f,12.28f,12.61f,12.99f,13.31f,13.64f,13.99f,14.37f,14.69f,15.074f,15.498f};
        int k=0;while(k<12&&x>=starts[k+1])k++;
        float beat=x-starts[k],u=ramp(11,16,x);
        float stac=pulse(beat,9.1f),note=peak(beat,.081f,.089f);
        // Wind the camera only once. The indices and hands answer every
        // triplet while the frame continues its turn across the whole run.
        float spin=fade(11.56f,15.87f,x);
        float wind=drum::gather(u,.526f);
        q.camera(circle(-.939f+1.613f*wind)*(9.13f-5.47f*wind)+Y*(1.476f-2.811f*wind),
                 ZERO,36.1f+2.39f*spin,2.203f-1.063f*wind-1.863f*spin);
        plainStudio(q,t*2.07f,.241f);
        s.fog={.017,.011,.019,.019};
        float span=(k<12?starts[k+1]:16.f)-starts[k];
        float rot=(k+easeOut(beat/span))*PI/8+.224f*u;
        float scale=2.84f-2.771f*ease(u);
        q.instance("bezel",trs(Z*(-.86f-1.33f*u),.967f+.263f*u,0,0,-.41f*rot));
        starDial(q,ZERO,X,Y,scale,rot,t*3.61f,.23f+.39f*u,15,2);
        V tint=k%2?s.accent.xyz:s.second.xyz;
        corona(q,ZERO,X,Y,1.13f+1.16f*u,rot,tint,.78f+1.61f*note,true);
        // Short exposures around the dial preserve the trajectory into
        // the two hands of the eclipse.
        for(int j=0;j<2;j++){
            float turn=(j?-.853f:1.f)*rot;
            V D=upright(turn);
            float len=scale*(.77f+.54f*sq(u));
            V pt=Z*(.367f*scale)+D*len;
            q.g.rod(pt-D*len*.73f,pt,.013f,j?ICE:FIRE,vc(2.361f+.856f*note),5,0,.47f);
            seedLight(q,pt,.051f*(1.f-.714f*sq(u)),j?s.second.xyz:s.accent.xyz,3.71f+note*5.73f);
        }
        floatDust(q,533,8,.044f,1.67f);
        s.edits.x=.347f*stac+.31f*powf(u,6);
        s.lens.w=.0071f+.0061f*stac;
        s.fx.x=.19f+.14f*stac;
        s.aim.w=.749f+.334f*note;
        s.fx.z=(.61f+.39f*note)*fade(15.968f,15.496f,x);
        s.print.x=(k%2?1.f:-1.f)*.344f*note;
        s.print.y=.377f;
        drum::pressure(q,beat,.517f-.264f*u,k%2?1.f:-1.f,.21f);
    }
}
// The phrase gives each hammer a weight. Locate its start in the
// recorded track. A close high note can displace a visual subdivision,
// but it cannot consume the next hammer or retime the camera.
inline float chimeStroke(const Shot&q,int take,initializer_list<drum::Strike> line,float &power){
    float now=q.t*60,age=80.f;
    power=0;
    for(auto k:line){
        float b=656.f+16.f*take+k.at;
        float grid=92.f+b*3600.f/215.f;
        if(now-grid>29.f||now-grid< -3.f)continue;
        float when=grid,weight=0.f;
        for(const auto&e:score::notes){
            float delta=e.frame-grid;
            if(delta< -2.19f)continue;
            if(delta>2.19f)break;
            if(e.kind==0)continue;
            float v=(e.kind==2?3.f:(e.kind==1?2.f:1.f))-.28f*abs(delta);
            if(v>weight){weight=v;when=e.frame;}
        }
        // Start inside the chosen frame's exposure, with the highlight
        // crest just after contact. Never wait for a later integer beat.
        float d=now-when;
        if(d>=-.44f){
            float t=max(0.f,d+.44f)*215.f/3600.f;
            if(t<age){age=t;power=k.power;}
        }
    }
    return age;
}
inline void shatterHands(Shot&q,float x,int take){
    State&s=q.s;
    float m=drum::tempo(x,.73f),v=sat(m*.125f),t=q.t;
    float power,hit=chimeStroke(q,take,{{0,1.386f},{.75f,.77f},{1.5f,.914f},{2.125f,.487f},
                       {2.75f,.646f},{3.5f,.711f},{4,1.153f},{4.75f,.613f},{5.5f,.911f},
                       {6.25f,.653f},{6.75f,.531f},{7.25f,.743f},{8,.976f},{9,.741f},
                       {9.5f,.414f},{10.5f,.643f},{11,.736f},{12,.893f},{12.5f,.547f},
                       {13.5f,.717f},{14,.677f},{14.5f,.631f}},power);
    V h={0,3.479f,0};
    float phase=x<4?x:x-4;
    // The treble line is inside the bass instrument. The lens can
    // travel from one to the other without crossing a splice.
    float answer=fade(6.27f,8.83f,m),chime=metallicHit(x-8,0);
    float windup=fade(6.47f,8.611f,m);
    V spindle=h+Z*(.37f+.942f*windup);
    V axis=norm(V{-.297f*sinf(2.41f*(m-8)),1.f,-.086f*sinf(3.47f*(m-8))});
    V drop=spindle-axis*(1.626f*windup);
    float bloom=fade(10.683f,13.327f,m);
    V blossom=h+Z*(.343f+.634f*bloom);
    const auto accents=score::read(q);
    if(take==0){
        auto path=phrase::rail(phrase::Ruby,m,x,{
            {0,   {.381,3.643,.174,-.723},{0,0,0,45.68}},
            {1.66,{-.35,12.81,-2.86,.093},{0,-.24,0,41.41}},
            {3.8, {-.987,14.718,-.409,.64},{0,.017,0,41.65}},
            {5.41,{-.508,8.71,3.42,.036},{0,.217,.19,40.12}},
            {7.13,{.879,5.63,.684,-.746},{0,-.667,.617,41.19}},
            {8.66,{.751,2.493,-2.277,-.32},{0,-1.45,1.37,38.11}},
            {10.34,{-.457,2.04,-2.481,.611},{0,-1.591,1.34,36.35}},
            {12.36,{-1.127,3.139,-.461,1.169},{0,-1.59,1.34,33.21}},
            {14.12,{.141,3.421,-1.681,.309},{0,-1.59,1.34,31.77}},
            {16,   {1.173,4.791,-2.81,-.634},{0,-1.21,1.16,38.71}}
        });
        path.aim.xyz+=h;
        // Let the jewel swing within the shot instead of steering the lens.
        path.aim.xyz=lerp(path.aim.xyz,drop,answer*.178f);
        phrase::follow(q,path,true,h+Z*(answer*1.31f));
    }else{
        auto path=phrase::rail(phrase::Blue,m,x,{
            {0,    {1.113,6.976,.974,-.634},{.447,.19,.11,38.71}},
            {1.65, {.193,14.37,-1.894,-1.156},{.337,.376,.07,40.36}},
            {3.63, {-.947,16.89,-2.451,-.41},{0,.379,0,41.41}},
            {5.42, {-.713,10.141,5.841,.061},{0,.197,0,41.43}},
            {7.43, {.731,6.518,1.319,1.037},{0,.073,.09,38.51}},
            {9.64, {-.164,4.397,-.871,.104},{0,0,.214,36.65}},
            {11.27,{-.891,3.071,.481,-.613},{0,0,.671,37.38}},
            {12.84,{.143,2.717,.517,.146},{0,0,1.079,38.62}},
            {14.3, {.536,3.468,-.374,.547},{0,0,1.091,36.67}},
            {15.44,{-.378,5.561,-1.521,.047},{0,0,.872,38.61}},
            {16,   {-.496,6.317,-1.913,-.082},{0,0,.79,39.316}}
        });
        path.aim.xyz+=h;
        phrase::follow(q,path,true,h+Z*(answer*.716f));
    }
    obsidian(q,take==0?.17f:.84f,1);
    s.aim.w=(take?.706f:.761f)+.084f*q.kick;
    s.fog=take==0?V4{.031,.004,.013,.024f}:V4{.003,.011,.031,.031f};
    s.air.z=.49f;
    s.edits.w=.037f;
    s.center=pack(h,.63f);
    score::pins(q,h+Z*.191f,X,Y,2.692f,.73f*t,take?iceWhite:gild,.97f);
    if(take==0){
        q.instance("bezel",trs(h-Z*.413f,1,0,0,.73f*t));
        float erupt=.92f*peak(phase,.461f,.54f)+.394f*peak(phase,1.69f,.314f);
        V red={1,.079,.026},hot={1,.331,.073};
        blackSun(q,h-Z*.217f,X,Y,1.71f,t*2.13f,.431f+.37f*ease(v)+.179f*erupt,red,40);
        prominences(q,h-Z*.146f,X,Y,1.725f,1.041f*m,lerp(red,hot,erupt),.811f+.781f*erupt);
        for(int j=0;j<2;j++){
            float wind=.936f*m+.091f*score::torsion(q)+.053f*accents.turn+.017f*accents.advance+.631f*easeOut(x*.66f)+1.043f*easeOut((x-4)*.77f);
            float angle=j?.879f-wind:-.463f+wind;
            float len=j?2.813f:2.126f;
            V center=h+Z*(.081f+.119f*j);
            secondHand(q,center,X,Y,angle,len,j,1.23f+.34f*erupt+.63f*accents.accent);
            float light=accents.accent*(1.f-answer);
            if(light>.021f)seedLight(q,center+upright(angle)*len,.089f*light,j?iceWhite:hot,6.61f*light);
            // As the hands sweep through each other their light leaves
            // two fine counter-rotating, slightly frayed after-images.
            for(int i=0;i<7;i++){
                float sign=j?1.f:-1.f;
                float reach=1.616f+.616f*rnd(61+i);
                auto trajectory=[&](float u){
                    float a=angle+sign*(u*reach+.11f*u*sinf(6.f*u+i*3.46f));
                    float r=len*(1.f+u*(.091f+.116f*cosf(7.716f*u+i*.62f+t)));
                    return center+upright(a)*r+Z*(.353f*u*cosf(4.79f*u+i+.776f*t));
                };
                q.g.tube(95,4,trajectory,(.0097f+.0047f*light),j?ICE:FIRE,vc(1.67f+.37f*erupt+.87f*light),0,.018f);
            }
        }
        q.instance("broken",trs(ZERO,1.68f,t*.116f));
        wavesOfGlass(q,3.59f,.671f,t*3.81f,t*.179f,q.kick*.34f+erupt*.931f,.061f,157);
        burst(q,h,v*.89f,8.63f,562,.89f,2.31f,210);
        s.lens.x=5.34f+13.76f*answer;
        if(windup>.002f){
            // The pendant pays out from the actual pivot of the hands.
            V dir=norm(cross(axis,Z)),n=cross(dir,axis);
            q.g.rod(h+Z*.137f,spindle,.073f,BRASS,gild,16);
            q.g.sphere(spindle,.114f,BRASS,gild,20,10);
            pearStone(q,drop,axis,Z,.574f*windup,t,iceWhite,true);
            for(int j=0;j<16;j++){
                V p=spindle-axis*((j+.5f)*.061f*windup);
                q.g.ring(p,axis*(.041f*windup),(j%2?dir:n)*(.022f*windup),
                         .0059f*windup,BRASS,gild,16,5);
            }
            corona(q,drop,ry(X,t*1.91f),Y,.89f*windup,t,iceWhite,.49f*windup,true);
            for(int j=0;j<2;j++){
                float theta=t*6.21f+j*PI;
                auto line=[&](float w){
                    float a=theta-w*3.14f;
                    return drop+(circle(a)*.631f+Y*(.27f*sinf(3.71f*t-1.31f*w+j*PI)))*windup;
                };
                seedLight(q,line(0),.017f*windup,j?pale:warmWhite,5.74f+chime);
                q.g.tube(78,5,line,.0071f*windup,j?ICE:FIRE,vc(4.611f),0,.041f);
            }
        }
        s.sun=lerp(s.sun,pack(norm(V{.39,.811,.234}),2.71f),answer);
        s.sunRGB=lerp(s.sunRGB,V4{1,.43,.293,.29},answer);
    }else{
        // The brass meridians draw in as the dial splits.
        if(x>5.f)q.instance("rose",trs(h-Z*3.63f,3.51f*fade(5.f,8.17f,x)+.003f,0,0,-t*.631f));
        q.instance("lanterns",trs(Y*3.69f,1.61f,-.041f));
        q.instance("halls",trs(Y*3.4f,1.22f,.141f));
        float close=fade(3.97f,7.976f,x);
        float free=fade(8.61f,4.13f,x);
        if(free>.007f)observatory::instrument(q,h-Z*.136f,(1.232f+.126f*close)*free,48.f+m,
                                      .88f-.67f*close,1.17f*free,true);
        drum::splinters(q,h,X,Y,x,6.17f,416,1.17f,77,gild,pale);
        drum::splinters(q,h,X,Y,x-4,4.23f,241,.877f,11,iceWhite,pale);
        prominences(q,h,X,Y,1.981f-.29f*close,-1.373f*m,V{.043,.367,1},.741f+.371f*peak(phase,.431f,.611f));
        s.sun=pack(norm(V{.37f,.81f,.191f}),2.3f+.141f*accents.bass);
        s.sunRGB={.183,.614,1,.459};
        s.lens.z=.148f;
        // One jewel becomes the heart of the blossom. Allow a clear
        // silhouette between the blue stone and the next gold flower.
        if(x>4.13f){
            float spark=fade(4.13f,7.09f,m);
            burst(q,h,spark,6.41f,314,.73f,1.137f,89,2);
        }
        traces(q,h,3.16f+1.26f*v,t*3.674f,.49f,.78f,.887f,t);
        float open=fade(6.61f,8.617f,m);
        if(open>.003f){
            starDial(q,h-Z*.266f,X,Y,(1.52f+.31f*bloom)*open,-1.24f*t,t*1.91f,
                     .41f+.321f*open+.13f*chime+.109f*bloom,14,1);
        }
        if(bloom>.001f){
            wildRose(q,blossom,X,Y,1.041f*bloom,fade(10.971f,13.643f,m),-.67f*t,312);
            corona(q,blossom,X,Y,1.141f*bloom,t,gild,bloom,false);
            float u=ramp(10,16,m);
            for(int j=0;j<2;j++){
                float f=j?-1.f:1.f;
                auto arc=[&](float t){
                    float a=(u*7.73f-1.717f*t)*f+PI*j+.37f;
                    return blossom+(upright(a)*(1.27f-.831f*sq(u)+.131f*t)+Z*(.52f+.274f*sinf(a*2.41f)))*bloom;
                };
                seedLight(q,arc(0),.017f*bloom,j?s.second.xyz:s.accent.xyz,5.131f);
                q.g.tube(81,5,arc,.0067f*bloom,j?ICE:FIRE,vc(2.871f),0,.046f);
            }
        }
        s.sun=lerp(s.sun,pack(norm(V{.29,.41,.76}),1.73f),answer);
        s.sunRGB=lerp(s.sunRGB,V4{1,.67,.33,.36},answer);
        s.shadow=pack(blossom,1.471f);
        s.lens.x+=4.f*answer;
    }
    V warmth=take?iceWhite:V{1.f,.28f,.051f};
    drum::splinters(q,h+Z*.58f,X,Y,phase,4.381f,739,1.71f,41+int(x/4)+19*take,warmth,gild);
    drum::splinters(q,h+Z*.21f,X,Y,phase-1.5f,3.371f,196,1.24f,313+take,warmth,pale);
    s.fx.x=.054f*q.bar+.083f*accents.bass+.119f*pulse(x,3.173f);
    s.fx.y=.089f*pulse(phase,8.17f);
    s.edits.x=.148f*max(q.bar,q.impact)+.436f*peak(phase,3.611f,.124f);
    s.edits.y=.146f+.113f*accents.accent;
    glassRain(q,h,11,take?361:534,.81f,1.41f,.836f,563);
    s.print.x=(take?-1.f:1.f)*(.444f*peak(phase,.151f,.351f)+.246f*peak(phase,1.667f,.23f));
    s.print.y=.47f*peak(phase,.057f,.101f);
    s.print.w=.126f;
    if(x<4)drum::pickup(q,4-x,.719f);
    if(x>7)drum::pickup(q,8-x,.557f);
    s.fx.z=fade(15.957f,15.337f,x);
    s.edits.x+=.34f*chime+.29f*peak(x,12.07f,.174f);
    s.fx.x+=.146f*chime;
    s.fx.y+=.031f*chime;
    s.aim.w*=1.f+.074f*answer+.071f*chime;
    s.print.y+=.31f*peak(x,11.84f,.214f)+.61f*fade(14.79f,15.481f,x);
    drum::pressure(q,hit,power,take?-1.f:1.f,phase<.8f?1.247f:.81f-.397f*answer);
}
#include "Farewell.h"
inline void finalDrop(Shot&q){
    float x=q.b-656;
    if(x<16)shatterHands(q,x,0);
    else if(x<32)shatterHands(q,x-16,1);
    else if(x<48)farewell::suspended(q,x-32);
    else if(x<64)fallingHours(q,x-56);
    else landing(q,x-64);
}
