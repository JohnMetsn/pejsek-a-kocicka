// Pixel primitives with two interchangeable back ends, so the same scene code can be timed both ways:
//   GFX_FB: writes straight into the captured frame buffer (row info, so it clips to the round display)
//   GFX_GC: uses GContext calls (fill_rect / draw_pixel / draw_line / fill_circle)
#pragma once
#include <pebble.h>

typedef enum { GFX_FB, GFX_GC } GfxMode;

// Start a frame in the given mode. Returns false if the frame buffer could not be captured.
bool gfx_begin(GContext *ctx, GfxMode mode);
void gfx_end(void);
// Frame-buffer mode only: save / restore the whole visible screen to a W*H byte buffer
void gfx_save(uint8_t *buf, int w);
void gfx_restore(const uint8_t *buf, int w);

// Chunky mode (frame-buffer back end): every logical pixel (x,y) becomes a k x k block at (ox + k*x, oy + k*y).
// gfx_set_scale(1, 0, 0) returns to screen pixels. The characters and their props draw at k = 2.
void gfx_set_scale(int k, int ox, int oy);
int gfx_scale(void);
// Base y offset added to everything drawn afterwards (frame-buffer back end). 0 = none.
void gfx_set_base_y(int dy);

// Colours are Pebble ARGB8 bytes (0b11rrggbb); 0 = draw nothing.
void g_rect(int x, int y, int w, int h, uint8_t c);
void g_px(int x, int y, uint8_t c);
void g_line(int x0, int y0, int x1, int y1, uint8_t c);
void g_disc(int cx, int cy, int r, uint8_t c);       // the concept's disc(): row spans
void g_box(int x, int y, int w, int h, uint8_t fill); // 1 px black frame, optional fill

typedef struct { uint8_t w, h; const uint8_t *px; } Sprite;
void g_sprite(const Sprite *s, int x, int y, bool flip);

// 5x7 pixel font, sc = scale, outline colour 0 = none
int g_text_w(const char *s, int sc);
void g_text(const char *s, int x, int y, int sc, uint8_t col, uint8_t outline);

// Fixed-point helpers. Angles in Pebble TRIG units (0x10000 = full turn); results x65536.
static inline int32_t isin(int32_t a) { return sin_lookup(a & 0xFFFF); }
static inline int32_t icos(int32_t a) { return cos_lookup(a & 0xFFFF); }
// JS Math.round(n / d) for d > 0
static inline int rdiv(int32_t n, int32_t d) {
  int32_t q = 2 * n + d, dd = 2 * d;
  return q >= 0 ? q / dd : -((-q + dd - 1) / dd);
}
// angle for sin(t * k) with t in seconds: t_ms * k_milli / 1000 rad -> TRIG units
static inline int32_t ang_t(int32_t t_ms, int32_t k_milli) {
  return (int32_t)(((int64_t)t_ms * k_milli * 65536 / 6283185) & 0xFFFF);
}
// radians x1000 -> TRIG units
static inline int32_t ang_mrad(int32_t mrad) { return (int32_t)(((int64_t)mrad * 65536 / 6283) & 0xFFFF); }
