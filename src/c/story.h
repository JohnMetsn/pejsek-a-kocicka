// Glance stories (story.c) and the phrase library (phrases.c).
// A story plays while World.look is true: a 4-10 s scripted moment in the current scene where the
// characters move across the screen, use the scene's platforms, play with the clock digits, unwrap
// a new toy (World.celebrate) and say something. acts.c calls these and draws no characters itself
// while a story plays (only its activity props).
#pragma once
#include "actor.h"

void story_prepare(int W, int H, bool round, const World *w, const Plan *p, SceneInfo *si);  // may set g_hudfx
void story_draw(int W, int H, bool round, const World *w, const Plan *p, SceneInfo *si);     // after the HUD
void story_front(int W, int H, bool round, const World *w, const Plan *p, const SceneInfo *si);  // bubbles, banners
// a line for this glance (never the same as the last few); NULL = stay quiet
const char *phrase_pick(const World *w, const Plan *p);

// the story id playing this glance (SID_* in story_ids.h), -1 = none / unwrap; valid after story_prepare
int story_current(void);
