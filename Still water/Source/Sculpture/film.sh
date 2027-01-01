#!/bin/bash
# From Source, run bash Sculpture/film.sh [output.blend] to build both scenes.
set -euo pipefail
cd "$(dirname "$0")/.."
blender=${BLENDER:-/Applications/Blender.app/Contents/MacOS/Blender}
out=${1:-../Loreley.blend}
if [[ ! -x "$blender" ]]; then
    echo "Set BLENDER to the full path of the Blender executable." >&2
    exit 1
fi
tmp=$(mktemp -d)
trap 'rm -f "$tmp"/{Cameras.txt,Plateau.txt,Monument.wav,aspen.dat,summer.dat,blades.dat,summit.dat,verge.dat,plateau}; rmdir "$tmp"' EXIT
clang++ -std=c++17 -O1 -ffast-math Sculpture/plateau.cpp -o "$tmp/plateau"
"$tmp/plateau" "$tmp"
ffmpeg -nostdin -v error -ss 19.400000000 -t 8.933333333 -i LORELEI.mp3 -map 0:a:0 \
    -af volume=-5dB -c:a pcm_s16le -ar 48000 -ac 2 "$tmp/Monument.wav"
"$blender" --background --factory-startup --python-exit-code 3 --python Sculpture/atelier.py -- \
    --motion "$tmp" --save "$out"
