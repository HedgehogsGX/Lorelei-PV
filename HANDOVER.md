# Editing and rebuilding Lorelei

Use the [README](README.md) to restore the production files or get a standalone review copy. The archived frame counts below describe the delivered films. Each edition keeps its own renderer and art folder. Edit the copy in the edition you intend to change. The paths in the next table describe each original script. The [launcher](rebuild.sh) uses separate output folders.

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

Use macOS with Metal and the Apple command line tools. Run `xcode-select --install` first if needed. For the full set, install Blender 4.4.3 at `/Applications/Blender.app` or set `BLENDER` to the absolute path of its executable. The Blender builds run in background mode. The comparison tools use macOS fonts including Avenir Next, Baskerville, Didot, Georgia and Menlo.

Run these commands from a fully restored checkout with Homebrew and Python available. The [package versions](requirements-rebuild.txt) were tested in a fresh CPython 3.9.6 environment on Apple silicon. For a newer Python installation, use a 3.9–3.12 interpreter for this environment.

```sh
brew install ffmpeg pkgconf rubberband
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -r requirements-rebuild.txt
pkg-config --modversion libavformat libavcodec libavutil
ffmpeg -hide_banner -encoders | grep libx264
```

The renderer compiles Objective-C++ with Clang and loads Metal shaders at runtime. FFmpeg must provide ffprobe and the libx264 encoder. The Resonance edit needs the FFmpeg headers and libraries listed above. The two short films and Refraction use Python's standard library. Blender and Rubber Band are only needed for the studies and G soundtrack respectively.

## Run the complete rebuild

Allow about 45 GB free before the initial restore and full render. The run on an Apple M4 took about three hours for all nine film editions, including comparisons and previews. Keep the Mac plugged in. After activating the environment, run

```sh
python3 handover.py --check
caffeinate -i bash rebuild.sh all
```

Each target prints its output directory, named `Rebuild.<target>.<unique suffix>` at the repository root. The MP4s are in the top level of each directory. Some targets retain silent segments, a working source copy or intermediate files there. A fresh run leaves older outputs in place. For a subset or to restart at a particular target, pass one or more names, for example `bash rebuild.sh refraction resonance`.

| Target | Deliveries | Inputs shared with another edition |
| --- | --- | --- |
| `110` | Two 110-second prints | The C and F masters are in the source folder. |
| `resonance` | Full film and before/after comparison | Delivered Refraction and Afterglow Daylight films |
| `refraction` | Full film and first 110 seconds | Delivered Afterglow Daylight |
| `afterglow` | Amber, Daylight and two continuous previews | The local F master drives both prints. |
| `quiet` | Master, opening and comparison | The opening is rendered and joined to the delivered master at frame 1,700. The comparison uses the included silent reference. |
| `river` | Amber, Daylight and Glass | Quiet opening supplies the original AAC. |
| `still`, `undercurrent`, `rapids` | Two prints per edition and five comparisons in total | Quiet opening supplies AAC. Each comparison uses the preceding edition. |
| `soundtrack` | G as a 24-bit WAV and chaptered M4A | F WAV and the original project MP3 |
| `blender` | Chamber, Garden, River, Rose and Sculpture scenes | The shared studies use the original shot clock, MP3, camera helpers and score tables in `River memory/Source`. |

**Source boundaries.** The launcher uses the release masters for edits that depend on them. Rebuilding one edition leaves the inputs to every other edition unchanged. The WAV masters A–F, supplied reference footage, artwork and milestone archives are restored inputs. The handover contains their delivered files. Recording sessions and editable source material for those inputs are outside this project.

For Blender, use `bash rebuild.sh blender`. Some later editions retain study scripts that refer to the earlier camera rig. Their local source folders lack parts of that rig or use a different beat clock. The launcher runs the five shared exports with their matching original rig. These are scene studies, while the full films use the Metal renderer.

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

## What the restore test verified

A clean GitHub clone and the `handover-v1` release restored all 1,222 production files. Every size and SHA-256 matched [the inventory](handover.csv). The builds used a fresh Python environment with access to the original user home and outbound network blocked.

All nine editions ran at full length. FFmpeg decoded all 27 outputs, including previews and comparisons, across 221,612 frames. Frame counts, dimensions, frame rates, chapter counts and audio streams matched the delivered versions.

- 13 MP4s matched byte for byte. Two more had identical audio and video streams with different container bytes.
- The other 12 had different video encodes. Comparing every frame at 320 × 180 gave a mean structural similarity (SSIM) above 0.9994 for each video. Use the release downloads whenever you need the exact original bytes.
- The G WAV and M4A both matched their original SHA-256 checksums.
- All five Blender scenes reopened and produced audible mixdowns after their temporary WAVs were removed. The scenes store the audio internally, even if a strip still shows a temporary source path.

## Preserve the handover

- The `handover-v1` tag pairs a Git snapshot with its release media. The 1,222 rows in [handover.csv](handover.csv) cover the project tree, including the supplied AWC video. Each row gives the local path, byte count, SHA-256 and, for release files, the download name.
- Run `python3 handover.py --check` on a restored copy **before editing**. It checks the archived bytes and reports intentional edits as changes. Git tracks sources. The restored MP4s, three milestone ZIPs and G WAV are ignored by Git. The optional review ZIP duplicates the short review for convenient sharing.
- Preserve the three original ZIPs and their matching `.sha256` files in `Milestones/`. On macOS, verify them separately with `(cd Milestones && shasum -a 256 -c *.sha256)`.
- For future handovers, commit edited source, publish new media under a new release tag, and update the file inventory, release tag in `handover.py` and README downloads together. Keep previous releases available to older checkouts.
