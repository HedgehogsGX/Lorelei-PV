# LORELEI · Quiet opening

[Watch the opening](Opening.mp4) · [Play the full film](LORELEI.mp4) · [Compare the two cuts](Compare.mp4) · [Review frame by frame](Review.html)

The opening now has six slow shots. The camera drifts across the Rhine, moves with the boat over the postcard, and passes the brass oarlock. Light on the water dissolves into the carved hand. The camera draws back through the aspens and holds its direction into the light.

The staircase enters at **0:28.33**. From that frame onward, the footage matches the previous cut. The film keeps the same soundtrack, 20 chapters and 12,394 frames at 1920 × 1080, 60 fps. The 31-second preview includes the first staircase shot and fades its audio at the end.

## How to compare

The comparison plays the opening at normal speed with the earlier cut on the left. The graph shows camera roll in world coordinates. The postcard and oarlock cameras are fixed to the boat, so its gentle tilt also appears in their readings. In the frame-by-frame viewer, select Compare and drag the divider. The player uses a [silent reference clip](Source/Review/Reference.mp4) for the first 1,700 frames and returns to the full picture at the staircase.

## Edit and rebuild

[Prelude.h](Source/Prelude.h) contains all six moves. [Project.mm](Source/Project.mm) renders both views during the short dissolves. [opening.py](Source/opening.py) joins the new footage to the current master at the staircase.

On macOS with Metal, Apple command line tools, Python 3 and FFmpeg with ffprobe, run these commands from [Source](Source) to render a fresh opening and assemble a separate copy.

```sh
python3 opening.py --base ../LORELEI.mp4 --out ../Rebuild.mp4 --preview ../Rebuild-opening.mp4
```

## Visual references and credits

Music by [Camellia](https://www.youtube.com/watch?v=bef23j792eE).

The opening draws on the staging and camera movement in the [ADOFAI video](https://www.youtube.com/watch?v=G6WpxJLc2ss). The [rhythm direction guide](https://github.com/novahanser/ai-motion-creation/tree/main/skills/direct-rhythm-pv) inspired the separate timings for the camera, light and debris on musical accents.

The sculpture is based on [Mariano Pinton’s 1979 Loreley](https://commons.wikimedia.org/wiki/Category:Loreley_(1979_by_Mariano_Pinton)). The sculpture study used these photographs.

- [Bornich, Germany – panoramio (1)](https://commons.wikimedia.org/wiki/File:Bornich%2C_Germany_-_panoramio_%281%29.jpg) by mroszewski, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- [Loreley – Scultore – Mariano Pinton – Lerino Vicenza 1979](https://commons.wikimedia.org/wiki/File:Loreley_%E2%80%93_Scultore_%E2%80%93_Mariano_Pinton_%E2%80%93_Lerino_Vicenza_1979_-_panoramio.jpg) by giggel, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).

The [postcard](Source/Art/Rhine.png) was generated for the film. Its [illustration notes](Source/Art/Illustration.txt) describe the composition. The sky maps are Poly Haven’s [Kloofendal](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) and [Qwantani Sunset](https://polyhaven.com/a/qwantani_sunset_puresky). Surface maps come from [Marble Rock 01](https://polyhaven.com/a/marble_rock_01), [Mossy Rock](https://polyhaven.com/a/mossy_rock) and [Rough Wood](https://polyhaven.com/a/rough_wood).
