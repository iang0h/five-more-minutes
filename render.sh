#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
g++ -O3 -march=native -ffast-math -std=gnu++17 film.cpp -o build/film
python3 titles.py
render_shot() {
  local shot=$1
  local start=$((240 * shot))
  local offset=$((10 * shot))
  build/film "$start" "$((start + 240))" | ffmpeg -loglevel error -y -f rawvideo -s 1920x1080 -pix_fmt rgb24 -framerate 24 -i - -filter_threads 1 -vf "setpts=PTS+$offset/TB,eq=saturation=1.09:contrast=1.04,ass=story.ass,setpts=PTS-STARTPTS,format=yuv420p" -threads 1 -c:v libx264 -crf 17 -preset veryfast -video_track_timescale 24000 "build/tmp$shot.mp4"
  mv "build/tmp$shot.mp4" "build/shot$shot.mp4"
  echo "Rendered shot $shot"
}
export -f render_shot
if [[ ${1:-} == --shots ]]; then
  shift
  (( $# )) || { echo "Supply at least one shot ID" >&2; exit 1; }
  shots=("$@")
else
  (( $# <= 2 )) || { echo "Use --shots for a list" >&2; exit 1; }
  start=${1:-0}
  end=${2:-23}
  [[ $start =~ ^([0-9]|1[0-9]|2[0-3])$ && $end =~ ^([0-9]|1[0-9]|2[0-3])$ ]] && (( start <= end )) || exit 1
  mapfile -t shots < <(seq "$start" "$end")
fi
for i in "${shots[@]}"; do
  [[ $i =~ ^([0-9]|1[0-9]|2[0-3])$ ]] || { echo "Invalid shot ID $i" >&2; exit 1; }
done
printf '%s\n' "${shots[@]}" | sort -nu | xargs -P "${JOBS:-5}" -n 1 bash -eo pipefail -c 'render_shot "$0"'
