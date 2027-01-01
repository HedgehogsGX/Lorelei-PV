# Lorelei · Resonance

[Watch the film](LORELEI%20-%20Resonance.mp4)  ·  [Compare both cuts](F%20-%20Before%20and%20After.mp4)  ·  [Earlier cut](../F%20-%20Refraction/LORELEI%20-%20Refraction.mp4)

The comparison plays one continuous stretch of F from 0:41 to 2:14. Refraction is on the left and Resonance is on the right. The clock shows time in the full song.

## The edit

After the bells at 0:44.59, the reference goes to piano. F plays another 288 beats before that piano enters. The earlier cut kept the reference picture at its original time. Here the hillside, the two passes around the spire and the title follow the music they originally accompanied. The sculpture, boat, river and chamber all come from the existing 3D sets.

| Time in F | What to watch |
| --- | --- |
| 0:23.42 | The first lift in the reeds, then the return to the quiet water and hand. |
| 0:44.59 | The drums pull the camera away from the wreath, down to the dew and over the petals. |
| 0:57.91 | Four short silver reflections answer the voices. The gallery opens on the next long lead. |
| 1:24.77 | The camera follows a bead of water from the fingers. It hits the river at 1:28.12. |
| 1:38.17 | A sustained underwater shot gives the filtered passage space. |
| 1:47.10 | The bass drives the camera through the submerged arches. Two short rests interrupt the run. |
| 2:04.96 | The piano brings back the hillside from the reference at 0:44.59. |
| 2:49.60 | The fast spire pass returns with the phrase heard at 1:29.23 in the reference. |
| 3:07.47 | The chimes alternate between the dark room and the sunlit stair. |
| 3:20.87 | The bass figure from 1:47 returns above water. The camera circles the crystal and pulls away with the last particles. |

The reference was used to study timing and light. No reference footage or reference audio is in either export. The full film runs 3:42.83 at 1920 × 1080, 60 fps, Rec. 709. Its stereo AAC stream is copied unchanged from Refraction and matches Daylight. The comparison uses the same section of the F WAV.

## Editing and rebuilding

[score.py](Source/score.py) holds the edit, camera speed changes and light cues. Beat zero in this script is 0:44.587 at 215 BPM. The stage counts from an earlier pickup, so its equivalent beat is 96. [Resonance.h](Source/Stage/Resonance.h) contains the garden and river cameras. [LastLight.h](Source/Stage/LastLight.h) contains the final orbit.

The movies play independently. Rebuilding uses the existing [Refraction](../F%20-%20Refraction/LORELEI%20-%20Refraction.mp4) and [Daylight](../F%20-%20Afterglow/B%20-%20Daylight.mp4) as sources. From the Source directory on a Mac with Metal, the Apple command line tools, Python with NumPy and Pillow, FFmpeg with development libraries and pkg-config, run the following.

```sh
python3 -B finish.py /private/tmp/lorelei-resonance-plates
python3 -B compare.py /private/tmp/lorelei-resonance-plates
```

Use a fresh cache directory after changing 3D cameras. For timing or light changes in the edit, the cached 3D passes can be reused.
