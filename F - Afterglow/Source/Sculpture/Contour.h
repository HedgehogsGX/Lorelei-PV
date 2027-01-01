#pragma once
// Lay a line of relief on the front of the slab. The widths are measured
// transversely on the carving. A negative depth is a channel.
struct Mark {float x,y,w;};
void detail(Grid& g,initializer_list<Mark> knots,float amount,float zmin=-1.5f){
    vector<V> c;
    for(auto p:knots)c.push_back(V{p.x,p.y,p.w});
    V lo=all(100),hi=-lo;
    for(auto p:c){lo=simd_min(lo,p-all(p.z*2));hi=simd_max(hi,p+all(p.z*2));}
    int ia=g.x.index(lo.x),ib=g.x.index(hi.x),ja=g.y.index(lo.y),jb=g.y.index(hi.y);
    int n=ib-ia;
    vector<float>val(n*(jb-ja),2.f),depth(n*(jb-ja),0.f);
    for(int m=0;m<c.size()-1;m++){
        auto at=[&](float u){return spline(c[max(m-1,0)],c[m],c[m+1],c[min(int(c.size())-1,m+2)],u);};
        for(int j=0;j<7;j++){
            V p=at(j/7.f),q=at((j+1)/7.f);
            float r=max(p.z,q.z)*1.39f;
            int x0=max(ia,g.x.index(min(p.x,q.x)-r)),x1=min(ib,g.x.index(max(p.x,q.x)+r));
            int y0=max(ja,g.y.index(min(p.y,q.y)-r)),y1=min(jb,g.y.index(max(p.y,q.y)+r));
            V u=q-p;float w=1.f/max(1.e-9f,sq(u.x)+sq(u.y));
            for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
                V a=V{g.x[x],g.y[y],0}-p;
                float t=sat((a.x*u.x+a.y*u.y)*w);a-=u*t;
                float D=sqrtf(sq(a.x)+sq(a.y))/max(.001f,-a.z);
                int idx=(y-ja)*n+x-ia;
                if(D<val[idx]){
                    val[idx]=D;
                    float u=m+(j+t)/7.f;
                    float tip=sm(0.f,.97f,u)*sm(float(c.size()-1),float(c.size())-1.952f,u);
                    depth[idx]=.089f+.911f*tip;
                }
            }
        }
    }
    for(int j=ja;j<jb;j++)for(int i=ia;i<ib;i++){
        float r=val[(j-ja)*n+i-ia];if(r>=1.351f)continue;
        float rough=fb(V{g.x[i]*5.3f,g.y[j]*4.6f,15.f});
        float dz=amount*sm(1.35f,0,r)*(.917f+rough*.661f);
        if(g.y[j]>-1.91f)dz*=depth[(j-ja)*n+i-ia];
        int k0=g.z.index(zmin);
        int k=g.nz-1;float *p=g.d.data()+g.plane*j+i;
        for(;k>k0&&p[k*g.nx]>0;k--);
        if(k<=k0)continue;
        float z=g.z[k];
        // Advect the distance field in the depth direction. This keeps the
        // engraved channel shallow even at large grazing angles.
        int start=g.z.index(z-.552f),end=g.z.index(z+.451f);
        for(int step=0;step<end-start;step++){
            int u=dz>0?end-step-1:start+step;
            float actual=g.z[u]-dz*sm(.437f,.109f,fabsf(g.z[u]-z));
            int v=g.z.index(actual);
            if(v<1||v>=g.nz)continue;
            p[u*g.nx]=mix2(p[(v-1)*g.nx],p[v*g.nx],(actual-g.z[v-1])/(g.z[v]-g.z[v-1]));
        }
    }
}
void parting(Grid& g){
    // Narrow incisions follow the changing radius of the locks. Each
    // channel loses depth as it runs into a much wider weathered fold.
    detail(g,{{.016,.51,.007},{.024,.612,.027},{.084,.845,.041},{.126,1.024,.034},{.139,1.125,.024}},-.073f);
    detail(g,{{.009,.544,.011},{-.116,.387,.021},{-.246,.291,.031},{-.341,.158,.031},
      {-.435,.119,.042},{-.547,-.07,.031},{-.475,-.323,.037},{-.494,-.523,.062},
      {-.628,-.814,.039}},-.041f);
    detail(g,{{.012,.521,.008},{.102,.336,.021},{.268,.231,.028},{.367,.171,.032},
      {.437,.009,.051},{.482,-.238,.065},{.439,-.612,.065},{.491,-.927,.061},
      {.603,-1.159,.044}},-.052f);
    // The wisps across the forehead are shorter than the locks behind.
    for(int j=0;j<4;j++){
        float a=j*.039f;
        detail(g,{{.002f+a*.17f,.521f+a,.009},{.045f+a*.34f,.39f+a,.014},
          {.131f+a*.49f,.274f+a,.016},{.249f+a*.542f,.224f+a*.83f,.015},{.328f+.331f*a,.224f+a*.666f,.006}},
          -.014f-.0021f*sinf(j*3.5f));
    }
    // Deep alternating ridges on the near temple differ in width and pitch.
    for(int j=0;j<6;j++){
        float a=j*.091f, w=.029f+.004f*sinf(j*1.46f), s=.051f*sinf(j*3.98f);
        float v=1.f-.126f*j;
        detail(g,{{.022f+a*.258f,.653f+a*.693f,.014},
          {.157f+a*.379f,.525f+a*.821f+s,w},
          {.331f+a*.456f,.455f+a*.667f-s*.46f,w*1.404f},
          {.42f+a*.529f,.316f+a*.56f+s,w*1.244f},
          {.493f+a*.657f,.133f+a*.64f,w*1.263f},
          {.589f+a*.625f,.026f+a*.613f+s*.279f,w*1.473f},
          {.539f+a*.637f,-.291f+a*.31f+s,.046f*v},
          {.582f+a*.557f,-.5f+a*.059f,.051f*v},
          {.538f+a*.591f,-.788f+s*.47f,.034f*v},
          {.732f+a*.539f,-1.198f+a*.674f,.018f}},-.039f+.011f*cosf(j*3.43f));
    }
    for(int j=0;j<5;j++){
        float t=.083f*j+.014f*sinf(3.78f*j);
        detail(g,{{.014f+.168f*t,.611f+.823f*t,.01},{-.103f-.421f*t,.47f+.961f*t,.026},
          {-.263f-.714f*t,.373f+.83f*t,.024},{-.383f-.769f*t,.239f+.77f*t,.036},
          {-.528f-.777f*t,.17f+.606f*t,.031},{-.715f-.784f*t,.096f+.403f*t,.016}},-.033f-.008f*sinf(1.79f*j));
    }
    // Broken ridges on the exposed left-hand curl.
    for(int j=0;j<3;j++){
        float t=.119f*j;
        detail(g,{{-.465f,.314f+t,.019},{-.811f,.229f+t,.047},
           {-1.045f,.093f+t,.059},{-1.353f,-.101f+t,.052},
           {-1.615f,-.094f+t*.81f,.061},{-1.796f,-.154f+t*.83f,.041}},-.051f);
    }
    for(int j=0;j<7;j++){
        float h=.19f*j+.032f*sinf(4.21f*j);
        float t=.17f*j+.051f*sinf(3.78f*j);
        float f=sm(0,1.2f,h), d=.82f+.23f*sinf(1.39f*j);
        detail(g,{{-.435f-.141f*(1.f-f),.246f-h,.021},{-.682f,.116f-h-.151f*f,.043f*d},
                  {-.891f,-.168f-t,.069f*d},{-1.159f,-.317f-t*.836f,.065f*d},
                  {-1.387f,-.331f-t*.697f+.048f*sinf(1.65f*j),.061f*d},
                  {-1.622f-.069f*f,-.329f-t*.761f-.053f*sinf(j*1.684f),.054f*d},
                  {-1.821f,-.577f-t*.651f,.019}},-.047f-.009f*cosf(1.31f*j));
    }
}
