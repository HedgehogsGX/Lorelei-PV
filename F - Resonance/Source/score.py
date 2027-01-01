"""Picture edit for F. Beat zero here is the downbeat after the bells, never the first frame."""
from pathlib import Path
import math
import numpy as np

HERE=Path(__file__).resolve().parent
N=13370
fps=60
T=60/215
zero=44.587
def f(b):
    return math.ceil((zero+b*T)*fps)
def clock(b):
    return zero+b*T

def picture():
    # Reel 0 = Refraction, 1 = Daylight, 2–4 = native F cameras.
    q=np.zeros((N,12),np.float32)
    q[:,1]=np.arange(N);q[:,2]=np.arange(N)/fps;q[:,3]=(q[:,2]-zero)/T
    q[:,8]=1
    def use(a,z,reel,src,until=None,press=()):
        """Exclusive frame bounds. Vary *camera time* through the shot, leaving F alone.
        Each (position, width, weight) adds velocity under a note or roll."""
        n=z-a
        if until is None:until=src+n
        assert n>1 and src<until
        v=np.ones(n-1)
        time=(a+np.arange(n-1)+.5)/fps
        for b,width,strength in press:
            v+=strength*np.exp(-.5*((time-clock(b))/(T*width))**2)
        v=np.maximum(v,.075)
        ticks=np.r_[0,v.cumsum()]
        q[a:z,0]=reel
        q[a:z,1]=src+(until-1-src)*ticks/ticks[-1]
    def play(a,z,reel=1,start=None,stop=None,press=()):
        use(f(a),f(z),reel,f(a) if start is None else start,f(z) if stop is None else stop,press)
    def quote(a,z,src,stop=None,press=()):
        use(f(a),f(z),0,src,stop,press)
    def edit(a,z,src,stop):
        # An isolated response. Let the action underneath progress in real time.
        quote(a,z,src,stop)

    # The scored 3D opening stays on the same clock through the bell rest.
    use(f(0),f(48),2,0)
    # Four vocal pickups. Rock between a flower on water and its silver reflection.
    play(48,56,1,3482,3613,[(49,.39,1),(51,.39,1),(53,.39,1),(55,.39,1)])
    for j,src in enumerate((5868,5877,5886,5895)):
        a=47.75+2*j
        edit(a,a+.53,src,src+9)
    play(56,60,1,3613,3747,[(56.38,.43,1.5),(59.4,.47,1.5)])
    quote(60,60.42,5068,5075)
    quote(60.42,62.88,5116,5148)
    quote(62.88,64,5216,5258)

    # Lead A. A long moving line with a short, answering phrase at the end.
    # The first run carries through the entire hall. Follow the lights up on the repeat.
    play(64,80,press=[(64.55,.8,1.28),(70.57,.49,1.9),(72.18,.56,1.1),(78.76,.76,1.58)])
    play(80,86.5,1,4015,4183,[(80.35,.6,1.16),(85.6,.55,1.43)])
    quote(86.5,88,10318,10370)
    play(88,92,1,4190,4283,[(88.3,.72,1.41)])
    quote(92,95,10462,10548)
    quote(95,96,5066,5082)
    quote(96,102.5,10177,10311,[(96.29,.54,1.69),(101.97,.5,1.47)])
    play(102.5,104,1,4362,4417)
    quote(104,108,10378,10445,[(104.25,.6,1.48)])
    play(108,112,1,4454,4551,[(109.88,.43,1.8),(111.7,.35,1.3)])
    play(112,120,1,4551,4728,[(112.28,.58,1.34),(116.59,.69,1.89)])
    # Stop the approach on the snare fill, then step down through its detail.
    play(120,122,1,4738,4788)
    quote(122,123,4960,4982)
    quote(123,124,4998,5021)
    quote(124,125.25,5044,5066)
    quote(125.25,127.4,4841,4920,[(126.6,.36,2)])
    quote(127.4,128,5072,5082)

    # Lead B. First time the staircase turns into the ripples around a single drop.
    quote(128,136,10445,10579,[(128.2,.69,1),(132.06,.58,1.3),(135.33,.66,2.04)])
    play(136,142,1,4819,4953,[(136.07,.51,1.2),(141.42,.44,2.4)])
    quote(142,144,10579,10612)
    # Track the pearl, its expanding crown, the bridge and print with
    # continuous native motion. The two voices recall the dry print then the wet.
    use(f(144),f(192),4,0)
    quote(179.28,180,1244,1256)
    quote(183.22,184,2388,2402)
    # The filter closes here. Let the print fall in one continuous take.
    play(192,208,press=[(205.81,1.7,.76)])
    play(208,216,press=[(208.34,.42,1.2),(210.4,.44,1.14),(212.41,.4,1.33),(214.37,.5,1.31)])
    for j,src in enumerate((4912,4921,4930,4939)):
        a=207.75+2*j
        edit(a,a+.53,src,src+9)
    play(216,220,1,6292,6394,[(219.22,.55,1.82)])
    quote(220,220.42,5068,5075)
    play(220.42,222.88,1,6372,6426)
    quote(222.88,224,5216,5258)

    # Three iterations of the distorted bass phrase. First in the ruins,
    # later in the light above them. The breaks are shorter than half a beat.
    play(224,232,1,6426,6600,[(224.63,.6,1.8),(228.32,.6,1.32),(231.58,.44,2.19)])
    play(232,235.5,1,6600,6663,[(232.31,.36,1.8),(233.61,.45,1.52)])
    quote(235.5,237.5,4904,4945)
    play(237.5,240,1,6663,6694,[(237.9,.4,2.39)])
    play(240,248,1,6694,6861,[(240.38,.63,1.58),(244.6,.47,1.56),(247.23,.51,1.79)])
    play(248,251.5,1,6861,6916,[(248.32,.36,1.8),(249.68,.42,1.3)])
    quote(251.5,253.5,10856,10911)
    play(253.5,256,1,6916,6962,[(253.89,.47,2.09)])
    play(256,264,1,6962,7096,[(256.48,.82,1.12),(260.35,.61,1.6),(263.33,.5,1.79)])
    play(264,267.5,1,7096,7160,[(264.37,.4,2.02),(265.66,.49,1.42)])
    quote(267.5,269.5,6320,6355)
    play(269.5,272,1,7160,7230,[(270.14,.57,1.65)])
    play(272,280,1,7230,7364,[(273.61,.69,1.16),(277.65,.84,1.47)])
    use(f(280),7492,1,7364,7498,[(280.36,.51,.74),(285.7,.69,1.78)])

    # Verified by waveform on the corresponding passage. The reveal, two
    # spire passes, spiral and title retain their original pickups and pauses.
    use(7492,11244,0,2670)
    use(11244,11249,0,6421,6422)
    # The recording continues here. Change between the two sets of keys on
    # each answered figure, with the camera crossing the sky on the run up.
    quote(512,528,11249)
    quote(515.63,518.91,10847,10965,[(516.18,.44,.9)])
    quote(523.63,526.96,10965,11064,[(524.17,.42,1.09)])
    quote(528,536,11517)
    quote(531.63,534.85,11068,11115)
    quote(536,544,11115,11249,[(536.3,.46,1.4),(540.1,.67,1.34),(543.42,.48,1.29)])
    quote(544,552,11785,11919,[(544.4,.71,1.48),(550.73,.61,2.37)])
    quote(552,560,11919,12052,[(552.22,.81,1.29),(557.8,.55,2.13)])
    use(f(560),f(624),3,0)
    # A glimpse of the sun court in each high reply, then stay in the final
    # camera as the sculpture breaks apart and the card returns to the bench.
    quote(571.5,573.5,10951,11001)
    quote(587.5,589.5,11156,11216)
    quote(603.5,605.5,11209,11249)
    for r,size in enumerate((N,N,803,1072,804)):
        pts=q[q[:,0]==r,1]
        assert pts.min()>=0 and pts.max()<=size-1
    return q

