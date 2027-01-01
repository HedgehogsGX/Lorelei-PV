# LORELEI · Still water

[Watch Amber](A%20-%20Amber.mp4) · [Watch Daylight](B%20-%20Daylight.mp4) · [Compare cameras](Review.html) · [Watch the 27-second comparison](Camera%20comparison.mp4)

The camera stays level. In the opening, the water moves against a fixed hull-side view. The close-up of the print returns at the end with one petal on the paper. In the hall, the two lights circle the spire while it stays at the center of the picture.

**Amber** has warm light and violet reflections. **Daylight** uses a cooler window light and silver highlights. Both films use the same camera and the same audio. [Glass](../River%20memory/C%20-%20Glass.mp4) already has a fixed composition and remains unchanged.

## Comparing the cuts

In [Review.html](Review.html), select **Side by side** to put the previous cut first and the revised cut second. Both show the same moment. For a full-size comparison, switch between **Previous** and **Revised**, or choose **Wipe** and drag the divider. Keep the *River memory* and *Still water* folders beside each other. Each film also plays on its own.

Use **1** or **2** to select the lighting, **3** to switch camera versions, **4** to see both and **5** for the wipe. Space plays or pauses. The left and right arrows move by one frame, or by one second with Shift held. **M** toggles sound and **F** toggles full screen.

| Cue | Watch for |
| --- | --- |
| 0:00 | Light ripples along the hull. The waterline returns in the same place after the eye. |
| 0:28 | The red and blue lines pass in front of the spire, then behind it. |
| 0:46 | The hall holds for the first phrase. A short move toward the statue ends before the cut to silver. |
| 1:00 | The wide shot cuts to the face, then to the hand. The camera keeps a level horizon through both cuts. |
| 1:22 | The card falls past the boat. The first view stays still. The second tilts down once. |
| 2:18 | The opening rose fills the frame and the flowers reappear on the hand. |
| 2:33 | The lights climb the stair. One straight rise follows them before the cut to the spire. |
| 3:00 | Sunlight crosses the stone eyelid before the cut to the living eye. |
| 3:17 | The marble breaks into light. The stair stays in view after the figure has disappeared. |

## Source and playback

The two full films are 1920 × 1080, 60 fps and 12,394 frames each, with 22 chapters. The short [comparison](Camera%20comparison.mp4) shows Amber from 0:46.20 to 1:12.98, with the previous camera on the left. Only the excerpt has a short audio fade at each end.

[Sequence.h](Source/Sequence.h) defines the cuts and shutter boundaries. [Waterline.h](Source/Waterline.h) and [Approach.h](Source/Approach.h) stage the opening. [Current.h](Source/Current.h) and [Flood.h](Source/Flood.h) cover the chamber and the underwater passage. [ReturnLight.h](Source/ReturnLight.h), [Blossom.h](Source/Blossom.h), [SecondFlight.h](Source/SecondFlight.h) and [LastLight.h](Source/LastLight.h) cover the return to the surface through the last petal. [Print.metal](Source/Print.metal) handles both lighting treatments.

On a Mac with Metal, the Apple command line tools, Python 3, FFmpeg and ffprobe, run the following in [Source](Source).

```sh
python3 -B editions.py AB
```

This builds both films in **Rebuild** and keeps the silent segments in **Source/Render**. Use A or B to select one film. The renderer copies the stereo AAC track from the [original master](../Quiet%20opening/LORELEI.mp4). Use `--audio` to specify a relocated master. If it is missing, the project MP3 supplies the audio. The optional [comparison script](Source/compare.py) uses Pillow and the previous Amber film. Run `python3 -B compare.py --revised "../Rebuild/A - Amber.mp4" --out "../Rebuild/Camera comparison.mp4"` after rebuilding.

## References and credits

Music by [Camellia](https://www.youtube.com/watch?v=bef23j792eE). The linked visualizer informed the warm palette and the decision to let the light and reflections move within a fixed frame. The [ADOFAI cutscene](https://www.youtube.com/watch?v=G6WpxJLc2ss) informed the holds on the boat, hand and silver spire. The [rhythm direction guide](https://github.com/novahanser/ai-motion-creation/tree/main/skills/direct-rhythm-pv) informed the separate timing of lights, camera and particles. The 3D scenes use the project’s own assets. The [boatman’s eye](Source/Art/Boatman.png) is mapped onto a curved relief using the original [portrait brief](Source/Art/Boatman.txt).

The sculpture is based on [Mariano Pinton’s 1979 Loreley](https://commons.wikimedia.org/wiki/Category:Loreley_(1979_by_Mariano_Pinton)). The sculpture study used these photographs.

- [Bornich, Germany – panoramio (1)](https://commons.wikimedia.org/wiki/File:Bornich%2C_Germany_-_panoramio_%281%29.jpg) by mroszewski, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- [Loreley – Scultore – Mariano Pinton – Lerino Vicenza 1979](https://commons.wikimedia.org/wiki/File:Loreley_%E2%80%93_Scultore_%E2%80%93_Mariano_Pinton_%E2%80%93_Lerino_Vicenza_1979_-_panoramio.jpg) by giggel, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).

The [postcard](Source/Art/Rhine.png) was generated for the film. Its [illustration notes](Source/Art/Illustration.txt) describe the composition. The sky maps are Poly Haven’s [Kloofendal](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) and [Qwantani Sunset](https://polyhaven.com/a/qwantani_sunset_puresky). Surface maps come from [Marble Rock 01](https://polyhaven.com/a/marble_rock_01), [Mossy Rock](https://polyhaven.com/a/mossy_rock) and [Rough Wood](https://polyhaven.com/a/rough_wood).
