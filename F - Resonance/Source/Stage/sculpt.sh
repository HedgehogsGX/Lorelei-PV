#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -f "$tmp/form"; rmdir "$tmp"' EXIT
clang++ -std=c++17 -O3 -ffast-math Sculpture/Loreley.cpp -o "$tmp/form"
"$tmp/form" "${1:-Art/Monument.mesh}" "${2:-1.025}" "${3:-192}" "${4:-1.0}"
