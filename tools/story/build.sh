#!/bin/sh
# Host renderer with the story hooks (STORY=n forces a story). Usage: tools/story/build.sh [extra cc flags]
cd "$(dirname "$0")/../.." || exit 1
cc -O1 -std=c11 -Wall -Wextra -Wno-unused-parameter -Wno-unused-function -Wno-sign-compare -DSTORY_HOST "$@" -Ihost/stub -Isrc/c -o host/render_story host/render.c host/gfx_host.c src/c/showcase.c src/c/assets.c src/c/plan.c src/c/scenes.c src/c/acts.c src/c/hud.c src/c/actor.c src/c/story.c src/c/phrases.c -lm 2>&1 | grep -v "reducing alignment" | grep -E "story.c|phrases.c|error" 
exit 0
