#pragma once
void wear(Model&m,float amount=1.f){
    m.normals();
    parallel((m.p.size()+255)/256,[&](int b){
        for(int i=b*256;i<(b+1)*256&&i<m.p.size();i++){
            V p=m.p[i],n=m.n[i];
            float a=fabsf(p.x);
            float skin=sm(.57f,.334f,a)*sm(-.712f,-.628f,p.y)*sm(.52f,.35f,p.y)*sm(.438f,.61f,p.z);
            float lids=sm(.40f,.325f,a)*sm(.132f,.063f,p.y)*sm(-.111f,-.045f,p.y)*sm(.5f,.64f,p.z);
            float fine=max(.968f*lids,sm(.227f,.138f,a)*sm(-.554f,-.465f,p.y)*sm(.149f,.024f,p.y));
            float neck=sm(.47f,.314f,a)*sm(-.50f,-.699f,p.y)*sm(-1.66f,-1.27f,p.y)*sm(.24f,.407f,p.z);
            float hand=sm(1.335f,.91f,a)*sm(2.31f,2.91f,p.z)*sm(-6.07f,-5.57f,p.y)*sm(-4.11f,-4.48f,p.y);
            float scale=mix2(1.f,3.1f,sm(-2.31f,-9.f,p.y))*(1.f-.42f*hand);
            float block=sm(-6.29f,-9.61f,p.y)+.6f*sm(2.01f,3.11f,a);
            float chip=sm(-.27f,.51f,fb(p*2.41f+V{2.7,.37,.361}));
            float rough=(1.f-.884f*skin)*(1.f-.91f*fine)*(1.f-.571f*hand)*(1.f-.92f*neck);
            float rise=(.309f+chip*1.119f)*rough*(.0238f*fb(p*(9.82f/scale))+.021f*fb(p*(2.137f/scale))+.0106f*fb(p*(23.61f/scale)));
            rise+=.051f*block*fb(p*V{1.6,3.46,1.82});
            rise-=rough*.017f*sq(sm(.21f,.81f,-fb(p*13.6f)));
            // Broad mottled pits concentrate on the windward cheek, brow and hand.
            float erosion=sm(-6.6f,-5.61f,p.y)*(.157f+.197f*sm(-3.8f,-1.f,p.y))*(1.f-.89f*fine)*(1.f-.62f*skin);
            erosion+=.093f*sm(.08f,.36f,p.x)*sm(.012f,-.137f,p.y)*sm(-.68f,-.42f,p.y)*skin;
            float field=fb(p*6.2f+V{41.73,6.12,4.71})+.33f*fb(p*12.41f);
            float scatter=fb(p*42.13f+V{.07,2.61,1.831});
            rise+=.0261f*sm(-.12f,.54f,field)*erosion*(scatter-.29f);
            rise-=.0248f*sm(.064f,.431f,field)*sm(.14f,.48f,-scatter)*erosion;
            p+=n*amount*scale*rise*(1.f-.28f*sm(-1.44f,-.806f,p.y));
            // In profile the skull turns inward behind the ear. A much
            // slimmer line of hair hangs past the exposed neck on this side.
            float curtain=sm(.369f,.912f,p.x)*sm(-1.803f,-.784f,p.y);
            p.x-=curtain*(.119f+.086f*sm(.44f,-.2f,p.z)+.14f*sm(.21f,-.694f,p.y));
            float fringe=sm(.051f,.322f,p.y)*sm(.956f,.41f,p.y)*sm(.564f,.271f,a);
            p.y+=.137f*fringe*(.5f+.51f*sm(.41f,.04f,a));
            p.z-=.031f*fringe;
            float lock=sm(.321f,.59f,p.x)*sm(1.635f,1.019f,p.x)*sm(-1.87f,-1.023f,p.y);
            p.x+=lock*.096f*sm(.108f,.46f,p.z);
            // Follow the skull in three dimensions, back from the temple,
            // then down in long shallow flutes behind the ear.
            float wind=sm(.358f,.66f,p.x)*sm(-1.97f,-.562f,p.y);
            float back=sm(.369f,-.51f,p.z)*sm(-2.207f,-.737f,p.y)*sm(-.32f,.56f,p.x);
            float ridge=p.z+.29f*p.x+.152f*sinf(2.31f*p.y+.543f*p.z)-.21f*p.y+.036f*sinf(11.f*p.y+3.f*p.z);
            float hair=.022f*sinf(34.f*ridge)+.009f*sinf(63.f*ridge+.93f)+.006f*sinf(88.f*ridge+.835f*p.y);
            p.x+=wind*hair;
            p.x-=back*.205f;
            p.z+=.213f*back-.037f*lock*sm(.53f,.17f,p.z);
            p.y+=.052f*wind*hair;
            p.z+=.019f*lock*sinf(27.f*p.x+5.f*p.y);
            float far=sm(-.741f,-1.623f,p.x)*sm(-1.971f,-1.217f,p.y);
            p.x+=far*(.023f*sinf(12.93f*p.y+.821f)+.019f*sinf(27.74f*p.y+.131f));
            p.y+=.166f*far;
            p.x-=.061f*far;
            p.x-=.053f*sm(.411f,.739f,p.x)*sm(.654f,1.091f,p.y);
            p.y-=.044f*sm(.618f,1.041f,p.y);
            p.y-=.027f*sm(.544f,.839f,p.y);
            float jaw=sm(.313f,.14f,a)*sm(-.448f,-.66f,p.y)*sm(-.847f,-.643f,p.y)*sm(.254f,.625f,p.z);
            p.y-=.021f*jaw;
            p.x-=.061f*p.x*jaw;
            p.z+=.023f*sm(-.41f,-.642f,p.y)*sm(-.836f,-.725f,p.y)*sm(.211f,.72f,p.z);
            p.z+=.075f*curtain;
            p.x+=.102f*sm(.456f,.141f,a)*sm(-.41f,-1.019f,p.y)*sm(-2.11f,-1.161f,p.y);
            p.z+=.088f*sm(.49f,.201f,a)*sm(-.54f,-.901f,p.y)*sm(-1.49f,-1.069f,p.y);
            // The shoulder drops away below the chin before the drapery begins.
            p.y-=.147f*sm(-.728f,-1.348f,p.y)*sm(-3.f,-1.61f,p.y);
            p.y-=.111f*sm(-.804f,-1.43f,p.y);
            p.z-=.117f*sm(-.777f,-1.417f,p.y)*sm(-4.683f,-2.617f,p.y);
            // A less symmetrical mass at the part and strong wind behind the right shoulder.
            p.z-=.246f*sm(-.74f,-1.59f,p.x)*sm(.061f,-.971f,p.y)*sm(-3.166f,-1.896f,p.y);
            p.z+=.128f*sm(-1.494f,-.95f,p.y)*sm(.71f,.21f,p.y)*sm(.289f,.583f,p.x)*sm(1.49f,.86f,p.x);
            p.z-=.089f*sm(-.796f,-1.181f,p.y)*sm(-2.686f,-1.637f,p.y)*sm(1.f,.59f,a);
            // Turn the face gently in the opposite direction to the wind.
            float w=sm(-1.331f,-.581f,p.y)*sm(1.56f,.61f,a);
            float canopy=sm(-.481f,-1.143f,p.x)*sm(-1.873f,-.371f,p.y);
            p.y-=.239f*canopy;
            p.z-=.142f*canopy;
            // Lift the inside of the near elbow and carry the arm across the lap.
            float nearArm=sm(-.56f,-1.01f,p.x)*sm(-2.23f,-1.41f,p.x)*sm(-4.93f,-3.28f,p.y)*sm(-1.124f,-2.11f,p.y)*sm(.04f,.479f,p.z);
            p.x+=.097f*nearArm;
            p.z+=.063f*nearArm;
            p.y-=.061f*nearArm;
            p.x+=.163f*sm(-1.06f,-1.66f,p.x)*sm(-3.041f,-1.431f,p.y)*sm(.37f,-.841f,p.y);
            // Preserve a flat bearing surface after weathering the plinth.
            p.y=max(p.y,-16.913f);
            V turned=ry(rx(rz(p,.019f),.237f),-.294f)+V{.167f,.054f,.012f};
            m.p[i]=mix2(p,turned,w);
        }
    });
    m.normals();
}
// Cosine-weighted visibility, rendered from a Fibonacci lattice. Near field is
// sampled separately to preserve the fine shadow in a 2 cm carved slit.
void bake(Model& m,int count){
    m.ao.assign(m.p.size(),1.f);
    if(count<1)return;
    int batches=min(4,count);
    vector<vector<float>> occlusion(batches,vector<float>(m.p.size(),0.f));
    vector<vector<float>> total(batches,vector<float>(m.p.size(),0.f));
    for(int band=0;band<2;band++){
        int S=band?(count>40?1200:620):(count>40?1552:750);
        V mid=band?V{0,-.074,.517}:V{0,-5.751f,.57f};
        float radius=band?1.97f:11.385f;
        vector<unsigned> vertices;
        vector<I> faces;
        vector<int> active(m.p.size(),0);
        for(int i=0;i<m.p.size();i++){
            if(len(m.p[i]-mid)<radius){
                active[i]=1;vertices.push_back(i);
            }
        }
        for(I f:m.faces)if(active[f.x]&&active[f.y]&&active[f.z])faces.push_back(f);
        parallel(batches,[&](int worker){
            vector<V> plane(m.p.size());
            vector<float> visibility(S*S);
            for(int k=worker;k<count;k+=batches){
                float a=k*2.39996323f,h=(k+.5f)*2.f/count-1,r=sqrtf(1-h*h);
                V l={r*cosf(a),h,r*sinf(a)},right=norm(simd_cross(Y,l)),up=simd_cross(l,right);
                fill(visibility.begin(),visibility.end(),-1.e5f);
                for(unsigned i:vertices){
                    V p=m.p[i]-mid;plane[i]=V{simd_dot(right,p),simd_dot(up,p),simd_dot(l,p)}*((S*.5f-3.f)/radius)+(float)S*.5f;
                }
                for(I f:faces){
                    V p=plane[f.x],q=plane[f.y],s=plane[f.z],u=q-p,v=s-p;
                    float det=u.x*v.y-u.y*v.x;
                    if(det<.0001f)continue;
                    V lo=simd_min(p,simd_min(q,s)),hi=simd_max(p,simd_max(q,s));
                    float inv=1.f/det;
                    for(int y=int(ceilf(lo.y));y<=int(hi.y);y++)for(int x=int(ceilf(lo.x));x<=int(hi.x);x++){
                        float t=((x-p.x)*v.y-(y-p.y)*v.x)*inv,w=((y-p.y)*u.x-(x-p.x)*u.y)*inv;
                        if(t>=0&&w>=0&&t+w<=1)visibility[y*S+x]=max(visibility[y*S+x],p.z+t*u.z+w*v.z);
                    }
                }
                for(unsigned i:vertices){
                    float w=simd_dot(l,m.n[i]);if(w<.001f)continue;
                    V v=plane[i];float depth=visibility[int(v.y+.5f)*S+int(v.x+.5f)]-v.z;
                    float bias=.416f+.619f/(w+.03f);
                    float hidden=sm(.57f*bias,1.16f*bias,depth);
                    float weight=band==0?1.f:2.8f*sm(1.74f,1.124f,len(m.p[i]-mid));
                    total[worker][i]+=w*weight;
                    occlusion[worker][i]+=w*weight*hidden;
                }
            }
        });
    }
    for(int i=0;i<m.p.size();i++){
        float w=0,h=0;
        for(int k=0;k<batches;k++){w+=total[k][i];h+=occlusion[k][i];}
        m.ao[i]=sat(1.f-h/max(.001f,w));
    }
    vector<float>amp(m.p.size()),num(m.p.size());
    for(I f:m.faces)for(int j=0;j<3;j++)num[f[j]]+=2.f;
    for(int u=0;u<3;u++){
        fill(amp.begin(),amp.end(),0.f);
        for(I f:m.faces)for(int j=0;j<3;j++)amp[f[j]]+=m.ao[f[(j+1)%3]]+m.ao[f[(j+2)%3]];
        for(int i=0;i<m.p.size();i++)m.ao[i]=.26f*m.ao[i]+.74f*amp[i]/max(1.f,num[i]);
    }
}
