#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
ffmpeg -loglevel error -y -threads 3 -i build/Five-More-Minutes-1080p.mp4 -vf scale=640:360 -threads 4 -c:v libx264 -b:v 335k -maxrate 540k -bufsize 1080k -preset veryfast -c:a aac -b:a 64k -ac 1 -movflags +faststart docs/screening.mp4
