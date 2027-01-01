#!/bin/bash
# Usage: bash encode.sh RENDERER WIDTH QUALITY SAMPLES FPS ANGLE FIRST_FRAME END_FRAME VIDEO_PATH [CRF]
set -euo pipefail
cd "$(dirname "$0")"
renderer="$1"; w="$2"; q="$3"; n="$4"; fps="$5"; angle="$6"; first="$7"; last="$8"; dest="$9"; crf="${10:-15}"
h=$((w*9/16))
# The studies starting within sections get clean edit points. First
# frames of sections are already IDRs. Keep offsets relative to this clip.
force="expr:eq(n,0)"
if [ "$fps" = 60 ]; then
    for mark in 1164 2068 2236 2638 8130 8666 9134 10340; do
        if [ "$mark" -gt "$first" ] && [ "$mark" -lt "$last" ]; then
            force="$force+eq(n,$((mark-first)))"
        fi
    done
fi
"$renderer" "$w" "$q" "$n" "$fps" "$angle" - "$first" "$last" | \
  ffmpeg -nostdin -hide_banner -loglevel error -y -f rawvideo -pix_fmt rgba -s:v "${w}x${h}" -framerate "$fps" -i pipe:0 \
  -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p' \
  -c:v libx264 -preset fast -crf "$crf" -profile:v high -threads 4 -g "$((fps*2))" -keyint_min 10 -force_key_frames "$force" -forced-idr 1 \
  -colorspace bt709 -color_trc bt709 -color_primaries bt709 -color_range tv -video_track_timescale 60000 -movflags +faststart -an "$dest"
frames=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$dest")
if [ "$frames" -ne "$((last-first))" ]; then echo "Expected $((last-first)) frames, got $frames" >&2; exit 4; fi
