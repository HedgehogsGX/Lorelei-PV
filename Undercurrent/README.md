# LORELEI · Undercurrent

[Amber](A%20-%20Amber.mp4) · [Daylight](B%20-%20Daylight.mp4) · [Interactive comparison](Review.html)

In the hall the camera follows the light down the sculpture. It stops on her hand and starts moving again as the postcard takes over. On the return to the stairs the lights lead and the camera follows. The last pullback comes to rest just before the figure disappears.

## Watch the changes

The two short clips put **Still water** on the left and **Undercurrent** on the right. Each uses a single audio track with short fades at the ends.

| Passage | What to watch |
| --- | --- |
| [1:00–1:49 · Amber](Camera%20comparison.mp4) | The camera descends past the steps, pauses at the face and follows the light to the hand. The card drifts free before the camera follows it under the hull. The blue and red trails turn upward first. |
| [2:33–2:51 · Daylight](Stair%20comparison.mp4) | The lower steps pass close to the lens. A wider view follows the lights up to the spire. There is a brief hold on silver before the dive. |

The full cuts have the same camera and soundtrack. **Amber** pairs warm window light with violet water. **Daylight** keeps the hall cooler with silver highlights. [Glass](../River%20memory/C%20-%20Glass.mp4) remains the fixed visualizer.

Open [Review.html](Review.html) in Chrome and jump to **One minute** or **Stairs**. Select **Side by side** for synchronized playback or **Wipe** to drag across the same frame. Keep the *Still water* and *Undercurrent* folders beside one another for comparisons. The movies play independently.

Press **1** or **2** for the lighting, **3** to switch cameras, **4** for both or **5** for the wipe. Space plays or pauses. The arrow keys step one frame. Hold Shift for one second. **M** toggles sound and **F** toggles full screen.

## Camera and timing

The camera moves with the longer phrases at 215 BPM. The lights, ripples and petals take the fast notes. After 1:00 the camera holds still for about 34% of this cut and 79% of *Still water*. This compares position, orientation and field of view at 0.1-second intervals. A focus change alone counts as a hold.

[CameraMoves.h](Source/CameraMoves.h) sets the start, peak speed and landing of each move in beats. [Sequence.h](Source/Sequence.h) defines the cuts. The opening uses [Waterline.h](Source/Waterline.h), [Approach.h](Source/Approach.h) and [Spiral.h](Source/Spiral.h). The hall and the dive are in [Current.h](Source/Current.h) and [Flood.h](Source/Flood.h). The return, the flower, the second stair and the last petal are in [ReturnLight.h](Source/ReturnLight.h), [Blossom.h](Source/Blossom.h), [SecondFlight.h](Source/SecondFlight.h) and [LastLight.h](Source/LastLight.h).

## Rebuild

Both full cuts are 1920 × 1080 at 60 fps with 12,394 frames and 22 chapters. Run the following from [Source](Source) on a Mac with Metal, the Apple command line tools, Python 3, FFmpeg and ffprobe.

```sh
python3 -B editions.py AB
```

The films go in **Rebuild** and the silent segments in **Source/Render**. Use A or B for a single film. The renderer copies the stereo AAC track from the [original master](../Quiet%20opening/LORELEI.mp4). Use `--audio` for a relocated master. If the master is missing it uses the project MP3.

To rebuild the comparisons, keep the previous films in *Still water* and install Pillow. Run these from [Source](Source) after the render.

```sh
python3 -B compare.py --clip water --stage Render --out "../Rebuild/Camera comparison.mp4"
python3 -B compare.py --clip stairs --stage Render --out "../Rebuild/Stair comparison.mp4"
```

## References and credits

Music by [Camellia](https://www.youtube.com/watch?v=bef23j792eE). The visualizer informed the warm palette and the use of reflections within a steady frame. The [ADOFAI cutscene](https://www.youtube.com/watch?v=G6WpxJLc2ss) informed the changes of speed, the foreground steps and the pauses at the spire. The moves follow the timing of the local master. The [rhythm direction guide](https://github.com/novahanser/ai-motion-creation/tree/main/skills/direct-rhythm-pv) informed the separate timing of lights, camera and particles. The [boatman’s eye](Source/Art/Boatman.png) is mapped onto a curved relief using the original [portrait brief](Source/Art/Boatman.txt).

The sculpture is based on [Mariano Pinton’s 1979 Loreley](https://commons.wikimedia.org/wiki/Category:Loreley_(1979_by_Mariano_Pinton)). The sculpture study used these photographs.

- [Bornich, Germany – panoramio (1)](https://commons.wikimedia.org/wiki/File:Bornich%2C_Germany_-_panoramio_%281%29.jpg) by mroszewski, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- [Loreley – Scultore – Mariano Pinton – Lerino Vicenza 1979](https://commons.wikimedia.org/wiki/File:Loreley_%E2%80%93_Scultore_%E2%80%93_Mariano_Pinton_%E2%80%93_Lerino_Vicenza_1979_-_panoramio.jpg) by giggel, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).

The [postcard](Source/Art/Rhine.png) was generated for the film. Its [illustration notes](Source/Art/Illustration.txt) describe the composition. The sky maps are Poly Haven’s [Kloofendal](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) and [Qwantani Sunset](https://polyhaven.com/a/qwantani_sunset_puresky). Surface maps come from [Marble Rock 01](https://polyhaven.com/a/marble_rock_01), [Mossy Rock](https://polyhaven.com/a/mossy_rock) and [Rough Wood](https://polyhaven.com/a/rough_wood).
