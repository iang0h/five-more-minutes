#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
# Keep the previous master available during muxing and verification.
manifest=$(mktemp build/sequence.XXXXXXXX)
candidate=""
trap 'rm -f -- "$manifest" "$candidate"' EXIT
for i in {0..23}; do
  test -s "build/shot$i.mp4" || { echo "Missing shot $i" >&2; exit 1; }
  printf 'file shot%d.mp4\nduration 10\n' "$i"
done > "$manifest"
candidate=$(mktemp build/master.XXXXXXXX)
ffmpeg -loglevel error -y -f concat -safe 0 -i "$manifest" -i audio/harbour.m4a -map 0:v -map 1:a -c copy -video_track_timescale 24000 -movflags +faststart -f mp4 "$candidate"
python3 verify.py "$candidate"
mv -f -- "$candidate" build/Five-More-Minutes-1080p.mp4
