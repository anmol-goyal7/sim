#!/usr/bin/env bash
# Record a running simulation window into media/<name>.mp4 and media/<name>.gif
# Usage: scripts/record.sh 01_cannonball2d
# Needs: wf-recorder, slurp, ffmpeg (Wayland / Hyprland)
set -euo pipefail

name="${1:?usage: scripts/record.sh <name>   e.g. 01_cannonball2d}"
root="$(cd "$(dirname "$0")/.." && pwd)"
out="$root/media"
mkdir -p "$out"

for tool in wf-recorder slurp ffmpeg; do
  command -v "$tool" >/dev/null || { echo "missing: $tool (sudo pacman -S --needed wf-recorder slurp ffmpeg)"; exit 1; }
done

echo "Drag a box around the simulation window. Press Ctrl+C to stop recording."
wf-recorder -g "$(slurp)" -f "$out/$name.mp4" -y || true

echo "Making GIF..."
ffmpeg -loglevel error -y -i "$out/$name.mp4" \
  -vf "fps=30,scale=480:-1:flags=lanczos,split[a][b];[a]palettegen[p];[b][p]paletteuse" \
  "$out/$name.gif"

ls -lh "$out/$name.mp4" "$out/$name.gif"
