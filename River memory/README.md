# LORELEI · River memory

[Compare in a browser](Review.html) · [A — Amber](A%20-%20Amber.mp4) · [B — Daylight](B%20-%20Daylight.mp4) · [C — Glass](C%20-%20Glass.mp4)

The three films use the same audio and the same 12,394 frames of running time at 1920 × 1080 and 60 fps. Open **Review.html** in Chrome with the three movies and Source folder beside it. Press Space to play or pause. Switch with **1**, **2** or **3**. Press **4** and drag the line to compare the two lighting treatments, or press **5** for all three. The arrow keys move one frame. Shift and an arrow move one second. Press M for mute or F for full screen.

## What to look for

![Amber, Daylight and Glass at the same point just after 48 seconds](Source/Previews/Triptych.jpg)

| Version | Camera and light |
| --- | --- |
| **A · Amber** | The boat, sculpture and stair follow the motion of the cutscene. An amber shaft of light falls through the chamber onto the stone. The water casts a cool violet reflection. |
| **B · Daylight** | The same frames use clearer sunlight on the river and cold silver light in the hall. Switch between A and B to isolate the effect on the face, sky and water. |
| **C · Glass** | The square artwork and type hold their position for the full piece. Reflections in rotating glass, lights on the steps and eighty frequency bands follow the track. |

Try the **One minute** cue and let it run through the next phrase. In A and B, the camera moves from the spire down to the figure’s hands and the print floating beside the skiff. The camera follows that print under the water, then looks back up at the same spiral. A rose leads back to those stairs later in the song. Watch the last four seconds for the petal.

## Editable source

The [sequence](Source/Sequence.h) chooses the shots. [Waterline](Source/Waterline.h) stages the opening and [Sanctuary](Source/Sanctuary.h) builds the chamber. The camera moves are in [Current](Source/Current.h), [Flood](Source/Flood.h), [ReturnLight](Source/ReturnLight.h), [Blossom](Source/Blossom.h), [SecondFlight](Source/SecondFlight.h) and [LastLight](Source/LastLight.h). The [two lighting treatments](Source/Print.metal) use surface depth before the final color curve. The [Glass set](Source/Glass.h) and [glass shader](Source/Glass.metal) share those assets.

To render on a Mac with Metal, Apple command line tools, Python 3 and FFmpeg with ffprobe, run this in [Source](Source).

```sh
python3 -B editions.py ABC
```

This builds a separate **Rebuild** folder and keeps the silent segments in **Source/Render**. Substitute A, B, AB or C to select versions. The renderer copies the AAC track from [the original master](../Quiet%20opening/LORELEI.mp4). Use `--audio` to specify a relocated original. If the master is missing, it falls back to encoding the project MP3. The precomputed spectrum is included. To regenerate it from the soundtrack, run `python3 -B spectrum.py` with NumPy installed.

## References and credits

Music by [Camellia](https://www.youtube.com/watch?v=bef23j792eE). The linked visualizer informed the palette of A and the composition and motion of C. The [ADOFAI cutscene](https://www.youtube.com/watch?v=G6WpxJLc2ss) informed the staging and camera motion of A and B. The [rhythm direction guide](https://github.com/novahanser/ai-motion-creation/tree/main/skills/direct-rhythm-pv) informed the separate timing of lights, camera and particles. The 3D scenes use the project’s own assets. The [boatman’s eye](Source/Art/Boatman.png) is mapped onto a curved relief using the original [portrait brief](Source/Art/Boatman.txt).

The sculpture is based on [Mariano Pinton’s 1979 Loreley](https://commons.wikimedia.org/wiki/Category:Loreley_(1979_by_Mariano_Pinton)). The sculpture study used these photographs.

- [Bornich, Germany – panoramio (1)](https://commons.wikimedia.org/wiki/File:Bornich%2C_Germany_-_panoramio_%281%29.jpg) by mroszewski, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- [Loreley – Scultore – Mariano Pinton – Lerino Vicenza 1979](https://commons.wikimedia.org/wiki/File:Loreley_%E2%80%93_Scultore_%E2%80%93_Mariano_Pinton_%E2%80%93_Lerino_Vicenza_1979_-_panoramio.jpg) by giggel, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).

The [postcard](Source/Art/Rhine.png) was generated for the film. Its [illustration notes](Source/Art/Illustration.txt) describe the composition. The sky maps are Poly Haven’s [Kloofendal](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) and [Qwantani Sunset](https://polyhaven.com/a/qwantani_sunset_puresky). Surface maps come from [Marble Rock 01](https://polyhaven.com/a/marble_rock_01), [Mossy Rock](https://polyhaven.com/a/mossy_rock) and [Rough Wood](https://polyhaven.com/a/rough_wood).
