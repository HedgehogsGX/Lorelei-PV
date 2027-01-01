# LORELEI · G · Long version

[Listen with chapters](LORELEI%20-%20G%20-%20Long%20version.m4a) · [24-bit WAV](LORELEI%20-%20G%20-%20Long%20version.wav) · [Version F milestone](../Milestones/2026-12-30%20-%20LORELEI%20F%20-%20Full%20arrangement.zip)

G runs **6:14.642**. It adds 2:31.814 to [F](LORELEI%20-%20F%20-%20Full%20arrangement.wav) in two places. Both new sections use sounds from F and the [project song](../Rapids/Source/LORELEI.mp3). They keep the pulse at 215 BPM while changing the speed and pitch of individual samples.

| Time in G | What to listen for |
| --- | --- |
| 0:00–1:20.308 | F’s water, piano, hand percussion, bell break and first drop. |
| 1:20.308–2:13.889 | **New bass section.** A lower, half-time riff trades phrases with the faster synth. The responses shorten into a drum fill and vocal pickup. |
| 2:13.889–2:58.541 | F resumes at 1:20.308 and follows the original sequence up to the piano break. |
| 2:58.541–4:36.773 | **New piano and strings section.** Water and stretched piano give way to hand percussion. The string line from the MP3 enters at 3:34.261. It reaches full speed at 3:52.122. Shorter synth phrases answer the strings at 4:09.982. |
| 4:36.773–6:14.642 | F resumes at 2:04.959. The melodic drop lands at 5:21.424 and the final drop at 5:52.680. This entire closing sequence matches F sample for sample in the WAV. |

The new sections last 192 and 352 beats. The existing video renders have not been retimed. The stereo 48 kHz WAV measures −10.1 LUFS integrated and −1.1 dBTP. The M4A includes ten chapters for players that support them.

## Rebuild

The [arrangement script](Source/long_version.py) reads F and the project MP3 directly. With Python, NumPy, SciPy, SoundFile, FFmpeg and Rubber Band installed, run this from the project folder to render another WAV and M4A under fresh names.

```sh
python3 -B "Soundtrack/Source/long_version.py" "Soundtrack/G - New render.wav"
```
