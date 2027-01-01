#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -std=c++17 -fobjc-arc -O3 -framework Metal -framework Foundation \
    Conform.mm $(pkg-config --cflags --libs libavformat libavcodec libavutil) -o "$1"
