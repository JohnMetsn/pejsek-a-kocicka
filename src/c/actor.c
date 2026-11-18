#include "actor.h"

int A_W = 200, A_H = 228;
bool A_RND;

void actor_frame(int W, int H, bool round) { A_W = W; A_H = H; A_RND = round; }

static int isqrt32(int32_t v) {
  if (v <= 0) return 0;
  int32_t r = 0, b = 1L << 30;
  while (b > v) b >>= 2;
  while (b) { if (v >= r + b) { v -= r + b; r = (r >> 1) + b; } else r >>= 1; b >>= 2; }
  return (int)r;
}
static int half_chord2(int y) {
  int dy = 2 * y + 1 - A_H;
  int32_t v = (int32_t)A_W * A_W - (int32_t)dy * dy;
  return v > 0 ? isqrt32(v) : 0;
}
int a_vis_l(int y) { return A_RND ? (A_W - half_chord2(y) + 1) / 2 : 0; }
int a_vis_r(int y) { return A_RND ? (A_W + half_chord2(y)) / 2 - 1 : A_W - 1; }

Box actor_box(SprId id, int cx, int ground_y, int lift) {
  const Sprite *s = spr(id);
  Box b = {(int16_t)(cx - s->w), (int16_t)(ground_y - lift - 2 * s->h), (int16_t)(2 * s->w), (int16_t)(2 * s->h)};
  return b;
}
Box actor(SprId id, int cx, int ground_y, bool flip, int lift) {
  Box b = actor_box(id, cx, ground_y, lift);
  g_spr(id, b.x, b.y, flip, 2);
  return b;
}
void actor_head(SprId id, Box b, bool flip, int16_t *hx, int16_t *hy) {
  bool dog = id <= SP_DOG_LIE;
  int fx = dog ? b.w * 7 / 10 : b.w / 2;
  *hx = (int16_t)(b.x + (flip ? b.w - fx : fx));
  *hy = (int16_t)(b.y + (dog ? 2 : 0));
}

void actor_2x_begin(int ox, int oy) { gfx_set_scale(2, ox, oy); }
void actor_2x_end(void) { gfx_set_scale(1, 0, 0); }

// split at the space nearest the middle when the text is wider than max_w at scale 2
static int split_at(const char *t, int max_w) {
  if (g_text_w(t, 2) <= max_w) return -1;
  int n = (int)strlen(t), best = -1, mid = n / 2;
  for (int i = 0; i < n; i++)
    if (t[i] == ' ' && (best < 0 || a_abs(i - mid) < a_abs(best - mid))) best = i;
  return best;
}

int bubble_w(const char *text) {
  int cut = split_at(text, A_W - 24);
  if (cut < 0) return g_text_w(text, 2) + 10;
  char a[48], b[48];
  int n = a_min(cut, 47);
  memcpy(a, text, n); a[n] = 0;
  snprintf(b, sizeof b, "%s", text + cut + 1);
  return a_max(g_text_w(a, 2), g_text_w(b, 2)) + 10;
}

void bubble(int x, int y, const char *text, int min_y) {
  char l1[48], l2[48];
  int cut = split_at(text, A_W - 24);
  if (cut < 0) { snprintf(l1, sizeof l1, "%s", text); l2[0] = 0; }
  else { int n = a_min(cut, 47); memcpy(l1, text, n); l1[n] = 0; snprintf(l2, sizeof l2, "%s", text + cut + 1); }
  int lines = l2[0] ? 2 : 1;
  int tw = a_max(g_text_w(l1, 2), l2[0] ? g_text_w(l2, 2) : 0);
  int bw = tw + 10, bh = lines * 16 + 6;
  int by = y - bh - 8;
  if (by < min_y) by = min_y;
  int l = a_max(a_vis_l(by), a_vis_l(by + bh)) + 3, r = a_min(a_vis_r(by), a_vis_r(by + bh)) - 3;
  int bx = a_clamp(x - bw / 2, l, a_max(l, r - bw));
  // body: white with a 2 px black rim and rounded corners
  g_rect(bx + 2, by - 2, bw - 4, bh + 4, C_BLACK);
  g_rect(bx, by, bw, bh, C_BLACK);
  g_rect(bx + 1, by - 1, bw - 2, bh + 2, C_BLACK);
  g_rect(bx + 2, by, bw - 4, bh, C_WHITE);
  g_rect(bx + 1, by + 1, bw - 2, bh - 2, C_WHITE);
  // tail towards the speaker, if the speaker is below the bubble
  if (y > by + bh + 2) {
    int tx = a_clamp(x, bx + 8, bx + bw - 9);
    for (int k = 0; k < 6; k++) {
      int hw = 4 - k * 2 / 3;
      if (hw < 1) hw = 1;
      g_rect(tx - hw - 1, by + bh + k, 2 * hw + 3, 1, C_BLACK);
      g_rect(tx - hw, by + bh + k - 1, 2 * hw + 1, 1, C_WHITE);
    }
  }
  int cx = bx + bw / 2;
  g_text(l1, cx - g_text_w(l1, 2) / 2, by + 4, 2, C_BLACK, 0);
  if (l2[0]) g_text(l2, cx - g_text_w(l2, 2) / 2, by + 20, 2, C_BLACK, 0);
}
