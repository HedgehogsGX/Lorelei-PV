#pragma once
// The profile is specified at changes of plane, from under the chin to the crown.
// Each ring gives its altitude, half width, anterior and posterior extents.
V section(float y,const vector<B>& controls){
    size_t i=0;
    while(i+2<controls.size()&&y>controls[i+1].x)i++;
    auto a=controls[i?i-1:0],b=controls[i],c=controls[i+1],e=controls[min(i+2,controls.size()-1)];
    float dy=c.x-b.x,q=sat((y-b.x)/dy);
    V v=(c.yzw-a.yzw)*(dy/(c.x-a.x)),w=(e.yzw-b.yzw)*(dy/(e.x-b.x));
    return b.yzw+(c.yzw-b.yzw)*(q*q*(3.f-2.f*q))+v*q*sq(1.f-q)-w*q*q*(1.f-q);
}
float features(float x,float y){
    float a=fabsf(x),b=y-.006f*x-.0026f*sm(.04f,.22f,x);
    // Front plane of the brow rises into a single arch that continues
    // into the bridge. The undercut runs deepest near the inner canthus.
    float h=0;
    float r=(a-.207f)/.154f;
    float arch=.124f+.028f*r-.039f*sq(r)-.008f*r*sq(r);
    float tail=sm(1.178f,.61f,abs(r));
    h+=.04f*mound(a-.194f,b-.129f,.178f,.103f);
    h+=.018f*tail*bell((b-arch)/.057f);
    h-=.009f*tail*bell((b-arch+.034f)/.017f);
    h+=.015f*mound(x,b-.168f,.094f,.154f);
    h-=.128f*mound(a-.185f,b-.004f,.166f,.083f);
    h-=.029f*mound(a-.108f,b+.009f,.042f,.086f);
    h-=.017f*mound(a-.438f,b-.083f,.09f,.155f);

    // The eyes are carved in relief. Each has a full convex plane under
    // the arch and two distinct rims. The upper rim casts its own shadow.
    float t=(a-.198f)/.128f;
    float e=max(0.f,1.f-t*t);
    float corner=-.018f+.012f*t+.003f*sm(.08f,.31f,x);
    float archLid=corner+.04f*e*(1.f-.33f*t);
    float lowerLid=corner-.022f*e*(1.f+.34f*t);
    float inner=sm(-1.075f,-.64f,t), taper=inner*sm(1.28f,.761f,t);
    float mid=sm(1.065f,.486f,fabsf(t));
    h+=.057f*mound(a-.206f,b+.013f,.121f,.064f);
    h+=.015f*mound(a-.271f,b+.001f,.096f,.091f);
    h-=.018f*mid*bell((b-archLid-.037f)/.0139f);
    h+=.02f*taper*bell((b-archLid-.015f)/.019f);
    h-=.017f*taper*bell((b-archLid+.001f)/.0111f);
    h-=.017f*taper*bell((b-lowerLid)/.0097f);
    h+=.012f*taper*bell((b-lowerLid+.014f)/.021f);
    h+=.008f*mound(a-.204f,b+.079f,.112f,.052f);
    h-=.012f*mound(a-.093f,b+.035f,.019f,.036f);
    h-=.008f*mound(a-.326f,b+.006f,.032f,.019f);

    // The cheek catches a broader patch of light than the lid. One faint
    // change of plane runs diagonally in from the temple to the mouth.
    h+=.045f*mound(a-.258f,b+.171f,.171f,.168f);
    h+=.028f*mound(a-.197f,b+.201f,.131f,.161f);
    h+=.014f*mound(a-.24f,b+.313f,.106f,.161f);
    h-=.009f*mound(a-.207f+.452f*(b+.31f),b+.293f,.053f,.121f);
    float bridge=.047f+.064f*sm(-.082f,.164f,b)+.009f*sm(-.131f,-.214f,b);
    h+=.087f*bell(x/bridge)*sm(.124f,-.175f,b)*sm(-.265f,-.19f,b);
    h+=.012f*mound(x,b+.133f,.104f,.079f);
    h-=.008f*mound(a-.103f,b+.244f,.031f,.033f);
    h+=.018f*mound(x,b+.327f,.147f,.106f);
    h-=.006f*mound(x,b+.299f,.019f,.044f);
    h+=.005f*mound(a-.026f,b+.3f,.018f,.049f);
    h+=.011f*mound(x,b+.393f,.17f,.12f);

    // Neutral lip seam. The outer quarters fall almost imperceptibly
    // into small drilled corners; the lower lip is shorter than the upper.
    float u=a/.158f, v=min(1.f,u);
    float line=-.406f-.0036f*sq(v)+.005f*x+.0037f*bell((a-.052f)/.042f)-.001f*bell(a/.028f);
    float bow=line+.026f-.014f*sq(v)+.006f*bell((a-.04f)/.027f);
    float upper=sm(1.083f,.19f,u), lower=sm(.972f,.143f,u);
    h+=.029f*bell((b-bow)/(.012f+.016f*upper))*upper;
    h+=.006f*mound(a,b-line-.016f,.029f,.027f);
    h+=.031f*bell((b-line+.032f-.006f*v)/(.011f+.026f*lower))*lower;
    h-=.025f*bell((b-line)/(.0081f+.003f*lower))*sm(1.048f,.657f,u);
    h-=.015f*mound(a-.144f,b+.411f,.023f,.019f);
    h-=.018f*mound(a,b+.477f,.101f,.029f);
    h+=.022f*mound(a,b+.543f,.136f,.071f);
    return h*sm(.524f,.359f,a)*sm(-.69f,-.581f,b);
}
void visage(Grid& g){
    static const vector<B> rings={
      B{-.694,.011,.391,.378},B{-.681,.071,.532,.287},B{-.659,.126,.632,.221},
      B{-.622,.18,.714,.11},B{-.561,.248,.739,-.048},B{-.481,.318,.76,-.18},
      B{-.392,.378,.761,-.312},B{-.291,.424,.779,-.431},B{-.189,.46,.796,-.514},
      B{-.098,.486,.8,-.563},B{.01,.497,.801,-.598},B{.18,.517,.818,-.622},
      B{.306,.524,.824,-.61},B{.456,.519,.799,-.571},B{.624,.492,.745,-.477},
      B{.765,.422,.629,-.349},B{.889,.239,.417,-.148},B{.927,.01,.143,.13}};
    parallel(g.ny,[&](int j){
        float y=g.y[j];if(y<-.694f||y>.927f)return;
        V a=section(y,rings);
        int u0=g.x.index(-a.x-.125f),u1=g.x.index(a.x+.125f);
        for(int i=u0;i<u1;i++){
            float x=g.x[i],q=fabsf(x)/a.x,mid=(a.y+a.z)*.5f,rad=(a.y-a.z)*.5f;
            float relief=features(x,y);
            // Flatten the frontal planes very slightly, especially the cheek and jaw.
            float t=sm(.91f,.46f,y)*sm(-.79f,-.536f,y);
            float q2=q*q;
            float front=(.286f-.159f*sm(-.162f,-.474f,y))*t*q2*(1.f-min(q2,1.f));
            for(int k=g.z.index(-.73f);k<g.nz&&g.z[k]<1.27f;k++){
                float z=g.z[k];
                float d=(z-mid-sm(mid,mid+.24f,z)*relief)/rad;
                float value=(sqrtf(q2-sm(.09f,.583f,d)*front+d*d)-1.f)*min(a.x,rad);
                float &raw=g.d[i+g.nx*k+g.plane*j];
                raw=smin(raw,value,.043f);
            }
        }
    });
    // The bridge lengthens as it leaves the forehead, with a narrow
    // tip, two low wings and a shadowed underside just above the lips.
    g.stroke({{0,.076,.778,.04},{0,.005,.794,.039},{0,-.081,.831,.039},
         {0,-.149,.861,.042},{0,-.196,.883,.046},{0,-.222,.869,.044},{0,-.248,.836,.026}},
         .031f,V{.861,1,.973},false,8);
    for(float side:{-1.f,1.f}){
        g.ball(V{.054f*side,-.221f,.824f},V{.035,.03,.042},.033f,V{.31f,.23f*side,.117f*side});
        g.ball(V{side*.042f,-.252f,.851f},V{.014,.029,.022},.008f,V{-.34f,-.26f*side,.391f*side},true);
        g.stroke({{side*.274f,-.11f,.083f,.139f},{side*.199f,-.613f,.037f,.099f},{side*.115f,-1.37f,.38f,.088f}},.091f);
    }
    g.stroke({{0,-.12,.061,.402},{0,-.53,.074,.337},{.009,-.975,.18,.342},{.047,-1.24,.108,.403},{.021,-1.451,-.09,.64}},.139f,V{1,1,1.073});
}
void tresses(Grid& g){
    // The wind presses the right-hand mass of hair against the upper arm,
    // lifting the opposite locks into a broad S silhouette behind the shoulder.
    g.ball(V{-.015,.199,-.092},V{.723,.921,.854},.216f);
    g.stroke({{.088,.561,.213,.405},{.42,.345,.216,.291},{.59,-.11,.121,.214},
              {.621,-.64,.066,.224},{.83,-1.274,.011,.347},{1.32,-1.873,.02,.513},
              {1.646,-2.631,.034,.483},{1.934,-3.9,-.267,.569},{2.29,-5.25,-.838,.657}},
              .18f,V{1,1,1.51});
    g.stroke({{-.068,.684,.084,.37},{-.568,.416,.071,.361},{-.923,.103,-.104,.455},
              {-1.352,-.647,-.238,.526},{-1.16,-1.123,-.314,.579},{-1.866,-1.826,-.459,.541},
              {-2.05,-2.281,-.532,.627},{-1.663,-3.07,-.64,.49},{-1.705,-4.24,-.751,.648},
              {-1.89,-5.241,-.928,.703}},.23f,V{1,1,1.51});
    g.stroke({{-.08,.47,-.343,.467},{-.13,-.311,-.418,.742},{-.334,-1.056,-.541,.811},
              {-.072,-2.411,-.623,1.064},{-.077,-4.51,-.87,1.461}},.25f,V{1.318,1,.75});
    // Side part. Each crest is an individually tapered sweep. Their roots
    // overlap, leaving valleys in the same continuous carved surface.
    for(int j=0;j<5;j++){
        float f=j*.25f;
        g.stroke({{.049f+.057f*f,.596f+.359f*f,.714f-.475f*f,.073f+.047f*f},
          {-.129f-.061f*f,.449f+.39f*f,.691f-.237f*f,.119f},
          {-.394f-.079f*f,.347f+.326f*f,.573f-.162f*f,.127f+.021f*f},
          {-.508f-.259f*f,.093f+.436f*f,.469f-.237f*f,.13f},
          {-.545f-.542f*f,-.226f+.483f*f,.434f-.289f*f,.129f+.04f*f},
          {-.75f-.692f*f,-.57f+.33f*f,.342f-.191f*f,.16f},
          {-1.147f-.522f*f,-.83f+.261f*f,.296f-.289f*f,.171f},
          {-1.477f-.296f*f,-.719f-.024f*f,.16f-.201f*f,.123f}},.109f,V{1,1,1.156});
        g.stroke({{.036f+.128f*f,.58f+.332f*f,.713f-.379f*f,.072f},
          {.238f+.151f*f,.417f+.341f*f,.661f-.241f*f,.102f+.038f*f},
          {.422f+.189f*f,.26f+.218f*f,.567f-.28f*f,.118f},
          {.523f+.212f*f,-.04f+.105f*f,.423f-.259f*f,.112f},
          {.556f+.187f*f,-.438f,.394f-.319f*f,.111f},
          {.618f+.145f*f,-.889f,.417f-.359f*f,.13f},
          {.737f+.327f*f,-1.267f,.573f-.53f*f,.163f},
          {1.224f+.302f*f,-1.708f,.763f-.641f*f,.139f},
          {1.277f+.531f*f,-2.264f,.981f-.62f*f,.103f},
          {1.569f+.377f*f,-2.708f,.723f-.652f*f,.124f},
          {1.744f+.263f*f,-2.874f,.411f-.551f*f,.056f}},.051f);
    }
    // A broad, worn fold gathers the finer strands before curling outwards.
    g.stroke({{-.424,.583,.089,.21},{-.738,.359,.012,.317},{-1.105,.128,-.151,.354},
        {-1.293,-.416,-.16,.399},{-1.397,-.818,-.163,.481},{-1.341,-1.159,-.25,.454},
        {-1.613,-1.764,-.276,.441},{-1.869,-2.084,-.395,.426}},.201f,V{1,1,1.51});
    g.stroke({{-.957,.325,.052,.161},{-1.194,.048,.18,.156},{-1.29,-.318,.278,.183},
        {-1.34,-.754,.297,.189},{-1.287,-1.102,.238,.18},{-1.357,-1.421,.035,.117},
        {-1.49,-1.784,.039,.059}},.154f);
    // Lower locks start at the nape and turn over the far shoulder.
    for(int j=0;j<4;j++){
        float f=j/3.f;
        g.stroke({{-.355f,-.011f-.723f*f,.026f,.144f},
            {-.55f,-.282f-.644f*f,.261f,.149f},{-.969f,-.72f-.529f*f,.46f-.28f*f,.139f},
            {-1.271f,-.82f-.52f*f,.458f-.307f*f,.156f},
            {-1.562f,-.669f-.594f*f,.319f-.247f*f,.142f},
            {-1.743f,-.778f-.665f*f,.137f-.251f*f,.141f},
            {-1.624f,-1.172f-.47f*f,.031f-.267f*f,.143f},
            {-1.336f,-1.612f-.29f*f,-.238f,.101f}},.066f);
        g.stroke({{-1.345f,-1.311f,-.317f,.203f},{-1.731f,-1.499f,.041f,.163f},
            {-2.012f,-1.815f-.341f*f,.191f-.463f*f,.185f},
            {-2.141f,-2.143f-.561f*f,.239f-.462f*f,.191f},
            {-2.316f,-2.209f-.694f*f,.04f-.423f*f,.18f},
            {-2.437f,-2.119f-.66f*f,-.057f-.241f*f,.161f},{-2.39f,-1.961f-.623f*f,-.278f,.096f}},.061f);
    }
    // Gather the side locks into one broad turn of the stone behind the
    // shoulder. The upper ridge stays soft where it meets the finer hair.
    g.stroke({{-.55,.479,.036,.156},{-.889,.385,.026,.261},{-1.168,.173,.026,.238},
        {-1.343,-.384,.087,.321},{-1.384,-.755,.097,.354},{-1.391,-1.097,.046,.359},
        {-1.474,-1.398,-.061,.319},{-1.696,-1.633,-.028,.301},{-1.931,-1.814,-.036,.211}},
        .216f,V{1,1,1.47});
    g.stroke({{-1.111,.153,.216,.136},{-1.134,-.151,.282,.151},
        {-1.173,-.71,.367,.164},{-1.187,-.967,.317,.176},
        {-1.109,-1.293,.17,.143},{-.916,-1.411,.061,.09}},.181f);
    g.stroke({{-.791,-.62,.319,.169},{-.851,-.94,.36,.226},{-1.044,-1.289,.289,.164},
        {-1.271,-1.609,.127,.197},{-1.461,-1.792,.061,.086}},.191f);
    // A pair of windblown S curves beside the head. The outer lobes flow
    // into the supporting block, with separate hollows beneath their crests.
    g.stroke({{-.46,.18,.387,.076},{-.583,.151,.506,.112},{-.739,-.11,.53,.153},
        {-.993,-.304,.495,.159},{-1.278,-.433,.593,.193},{-1.50,-.394,.49,.156},
        {-1.694,-.458,.221,.121},{-1.736,-.663,.036,.102}},.064f);
    g.stroke({{-.421,-.19,.256,.077},{-.566,-.444,.359,.112},{-.863,-.759,.498,.133},
        {-1.09,-.849,.612,.181},{-1.368,-.807,.613,.171},{-1.626,-.683,.486,.155},
        {-1.767,-.781,.218,.151},{-1.719,-1.075,.019,.112}},.06f);
    g.stroke({{-.378,-.641,.204,.089},{-.56,-.903,.311,.139},{-.936,-1.145,.467,.179},
        {-1.24,-1.241,.461,.155},{-1.454,-1.134,.308,.129},{-1.676,-.96,.267,.11}},.069f);
    // Interleaved locks emerge to one side of the part. A few run forward
    // over the brow while the next ridge turns back towards the temple.
    g.stroke({{.035,.66,.714,.056},{.067,.487,.762,.084},{.192,.342,.762,.093},
        {.34,.271,.661,.103},{.424,.196,.559,.085},{.454,.047,.484,.079},
        {.484,-.085,.451,.089},{.511,-.243,.423,.084},{.516,-.415,.407,.087},
        {.564,-.647,.405,.078},{.526,-.844,.438,.089},{.619,-1.017,.504,.097},
        {.769,-1.341,.608,.067}},.04f);
    g.stroke({{.071,.671,.684,.078},{.182,.522,.698,.09},{.374,.431,.678,.082},
        {.48,.311,.56,.094},{.519,.137,.51,.081},{.588,.031,.423,.077},
        {.677,-.157,.332,.11},{.678,-.362,.302,.103},{.698,-.612,.286,.136},
        {.754,-.881,.337,.133},{.813,-1.111,.349,.096},{.904,-1.264,.358,.072}},.046f);
    g.stroke({{-.012,.637,.713,.06},{-.093,.491,.782,.071},{-.159,.411,.761,.074},
        {-.311,.304,.693,.068},{-.356,.204,.63,.089},{-.465,.17,.589,.091},
        {-.591,.157,.53,.078},{-.663,.067,.475,.064},{-.744,-.073,.393,.053}},.034f);
    g.stroke({{-.106,.663,.712,.046},{-.236,.464,.76,.058},{-.361,.389,.699,.066},
        {-.493,.285,.556,.083},{-.547,.214,.559,.092},{-.744,.142,.479,.102},
        {-.972,-.058,.326,.08},{-1.167,-.241,.197,.033}},.041f);
}
