#!/bin/sh
# Compiles tools/story/stories.c into resources/data/stories.bin, src/c/story_ids.h, src/c/story_vm.h and
# tools/story/stories_blob.h (host). Run after editing a story; the SDK build packs the .bin as a raw resource.
cd "$(dirname "$0")/../.." || exit 1
python3 tools/story/stc.py
