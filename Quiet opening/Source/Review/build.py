"""Turn the measured tables into one local, offline player.
Outputs Review.html beside LORELEI.mp4. No browser libraries are needed.
"""
import base64, csv, json, math, subprocess as sp, sys
from pathlib import Path
here=Path(__file__).resolve().parent
src=here.parent
dst=src.parent
sys.dont_write_bytecode=True
sys.path.insert(0,str(src))
from project import PHRASES
from measure import edges
score=src/'Score'
def frame(b):return math.ceil(92+b*3600/215)
def reader(path):
    with path.open() as h:return list(csv.reader(h))[1:]
def matrix(path,cols,precision=3):
    return [[round(float(row[i]),precision) if row[i] else None for i in cols] for row in reader(path)]
def preview(b):
    pic=sp.check_output(['ffmpeg','-v','error','-nostdin','-threads','2','-ss',str(frame(b)/60),'-i',dst/'LORELEI.mp4',
                        '-frames:v','1','-vf','scale=408:230:flags=lanczos','-q:v','3','-f','image2pipe','-vcodec','mjpeg','pipe:1'])
    return 'data:image/jpeg;base64,'+base64.b64encode(pic).decode()
moments=[
    (5,-5,0,'On the Rhine'),
    (26,16,0,'The postcard'),
    (40,32,0,'Brass'),
    (57,48,0,'Waterline'),
    (70,64,0,'Carved hands'),
    (85,76,0,'The hill'),
    (100,94,0,'The stair'),
    (165,160,0,'Rose window'),
    (322,320,0,'Eclipse'),
    (554,552,1,'Sapphire'),
    (713,707,1,'Last chime')]
# Start, director's note, current movement. Values refer to score beats.
phrasing=[
    (-6,'On the Rhine','The skiff drifts in front of the hill. The camera stays level as the two silhouettes draw apart.'),
    (16,'The postcard','The river view dissolves into the painting. The camera moves with the boat and slowly draws closer.'),
    (32,'Brass','Watch the reflection cross the base of the oarlock as the camera slides along the rail.'),
    (48,'At the waterline','Light in the brass ring dissolves into ripples on the water. The lens stays just above the surface.'),
    (64,'Carved hands','The ripples give way to pale stone. The light reveals the grain across the fingers.'),
    (76,'Above the river','The view opens through the trees. A wash of light at the end of the phrase leads into the stair.'),
    (96,'The silver stair','The bank starts the turn before the camera rises. Watch the two light paths take different routes.'),
    (105.5,'Past the lamps','The silver spire stays in view across two cuts. The lens continues the inward turn at 106 and settles as the next camera takes over at 114.'),
    (128,'Through the rift','The camera moves through the widening opening while the smaller fragments turn on shorter beats.'),
    (144,'Three syllables','Short images break up the title. The screen clears for the first long flight.'),
    (160,'The rose window','The metal turns first. Its opening follows by 0.19 beat, then the light trails answer at 0.36. Pairs of blades catch the offbeats.'),
    (184,'From rose to aisle','The tilt carries through beat 192 at −13° per beat. Watch the edge of the rose become the vault of the aisle.'),
    (200,'Through the aisle','The near gates rush by. The rose stays near the vanishing point as the camera accelerates into it.'),
    (224,'A river under glass','Listen for the falling bass. Changes in height and bank reach their extremes at different times.'),
    (264,'Across the water','At beat 272 the camera stays above the same water. Its path and turning speed carry through the musical change.'),
    (288,'Under the skiff','The pendant answers the melody. The camera moves past its swing before starting the next turn.'),
    (320,'Red eclipse','A short pull toward the dark sphere gives way to a long, low sweep above the water.'),
    (384,'Homeward','The piano returns. The orbit widens and the skiff comes back into view.'),
    (416,'Gold threads','The strings pick out the hanging lights. Each moves individually as the camera passes.'),
    (440,'Into the stair','The camera continues to bank into the climb at beat 448. It leaves the stair at the same angle as the shot of the eye.'),
    (480,'The garden','Light moves across the carved face. At beat 488 the curve of the eyelid gives way to the folds of a rose. The turn and the lens change continue through the cut.'),
    (488,'The opening rose','The outer petals reach half-open 19 frames ahead of the inner ones. The camera draws back as the centre comes into view.'),
    (496,'The wreath','The camera climbs out of the flower. The petals pick up its turn as the sound thickens.'),
    (512,'A storm of petals','The flower closes. Blue hour pins appear in four ranks and anticipate the rings above the river.'),
    (541,'The name','Three beats of type leave space for the first impact. The downbeat belongs to the sapphire.'),
    (544,'The river dial','The bass lifts the jewel. Shorter sounds move the lights around its rim. The camera pulls clear to show the full instrument.'),
    (552,'The river dial','The lens follows the stone upward. The camera rolls through the cut at beat 560 and the compass appears on the water.'),
    (560,'The compass','The view opens from overhead. The engraved ring turns more slowly than the inner hoops and their orbiting lights.'),
    (568,'Counterpoint','Ten strong accents and four lighter notes cross these eight beats. Each reaches a different pin while the camera follows a longer arc.'),
    (575,'A glint on the water','The glint on the sapphire becomes the oarlock at beat 576. The lens turns at nearly the same speed across a large change of scale.'),
    (580,'Back to the Rhine','The boat passes below the camera. Look for the inverted sapphire in the reflection before the lens rises above the river.'),
    (592,'The arcade','The camera accelerates down the arcade. The far dial stays in view through the alternating arches.'),
    (603.7,'The ascending run','Twenty-one measured attacks light pairs of pins at the far dial. The camera settles onto the clock axis before the cut.'),
    (608,'Between the gears','The camera drifts through the gap in the kick. A shared spring motion keeps the meshed gears turning together.'),
    (640,'One last call','The housing draws inward. Short metallic rolls lead into a three-beat title and the last run of the hands.'),
    (656,'The red dial','The pattern repeats every sixteen beats. Watch the hands advance on the offbeats and the lens follow the pendant downward.'),
    (672,'The blue dial','The sapphire returns on the same turning curve as the red dial. The rings contract into the centre of the rose.'),
    (688,'The stone releases','The stone dissolves in a single rising spiral. The camera follows the fragments toward a winding key.'),
    (696,'The winding key','The blue centre of the key moves to the middle of the frame. The red pivot of the watch takes its place on beat 704.'),
    (704,'Inside the watch','The camera crosses the moving gears, clears the rim and dives back toward the watch face.'),
    (716,'The last chime','At beat 720 the large clock becomes the watch on the boat. The roll continues at about 4° per beat before settling.'),
    (722,'On the boat','The last movement is small. The watch, winding key and painted card share the same plank.')]
