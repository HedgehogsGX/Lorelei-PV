# Lorelei PV

[![Three lighting treatments in River memory](River%20memory/Source/Previews/Triptych.jpg)](River%20memory/README.md)

Nine editions of a 3D music film, with the Metal renderer, art, camera and lighting cues, soundtracks, and review players. Start with **Lorelei 110** to compare the two mixes against the AWC reference. For the full F arrangement, start with **Resonance**.

## Watch or review

You can download these files without cloning the repository. If access is restricted, sign in to GitHub with an account that has access.

| Download | What to look for |
| --- | --- |
| [110-second review ZIP · 881 MB](https://github.com/HedgehogsGX/Lorelei-PV/releases/download/handover-v1/Lorelei-110-Review.zip) | Extract the whole folder and open **Review.html** in Chrome. Compare the reference and the 3D cut, switch music at the same frame, or drag the divider. |
| [110 · reference mix](https://github.com/HedgehogsGX/Lorelei-PV/releases/download/handover-v1/LORELEI-110.mp4) · [110 · F mix](https://github.com/HedgehogsGX/Lorelei-PV/releases/download/handover-v1/LORELEI-110-F.mp4) | Two standalone 1:50 films. The picture is identical. Listen for the change at 0:44.59. |
| [Resonance · 3:42.83](https://github.com/HedgehogsGX/Lorelei-PV/releases/download/handover-v1/LORELEI-Resonance.mp4) | The full cut follows the musical phrases of F, including the added 288 beats. |
| [Refraction · 3:42.83](https://github.com/HedgehogsGX/Lorelei-PV/releases/download/handover-v1/LORELEI-Refraction.mp4) · [Before and after · 1:33](https://github.com/HedgehogsGX/Lorelei-PV/releases/download/handover-v1/F-Resonance-F-Before-and-After.mp4) | Refraction follows the picture clock of the reference for 110 seconds. The comparison puts it beside Resonance from 0:41 to 2:14. |

## Get the working project

Git contains the editable sources and render inputs. The [handover-v1 release](https://github.com/HedgehogsGX/Lorelei-PV/releases/tag/handover-v1) holds the films, reference, long WAV and original milestone ZIPs. **Cloning alone leaves out those 33 files.** The review ZIP above is an optional convenience copy.

With [Git](https://git-scm.com/), [GitHub CLI](https://cli.github.com/) and Python 3.9 or later, run the following. Skip login if already signed in. Allow about 20 GB of free space for a full checkout before rendering.

```sh
gh auth login
gh repo clone HedgehogsGX/Lorelei-PV
cd Lorelei-PV
python3 handover.py
```

On Windows use `py -3` in place of `python3`. The script puts media back under the correct filenames and checks all **1,222 production files** against [handover.csv](handover.csv). A complete checkout contains 17.29 GB of production files. Keep the edition folders together so their relative links resolve.

| Task | Command from the repository root |
| --- | --- |
| Restore the short review and its reference, 0.88 GB | `python3 handover.py --only 110` |
| Restore Refraction, the reference and Daylight, 2.02 GB | `python3 handover.py --only refraction` |
| Restore Resonance, its comparison and both input films, 2.55 GB | `python3 handover.py --only resonance` |
| See release filenames and destinations | `python3 handover.py --list` |
| Check a complete handover offline | `python3 handover.py --check` |

Re-run the same command after an interrupted download. Existing files are preserved. If a file differs, move it aside before restoring its archived copy. For a manual download, place the individual release files together and run `python3 handover.py --from-dir "/path/to/downloads"`. The edition pages use local media links, so open their **Review.html** files from disk after restoring.

## Continue production

After restoring the project, [set up the render Mac](HANDOVER.md#set-up-a-render-mac). Use `bash rebuild.sh 110` for the two short films or `bash rebuild.sh all` for all nine editions, their previews and comparisons, the G soundtrack and the five Blender studies. Each target writes into a fresh folder and preserves the delivered files.

The [rebuild guide](HANDOVER.md#run-the-complete-rebuild) lists individual targets, dependencies and the differences between the original masters and fresh renders.

| Edition | Working notes |
| --- | --- |
| [Lorelei 110](Lorelei%20-%20110/README.md) | Two 6,600-frame prints, lighting measurements and the 110-second shot list. |
| [F · Resonance](F%20-%20Resonance/README.md) | Full music-led edit, beat positions and three new camera passes. |
| [F · Refraction](F%20-%20Refraction/README.md) | Reference-timed opening and full-length conform. |
| [F · Afterglow](F%20-%20Afterglow/README.md) | Amber and Daylight prints. Daylight feeds both full-length edits above. |
| [Rapids](Rapids/README.md) · [Undercurrent](Undercurrent/README.md) · [Still water](Still%20water/README.md) | Earlier camera, river, stair and lighting comparisons. |
| [River memory](River%20memory/README.md) · [Quiet opening](Quiet%20opening/README.md) | Three visual treatments and the original opening master. |

[Soundtracks A and B](Soundtrack/README.md) · [C](Soundtrack/C%20-%20Reference%20first.md) · [D](Soundtrack/D%20-%20Continuous.md) · [E and F](Soundtrack/E%20and%20F%20-%20Arrangement.md) · [G](Soundtrack/G%20-%20Long%20version.md) · [Timing study](Reference%20study/Timing.md) · [Milestone checksums](Milestones)

Music by Camellia. The AWC Chart Team reference credits Ssimille for the cutscene. See the [production credits](Lorelei%20-%20110/README.md#references-and-credits) for the sculpture, photographs, illustration and surface maps.
