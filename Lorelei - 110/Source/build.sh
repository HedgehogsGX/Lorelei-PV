#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
DEST="${1:-./render}"
clang++ -std=c++17 -O1 -ffast-math -fobjc-arc Project.mm -framework Foundation -framework ImageIO -framework CoreGraphics -framework Metal -o "$DEST"
