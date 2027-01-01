# Lorelei · Refraction

[Full film](LORELEI%20-%20Refraction.mp4)  ·  [Opening](Opening%20-%201m50.mp4)  ·  [Compare the first 1:50](Review.html)  ·  [Previous F cut](../F%20-%20Afterglow/Review.html)

This edition follows the picture clock of the local AWC cutscene through 1:50 and uses the full F soundtrack. All footage comes from the existing Lorelei 3D sets. The master copies the stereo AAC stream from [Daylight](../F%20-%20Afterglow/B%20-%20Daylight.mp4). Its 13,370 frames play at 60 fps in 1920 × 1080, Rec. 709.

## Comparing the opening

From the repository root, run `python3 handover.py --only refraction` to restore the films and [AWC reference](../Reference%20study/AWC%20-%20G6WpxJLc2ss.mp4). Open [Review.html](Review.html) from this folder. The left view plays the muted reference. The right view plays the new cut with F audio. The two MP4s here play independently without the reference.

Use **4** for both pictures, **5** for the movable split, **1** for the reference and **2** for Refraction. Select a moment, then press **L** to loop it. **Space** plays or pauses. The arrow keys step through the 60 fps film. Each reference frame spans two frames of Refraction.

## Picture and music

The postcard, backlit reeds and eye lead into the bells. The camera travels gently on the boat, picks up with the reeds and settles on the hand. The hillside opens in the white flash at 0:44.5. The acceleration at the end of the hill shot lasts less than a second.

| Film time | What to watch |
| --- | --- |
| 0:00–0:23.33 | The waterline fades out and the camera moves closer to the postcard in three angles. |
| 0:23.33–0:44.50 | The reeds cross the lens. The eye dissolves into the water and the paper returns in reflection. |
| 0:44.50–0:53.47 | The low reveal gives way to a two-second profile, a wide view and the rush into the spire. |
| 0:53.47–1:11.30 | The spiral opens slowly. A foreground lamp crosses the crystal, then the camera pulls back. |
| 1:11.30–1:29.23 | The stair turns overhead. The streaks, shards and silver folds resolve into the title. |
| 1:29.23–1:50 | The spire passage returns in 4.4 seconds. The mirrored rush leads to the landing, the short line of type and black. |
| 1:50–2:04.97 | The underwater passage carries F to the piano return. |
| 2:04.97–2:49.62 | The garden, dew, flower, flooded gallery and falling drop move here from the first F drop. |
| 2:49.62–3:20.87 | The spire returns on a falling arc. The stair and sky runs lead to the chimes, oarlock and eye. |
| 3:20.87–3:42.83 | The camera descends across the steps and eases back as the stone breaks into particles. The petal returns to the boat. |

F adds 288 beats, about 80.37 seconds, after 0:44.59. The opening cut therefore follows the reference's elapsed time even where F plays a different phrase. The later drops follow F. The storyboard supplied the ideas for foreground depth, soft light and brief changes in speed. Its timestamps were left out.

The original postcard illustration, sculpture, boat, stair geometry and artist credit remain visible. The reference's subtitles, event graphics and gameplay inset are absent. The 3D framing, motion paths and focus differ in detail. The reference file is used only for comparison and light measurements.

## Export checks

The opening preview and the first 6,600 frames in the full film have the same encoded video. The full film and Daylight have the same AAC stream, verified by SHA-256. The final picture decoded through the last black frame.

As a check on the light cues, I sampled 3,300 matching moments in the first 110 seconds at 320 × 180. For each frame I measured average red, green and blue in a central crop above the subtitles. The average absolute difference from the reference fell from 45.3 levels for Daylight to 5.9 for Refraction on the 0–255 scale. This measures overall color and brightness, including the effect of moving shots onto the same clock. Use the side-by-side view to judge framing, motion and light placement.

## Rebuilding

Keep [Daylight](../F%20-%20Afterglow/B%20-%20Daylight.mp4) in place. It supplies the original 60 fps footage for the unchanged passages and the F audio. From [Source](Source) on a Mac with Metal, the Apple command line tools, Python 3.9 or newer, FFmpeg and ffprobe, run

```sh
python3 -B deliver.py
```

The two videos go into **Rebuild**. The scene files, F waveform, light curves and type are included. The local AWC video is unnecessary for rebuilding the film.

- [Refraction.h](Source/Refraction.h) sets the reference-clock cuts. [Sequence.h](Source/Sequence.h) keeps the shutter on the correct side of each edit. [Project.mm](Source/Project.mm) renders the double exposures.
- [Afterglow.h](Source/Afterglow.h), [SunCourt.h](Source/SunCourt.h) and [LastLight.h](Source/LastLight.h) control the hill, repeated spire and final camera moves.
- [Develop.metal](Source/Develop.metal) controls highlight diffusion, color balance and rushes. [Develop.mm](Source/Develop.mm) measures the current frame. [lightstudy.py](Source/lightstudy.py) wrote the included reference lighting table with 12 aggregate values per sample. Rerunning the study requires the local reference file, NumPy and Pillow.
- [deliver.py](Source/deliver.py) contains the final edit, chapters, F audio check and export settings.

## References and credits

Music by [Camellia](https://www.youtube.com/watch?v=bef23j792eE). The AWC Chart Team [ADOFAI video](https://www.youtube.com/watch?v=G6WpxJLc2ss) credits the cutscene to Ssimille. The [rhythm direction guide](https://github.com/novahanser/ai-motion-creation/tree/main/skills/direct-rhythm-pv) informed the separate timing of lights, camera and particles. The [boatman’s eye](Source/Art/Boatman.png) is mapped onto a curved relief using the original [portrait brief](Source/Art/Boatman.txt).

The sculpture is based on [Mariano Pinton’s 1979 Loreley](https://commons.wikimedia.org/wiki/Category:Loreley_(1979_by_Mariano_Pinton)). The sculpture study used these photographs.

- [Bornich, Germany – panoramio (1)](https://commons.wikimedia.org/wiki/File:Bornich%2C_Germany_-_panoramio_%281%29.jpg) by mroszewski, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- [Loreley – Scultore – Mariano Pinton – Lerino Vicenza 1979](https://commons.wikimedia.org/wiki/File:Loreley_%E2%80%93_Scultore_%E2%80%93_Mariano_Pinton_%E2%80%93_Lerino_Vicenza_1979_-_panoramio.jpg) by giggel, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).

The [postcard](Source/Art/Rhine.png) was generated for the film. Its [illustration notes](Source/Art/Illustration.txt) describe the composition. The sky maps are Poly Haven’s [Kloofendal](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) and [Qwantani Sunset](https://polyhaven.com/a/qwantani_sunset_puresky). Surface maps come from [Marble Rock 01](https://polyhaven.com/a/marble_rock_01), [Mossy Rock](https://polyhaven.com/a/mossy_rock) and [Rough Wood](https://polyhaven.com/a/rough_wood).