def develop():
    q=picture()
    t=np.arange(N)/60
    b=(t-zero)/T
    # F's analysed track is the same 240 Hz control recording the stage uses.
    music=np.fromfile(HERE/'Stage/Music.f32','<f4').reshape(-1,8)
    hit=music[np.minimum(np.arange(N)*4,len(music)-1)]
    kick,attack,bass,strings,lead,hats,drive,shine=hit.T
    lamp,glow,rake,hue,gate,split,origin,curve=q[:,4:].T
    drop=((b>=0)&(b<192))|((b>=207.75)&(b<287.65))|((b>=512)&(b<544))|((b>=559.99)&(b<623))
    soft=((t>23.40)&(t<41.12))|((t>=124.86)&(t<160.6))
    # Leave the title and intentional rests unlit. Bounce intensity follows the
    # actual transient, never a mechanical change to the whole frame's exposure.
    glow[:]=drop*(.075*lead+.23*attack+.11*shine)+soft*(.084*strings+.15*attack)
    lamp[:]=drop*np.maximum(kick-.19,0)*.163+soft*attack*.091
    curve[:]=drop*(.052*kick+.028*attack)
    hue[:]=np.where((b>47)&(b<144),-.69,.57)
    hue[(b>192)&(b<288)]=-.99
    origin[:]=.5
    def mark(note,power=.5,tone=1.,duration=.122,direction=1.,wash=.25):
        start=round(clock(note)*60)
        s=slice(max(start,0),min(N,start+int(duration*60*3)+1))
        dt=t[s]-start/60
        amount=power*np.exp(-dt/duration)
        lamp[s]+=amount*.62
        glow[s]+=amount*.75
        # A travelling reflection, always on the original surfaces.
        a=amount*wash
        mask=a>=rake[s]
        pos=1.06-np.minimum(1.25,.87*dt/duration)
        origin[s][mask]=(pos if direction>0 else 1-pos)[mask]
        hue[s][mask]=tone
        rake[s]=np.maximum(rake[s],a)
    def aperture(note,off,low,fade=.13):
        x=np.clip(np.minimum((b-note)/fade,(off-b)/fade),0,1)
        gate[:]=np.minimum(gate,1-(1-low)*x*x*(3-2*x))
    def flick(note,amount,side):
        u=(b-note)
        split[:]+=side*amount*np.where(u>=0,np.exp(-np.maximum(u,0)*8),0)
    # Live-action light. Sustained reeds and a much slower lift off the water.
    for s,h in ((23.42,.26),(24.96,.18),(27.88,.18),(32.34,.18),(36.87,.14),(39.78,.17)):
        mark((s-zero)/T,h,1.,.22,1,.59)
    for j,n in enumerate((0,4,8,16,24,32,40,44)):
        mark(n,.97 if n in (0,8,32,40) else .69,1 if n<40 else -.64,.156,1-2*(j%2),.94)
    for n in (2,6,10,12,14,18,20,22,26,28,30):
        mark(n,.34,.9,.092,-1,.55)
    for start in [32,40]:
        for j,r in enumerate((.75,1.5,2.25,3,3.5,4.75,5.5,6.25,7)):
            mark(start+r,.41 if j%2==0 else .28,(-1)**j,.068,(-1)**j,.66)
    for start in (48,208):
        for j in range(4):
            n=start+2*j
            mark(n-.25,.39,-.54,.077,-1,.79)
            mark(n+.26,.46,.72,.097,1,.73)
        for j,n in enumerate((8,9.24,10.25,10.63,10.88,11.38,12.32,14.9)):
            mark(start+n,.83 if j in (0,7) else .36,(-1)**j,.092,(-1)**j,1.05)
        aperture(start+11.72,start+12.42,.03,.19)
    for j,n in enumerate((64,70.5,72,78.5,80,86.5,88,92,96,102.5,104,108,112,116.5,120,122,123,124,
                            128,132.5,136,142,144,150.5,152,156,158,160,166.5,168,174,176,179.29,180,
                            183.22,184,187.5,192)):
        strong=n%8==0
        mark(n,.78 if strong else .485,1 if n>=142 else (-1)**j,.129 if strong else .089,(-1)**j,.94)
    for n in (64,72,80,96,104,112,128,136,144,152,160,168):
        for j,r in enumerate((1.5,3,4,5.5)):
            mark(n+r,.27 if j!=2 else .36,(-1)**j,.068,(-1)**j,.48)
    aperture(94.95,96,.165,.22)
    aperture(127.19,128,.09,.16)
    for j,n in enumerate((120.5,121,121.5,122.5,123.5,124.5,125,126,127.5)):
        flick(n,.52,(-1)**j)
    # The two drops share the same rhythm. The held attack has a broad
    # reflection, the clipped arpeggio short alternating reflections.
    for start in (224,240,256,560,576,592):
        for j,n in enumerate((0,.75,1.5,2,2.75,3.5,4,4.75,5.5,6,6.75)):
            strong=j in (0,6)
            mark(start+n,.89 if strong else .395,-1 if start<500 else .83,.144 if strong else .07,(-1)**j,1.18 if strong else .77)
        for j,n in enumerate((8,8.5,9,9.5,10,10.5,11,11.5,12,12.5,13,13.5,14,14.5,15)):
            power=.65 if n in (8,11.5,13.5) else .30
            mark(start+n,power,(-1)**(j+1),.064,(-1)**j,.86)
            if n in (8,9,10.5,11.5,13.5,14.5):
                flick(start+n,.73 if n in (8,11.5,13.5) else .45,(-1)**j)
    # These actual stops only occur twice per refrain. The third carries on.
    for off in (240,256,576,592):
        aperture(off-(.47 if off==576 else .68),off,0,.16)
    for start in (272,608):
        for j,n in enumerate((0,1.5,2.75,4,5.75,6.75,7.5,8,9.5,11.75,12.5,14,15.5)):
            mark(start+n,.68 if j in (0,7) else .37,(-1)**j,.13,(-1)**j,.86)
    # Existing spire lighting stays intact on the quiet return. Reinforce the
    # four-note ascent, leave the silent title alone, then launch the second pass.
    for j,n in enumerate((320,352,384,400,416,424,432,434,436,438,440,448,456,464,472,480,488,496,504)):
        mark(n,.27 if n<416 else .41,(-1)**j,.127,(-1)**j,.55)
    for start in (512,520,528,536):
        for j,r in enumerate((0,1.5,2.5,4,5,6.5)):
            mark(start+r,.64 if j in (0,3) else .32,(-1)**j,.099,(-1)**j,.89)
    for j,n in enumerate((544,548.5,549.25,550,550.64,551.25,552,555,555.5,556,556.33,556.66,557.33,557.66,558.4,559)):
        mark(n,.62 if j in (0,6) else .26,.92,.133 if j<7 else .064,(-1)**j,.79)
    aperture(559.37,560,.04,.19)
    assert np.all(np.isfinite(q))
    return q
if __name__=='__main__':
    import sys
    develop().tofile(sys.argv[1])
