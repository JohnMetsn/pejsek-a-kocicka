// Shared helpers for the 2x characters (acts.c = still activities, story.c = glance stories).
// Every coordinate here is in SCREEN pixels; the characters themselves draw as 2x2 pixel blocks.
#pragma once
#include "world.h"

typedef struct { int16_t x, y, w, h; } Box;  // screen px

// screen geometry for the current frame (set by actor_frame)
extern int A_W, A_H;
extern bool A_RND;
void actor_frame(int W, int H, bool round);
int a_vis_l(int y);  // first visible x of row y (the circle on round screens)
int a_vis_r(int y);  // last visible x of row y

// A character sprite at 2x, feet on (cx, ground_y). Returns its screen box.
// lift = px above the ground (jumps); flip mirrors (sprites face right unflipped).
Box actor(SprId id, int cx, int ground_y, bool flip, int lift);
// The box an actor would occupy, without drawing.
Box actor_box(SprId id, int cx, int ground_y, int lift);
// head point of an actor box (for bubbles): dog's head is at the front, cat's at the top
void actor_head(SprId id, Box b, bool flip, int16_t *hx, int16_t *hy);

// Draw ANY primitives at 2x: between actor_2x_begin/end, gfx calls take screen px / 2 coordinates
// relative to the origin (ox, oy). Use a2(x) to convert screen x to the 2x grid at that origin.
void actor_2x_begin(int ox, int oy);
void actor_2x_end(void);

// Speech bubble with the 5x7 font at 2x (big, readable). Kept on screen, inside the circle and below
// the HUD (min_y). Long texts wrap to 2 lines at a space. (x, y) = the speaker's head.
void bubble(int x, int y, const char *text, int min_y);
// Width the bubble needs (screen px) for a text
int bubble_w(const char *text);

// small integer helpers
static inline int a_clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static inline int a_min(int a, int b) { return a < b ? a : b; }
static inline int a_max(int a, int b) { return a > b ? a : b; }
static inline int a_abs(int a) { return a < 0 ? -a : a; }
// fixed-point: v * f / 65536 without int32 overflow
static inline int a_m16(int v, int32_t f) { return (int)(((int64_t)v * f) >> 16); }
// 0..65535 progress of t between t0 and t1 (clamped)
static inline int32_t a_prog(int32_t t, int32_t t0, int32_t t1) {
  if (t <= t0) return 0;
  if (t >= t1) return 65536;
  return (int32_t)(((int64_t)(t - t0) << 16) / (t1 - t0));
}
// ease in-out on a 0..65536 progress
static inline int32_t a_ease(int32_t u) { return (int32_t)(((int64_t)u * u >> 16) * (196608 - 2 * u) >> 16); }
// parabolic hop height for progress u (0..65536) with peak h
static inline int a_hop(int32_t u, int h) { return (int)((int64_t)4 * h * u / 65536 * (65536 - u) / 65536); }
