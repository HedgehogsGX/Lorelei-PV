# LORELEI · Rapids

[Amber](A%20-%20Amber.mp4) · [Daylight](B%20-%20Daylight.mp4) · [Interactive comparison](Review.html)

The lights race down a flooded gallery. Its rose window reappears under the river and high above the water, where a blue crystal turns inside its brass rings. The postcard and the flower link those places to the boat.

**Amber** has warm reflections and violet shadows. **Daylight** uses cooler silver and blue. The films share the same camera and sound. The earlier [Undercurrent](../Undercurrent/Review.html) cuts and [Glass](../River%20memory/C%20-%20Glass.mp4) remain available.

## Compare the cuts

The comparison movies put **Undercurrent** on the left and **Rapids** on the right.

| Passage | Watch for |
| --- | --- |
| [0:46–1:49 · Amber](River%20comparison.mp4) | The light trails skim past the columns. Hanging glass parts around the statue, then the skiff comes into view under the bridge. A school of silver fish leads the camera through the submerged ruins. |
| [2:33–2:51 · Daylight](Court%20comparison.mp4) | The steps pass close to the lens. The camera stops briefly on the spire, pulls away from the blue crystal to reveal the court and races back up the steps. |

In [Review.html](Review.html), use **Gallery**, **Ruins**, **Shoal** and **Court** to jump to the new settings. Choose **Side by side** for synchronized playback or **Wipe** for a draggable divider. Keep the *Rapids* and *Undercurrent* folders together to compare cuts. The films play independently.

Use **1** or **2** to change the light, **3** to switch cuts, **4** for both and **5** for the wipe. Space plays or pauses. Left and right step by a frame, or by a second with Shift. **M** toggles sound and **F** toggles full screen.

## Shot timing

The clock starts 92 frames into the 60 fps master, at 215 BPM. [CameraMoves.h](Source/CameraMoves.h) places the fastest part of a move on a chosen beat. Foreground spacing makes the speed visible. [Sequence.h](Source/Sequence.h) controls the shot order and keeps shutter samples on the correct side of each cut.

| Score beats | Editable scene |
| --- | --- |
| 160–176, 208–224 | [Rapids.h](Source/Rapids.h) places the lights and glass along the gallery and the approach in [Current.h](Source/Current.h). |
| 256–320 | [Crossing.h](Source/Crossing.h) builds the bridge, cloth, birds and swimming fish. The water and postcard use the same wave height. |
| 320–384 | [Narrows.h](Source/Narrows.h) stages the chase and sunken window. [Flood.h](Source/Flood.h) brings the lights and fish back up to the boat. |
| 544–608 | [SecondFlight.h](Source/SecondFlight.h) follows the inside of the stair. [SunCourt.h](Source/SunCourt.h) sets the crystal, pipes, banners and last sprint above the water. |

## Rebuild

Both full cuts are 1920 × 1080 at 60 fps with 12,394 frames and 22 chapters. Run the following from [Source](Source) on a Mac with Metal, the Apple command line tools, Python 3, FFmpeg and ffprobe.

```sh
python3 -B editions.py AB
```

The films go in **Rebuild** and the silent segments in **Source/Render**. Use A or B for a single film. The renderer copies the stereo AAC track from the [original master](../Quiet%20opening/LORELEI.mp4). Use `--audio` for a relocated master. If the master is missing it uses the project MP3.

To rebuild the comparisons, keep the previous films in *Undercurrent* and install Pillow. Run these from [Source](Source) after the render.

```sh
python3 -B compare.py --clip water --stage Render --out "../Rebuild/River comparison.mp4"
python3 -B compare.py --clip stairs --stage Render --out "../Rebuild/Court comparison.mp4"
```

## References and credits

Music by [Camellia](https://www.youtube.com/watch?v=bef23j792eE). The visualizer informed the warm palette and the use of reflections within a steady frame. The [ADOFAI cutscene](https://www.youtube.com/watch?v=G6WpxJLc2ss) informed the changes of speed, the foreground steps and the pauses at the spire. The moves follow the timing of the local master. The [rhythm direction guide](https://github.com/novahanser/ai-motion-creation/tree/main/skills/direct-rhythm-pv) informed the separate timing of lights, camera and particles. The [boatman’s eye](Source/Art/Boatman.png) is mapped onto a curved relief using the original [portrait brief](Source/Art/Boatman.txt).

The sculpture is based on [Mariano Pinton’s 1979 Loreley](https://commons.wikimedia.org/wiki/Category:Loreley_(1979_by_Mariano_Pinton)). The sculpture study used these photographs.

- [Bornich, Germany – panoramio (1)](https://commons.wikimedia.org/wiki/File:Bornich%2C_Germany_-_panoramio_%281%29.jpg) by mroszewski, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- [Loreley – Scultore – Mariano Pinton – Lerino Vicenza 1979](https://commons.wikimedia.org/wiki/File:Loreley_%E2%80%93_Scultore_%E2%80%93_Mariano_Pinton_%E2%80%93_Lerino_Vicenza_1979_-_panoramio.jpg) by giggel, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).

The [postcard](Source/Art/Rhine.png) was generated for the film. Its [illustration notes](Source/Art/Illustration.txt) describe the composition. The sky maps are Poly Haven’s [Kloofendal](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) and [Qwantani Sunset](https://polyhaven.com/a/qwantani_sunset_puresky). Surface maps come from [Marble Rock 01](https://polyhaven.com/a/marble_rock_01), [Mossy Rock](https://polyhaven.com/a/mossy_rock) and [Rough Wood](https://polyhaven.com/a/rough_wood).
