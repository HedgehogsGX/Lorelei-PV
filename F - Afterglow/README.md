# Lorelei · Afterglow

[Play Daylight](B%20-%20Daylight.mp4) · [Play Amber](A%20-%20Amber.mp4) · [Compare both](Review.html) · [Preview the garden](The%20garden%20-%20Daylight.mp4) · [Preview both staircase passes](Spire%20and%20return%20-%20Daylight.mp4)

**Daylight** follows the white lamps, blue sky and cooler silver of the reference. **Amber** warms the reflections and softens the green and red changes in the light. Both prints share the same camera, edit and [F mix](Source/LORELEI%20-%20F.wav). The earlier [Rapids](../Rapids/Review.html) films are separate.

In [Review.html](Review.html), press **1** or **2** to change the light, **4** to watch side by side or **5** to move a divider across the picture. Select a moment below the player, then press **L** to loop that section. **Space** plays or pauses. Arrow keys step by one frame. Hold Shift to step by a second. **M** toggles sound and **F** toggles full screen.

## Where to look

| F time | Picture |
| --- | --- |
| 0:14.49 | The camera moves with the boat so the postcard stays visible past the oarlock. |
| 0:23.42 | Wind bends the seed heads. The grass dissolves over the boatman’s eye. Cool and warm light cross the surface before the bells. |
| 0:44.59 | The garden opens. A bead rolls down a leaf, then the rose opens and drifts into the flooded gallery. |
| 1:02.45 | The pair of lights races between the piers. The camera slows as the statue comes into view and advances again through the glass. |
| 1:20.31 | A high view looks down through the stair. A brief portrait at 1:22.54 tips down to the hand. The falling drop cuts to the river and hits the surface at 1:28.12. |
| 1:47.10 | The fish pass the lens and carry the two lights through the sunken window. |
| 2:04.96 | The piano brings daylight back. Branches clear the hill, the wide shot pauses, then the camera rushes forward. |
| 2:13.89 | The spire holds the center. The light crosses at 2:23, followed by the pullback, the ivory stair and the dive. |
| 2:49.61 | The same approach contracts into four bars. The lamps retain their speed. The cut to the stair comes sooner. |
| 3:07.47 | The chimes settle into a wide reflection. The oarlock leads back to the boatman. |
| 3:20.87 | The camera rises above the spiral, comes back down, then stops as the figure dissolves. A petal remains on the print. |

## How F sets the timing

The Daylight previews are continuous excerpts with F audio. *The garden* starts at 0:44.6. *Spire and return* runs from 2:04.97 to 3:07.48 and has its own chapter markers.

The [F arrangement](../Soundtrack/E%20and%20F%20-%20Arrangement.md) restores 288 beats between the bells and the piano. For the reference passage after the bells, add **1:20.372** to the [picture study](../Reference%20study/Timing.md). The [reference](https://www.youtube.com/watch?v=G6WpxJLc2ss) informed the camera timing through its first 1:50. The last part follows F through the last drop and the return to the boat.

The first view of the spire gets 32 beats. The close pass and pullback get 16 beats each. On the return, those three views get 8, 4 and 4 beats. On a 270-pixel-wide projection, the bottom of the lamp moves from x = 218 to x = 79 in one second on both passes. The crystal stays at x = 135. These positions come from the new 3D cameras.

## Editable source

[Sequence.h](Source/Sequence.h) selects shots. [Afterglow.h](Source/Afterglow.h) times the opening, hill, spire and return. [Dew.h](Source/Dew.h) contains the moving leaf and [Rain.h](Source/Rain.h) the falling water. [LastLight.h](Source/LastLight.h) controls the final wide views. [Project timing](Source/project.py) lists the chapters. The clock in the original sets is offset from F so the water and other simulations keep their phase. Audio features use the actual F playback time.

Both films are 1920 × 1080 at 60 fps with 13,370 frames and 32 chapters. The local 48 kHz, 24-bit F WAV is the audio master. The MP4s encode stereo AAC directly from it without an additional level change. To render both films again, run this from [Source](Source) on a Mac with Metal, the Apple command line tools, Python 3, FFmpeg and ffprobe.

```sh
python3 -B editions.py AB
```

The movies go to **Rebuild** and intermediate footage to **Source/Render**. The F light curves are included. To recalculate them, use NumPy, SciPy and Pillow with the `music()` function in [prepare.py](Source/prepare.py).

## References and credits

Music by [Camellia](https://www.youtube.com/watch?v=bef23j792eE). The AWC Chart Team [ADOFAI video](https://www.youtube.com/watch?v=G6WpxJLc2ss) credits the cutscene to Ssimille. The [rhythm direction guide](https://github.com/novahanser/ai-motion-creation/tree/main/skills/direct-rhythm-pv) informed the separate timing of lights, camera and particles. The [boatman’s eye](Source/Art/Boatman.png) is mapped onto a curved relief using the original [portrait brief](Source/Art/Boatman.txt).

The sculpture is based on [Mariano Pinton’s 1979 Loreley](https://commons.wikimedia.org/wiki/Category:Loreley_(1979_by_Mariano_Pinton)). The sculpture study used these photographs.

- [Bornich, Germany – panoramio (1)](https://commons.wikimedia.org/wiki/File:Bornich%2C_Germany_-_panoramio_%281%29.jpg) by mroszewski, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- [Loreley – Scultore – Mariano Pinton – Lerino Vicenza 1979](https://commons.wikimedia.org/wiki/File:Loreley_%E2%80%93_Scultore_%E2%80%93_Mariano_Pinton_%E2%80%93_Lerino_Vicenza_1979_-_panoramio.jpg) by giggel, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).

The [postcard](Source/Art/Rhine.png) was generated for the film. Its [illustration notes](Source/Art/Illustration.txt) describe the composition. The sky maps are Poly Haven’s [Kloofendal](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) and [Qwantani Sunset](https://polyhaven.com/a/qwantani_sunset_puresky). Surface maps come from [Marble Rock 01](https://polyhaven.com/a/marble_rock_01), [Mossy Rock](https://polyhaven.com/a/mossy_rock) and [Rough Wood](https://polyhaven.com/a/rough_wood).
