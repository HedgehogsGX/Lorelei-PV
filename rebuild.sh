#!/bin/bash
# Run on macOS with the dependencies in HANDOVER.md.
set -euo pipefail
cd "$(dirname "$0")"
root="$(pwd -P)"
films=(110 resonance refraction afterglow quiet river still undercurrent rapids)
usage() {
    echo "Usage: bash rebuild.sh all | {110|resonance|refraction|afterglow|quiet|river|still|undercurrent|rapids|soundtrack|blender} ..."
}
if [[ $# -eq 0 || "$1" == --help ]]; then usage; exit 0; fi
if [[ $# -eq 1 && "$1" == all ]]; then set -- "${films[@]}" soundtrack blender; fi
for key in "$@"; do
    case "$key" in
        110|resonance|refraction|afterglow|quiet|river|still|undercurrent|rapids|soundtrack|blender) ;;
        *) usage >&2; exit 2 ;;
    esac
done

for key in "$@"; do
    dest="$(mktemp -d "$root/Rebuild.$key.XXXXXXXX")"
    echo "Building $key in $dest"
    case "$key" in
        110|refraction)
            if [[ "$key" == 110 ]]; then src='Lorelei - 110/Source'; else src='F - Refraction/Source'; fi
            python3 -B "$src/deliver.py" --dest "$dest" --cache "$dest/plates"
            ;;
        resonance)
            # The original tools write one level above Source and read sibling editions.
            cp -R 'F - Resonance/Source' "$dest/Source"
            python3 -B "$dest/Source/finish.py" "$dest/plates"
            python3 -B "$dest/Source/compare.py" "$dest/plates"
            ;;
        quiet)
            src='Quiet opening/Source'
            python3 -B "$src/opening.py" --base 'Quiet opening/LORELEI.mp4' \
                --out "$dest/LORELEI.mp4" --preview "$dest/Opening.mp4"
            python3 -B "$src/Review/compare.py" --revision "$dest/LORELEI.mp4" --out "$dest/Compare.mp4"
            ;;
        afterglow|river|still|undercurrent|rapids)
            versions=AB
            case "$key" in
                afterglow) src='F - Afterglow/Source' ;;
                river) src='River memory/Source'; versions=ABC ;;
                still) src='Still water/Source' ;;
                undercurrent) src='Undercurrent/Source' ;;
                rapids) src='Rapids/Source' ;;
            esac
            python3 -B "$src/editions.py" "$versions" --stage "$dest/plates" --out "$dest"
            case "$key" in
                afterglow)
                    python3 -B tools/afterglow_previews.py "$dest" ;;
                still)
                    python3 -B "$src/compare.py" --revised "$dest/A - Amber.mp4" --out "$dest/Camera comparison.mp4" ;;
                undercurrent|rapids)
                    if [[ "$key" == rapids ]]; then water=River; stairs=Court; else water=Camera; stairs=Stair; fi
                    python3 -B "$src/compare.py" --clip water --stage "$dest/plates" --out "$dest/$water comparison.mp4"
                    python3 -B "$src/compare.py" --clip stairs --stage "$dest/plates" --out "$dest/$stairs comparison.mp4"
                    ;;
            esac
            ;;
        soundtrack)
            python3 -B Soundtrack/Source/long_version.py "$dest/LORELEI - G - Long version.wav"
            ;;
        blender)
            # These five shared studies use the original beat clock and its camera tables.
            src='River memory/Source'
            for study in Chamber Garden River Rose Sculpture; do
                case "$study" in
                    Chamber|Sculpture) bash "$src/$study/film.sh" "$dest/$study.blend" ;;
                    *) python3 -B "$src/$study/build.py" "$dest/$study.blend" ;;
                esac
                test -s "$dest/$study.blend"
            done
            ;;
    esac
    echo "Completed $key in $dest"
done
