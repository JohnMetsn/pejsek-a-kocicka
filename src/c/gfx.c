#include "gfx.h"

#define MAXH 260

static GfxMode s_mode;
static GContext *s_ctx;
static GBitmap *s_fb;
static GBitmapDataRowInfo s_rows[MAXH];
static int s_h;
static uint8_t s_stroke, s_fill;
static int s_k = 1, s_ox, s_oy;
static int s_by;                  // base y offset for every drawing call (Timeline Quick View lifts the world)
void gfx_set_base_y(int dy) { s_by = dy; }   // chunky mode: logical pixel (x,y) -> k x k block at (ox + k*x, oy + k*y)
void gfx_set_scale(int k, int ox, int oy) { s_k = k < 1 ? 1 : k; s_ox = ox; s_oy = oy; }
int gfx_scale(void) { return s_k; }  // last colours set on the GContext (avoid redundant calls)

extern const uint8_t SPR_PAL_EXT[16];

bool gfx_begin(GContext *ctx, GfxMode mode) {
  s_ctx = ctx;
  s_mode = mode;
  s_stroke = s_fill = 0;
  if (mode == GFX_GC) {
    graphics_context_set_antialiased(ctx, false);
    graphics_context_set_stroke_width(ctx, 1);
    return true;
  }
  s_fb = graphics_capture_frame_buffer(ctx);
  if (!s_fb) return false;
  GRect b = gbitmap_get_bounds(s_fb);
  s_h = b.size.h > MAXH ? MAXH : b.size.h;
  for (int y = 0; y < s_h; y++) s_rows[y] = gbitmap_get_data_row_info(s_fb, y);
  return true;
}

void gfx_end(void) {
  if (s_mode == GFX_FB && s_fb) graphics_release_frame_buffer(s_ctx, s_fb);
  s_fb = NULL;
}

static inline void gc_fill(uint8_t c) {
  if (c != s_fill) { s_fill = c; graphics_context_set_fill_color(s_ctx, (GColor){.argb = c}); }
}
static inline void gc_stroke(uint8_t c) {
  if (c != s_stroke) { s_stroke = c; graphics_context_set_stroke_color(s_ctx, (GColor){.argb = c}); }
}

// frame buffer span: clipped to the row's visible range (round display rows are shorter)
static inline void fb_span1(int x0, int x1, int y, uint8_t c) {
  y += s_by;
  if (y < 0 || y >= s_h) return;
  GBitmapDataRowInfo *r = &s_rows[y];
  if (x0 < r->min_x) x0 = r->min_x;
  if (x1 > r->max_x) x1 = r->max_x;
  if (x0 > x1) return;
  memset(r->data + x0, c, x1 - x0 + 1);
}
static inline void fb_span(int x0, int x1, int y, uint8_t c) {
  if (s_k == 1) { fb_span1(x0, x1, y, c); return; }
  int yy = s_oy + y * s_k;
  for (int j = 0; j < s_k; j++) fb_span1(s_ox + x0 * s_k, s_ox + x1 * s_k + s_k - 1, yy + j, c);
}
static inline void fb_px(int x, int y, uint8_t c) {
  if (s_k != 1) { fb_span(x, x, y, c); return; }
  y += s_by;
  if (y < 0 || y >= s_h) return;
  GBitmapDataRowInfo *r = &s_rows[y];
  if (x < r->min_x || x > r->max_x) return;
  r->data[x] = c;
}

void g_rect(int x, int y, int w, int h, uint8_t c) {
  if (!c || w <= 0 || h <= 0) return;
  if (s_mode == GFX_GC) {
    gc_fill(c);
    graphics_fill_rect(s_ctx, GRect(x, y, w, h), 0, GCornerNone);
    return;
  }
  for (int j = y; j < y + h; j++) fb_span(x, x + w - 1, j, c);
}

void g_px(int x, int y, uint8_t c) {
  if (!c) return;
  if (s_mode == GFX_GC) {
    gc_stroke(c);
    graphics_draw_pixel(s_ctx, GPoint(x, y));
    return;
  }
  fb_px(x, y, c);
}

void g_line(int x0, int y0, int x1, int y1, uint8_t c) {
  if (!c) return;
  if (s_mode == GFX_GC) {
    gc_stroke(c);
    graphics_draw_line(s_ctx, GPoint(x0, y0), GPoint(x1, y1));
    return;
  }
  int dx = x1 > x0 ? x1 - x0 : x0 - x1, sx = x0 < x1 ? 1 : -1;
  int dy = -(y1 > y0 ? y1 - y0 : y0 - y1), sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;
  for (int n = 0; n < 999; n++) {
    fb_px(x0, y0, c);
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

static int isqrt(int v) {
  if (v <= 0) return 0;
  int r = 0;
  while ((r + 1) * (r + 1) <= v) r++;
  return r;
}

void g_disc(int cx, int cy, int r, uint8_t c) {
  if (!c) return;
  if (s_mode == GFX_GC) {
    gc_fill(c);
    graphics_fill_circle(s_ctx, GPoint(cx, cy), r);
    return;
  }
  for (int y = -r; y <= r; y++) {
    int v = r * r - y * y;
    int hw = isqrt(v);
    if (100 * v >= (10 * hw + 7) * (10 * hw + 7)) hw++;  // floor(sqrt(v) + .3)
    fb_span(cx - hw, cx + hw, cy + y, c);
  }
}

void g_box(int x, int y, int w, int h, uint8_t fill) {
  if (fill) g_rect(x, y, w, h, fill);
  g_rect(x, y, w, 1, GColorBlackARGB8);
  g_rect(x, y + h - 1, w, 1, GColorBlackARGB8);
  g_rect(x, y, 1, h, GColorBlackARGB8);
  g_rect(x + w - 1, y, 1, h, GColorBlackARGB8);
}

// 4 bpp sprite, high nibble = left pixel, index 0 transparent. Drawn as horizontal runs.
void g_sprite(const Sprite *s, int x, int y, bool flip) {
  int bpr = (s->w + 1) >> 1;
  for (int j = 0; j < s->h; j++) {
    const uint8_t *row = s->px + j * bpr;
    int run_start = 0, run_c = 0;
    for (int i = 0; i <= s->w; i++) {
      int idx = i < s->w ? ((row[i >> 1] >> ((i & 1) ? 0 : 4)) & 15) : -1;
      if (idx == run_c) continue;
      if (run_c > 0) {
        int a = run_start, b = i - 1;
        if (flip) { int t = s->w - 1 - b; b = s->w - 1 - a; a = t; }
        uint8_t c = SPR_PAL_EXT[run_c];
        if (s_mode == GFX_GC) g_rect(x + a, y + j, b - a + 1, 1, c);
        else fb_span(x + a, x + b, y + j, c);
      }
      run_c = idx;
      run_start = i;
    }
  }
}

// Background cache: copy the visible part of every frame-buffer row to / from a W*H byte buffer.
void gfx_save(uint8_t *buf, int w) {
  if (s_mode != GFX_FB) return;
  for (int y = 0; y < s_h; y++) {
    GBitmapDataRowInfo *r = &s_rows[y];
    memcpy(buf + y * w + r->min_x, r->data + r->min_x, r->max_x - r->min_x + 1);
  }
}
void gfx_restore(const uint8_t *buf, int w) {
  if (s_mode != GFX_FB) return;
  for (int y = 0; y < s_h; y++) {
    GBitmapDataRowInfo *r = &s_rows[y];
    memcpy(r->data + r->min_x, buf + y * w + r->min_x, r->max_x - r->min_x + 1);
  }
}
