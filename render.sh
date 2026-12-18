#!/usr/bin/env bash
set -euo pipefail
if [[ $# != 1 ]]; then
  printf 'Usage: %s /path/to/music.mp3\n' "$0" >&2
  exit 2
fi
music=$(realpath "$1")
cd "$(dirname "$0")"
mkdir -p work
cp artwork/小镇里的花.srt work/
run_dir=$(mktemp -d "$PWD/work/render.XXXXXXXX")
cp render/* "$run_dir/"
cd "$run_dir"
ln -s "$music" music.mp3
ffmpeg -nostdin -v error -i music.mp3 -map 0:a:0 -ar 16000 -ac 1 mono.wav
ffmpeg -nostdin -v error -i music.mp3 -map 0:a:0 -c:a aac -b:a 256k -map_metadata -1 song.m4a
python3 prep.py
bash build 1920
bounds=(0 845 1690 2533 3140 3741 4410 5060 5692 6435 7178 7517)
for ((i=0; i+1<${#bounds[@]}; i++)); do
  bash encode "${bounds[i]}" "${bounds[i+1]}"
done
bash reduce
for version in part high small; do
  python3 mux.py "$version"
done
