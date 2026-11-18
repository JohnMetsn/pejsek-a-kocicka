#!/bin/sh
# Build the host renderer from the real sources and render states to PNG.  host/run.sh [STATE|all] [t_ms]
cd "$(dirname "$0")/.." || exit 1
mkdir -p host/out
cc -O1 -std=c11 -Wall -Wno-unused-function -Wno-unused-variable -Ihost/stub -Isrc/c -o host/render host/render.c host/gfx_host.c src/c/showcase.c src/c/assets.c src/c/plan.c src/c/scenes.c src/c/acts.c src/c/hud.c src/c/actor.c src/c/story.c $(ls src/c/phrases.c 2>/dev/null) -lm || exit 1
./host/render "${1:-all}" "${2:--1}" || exit 1
for f in host/out/*.ppm; do sips -s format png "$f" --out "${f%.ppm}.png" >/dev/null 2>&1 && rm "$f"; done
ls host/out | head -100
