# Lorelei · 110 seconds

[Compare the pictures](Review.html)  ·  [Reference mix](LORELEI%20-%20110.mp4)  ·  [F mix](LORELEI%20-%20110%20-%20F.mp4)

The two movies share one 3D render, cut to the first 1:50 of the supplied AWC video. Each has 6,600 frames at 60 fps in 1920 × 1080, Rec. 709, with stereo audio at 48 kHz.

**Reference mix** uses the opening of the project's [C master](../Soundtrack/C%20-%20Reference%20first.md). It keeps the music changes, final attack at 1:47.10 and decay in the same places as the reference. **F mix** uses the first 110 seconds of [F](../Soundtrack/E%20and%20F%20-%20Arrangement.md) without rearranging the music. F adds a passage at 0:44.59. Its later accents fall at different points and its audio continues under the closing black.

## Review

From the repository root, run `python3 handover.py --only 110` to restore both movies and the [AWC reference](../Reference%20study/AWC%20-%20G6WpxJLc2ss.mp4). Open [Review.html](Review.html) locally. The reference plays muted on the left. The new picture plays on the right. The music controls switch between the two mixes at the current frame. Each movie also plays independently.

Press **Space** to play or pause, **←** and **→** to step one frame and **L** to loop the selected section. Press **5** to drag the divider across the picture, **4** for side by side, **1** for the reference or **2** for the 3D cut.

| Time | Picture cue |
| --- | --- |
| 0:14.40 | The boat seat gives way to a close view of the card and then a view from above. |
| 0:23.33 | Reeds cross the sun. The light passes over the eye and returns to the water. |
| 0:41.13 | The frame narrows over the hand. The warm glow drains out of the borders and returns just before the hill. |
| 0:53.47 | The forward rush opens into the chamber. A hanging lamp crosses the crystal near 1:03.53. |
| 1:11.30 | Ivory steps slide across the foreground. The camera climbs over the rim at 1:15.80. |
| 1:20.23 | Horizontal slits open on the silver fold. Four flashes of lettering lead into the full title. |
| 1:29.23 | The chamber returns at a faster pace. The last run includes the mirrored hillside, paired lamps and the landing. |
| 1:47.03 | The short closing question fades to black. |

The geometry, materials, portrait and postcard come from the Lorelei project. Their details and silhouettes differ from those in the reference. The local video supplies timing and broad lighting measurements. The exported movies contain no reference frames, subtitles or game inset.

## Rebuild

On a Mac with Metal, Apple's command line tools, Python 3, FFmpeg and ffprobe, run the following from this folder.

~~~sh
cd Source
python3 -B deliver.py
~~~

The script writes both videos into a separate Rebuild directory. The source includes both audio masters, the measured lighting curves and the rendered type masks. The original AWC file is only needed for the comparison player or to regenerate the lighting measurements with [lightstudy.py](Source/lightstudy.py).

[Refraction.h](Source/Refraction.h) sets the shot boundaries and cameras. [Mercury.h](Source/Mercury.h) controls the lamp crossing. [Spiral.h](Source/Spiral.h) builds the stairs and silver folds. [Develop.metal](Source/Develop.metal) controls light diffusion, color and the final exposures. [deliver.py](Source/deliver.py) assembles the picture, chapters and soundtracks.

## References and credits

Music by [Camellia](https://www.youtube.com/watch?v=bef23j792eE). The AWC Chart Team [ADOFAI video](https://www.youtube.com/watch?v=G6WpxJLc2ss) credits the cutscene to Ssimille. The [rhythm direction guide](https://github.com/novahanser/ai-motion-creation/tree/main/skills/direct-rhythm-pv) informed the separate timing of lights, camera and particles. The [boatman’s eye](Source/Art/Boatman.png) is mapped onto a curved relief using the original [portrait brief](Source/Art/Boatman.txt).

The sculpture is based on [Mariano Pinton’s 1979 Loreley](https://commons.wikimedia.org/wiki/Category:Loreley_(1979_by_Mariano_Pinton)). The sculpture study used these photographs.

- [Bornich, Germany – panoramio (1)](https://commons.wikimedia.org/wiki/File:Bornich%2C_Germany_-_panoramio_%281%29.jpg) by mroszewski, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- [Loreley – Scultore – Mariano Pinton – Lerino Vicenza 1979](https://commons.wikimedia.org/wiki/File:Loreley_%E2%80%93_Scultore_%E2%80%93_Mariano_Pinton_%E2%80%93_Lerino_Vicenza_1979_-_panoramio.jpg) by giggel, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).

The [postcard](Source/Art/Rhine.png) was generated for the film. Its [illustration notes](Source/Art/Illustration.txt) describe the composition. The sky maps are Poly Haven’s [Kloofendal](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) and [Qwantani Sunset](https://polyhaven.com/a/qwantani_sunset_puresky). Surface maps come from [Marble Rock 01](https://polyhaven.com/a/marble_rock_01), [Mossy Rock](https://polyhaven.com/a/mossy_rock) and [Rough Wood](https://polyhaven.com/a/rough_wood).
