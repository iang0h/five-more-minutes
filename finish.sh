#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
for i in {0..23}; do
  test -s "build/shot$i.mp4" || { echo "Missing shot $i" >&2; exit 1; }
  printf 'file shot%d.mp4\nduration 10\n' "$i"
done > build/sequence.txt
ffmpeg -loglevel error -y -f concat -safe 0 -i build/sequence.txt -i audio/harbour.m4a -map 0:v -map 1:a -c copy -video_track_timescale 24000 -movflags +faststart build/Five-More-Minutes-1080p.mp4
python3 verify.py build/Five-More-Minutes-1080p.mp4
