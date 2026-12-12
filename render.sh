#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
clang++ -std=c++17 -O3 afterglow.cpp -o "$tmp/synth"
"$tmp/synth" | ffmpeg -hide_banner -loglevel error -f f32le -ar 48000 -ac 2 -i - \
    -c:a pcm_s24le -metadata title=Afterglow -metadata genre=Synthwave "$tmp/Afterglow.wav"
ffmpeg -hide_banner -loglevel error -i "$tmp/Afterglow.wav" -c:a libmp3lame -b:a 320k \
    -metadata title=Afterglow -metadata genre=Synthwave -metadata TBPM=119 "$tmp/Afterglow.mp3"
mv "$tmp"/Afterglow.{wav,mp3} .
