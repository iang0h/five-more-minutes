#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
frame=${1:-1548}
[[ $frame =~ ^[0-9]+$ ]] && ((frame>=0 && frame<5760)) || { echo 'Use a frame number from 0 to 5759'; exit 1; }
g++ -O3 -march=native -ffast-math -std=gnu++17 film.cpp -o build/preview
build/preview "$frame" "$((frame+1))" | ffmpeg -loglevel error -y -f rawvideo -s 1920x1080 -pix_fmt rgb24 -framerate 24 -i - -frames:v 1 -vf eq=saturation=1.09:contrast=1.04 "build/frame-$frame.png"
echo "Saved build/frame-$frame.png"
