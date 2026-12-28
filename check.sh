#!/usr/bin/env bash
# Run the motion checks without encoding the full film.
set -euo pipefail
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
for name in gait expression pickup carry offer harbour; do
  g++ -std=c++17 "tests/$name.cpp" -o "$work/$name"
  "$work/$name"
done
