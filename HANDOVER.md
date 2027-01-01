# Editing and rebuilding Lorelei

Use the [README](README.md) to restore the production files or get a standalone review copy. The archived frame counts below describe the delivered films. Each edition keeps its own renderer and art folder. Edit the copy in the edition you intend to change.

## Choose the edit

| Work | Entry points | Dependencies and outputs |
| --- | --- | --- |
| Rebuild the two short films | [Shot boundaries and cameras](Lorelei%20-%20110/Source/Refraction.h), [light and color](Lorelei%20-%20110/Source/Develop.metal), [chapters and export](Lorelei%20-%20110/Source/deliver.py) | Git includes the C and F WAVs, measured light and type masks. Both MP4s go to `Lorelei - 110/Rebuild/`. |
| Change the full F edit | [Resonance edit and light cues](F%20-%20Resonance/Source/score.py), [cameras](F%20-%20Resonance/Source/Stage/Resonance.h), [final orbit](F%20-%20Resonance/Source/Stage/LastLight.h) | Restore `--only resonance`. The edit reads the full Refraction film and Afterglow Daylight. The comparison reads the F WAV as well. Use the isolated build below. |
| Follow reference picture timing | [Refraction assembly](F%20-%20Refraction/Source/deliver.py), [shot timing](F%20-%20Refraction/Source/Refraction.h) | Restore `--only refraction`. Daylight supplies unchanged footage and audio. Full and opening MP4s go to `F - Refraction/Rebuild/`. |
| Regenerate the base F prints | [Afterglow sequence](F%20-%20Afterglow/Source/Sequence.h), [print selection](F%20-%20Afterglow/Source/editions.py) | The local F WAV drives Amber and Daylight. Outputs go to `F - Afterglow/Rebuild/` and silent passes to `Source/Render/` inside the edition. |

**Keep the clocks separate.** Both short films use the same 6,600 frames. C follows the reference opening. F adds 288 beats at 0:44.59. Refraction keeps the first 110 seconds on reference picture time. Resonance follows the longer musical arrangement. Its edit counts beat zero at 44.587 seconds, which is beat 96 in the stage renderer.

The AWC video in `Reference study/` is used by the two comparison pages and for optional light measurements. The included tables let you rebuild without regenerating those measurements. The G long version is a separate audio study. Its [rebuild instructions](Soundtrack/G%20-%20Long%20version.md) cover SciPy, SoundFile and Rubber Band.

## Set up a render Mac

Use a Mac with Metal, Apple command line tools, Python 3.9+, FFmpeg with libx264, and ffprobe. The renderers compile from Objective-C++ and load Metal shaders at runtime. The full Resonance edit also needs NumPy, pkg-config and the FFmpeg development libraries. Its comparison uses Pillow and the macOS Baskerville, Avenir Next and Menlo fonts.

With Homebrew installed, the following sets up the full film tools. Run `xcode-select --install` first if the Apple tools are missing. Run commands in this guide from the project root.

```sh
brew install ffmpeg pkgconf
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install numpy Pillow
pkg-config --modversion libavformat libavcodec libavutil
```

The handover was checked with Apple M4, Apple Clang 21, FFmpeg 9.0.2, Python 3.9.6, NumPy 2.0.2 and Pillow 11.2.1. Those versions describe the check environment. The core 110 and Refraction scripts use Python's standard library. Optional Blender studies and audio analysis scripts have separate dependencies.

### Try six silent frames

This compiles the camera and finishing pass, then renders frames 864 through 869 as a small H.264 clip. Use a fresh cache for changed shots.

```sh
cache="$(mktemp -d)"
python3 -B 'Lorelei - 110/Source/deliver.py' build --cache "$cache"
LORELEI_VERSION=B bash 'Lorelei - 110/Source/encode.sh' "$cache/camera" 320 1 1 60 .54 864 870 "$cache/preview.mp4"
ffprobe -v error -select_streams v:0 -show_entries stream=codec_name,width,height,nb_frames -of csv "$cache/preview.mp4"
```

Expect `stream,h264,320,180,6`. The preview and compiled tools are in the temporary directory printed by `echo "$cache"`.

### Render a delivery

Run only the entry point for the edition you need. The short edition can be rendered directly from a clone.

```sh
python3 -B 'Lorelei - 110/Source/deliver.py'
```

For Refraction, restore the Daylight input and render both lengths.

```sh
python3 handover.py --only refraction
python3 -B 'F - Refraction/Source/deliver.py'
```

For Resonance, the original scripts write directly above their Source directory. The following uses a separate copy so the archived MP4s stay intact. Keep this copy at the project root, alongside the other editions. Make source edits in `F - Resonance/Source` before copying. For another run, choose a fresh output directory.

```sh
python3 handover.py --only resonance
build="$(mktemp -d "$PWD/Rebuild.XXXXXXXX")"
cp -R 'F - Resonance/Source' "$build/Source"
python3 -B "$build/Source/finish.py" "$build/plates"
python3 -B "$build/Source/compare.py" "$build/plates"
echo "$build"
```

The two short prints have 6,600 frames each. The full F films have 13,370. Both formats use 1920 × 1080, 60 fps and 48 kHz stereo. To inspect a rebuilt file, substitute its path below.

```sh
ffprobe -v error -show_entries stream=codec_type,width,height,r_frame_rate,nb_frames,sample_rate,channels -of compact 'Lorelei - 110/Rebuild/LORELEI - 110.mp4'
```

For earlier editions, use the linked notes in the [edition index](README.md#continue-production). Several use `Quiet opening/LORELEI.mp4` for audio or rely on a previous edition for comparisons. Restore the entire project to work across editions.

## Preserve the handover

- The `handover-v1` tag pairs a Git snapshot with its release media. The 1,222 rows in [handover.csv](handover.csv) cover the project tree, including the supplied AWC video. Each row gives the local path, byte count, SHA-256 and, for release files, the download name.
- Run `python3 handover.py --check` on a restored copy **before editing**. It checks the archived bytes and reports intentional edits as changes. Git tracks sources. The restored MP4s, three milestone ZIPs and G WAV are ignored by Git. The optional review ZIP duplicates the short review for convenient sharing.
- Preserve the three original ZIPs and their matching `.sha256` files in `Milestones/`. On macOS, verify them separately with `(cd Milestones && shasum -a 256 -c *.sha256)`.
- For future handovers, commit edited source, publish new media under a new release tag, and update the file inventory, release tag in `handover.py` and README downloads together. Keep previous releases available to older checkouts.
