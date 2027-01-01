#!/bin/bash
# From Source, run bash Chamber/film.sh [output.blend].
set -euo pipefail
cd "$(dirname "$0")/.."
blender=${BLENDER:-/Applications/Blender.app/Contents/MacOS/Blender}
out=${1:-../Chamber.blend}
tmp=$(mktemp -d)
trap 'rm -f "$tmp"/*.dat "$tmp"/Cameras.txt "$tmp"/Chamber.wav "$tmp"/stage; rmdir "$tmp"' EXIT
clang++ -std=c++17 -O1 -ffast-math Chamber/stage.cpp -o "$tmp/stage"
"$tmp/stage" "$tmp"
ffmpeg -nostdin -v error -ss 28.333333333 -t 6.133333333 -i LORELEI.mp3 -map 0:a:0 \
    -af volume=-5dB -c:a pcm_s16le -ar 48000 -ac 2 "$tmp/Chamber.wav"
"$blender" --background --factory-startup --python-exit-code 3 --python Chamber/concert.py -- "$tmp" --save "$out"
