# LORELEI · Soundtrack and picture timing

> **Historical study.** The notes below predate the [soundtrack edits](../Soundtrack/README.md). The [AWC video](AWC%20-%20G6WpxJLc2ss.mp4) is included in the handover release. The original search for alternate audio is recorded here for context.

At the time of this study, neither Music library match contained a distinct replacement passage. The [project MP3](../Rapids/Source/LORELEI.mp3) and both PV cuts were unchanged. The edit points, transition checks and audition file were pending.

The AWC2023 file matches the project MP3 byte for byte. The shorter 44.1 kHz file starts the same material about **1.033 seconds earlier**. After aligning it to the 48 kHz source, the musical content matches throughout the first 1:50. The lowest one-second average spectral similarity was 0.976 on a scale where 1 is identical, using 100 ms stereo windows up to 12 kHz. This compares the two local recordings only.

For a splice, use a recording of the reference with sound, or the changed section plus 3–5 seconds of common material on each side. Match both sides independently. A different offset at the exit would change where the rest of the picture lands. Preserve the original outside the two joins and audition the result separately.

## Why the second pass feels faster

The [AWC Chart Team cutscene](https://www.youtube.com/watch?v=G6WpxJLc2ss) reaches the near steps in **17.8 seconds on the first pass and 4.5 seconds on the return**. The wide shot, close-up and pullback all recur. The return cuts out most of the waiting time around the foreground movement.

![The two staircase passages and the measured horizontal position of the light](Stair%20timing.png)

At [1:03](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=63s) and [1:31](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=91s), track the dark cap at the bottom of the hanging white light. It moves left across the crystal, which stays close to center. In comparable one-second windows the cap moves from x ≈ 217 to 84 and from x ≈ 226 to 92 on a 270-pixel-wide image. Both passes cover about half the screen. The few pixels of measurement uncertainty make the small difference immaterial.

## Picture cues · reference clock only

Times are sampled positions in the muted video from 0:00 up to 1:50. The last sample was at 1:49.85. Ranges around flashes and dissolves describe visible transitions. The samples cannot establish exact edit frames, the original camera rig or the soundtrack offset.

| Reference time | What changes on screen |
| --- | --- |
| [0:00–0:14.5](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=0s) | Black gives way to the hull and water by 0:02. A narrow strip of reflections shifts under a nearly fixed diagonal. The shot fades back to black around 0:13. |
| [0:14.5–0:23.3](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=14s) | The small postcard holds on the bench. A much closer angle appears by 0:19, then a steep overhead view by 0:22. A warm flare covers the print. |
| [0:23.3–0:32.4](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=23s) | Tall grass fills the frame. The blades overlap the eye at 0:27.7–0:27.9. Color and focus change across the held face before water reappears at 0:32.3–0:32.4. |
| [0:32.4–0:44.5](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=32s) | The waterline returns with alternating cool and warm washes. The postcard appears over it, then cuts to a letterboxed stone hand between 0:41.1 and 0:41.2. The hand holds until the white flash. |
| [0:44.5–0:53.45](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=44s) | Leaves obscure the figure. A low close view arrives at 0:48.9–0:49.0, then a wide view at 0:51.1–0:51.3. The wide view settles before the short rush at 0:53.0–0:53.4. The spire resolves by 0:53.48. |
| [0:53.45–1:02.35](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=53s) | The steps wrap around the spire. The red and blue trails change angle while the central scale grows slowly. Most of the sudden enlargement happens between 1:02.30 and 1:02.40. |
| [1:02.35–1:11.28](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=62s) | The light crosses the close-up. The frame pulls back sharply around 1:06.7–1:06.8. Large steps sweep across the lower edge and recede. A dark pillar passes over the center near 1:10 before the bright stair landing. |
| [1:11.28–1:20.2](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=71s) | The near steps broaden under level credits. A flash at 1:15.6–1:15.8 leads to a new credit. The stairs curl into an overhead ring by 1:17. The center brightens and expands into white at 1:20.2. |
| [1:20.2–1:29.15](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=80s) | Horizontal streaks replace the radial rush. Fragmented highlights and foliage give way to the stair landing again. White at 1:28.0 clears to a small centered title by 1:28.25. The title holds until the next flare. |
| [1:29.15–1:33.65](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=89s) | The wide composition returns. It blends into the close-up around 1:31.2, opens back out around 1:32.5 and reaches the near steps by 1:33.7. A small gameplay inset is part of the upload. |
| [1:33.65–1:50](https://www.youtube.com/watch?v=G6WpxJLc2ss&t=93s) | The montage alternates stone, foliage, reflections, pillars and the earlier horizontal streak. The stair landing returns at 1:46. A gold rush peaks at 1:47.0. A brief line of type appears on black at 1:47.1, then the frame is black by 1:47.4. |

## Phrase lengths and the local cut

At the project's **215 BPM**, 16 beats take 4.47 seconds. The reference spans of roughly 8.9, 4.4 and 4.5 seconds from the first spire to the near steps fit a **32 + 16 + 16** beat grouping. The second pass fits about 16 beats total. The two spire entrances are 35.7 seconds apart, close to 128 beats. These are visual interval comparisons. The reference sound is needed to verify where the beats actually fall.

The [Rapids clock](../Rapids/Source/project.py) starts beat zero at frame 92 at 60 fps. The [first stair shot](../Rapids/Source/Approach.h) begins at beat 96, with the close-up at 106, the return to wide at 114 and the [near steps](../Rapids/Source/Spiral.h) at 118. That gives the first wide view **2.79 seconds** and the whole progression **6.14 seconds**. The difference between the two stair entrances, about 25.1 seconds, is a picture comparison only. Do not shift the audio by that amount.

Once the soundtrack is settled, the first timing decision is how long to let the wide view breathe. Keep the crystal easy to follow as the lights pass. On the return, shorten the lead-in and tail of the shot while preserving the one-second foreground sweep.