def assemble(images=None):
    act=score/'Activity.csv'
    beats={}
    for b,n,i,p,d,k,e,l,h,v,j in reader(score/'Beats.csv'):
        beats[b]=[int(i),float(p) if p else None,float(d) if d else None,float(l),float(h)]
    marks=[]
    # Include every detected accent, including earlier music that uses
    # the original 240 Hz mix controls rather than the later pin score.
    events=reader(score/'Orchestration.csv')
    played={int(r[0]) for r in events if r[3]=='accent'}
    for i,b,x,k,*rest in reader(score/'Frames.csv'):
        if int(k) and int(i) not in played:marks.append([int(i),'accent',round(float(x),3)])
    marks+=[[int(a),k,round(float(p),3)] for a,t,b,k,p,f in events]
    onsets=[[int(math.floor(float(r[2])+.5)),float(r[2]),float(r[6])] for r in reader(score/'Peaks.csv')]
    shapes={}
    for i,b,key,name1,u,name2,v in reader(here/'Gestures.csv'):
        a=shapes.setdefault(key,[int(i),[]])
        if int(i)!=a[0]+len(a[1]):raise ValueError('Gesture frames out of order')
        a[1].append([float(u),float(v)])
    window=[[int(i),int(sector)+1,round(float(g),3),int(high),int(main)] for i,b,sector,g,high,main,m in reader(score/'Window.csv')]
    assert len(window)==86
    payload={
        'shapes':shapes,'window':window,
        'before':matrix(here/'Original.csv',range(2,9)),
        'after':matrix(here/'Revision.csv',range(2,15),4),
        'audio':matrix(score/'Frames.csv',[2,4,5,6,8]),
        'activity':matrix(act,[2,3,6,7,10]) if act.exists() else [],
        'beats':beats,'attacks':onsets,'events':sorted(marks),'cuts':[frame(b) for b in edges(src)],
        'previousCuts':[frame(b) for b in [8,16,24,32,40,48,64,68,78,88]+[c for c in edges(src) if c>=96]],
        'scenes':[[frame(b) if b is not None else 0,name] for b,name,copy in PHRASES],
        'phrases':[[max(0,frame(b)),name,txt] for b,name,txt in phrasing],
        'moments':[[b2,c,s,images[j] if images else preview(b1)] for j,(b1,b2,c,s) in enumerate(moments)]
    }
    assert len(payload['after'])==len(payload['before'])==len(payload['audio'])==12394
    html=(here/'player.html').read_text().replace('__MOVIE_DATA__',json.dumps(payload,separators=(',',':'),ensure_ascii=False))
    (dst/'Review.html').write_text(html)
    print(dst/'Review.html')
if __name__=='__main__':assemble()
