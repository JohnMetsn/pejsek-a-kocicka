// Glance stories: a scripted 4-9 s moment every time the wearer looks. Doggy and Kitty (2x sprites)
// run, chase, hop, climb, hang off the clock, throw balls at the digits, unwrap new toys...
// Every story is one function that runs three times per frame with the same maths:
//   PREP  (before the HUD)  -> may move / recolour single clock digits through g_hudfx
//   DRAW  (after the HUD)   -> characters and props (they may overlap the clock on purpose)
//   FRONT (after the scene) -> speech bubbles, big words, banners
// Story time S.t is "nominal" ms 0..6000 whatever the glance length (4, 6 or 9 s): scripts stay simple.
// Integer / fixed-point maths only; no allocation; small stack.
#include "story.h"
#ifdef STORY_HOST
#include <stdlib.h>
#endif

#define K C_BLACK
#define WH C_WHITE
#define C_RED HX(0xFF0000)
#define C_DRED HX(0xAA0000)
#define C_BLUE HX(0x0055FF)
#define C_NAVY HX(0x0000AA)
#define C_PURP HX(0x5500FF)
#define C_GRN HX(0x00AA00)
#define C_DGRN HX(0x005500)
#define C_YEL HX(0xFFFF00)
#define C_ORA HX(0xFF5500)
#define C_BRN HX(0xAA5500)
#define C_DBRN HX(0x550000)
#define C_GRY HX(0xAAAAAA)
#define C_DGRY HX(0x555555)
#define C_SKY HX(0x55AAFF)
#define C_PINK HX(0xFF55AA)
#define C_CYAN HX(0x00FFFF)

enum { PH_PREP, PH_DRAW, PH_FRONT };
#define DRAW (S.ph == PH_DRAW)
#define FRONT (S.ph == PH_FRONT)
#define PREP (S.ph == PH_PREP)
#define TL 6000  // nominal story length

// ---------------------------------------------------------------- frame state
typedef struct { Box b; SprId id; bool flip, on; } Act;
static struct {
  int W, H; bool rnd;
  const World *w; const Plan *p; const SceneInfo *si;
  ClockGeo g;
  int gy, top, left, right, L, R, exl, exr, hang;  // stage
  int32_t t, tr;  // nominal ms, real ms since the glance began
  int ph;
  bool mir, umb;  // mirrored story, umbrellas in the rain
  uint32_t ctx;
  uint8_t v;      // per-glance variant 0..255
  Act d, c;       // dog and cat as drawn this frame
  const char *line;
} S;

// ---------------------------------------------------------------- small maths
// Out-of-line copies of the 64-bit helpers from actor.h: inlined at hundreds of call sites they cost ~10 KB.
#define NI __attribute__((noinline))
static NI int m16_(int v, int32_t f) { return a_m16(v, f); }
static NI int32_t prog_(int32_t t, int32_t t0, int32_t t1) { return a_prog(t, t0, t1); }
static NI int32_t ease_(int32_t u) { return a_ease(u); }
static NI int hop_(int32_t u, int h) { return a_hop(u, h); }
#define a_m16 m16_
#define a_prog prog_
#define a_ease ease_
#define a_hop hop_
static uint32_t hash32(uint32_t x) { x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; x ^= x >> 16; return x; }
static NI int lerp(int a, int b, int32_t u) { return a + a_m16(b - a, u); }
static NI int32_t P(int32_t t0, int32_t t1) { return a_prog(S.t, t0, t1); }
static NI int32_t E(int32_t t0, int32_t t1) { return a_ease(a_prog(S.t, t0, t1)); }
static NI bool IN(int32_t t0, int32_t t1) { return S.t >= t0 && S.t < t1; }
static NI int sn(int32_t period_ms, int amp) { return a_m16(amp, isin((int32_t)((S.tr % period_ms) * 65536 / period_ms))); }
static NI int sn_at(int32_t ms, int32_t period_ms, int amp) { return a_m16(amp, isin((int32_t)((ms % period_ms) * 65536 / period_ms))); }
static NI bool blink(int32_t ms) { return (S.tr / ms) & 1; }
// quadratic Bezier point
static NI int bez(int a, int c, int b, int32_t u) { int ab = lerp(a, c, u), cb = lerp(c, b, u); return lerp(ab, cb, u); }

// stage x: percent of the walkable range (mirrored when S.mir); <= -50 / >= 120 = off screen
static NI int X(int pct) {
  if (S.mir) pct = 100 - pct;
  if (pct <= -50) return S.exl;
  if (pct >= 120) return S.exr;
  return S.L + (S.R - S.L) * pct / 100;
}
static NI int DX(int i) { return S.g.dig_x[i] + S.g.dig_w / 2; }  // digit centre (4 = colon)
static NI int DXc(int i) { return i >= 4 ? S.g.colon_x + S.g.colon_w / 2 : DX(i); }
static int DBOT(void) { return S.g.dig_y + S.g.dig_h; }
// which digit a story plays with: 1..3 (digit 0 may be blank on a 12 h clock)
static int pick_digit(void) { return 1 + S.v % 3; }
static NI void fx(int i, int dx, int dy, uint8_t col) {
  if (!PREP) return;
  g_hudfx.dx[i] = (int8_t)a_clamp(dx, -120, 120);
  g_hudfx.dy[i] = (int8_t)a_clamp(dy, -120, 120);
  if (col) g_hudfx.col[i] = col;
}
// a digit wobble after a hit at t0: decaying bounce
static NI int wob(int32_t t0, int amp) {
  int32_t dt = S.t - t0;
  if (dt < 0 || dt > 900) return 0;
  return a_m16(a_m16(amp, isin((int32_t)(dt * 65536 / 300))), 65536 - (int32_t)(dt * 65536 / 900));
}

// ---------------------------------------------------------------- characters
enum { P_STAND, P_WALK, P_RUN, P_JUMP, P_SIT, P_LIE, P_UP, P_WAVE, P_DANCE };
#define KF_L 0x10   // face left
#define KF_R 0x20   // face right
#define KF_HID 0x40 // not drawn
static NI SprId sp(bool dog, int po, bool moving) {
  SprId st = dog ? SP_DOG_STAND : SP_CAT_STAND;
  switch (po) {
    case P_WALK: return moving && blink(170) ? (dog ? SP_DOG_WALK : SP_CAT_WALK) : st;
    case P_RUN: return moving ? (blink(110) ? (dog ? SP_DOG_RUN : SP_CAT_RUN) : (dog ? SP_DOG_WALK : SP_CAT_WALK)) : st;
    case P_JUMP: return dog ? SP_DOG_JUMP : SP_CAT_JUMP;
    case P_SIT: return dog ? SP_DOG_SIT : SP_CAT_SIT;
    case P_LIE: return dog ? SP_DOG_LIE : SP_CAT_LIE;
    case P_UP: return dog ? SP_DOG_ARMUP : SP_CAT_ARMUP;
    case P_WAVE: return blink(260) ? (dog ? SP_DOG_ARMUP : SP_CAT_ARMUP) : st;
    case P_DANCE: return blink(250) ? (dog ? SP_DOG_JUMP : SP_CAT_JUMP) : (dog ? SP_DOG_ARMUP : SP_CAT_ARMUP);
    default: return st;
  }
}
static bool is_dog(SprId id) { return id <= SP_DOG_LIE || id == SP_DOG_RUN || id == SP_DOG_JUMP; }

static void umbrella(int x, int y, uint8_t c) {  // canopy top-centre at (x, y), screen px, 2x drawing
  static const uint8_t HW[7] = {2, 4, 5, 6, 6, 7, 7};
  actor_2x_begin(x, y);
  for (int j = 0; j < 7; j++) g_rect(-HW[j] - 1, j - 1, 2 * HW[j] + 3, 2, K);
  for (int j = 0; j < 7; j++) g_rect(-HW[j], j, 2 * HW[j] + 1, 1, (j < 2 || ((S.tr / 400) & 1)) ? c : c);
  for (int i = -7; i <= 7; i += 7) g_rect(i - (i > 0), 6, 2, 1, WH);
  g_rect(0, 7, 1, 7, K); g_px(-1, 13, K);
  actor_2x_end();
}

// Draw a character (centre x, ground y, lift px). left = faces left. Returns its box.
static NI Box put(bool dog, SprId id, int x, int gy, bool left, int lift) {
  bool flip = left;  // sprites face right
  Box b = actor_box(id, x, gy, lift);
  if (DRAW) {
    actor(id, x, gy, flip, lift);
    if (S.umb && id != SP_DOG_LIE && id != SP_CAT_LIE && id != SP_DOG_JUMP && id != SP_CAT_JUMP) {
      int hx = b.x + b.w / 2 + (dog ? (flip ? -4 : 4) : 0);
      umbrella(hx, b.y - 22, dog ? C_RED : C_BLUE);
    }
  }
  Act *a = dog ? &S.d : &S.c;
  a->b = b; a->id = id; a->flip = flip; a->on = true;
  return b;
}
static Box dog(int po, int x, bool left, int lift) { return put(true, sp(true, po, false), x, S.gy, left, lift); }
static Box cat(int po, int x, bool left, int lift) { return put(false, sp(false, po, false), x, S.gy, left, lift); }

static void head_of(const Act *a, int *hx, int *hy) {
  bool d = is_dog(a->id);
  int fx = d ? a->b.w * 7 / 10 : a->b.w / 2;
  *hx = a->b.x + (a->flip ? a->b.w - fx : fx);
  *hy = a->b.y + (d ? 2 : 0) - (S.umb ? 22 : 0);
}

// keyframes: t (nominal ms), x (stage %), pose | flags, lift (2 px units), hop (2 px units, arc into this key)
typedef struct { int16_t t; int8_t x; uint8_t po; uint8_t lift; uint8_t hop; } Key;
static Box track(bool dg, const Key *k, int n) {
  int i = 0;
  while (i + 1 < n && S.t >= k[i + 1].t) i++;
  const Key *a = &k[i], *b = i + 1 < n ? &k[i + 1] : a;
  int32_t u = b == a ? 0 : a_prog(S.t, a->t, b->t);
  int xa = X(a->x), xb = X(b->x);
  int x = lerp(xa, xb, u);
  int lift = 2 * lerp(a->lift, b->lift, u) + (b != a ? a_hop(u, 2 * b->hop) : 0);
  bool moving = b != a && xa != xb;
  int po = a->po & 15;
  if (b != a && b->hop && u > 0 && u < 65536) po = P_JUMP;
  bool left;
  uint8_t f = a->po & (KF_L | KF_R);
  if (f) left = (f == KF_L) != S.mir;
  else if (moving) left = xb < xa;
  else {
    left = x > S.W / 2;
    for (int j = i - 1; j >= 0; j--) { int p0 = X(k[j].x), p1 = X(k[j + 1].x); if (p0 != p1) { left = p1 < p0; break; } }
  }
  Act *ac = dg ? &S.d : &S.c;
  if (a->po & KF_HID) { ac->on = false; Box z = {0, 0, 0, 0}; return z; }
  return put(dg, sp(dg, po, moving), x, S.gy, left, lift);
}
#define TRACK(dg, arr) track(dg, arr, (int)(sizeof arr / sizeof arr[0]))

// ---------------------------------------------------------------- front layer: speech and big words
static NI void say(bool dg, int32_t t0, int32_t t1, const char *txt) {
  if (!FRONT || !txt || !S.w->bubbles_on || S.t < t0 || S.t >= t1) return;
  const Act *a = dg ? &S.d : &S.c;
  if (!a->on) return;
  int hx, hy;
  head_of(a, &hx, &hy);
  bubble(hx, hy, txt, S.top);
}
static void says(bool dg, int32_t t0, int32_t t1) { say(dg, t0, t1, S.line); }
// big outlined word (sc 2 or 3) centred on x, clamped inside the screen
static NI void word(int x, int y, const char *s, int sc, uint8_t col) {
  int w = g_text_w(s, sc);
  int l = a_max(a_vis_l(y), a_vis_l(y + 7 * sc)) + 3, r = a_min(a_vis_r(y), a_vis_r(y + 7 * sc)) - 3;
  x = a_clamp(x - w / 2, l, a_max(l, r - w));
  g_text(s, x, y, sc, col, K);
}
static NI void wordf(int32_t t0, int32_t t1, int x, int y, const char *s, int sc, uint8_t col) {
  if (FRONT && IN(t0, t1)) word(x, y, s, sc, col);
}

// ---------------------------------------------------------------- props (all at 2x: chunky like the characters)
#define Z(x, y) actor_2x_begin(x, y)
#define ZE() actor_2x_end()
static void p_ball(int x, int y) {
  Z(x, y);
  g_disc(0, 0, 5, K); g_disc(0, 0, 4, C_RED);
  if (blink(120)) { g_rect(-4, -1, 9, 2, WH); g_rect(-1, -4, 2, 9, C_BLUE); }
  else { g_rect(-1, -4, 2, 9, WH); g_rect(-4, -1, 9, 2, C_BLUE); }
  ZE();
}
static void p_balloon(int x, int y, uint8_t c, int string) {
  Z(x, y);
  g_disc(0, 0, 6, K); g_disc(0, 0, 5, c); g_rect(-3, -3, 2, 2, WH);
  g_rect(-1, 6, 3, 1, K);
  for (int j = 0; j < string; j++) g_px(((j + S.tr / 150) & 2) ? 0 : 1, 7 + j, K);
  ZE();
}
static void p_bird(int x, int y, bool left, bool flap) {  // a blackbird (kos), (x, y) = feet
  Z(x, y);
  int s = left ? -1 : 1;
  g_rect(-5, -6, 10, 5, K); g_rect(-4, -5, 8, 3, C_NAVY);           // body
  g_rect(s > 0 ? 2 : -7, -9, 5, 5, K); g_px(s > 0 ? 4 : -5, -8, WH);  // head + eye
  g_rect(s > 0 ? 7 : -9, -7, 2, 1, C_ORA);                            // beak
  g_rect(s > 0 ? -8 : 5, -6, 3, 2, K);                                // tail
  if (flap) { g_rect(-3, -11, 4, 5, K); g_rect(-2, -10, 2, 3, C_BLUE); }
  else { g_rect(-3, -4, 5, 2, C_BLUE); }
  g_px(-1, 0, C_ORA); g_px(1, 0, C_ORA); g_px(-1, -1, C_ORA); g_px(1, -1, C_ORA);
  ZE();
}
static void p_butterfly(int x, int y, bool flap) {  // a yellow brimstone: round wings, black body and feelers
  Z(x, y);
  int a = flap ? 4 : 2, r = flap ? 3 : 2, q = flap ? 2 : 1;
  g_disc(-a, -2, r + 1, K); g_disc(a, -2, r + 1, K); g_disc(-a + 1, 3, q + 1, K); g_disc(a - 1, 3, q + 1, K);
  g_disc(-a, -2, r, C_YEL); g_disc(a, -2, r, C_YEL); g_disc(-a + 1, 3, q, C_ORA); g_disc(a - 1, 3, q, C_ORA);
  if (flap) { g_px(-a - 1, -3, WH); g_px(a + 1, -3, WH); }
  g_rect(0, -4, 1, 9, K); g_px(-1, -6, K); g_px(1, -6, K); g_px(-2, -7, K); g_px(2, -7, K);
  ZE();
}
static void p_mouse(int x, int y, bool left) {  // y = ground
  Z(x, y);
  int s = left ? -1 : 1;
  g_rect(-3, -4, 7, 4, K); g_rect(-2, -3, 5, 2, C_GRY);
  g_rect(s > 0 ? 3 : -5, -3, 3, 2, K); g_px(s > 0 ? 6 : -6, -2, C_PINK);
  g_rect(s > 0 ? 1 : -2, -6, 2, 2, C_PINK); g_px(s > 0 ? 1 : -2, -6, K);
  g_line(-3 * s, -1, -7 * s, -2 - blink(150), K);
  ZE();
}
static void p_heart(int x, int y, uint8_t c) {
  Z(x, y);
  g_rect(-3, -2, 3, 3, K); g_rect(1, -2, 3, 3, K); g_rect(-3, 0, 7, 2, K); g_rect(-2, 2, 5, 1, K); g_px(0, 3, K);
  g_rect(-2, -1, 1, 2, c); g_rect(2, -1, 1, 2, c); g_rect(-2, 0, 5, 2, c); g_rect(-1, 2, 3, 1, c); g_px(-1, -1, c); g_px(1, -1, c);
  ZE();
}
static void p_star(int x, int y, uint8_t c, int r) {  // twinkle
  g_rect(x - r, y, 2 * r + 1, 1, c); g_rect(x, y - r, 1, 2 * r + 1, c);
  if (r > 2) { g_px(x - 1, y - 1, c); g_px(x + 1, y + 1, c); g_px(x + 1, y - 1, c); g_px(x - 1, y + 1, c); }
}
static void p_note(int x, int y, uint8_t c) {
  Z(x, y);
  g_rect(-1, 0, 3, 2, c); g_rect(1, -5, 1, 6, c); g_rect(2, -5, 2, 1, c);
  ZE();
}
static void sparkle(int x, int y, int n, int spread, uint8_t c) {
  for (int k = 0; k < n; k++) {
    int ph = (int)((S.tr / 90 + k * 3) % 8);
    int px = x + rndn(k * 7 + 3, 2 * spread + 1) - spread, py = y + rndn(k * 11 + 5, 2 * spread + 1) - spread;
    p_star(px, py, c, ph < 4 ? ph : 7 - ph);
  }
}
static void p_crate(int x, int gy, int w, int h) {  // screen px, x = centre, standing on gy
  g_rect(x - w / 2, gy - h, w, h, K);
  g_rect(x - w / 2 + 2, gy - h + 2, w - 4, h - 4, C_BRN);
  g_line(x - w / 2 + 2, gy - h + 2, x + w / 2 - 3, gy - 3, C_DBRN);
  g_line(x + w / 2 - 3, gy - h + 2, x - w / 2 + 2, gy - 3, C_DBRN);
  g_rect(x - w / 2 + 2, gy - h + 2, w - 4, 2, C_ORA);
}
static void p_ladder(int x, int y0, int y1) {  // screen: x centre, from y0 (top) to y1 (ground)
  g_rect(x - 10, y0, 4, y1 - y0, K); g_rect(x + 6, y0, 4, y1 - y0, K);
  g_rect(x - 9, y0, 2, y1 - y0, C_BRN); g_rect(x + 7, y0, 2, y1 - y0, C_BRN);
  for (int y = y0 + 6; y < y1 - 2; y += 12) { g_rect(x - 7, y, 14, 4, K); g_rect(x - 7, y + 1, 14, 2, C_ORA); }
}
static void p_gift(int x, int y, int sc, int open) {  // centre-bottom (x, y); scale sc (2 or 3); open 0..8 lid lift
  gfx_set_scale(sc, x, y);
  g_rect(-8, -12, 17, 12, K); g_rect(-7, -11, 15, 10, C_RED);
  g_rect(-1, -11, 3, 10, C_YEL);
  int ly = -15 - open;
  g_rect(-9, ly, 19, 4, K); g_rect(-8, ly + 1, 17, 2, C_DRED); g_rect(-1, ly + 1, 3, 2, C_YEL);
  g_rect(-4, ly - 3, 3, 3, K); g_rect(2, ly - 3, 3, 3, K); g_px(-3, ly - 2, C_YEL); g_px(3, ly - 2, C_YEL);
  gfx_set_scale(1, 0, 0);
}
static void p_snowball(int x, int y, int r) { g_disc(x, y, r + 1, K); g_disc(x, y, r, WH); g_px(x - r / 2, y - r / 2, C_SKY); }
static void p_rope(int x0, int y0, int x1, int y1, int sag, uint8_t c) {
  int px = x0, py = y0;
  for (int k = 1; k <= 8; k++) {
    int32_t u = k * 8192;
    int x = lerp(x0, x1, u), y = lerp(y0, y1, u) + a_hop(u, sag);
    g_line(px, py, x, y, c); g_line(px, py + 1, x, y + 1, c);
    px = x; py = y;
  }
}
static void drops(int x, int y, int32_t t0, int n, uint8_t c) {  // a splash burst at t0
  int32_t dt = S.t - t0;
  if (dt < 0 || dt > 700) return;
  for (int k = 0; k < n; k++) {
    int vx = rndn(k * 5 + 1, 13) - 6, vy = 6 + rndn(k * 3 + 2, 6);
    int px = x + vx * (int)dt / 60, py = y - vy * (int)dt / 60 + (int)(dt * dt / 9000);
    g_rect(px, py, 3, 3, c);
  }
}
static void speed_lines(int x, int y, bool left) {
  int s = left ? 1 : -1;
  for (int k = 0; k < 3; k++) g_rect(x + s * (22 + k * 4) - (s < 0 ? 12 : 0), y - 30 + k * 10, 12, 2, WH);
}
static void dizzy(int x, int y) {
  for (int k = 0; k < 3; k++) {
    int32_t a = (int32_t)((S.tr * 65536 / 900 + k * 21845) & 0xFFFF);
    p_star(x + a_m16(14, icos(a)), y + a_m16(5, isin(a)), C_YEL, 2);
  }
}

// =================================================================== the stories
// Each sets up keyframes, props, digit effects and speech. x in stage % (0..100), lift/hop in 2 px.













// --- 13. FETCH: doggy leaves through the door (or the edge) and brings something back
// what doggy dreams of, drawn at the current 2x origin (inside the thought cloud): 0 sausage, 1 bone, 2 ball, 3 cake
static void p_dream(int kind) {
  switch (kind & 3) {
    case 0:  // a sausage: rounded ends, a shine, tied with string at both ends
      g_disc(-6, 0, 3, K); g_disc(6, 0, 3, K); g_rect(-6, -3, 13, 7, K);
      g_disc(-6, 0, 2, C_ORA); g_disc(6, 0, 2, C_ORA); g_rect(-6, -2, 13, 5, C_ORA);
      g_rect(-4, -2, 9, 1, C_PINK); g_rect(-9, -1, 1, 2, K); g_rect(9, -1, 1, 2, K); g_px(-10, -2, K); g_px(10, -2, K);
      break;
    case 1:  // a white cartoon bone (on the white cloud): black outline, two knobs at each end, a notch between
      g_rect(-10, -4, 5, 4, K); g_rect(-10, 1, 5, 4, K); g_rect(6, -4, 5, 4, K); g_rect(6, 1, 5, 4, K); g_rect(-8, -2, 17, 5, K);
      g_px(-10, -4, WH); g_px(-10, 4, WH); g_px(10, -4, WH); g_px(10, 4, WH);
      g_rect(-9, -3, 3, 2, WH); g_rect(-9, 2, 3, 2, WH); g_rect(7, -3, 3, 2, WH); g_rect(7, 2, 3, 2, WH);
      g_rect(-7, -1, 15, 3, WH); g_rect(-7, -3, 1, 6, WH); g_rect(7, -3, 1, 6, WH);
      g_rect(-6, 1, 13, 1, C_GRY); g_rect(-9, 3, 3, 1, C_GRY); g_rect(7, 3, 3, 1, C_GRY);
      break;
    case 2:  // a striped beach ball with a shine, so it reads as a ball at a glance
      g_disc(0, 0, 7, K); g_disc(0, 0, 6, C_RED);
      g_rect(-2, -5, 5, 11, WH); g_rect(-1, -6, 3, 13, WH);
      g_rect(-1, -5, 3, 11, C_BLUE); g_disc(0, 0, 1, C_YEL);
      g_rect(-5, -3, 2, 2, WH);
      break;
    default:  // a birthday cake: sponge, cream, pink icing, a candle with a flame and a cherry
      g_rect(-8, -4, 17, 10, K); g_rect(-7, 0, 15, 5, C_BRN); g_rect(-7, 2, 15, 1, WH);
      g_rect(-7, -3, 15, 3, C_PINK); g_px(-5, 0, C_PINK); g_px(-1, 0, C_PINK); g_px(4, 0, C_PINK);
      g_rect(-1, -9, 3, 6, K); g_rect(0, -8, 1, 5, C_BLUE); g_px(0, -10, C_YEL); g_px(0, -11, C_ORA);
      g_disc(5, -4, 1, C_RED);
      break;
  }
}
// the kite story's diamond kite with a fluttering tail, centre (x, y), 2x
static void p_kite_kite(int x, int y) {
  Z(x, y);
  g_line(0, -8, 6, 0, K); g_line(6, 0, 0, 8, K); g_line(0, 8, -6, 0, K); g_line(-6, 0, 0, -8, K);
  for (int j = -7; j <= 7; j++) { int w = 6 - (j < 0 ? -j : j) * 6 / 8; g_rect(-w + 1, j, 2 * w - 1, 1, j < 0 ? C_RED : C_BLUE); }
  g_rect(0, -7, 1, 15, K); g_rect(-5, 0, 11, 1, K);
  for (int j = 0; j < 4; j++) g_rect(((j + S.tr / 160) & 1) ? 0 : 1, 9 + j * 3, 2, 2, C_YEL);
  ZE();
}
static void p_fetch(int x, int y) {  // centre (screen), 2x
  Z(x, y);
  switch (S.p->scene) {
    case SC_HOME:  // a sausage
      g_rect(-6, -2, 13, 5, K); g_rect(-5, -1, 11, 3, C_DRED); g_rect(-4, -1, 3, 1, C_PINK); break;
    case SC_BEACH:  // a fish
      g_rect(-5, -2, 9, 5, K); g_rect(-4, -1, 7, 3, C_SKY); g_rect(4, -3, 3, 7, K); g_px(-3, -1, K); break;
    case SC_FOREST:  // a mushroom
      g_disc(0, -2, 4, K); g_disc(0, -2, 3, C_RED); g_rect(-4, -1, 9, 2, K); g_rect(-1, 0, 3, 5, K); g_px(0, 1, WH); g_px(-1, -4, WH); g_px(2, -3, WH); break;
    case SC_WINTER:  // a snowball
      g_disc(0, 0, 4, K); g_disc(0, 0, 3, WH); break;
    default:  // flowers
      g_rect(-1, -2, 2, 8, C_DGRN);
      g_disc(-3, -3, 2, C_RED); g_disc(2, -4, 2, C_PURP); g_disc(0, -1, 2, C_YEL); break;
  }
  ZE();
}














// --- 27. SCOOTER (toy): zoom there, zoom back with kitty on board
static void p_scooter(int x, int gy, bool left) {
  int s = left ? -1 : 1;
  g_rect(x - 20, gy - 8, 40, 4, K); g_rect(x - 19, gy - 7, 38, 2, C_RED);
  g_rect(x + 16 * s - 1, gy - 46, 4, 40, K);
  g_rect(x + 16 * s - 7, gy - 48, 16, 4, K);
  g_disc(x - 16, gy - 4, 4, K); g_disc(x + 16, gy - 4, 4, K); g_px(x - 16, gy - 4, C_GRY); g_px(x + 16, gy - 4, C_GRY);
}

// --- 28. ROBOT (R.U.R.) visits and does the robot dance
static void p_robot(int x, int gy, int frame) {
  Z(x, gy);
  int arm = frame & 1;
  g_rect(-5, -24, 11, 9, K); g_rect(-4, -23, 9, 7, C_GRY);
  g_rect(-2, -21, 2, 2, (S.tr / 400) & 1 ? C_RED : C_YEL); g_rect(1, -21, 2, 2, (S.tr / 400) & 1 ? C_RED : C_YEL);
  g_rect(-2, -17, 5, 1, K); g_rect(0, -28, 1, 4, K); g_rect(-1, -29, 3, 2, C_RED);
  g_rect(-6, -15, 13, 10, K); g_rect(-5, -14, 11, 8, C_SKY); g_rect(-2, -12, 5, 3, C_NAVY);
  g_rect(-9, arm ? -18 : -14, 3, 7, K); g_rect(7, arm ? -14 : -18, 3, 7, K);
  g_rect(-4, -5, 3, 5, K); g_rect(2, -5, 3, 5, K);
  ZE();
}





















// --- night 50. SLEEPWALKER
static void bed(int x, int gy) {  // our own bed, only when the scene has none
  if (S.si->bed1x) return;
  g_rect(x - 36, gy - 14, 72, 10, K); g_rect(x - 35, gy - 13, 70, 8, C_BRN);
  g_rect(x - 36, gy - 4, 4, 4, K); g_rect(x + 32, gy - 4, 4, 4, K);
}
static void blanket(int x0, int x1, int y0, int y1, uint8_t c) {  // striped duvet
  g_rect(x0 - 1, y0 - 1, x1 - x0 + 2, y1 - y0 + 2, K);
  for (int x = x0; x < x1; x += 8) g_rect(x, y0, a_min(4, x1 - x), y1 - y0, c);
  for (int x = x0 + 4; x < x1; x += 8) g_rect(x, y0, a_min(4, x1 - x), y1 - y0, WH);
}
// a sleeper lying in bed, head out on the pillow side, tucked in
static void sleeper(bool dg, int x, int gy, uint8_t c) {
  Box b = put(dg, dg ? SP_DOG_LIE : SP_CAT_LIE, x, gy - 6, true, 0);  // head on the pillow (left)
  int hw = b.w * (dg ? 34 : 42) / 100;
  if (DRAW) blanket(b.x + hw, b.x + b.w + 2, b.y + b.h * (dg ? 62 : 66) / 100, b.y + b.h + 2, c);
}
// a sitter in bed (the blanket over the legs)
static void sitter(bool dg, SprId id, int x, int gy, uint8_t c) {
  Box b = put(dg, id, x, gy - 14, false, 0);
  if (DRAW) blanket(b.x - 8, b.x + b.w + 8, b.y + b.h - 14, b.y + b.h + 8, c);
}
static void zzz(int x, int y) {
  for (int k = 0; k < 3; k++) {
    int32_t ph = (S.tr + k * 700) % 2100;
    g_text("Z", x + (int)ph / 70, y - (int)ph / 40, ph > 1000 ? 2 : 1, WH, K);
  }
}
// an empty bed: the sleeper's duvet left behind, thrown back flat (same place as sleeper() draws it)
static void p_sleep_emptybed(bool dg, int x, int gy, uint8_t c) {
  Box b = actor_box(dg ? SP_DOG_LIE : SP_CAT_LIE, x, gy - 6, 0);
  int hw = b.w * (dg ? 34 : 42) / 100;
  blanket(b.x + hw, b.x + b.w + 2, b.y + b.h * 82 / 100, b.y + b.h + 2, c);
}
// a pale night moth (reads on the dark room): grey-white wings with a dark edge, a brown body, antennae
static void p_moth_bug(int x, int y, bool flap) {
  Z(x, y);
  int w = flap ? 6 : 3;
  g_rect(-w - 1, -5, w + 1, 6, K); g_rect(1, -5, w + 1, 6, K); g_rect(-w, 0, w, 4, K); g_rect(1, 0, w, 4, K);
  g_rect(-w, -4, w, 4, HX(0xFFFFAA)); g_rect(1, -4, w, 4, HX(0xFFFFAA));
  g_rect(-w + 1, 1, w - 1 > 0 ? w - 1 : 1, 2, C_GRY); g_rect(1, 1, w - 1 > 0 ? w - 1 : 1, 2, C_GRY);
  if (flap) { g_px(-3, -3, C_BRN); g_px(3, -3, C_BRN); }
  g_rect(0, -5, 1, 9, C_DBRN); g_px(-1, -6, K); g_px(1, -6, K); g_px(-2, -7, K); g_px(2, -7, K);
  ZE();
}
// kitty's midnight fish, held in her mouth: (x, y) = mouth, the fish hangs away from her face
static void p_snack_fish(int x, int y, bool left) {
  Z(x, y);
  int s = left ? -1 : 1;
  g_rect(s > 0 ? 0 : -9, -2, 10, 5, K); g_rect(s > 0 ? 1 : -8, -1, 8, 3, C_SKY);
  g_rect(s > 0 ? 1 : -8, 1, 8, 1, C_NAVY); g_rect(s > 0 ? 2 : -7, -1, 4, 1, WH);
  g_rect(s > 0 ? 9 : -12, -3, 3, 7, K); g_rect(s > 0 ? 10 : -11, -2, 1, 5, C_SKY);
  g_px(s > 0 ? 2 : -3, 0, K);
  ZE();
}
static int bedx(int k) { int b = k ? S.si->bed2x : S.si->bed1x; return b ? b + 30 : X(k ? 75 : 25); }


// 61. FLAG MARCH (Oct 28 / July 4 / Canada Day)
static void p_flag(int x, int y) {  // pole top at (x, y); flag waves
  int wv = (int)((S.tr / 200) & 1);
  g_rect(x - 1, y, 3, 60, K);
  int fx_ = x + 2, fy = y + wv;
  g_rect(fx_, fy, 34, 22, K);
  switch (S.p->act) {
    case ACT_JULY4:
      for (int k = 0; k < 5; k++) g_rect(fx_ + 1, fy + 1 + k * 4, 32, 2, k & 1 ? WH : C_RED);
      g_rect(fx_ + 1, fy + 1, 14, 10, C_NAVY); break;
    case ACT_CANADA:
      g_rect(fx_ + 1, fy + 1, 32, 20, WH); g_rect(fx_ + 1, fy + 1, 8, 20, C_RED); g_rect(fx_ + 25, fy + 1, 8, 20, C_RED);
      g_rect(fx_ + 14, fy + 6, 6, 10, C_RED); g_rect(fx_ + 12, fy + 9, 10, 4, C_RED); break;
    default:  // the Czech flag
      g_rect(fx_ + 1, fy + 1, 32, 10, WH); g_rect(fx_ + 1, fy + 11, 32, 10, C_RED);
      for (int j = 0; j < 20; j++) { int w = (j < 10 ? j : 19 - j) * 16 / 10 + 1; g_rect(fx_ + 1, fy + 1 + j, w, 1, C_BLUE); }
  }
}




// MUSHROOM: a fly-agaric cap (a flat dome, black rim, red, white spots, cream gills) on the stalk top (x, by), radius r
static void p_mushroom_cap(int x, int by, int r) {
  int rh = r * 3 / 4 + 1;  // dome height
  for (int j = 0; j <= rh + 1; j++) {
    int w = r + 1;  // half width of row j: an ellipse r x rh
    while (w > 0 && (int64_t)w * w * rh * rh + (int64_t)j * j * r * r > (int64_t)(r + 1) * (r + 1) * rh * rh) w--;
    g_rect(x - w, by - j, 2 * w + 1, 1, K);
    if (j > 0 && j <= rh) { int v = a_max(0, w - 2); g_rect(x - v, by - j, 2 * v + 1, 1, C_RED); }
  }
  g_rect(x - r - 1, by, 2 * r + 3, 4, K); g_rect(x - r + 1, by + 1, 2 * r - 1, 2, HX(0xFFFFAA));  // gills
  g_disc(x - r / 2, by - rh / 2, 2, WH); g_disc(x + r / 3, by - rh + 3, 2, WH); g_disc(x + r * 3 / 4 - 1, by - 3, 1, WH);
  g_rect(x - r / 2 - 2, by - rh + 2, 3, 1, WH);  // shine
}
// SQUIRREL hanging from a ledge by its front paws, tail curled up beside it: paws at (x, y) on the ledge, f = 1 tail right
static void p_squirrel_body(int x, int y, int f) {
  Z(x, y);
  f = f < 0 ? -1 : 1;
  g_disc(6 * f, 13, 5, K); g_disc(8 * f, 7, 5, K); g_disc(7 * f, 2, 4, K);  // bushy tail (outline)
  g_disc(6 * f, 13, 4, C_BRN); g_disc(8 * f, 7, 4, C_BRN); g_disc(7 * f, 2, 3, C_BRN); g_disc(8 * f, 6, 2, C_ORA);
  g_rect(-4, 0, 3, 5, K); g_rect(2, 0, 3, 5, K); g_px(-3, 1, C_ORA); g_px(3, 1, C_ORA);   // arms up, gripping
  g_disc(0, 13, 5, K); g_disc(0, 13, 4, C_ORA); g_rect(-2, 11, 4, 6, HX(0xFFFFAA));       // body, belly
  g_rect(-3, 17, 2, 3, K); g_rect(2, 17, 2, 3, K);                                         // dangling feet
  g_disc(0, 6, 4, K); g_disc(0, 6, 3, C_ORA);                                              // head
  g_rect(-4, 1, 2, 3, K); g_rect(3, 1, 2, 3, K);                                           // ears
  g_rect(-2, 5, 1, 2, K); g_rect(2, 5, 1, 2, K); g_px(-2, 5, WH); g_px(2, 5, WH);          // eyes
  g_px(0, 8, K);                                                                           // nose
  ZE();
}
static void p_squirrel_acorn(int x, int y) {  // an acorn, 2x: a nut with a dark cap and a stem
  Z(x, y);
  g_disc(0, 1, 3, K); g_disc(0, 1, 2, C_BRN); g_px(-1, 1, HX(0xFFAA55));
  g_rect(-3, -2, 7, 2, K); g_rect(-2, -2, 5, 1, C_DBRN); g_px(0, -3, K);
  ZE();
}

// =================================================================== the story VM
// The stories are bytecode (tools/story/stories.c compiled by tools/story/stc.py into the STORIES resource).
// A glance loads its script once into SB; every frame runs it three times (PREP, DRAW, FRONT). The VM is a
// small stack machine: int32 maths, locals in R[], and CALLs into the very same helpers above, so a script
// draws exactly what the C version drew.
#include "story_vm.h"
#include "story_ids.h"
#define CTX 1    // a context story: shown on its own regular slot when valid
#define NOUMB 2  // the story brings its own umbrella (or none): no automatic umbrellas
// The catalogue lives in the STORIES resource (tools/story/stc.py): per story need/any/deny masks, the
// script's offset and length, and flags. Read one entry at a time (16 bytes) when a glance chooses.
typedef struct { uint32_t need, any, deny; uint16_t off, lenf; } Story;
#define N_STORIES STORY_COUNT
#ifdef HOST_STUB
#include "../../tools/story/stories_blob.h"
static void stories_read(int off, uint8_t *buf, int len) {
  if (off < 0 || off >= STORIES_SIZE) { memset(buf, 0, (size_t)len); return; }
  if (off + len > STORIES_SIZE) { memset(buf, 0, (size_t)len); len = STORIES_SIZE - off; }
  memcpy(buf, STORIES_BIN + off, (size_t)len);
}
#else
static void stories_read(int off, uint8_t *buf, int len) {
  ResHandle h = resource_get_handle(RESOURCE_ID_STORIES);
  int size = (int)resource_size(h);
  memset(buf, 0, (size_t)len);
  if (off < 0 || off >= size) return;
  if (off + len > size) len = size - off;
  resource_load_byte_range(h, (uint32_t)off, buf, (size_t)len);
}
#endif
static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static void story_entry(int i, Story *e) {
  uint8_t b[16];
  stories_read(4 + 16 * i, b, 16);
  e->need = rd32(b); e->any = rd32(b + 4); e->deny = rd32(b + 8);
  e->off = (uint16_t)(b[12] | b[13] << 8); e->lenf = (uint16_t)(b[14] | b[15] << 8);
}

static uint8_t SB[512];           // the current script
static int SB_len, SB_id = -1, SB_flags;
static Key KB[16];                // keyframes for the next TRACK
static int KB_n;
static int32_t R[64];             // script locals
static char SFB[48];              // snprintf target ("buf" in a script)

static bool script_load(int id) {
  if (id == SB_id) return SB_len > 0;
  Story e;
  story_entry(id, &e);
  SB_id = id; SB_flags = e.lenf >> 12;
  SB_len = e.off == 0xFFFF ? 0 : a_min(e.lenf & 0xFFF, (int)sizeof SB);
  stories_read(e.off, SB, SB_len);
  return SB_len > 0;
}
static const char *vstr(int32_t h) {
  if (h == -1) return S.line;
  if (h == -2) return SFB;
  return h >= 0 && h < SB_len ? (const char *)SB + h : "";
}
static int32_t vget(int v) {
  switch (v) {
    case V_S_t: return S.t; case V_S_tr: return S.tr; case V_S_gy: return S.gy; case V_S_W: return S.W; case V_S_H: return S.H;
    case V_S_top: return S.top; case V_S_L: return S.L; case V_S_R: return S.R; case V_S_exl: return S.exl; case V_S_exr: return S.exr;
    case V_S_hang: return S.hang; case V_S_mir: return S.mir; case V_S_v: return S.v; case V_S_rnd: return S.rnd; case V_S_umb: return S.umb;
    case V_S_left: return S.left; case V_S_right: return S.right;
    case V_S_g_dig_y: return S.g.dig_y; case V_S_g_dig_h: return S.g.dig_h; case V_S_g_dig_w: return S.g.dig_w;
    case V_S_g_x: return S.g.x; case V_S_g_y: return S.g.y; case V_S_g_w: return S.g.w; case V_S_g_h: return S.g.h;
    case V_S_g_colon_x: return S.g.colon_x; case V_S_g_colon_w: return S.g.colon_w; case V_S_g_bottom: return S.g.bottom;
    case V_S_g_tab_y: return S.g.tab_y; case V_S_g_tab_h: return S.g.tab_h;
    case V_S_si_hide_x: return S.si->hide_x; case V_S_si_door_x: return S.si->door_x; case V_S_si_surf_y: return S.si->surf_y;
    case V_S_si_n_plat: return S.si->n_plat; case V_S_si_bed1x: return S.si->bed1x; case V_S_si_bed2x: return S.si->bed2x;
    case V_S_p_scene: return S.p->scene; case V_S_p_act: return S.p->act;
    case V_S_w_minute_of_day: return S.w->minute_of_day; case V_S_w_steps_pct: return S.w->steps_pct;
    case V_S_d_on: return S.d.on; case V_S_c_on: return S.c.on; case V_S_d_flip: return S.d.flip; case V_S_c_flip: return S.c.flip;
    case V_S_d_b_x: return S.d.b.x; case V_S_d_b_y: return S.d.b.y; case V_S_d_b_w: return S.d.b.w; case V_S_d_b_h: return S.d.b.h;
    case V_S_c_b_x: return S.c.b.x; case V_S_c_b_y: return S.c.b.y; case V_S_c_b_w: return S.c.b.w; case V_S_c_b_h: return S.c.b.h;
    case V_DRAW: return DRAW; case V_FRONT: return FRONT; case V_PREP: return PREP;
    default: return 0;
  }
}
static int plat_f(int i, int f) {
  if (i < 0 || i >= 6) return 0;
  return f == 0 ? S.si->plat[i].x0 : f == 1 ? S.si->plat[i].x1 : S.si->plat[i].y;
}
// one builtin: args a[0..argc), results pushed through r[] (returns how many)
#include "story_packs.h"  // 1.1: props drawn by the story packs (src/c/props_*.inc)

static int vcall(int f, const int32_t *a, int32_t *r) {
  Box b;
  switch (f) {
    case F_X: r[0] = X(a[0]); return 1;
    case F_DX: r[0] = DX(a_clamp(a[0], 0, 3)); return 1;
    case F_DXc: r[0] = DXc(a_clamp(a[0], 0, 4)); return 1;
    case F_DBOT: r[0] = DBOT(); return 1;
    case F_digx: r[0] = S.g.dig_x[a_clamp(a[0], 0, 3)]; return 1;
    case F_lerp: r[0] = lerp(a[0], a[1], a[2]); return 1;
    case F_P: r[0] = P(a[0], a[1]); return 1;
    case F_E: r[0] = E(a[0], a[1]); return 1;
    case F_IN: r[0] = IN(a[0], a[1]); return 1;
    case F_a_hop: r[0] = a_hop(a[0], a[1]); return 1;
    case F_a_m16: r[0] = a_m16(a[0], a[1]); return 1;
    case F_a_ease: r[0] = a_ease(a[0]); return 1;
    case F_a_prog: r[0] = a_prog(a[0], a[1], a[2]); return 1;
    case F_sn: r[0] = a[0] > 0 ? sn(a[0], a[1]) : 0; return 1;
    case F_sn_at: r[0] = a[1] > 0 ? sn_at(a[0], a[1], a[2]) : 0; return 1;
    case F_blink: r[0] = a[0] > 0 ? blink(a[0]) : 0; return 1;
    case F_bez: r[0] = bez(a[0], a[1], a[2], a[3]); return 1;
    case F_a_min: r[0] = a_min(a[0], a[1]); return 1;
    case F_a_max: r[0] = a_max(a[0], a[1]); return 1;
    case F_a_clamp: r[0] = a_clamp(a[0], a[1], a[2]); return 1;
    case F_a_abs: r[0] = a_abs(a[0]); return 1;
    case F_wob: r[0] = wob(a[0], a[1]); return 1;
    case F_rndn: r[0] = rndn(a[0], a[1]); return 1;
    case F_isin: r[0] = isin(a[0]); return 1;
    case F_icos: r[0] = icos(a[0]); return 1;
    case F_pick_digit: r[0] = pick_digit(); return 1;
    case F_bedx: r[0] = bedx(a[0]); return 1;
    case F_a_vis_l: r[0] = a_vis_l(a[0]); return 1;
    case F_a_vis_r: r[0] = a_vis_r(a[0]); return 1;
    case F_plat: r[0] = plat_f(a[0], a[1]); return 1;
    case F_sp: r[0] = sp(a[0], a[1], a[2]); return 1;
    case F_TRACK: b = track(a[0], KB, KB_n); break;
    case F_put: b = put(a[0], (SprId)a_clamp(a[1], 0, SP_COUNT - 1), a[2], a[3], a[4], a[5]); break;
    case F_dog: b = dog(a[0], a[1], a[2], a[3]); break;
    case F_cat: b = cat(a[0], a[1], a[2], a[3]); break;
    case F_sleeper: sleeper(a[0], a[1], a[2], a[3]); return 0;
    case F_sitter: sitter(a[0], (SprId)a_clamp(a[1], 0, SP_COUNT - 1), a[2], a[3], a[4]); return 0;
    case F_say: say(a[0], a[1], a[2], vstr(a[3])); return 0;
    case F_says: says(a[0], a[1], a[2]); return 0;
    case F_wordf: wordf(a[0], a[1], a[2], a[3], vstr(a[4]), a[5], a[6]); return 0;
    case F_word: word(a[0], a[1], vstr(a[2]), a[3], a[4]); return 0;
    case F_fx: if (a[0] >= 0 && a[0] < 5) fx(a[0], a[1], a[2], a[3]); return 0;
    case F_g_rect: g_rect(a[0], a[1], a[2], a[3], a[4]); return 0;
    case F_g_disc: g_disc(a[0], a[1], a_clamp(a[2], 0, 300), a[3]); return 0;
    case F_g_line: g_line(a[0], a[1], a[2], a[3], a[4]); return 0;
    case F_g_px: g_px(a[0], a[1], a[2]); return 0;
    case F_Z: Z(a[0], a[1]); return 0;
    case F_ZE: ZE(); return 0;
    case F_speed_lines: speed_lines(a[0], a[1], a[2]); return 0;
    case F_dizzy: dizzy(a[0], a[1]); return 0;
    case F_drops: drops(a[0], a[1], a[2], a_clamp(a[3], 0, 32), a[4]); return 0;
    case F_sparkle: sparkle(a[0], a[1], a_clamp(a[2], 0, 32), a_max(a[3], 0), a[4]); return 0;
    case F_p_star: p_star(a[0], a[1], a[2], a_clamp(a[3], 0, 20)); return 0;
    case F_p_note: p_note(a[0], a[1], a[2]); return 0;
    case F_p_heart: p_heart(a[0], a[1], a[2]); return 0;
    case F_p_ball: p_ball(a[0], a[1]); return 0;
    case F_p_balloon: p_balloon(a[0], a[1], a[2], a_clamp(a[3], 0, 40)); return 0;
    case F_p_bird: p_bird(a[0], a[1], a[2], a[3]); return 0;
    case F_p_butterfly: p_butterfly(a[0], a[1], a[2]); return 0;
    case F_p_mouse: p_mouse(a[0], a[1], a[2]); return 0;
    case F_p_crate: p_crate(a[0], a[1], a[2], a[3]); return 0;
    case F_p_ladder: p_ladder(a[0], a[1], a[2]); return 0;
    case F_p_snowball: p_snowball(a[0], a[1], a_clamp(a[2], 0, 100)); return 0;
    case F_p_rope: p_rope(a[0], a[1], a[2], a[3], a[4], a[5]); return 0;
    case F_p_robot: p_robot(a[0], a[1], a[2]); return 0;
    case F_p_flag: p_flag(a[0], a[1]); return 0;
    case F_umbrella: umbrella(a[0], a[1], a[2]); return 0;
    case F_zzz: zzz(a[0], a[1]); return 0;
    case F_bed: bed(a[0], a[1]); return 0;
    case F_blanket: blanket(a[0], a[1], a[2], a[3], a[4]); return 0;
    case F_p_scooter: p_scooter(a[0], a[1], a[2]); return 0;
    case F_p_fetch: p_fetch(a[0], a[1]); return 0;
    case F_p_dream: p_dream(a[0]); return 0;
    case F_p_kite_kite: p_kite_kite(a[0], a[1]); return 0;
    case F_p_mushroom_cap: p_mushroom_cap(a[0], a[1], a_clamp(a[2], 1, 60)); return 0;
    case F_p_squirrel_body: p_squirrel_body(a[0], a[1], a[2]); return 0;
    case F_p_squirrel_acorn: p_squirrel_acorn(a[0], a[1]); return 0;
    case F_p_sleep_emptybed: p_sleep_emptybed(a[0], a[1], a[2], a[3]); return 0;
    case F_p_moth_bug: p_moth_bug(a[0], a[1], a[2]); return 0;
    case F_p_snack_fish: p_snack_fish(a[0], a[1], a[2]); return 0;
    PACK_DISPATCH
    default: return 0;
  }
  r[0] = b.x; r[1] = b.y; r[2] = b.w; r[3] = b.h;
  return 4;
}

static void vm_run(void) {
  int32_t st[24], a[8], res[4];
  int sp = 0, pc = 0, budget = 40000;
#define POP() (sp > 0 ? st[--sp] : 0)
#define PUSH(x) do { int32_t v_ = (x); if (sp < 24) st[sp++] = v_; } while (0)
#define U8() (pc < SB_len ? SB[pc++] : 0)
  while (pc < SB_len && --budget > 0) {
    int op = SB[pc++];
    if (op >= 0xC0) { PUSH(vget(op & 63)); continue; }
    if (op >= 0x80) { PUSH(R[op & 63]); continue; }
    if (op >= 0x60) { R[op & 31] = POP(); continue; }
    if (op >= 0x40) { PUSH(op - 0x48); continue; }
    int f = -1;
    if (op >= OP_FAST) { if (op - OP_FAST >= (int)sizeof F_FAST) return; f = F_FAST[op - OP_FAST]; }
    else if (op == OP_CALL) { f = U8(); if (f >= F_COUNT) return; }
    if (f >= 0) {
      int n = F_ARGC[f];
      for (int i = n - 1; i >= 0; i--) a[i] = POP();
      int k = vcall(f, a, res);
      for (int i = 0; i < k; i++) PUSH(res[i]);
      continue;
    }
    int32_t x, y;
    switch (op) {
      case OP_END: return;
      case OP_PUSH8: PUSH((int8_t)U8()); break;
      case OP_PUSH16: x = U8(); x |= U8() << 8; PUSH((int16_t)x); break;
      case OP_PUSH32: x = U8(); x |= U8() << 8; x |= U8() << 16; x = (int32_t)((uint32_t)x | (uint32_t)U8() << 24); PUSH(x); break;
      case OP_PUSHC: PUSH(U8() * 100); break;
      case OP_LD: PUSH(R[U8() & 63]); break;
      case OP_ST: x = U8() & 63; R[x] = POP(); break;
      case OP_LDV: PUSH(vget(U8())); break;
      case OP_STV: x = U8(); y = POP(); if (x == V_S_umb) S.umb = y != 0; break;
      case OP_STR: x = U8(); x |= U8() << 8; PUSH(x); break;
      case OP_NEG: x = POP(); PUSH((int32_t)(0u - (uint32_t)x)); break;
      case OP_NOT: x = POP(); PUSH(!x); break;
      case OP_BNOT: x = POP(); PUSH(~x); break;
      case OP_BOOL: x = POP(); PUSH(x != 0); break;
      case OP_CAST8: x = POP(); PUSH((int8_t)(uint8_t)x); break;
      case OP_CASTU8: x = POP(); PUSH(x & 255); break;
      case OP_DUP: x = POP(); PUSH(x); PUSH(x); break;
      case OP_POP: (void)POP(); break;
      case OP_POPN: x = U8(); while (x-- > 0) (void)POP(); break;
      case OP_JMP: x = U8(); x |= U8() << 8; pc = x; break;
      case OP_JZ: case OP_JNZ: x = U8(); x |= U8() << 8; y = POP(); if ((y == 0) == (op == OP_JZ)) pc = x; break;
      case OP_JMPS: x = U8(); pc += x; break;
      case OP_JZS: case OP_JNZS: x = U8(); y = POP(); if ((y == 0) == (op == OP_JZS)) pc += x; break;
      case OP_TAB: {
        int n = U8(); x = POP(); y = 0;
        if (x >= 0 && x < n && pc + 2 * x + 1 < SB_len) y = (int16_t)(SB[pc + 2 * x] | SB[pc + 2 * x + 1] << 8);
        pc += 2 * n; PUSH(y); break;
      }
      case OP_KEYS: {
        int n = U8(), np = U8(), p0 = pc;
        pc += np;
        if (n > 16 || pc + 6 * n > SB_len) return;
        for (int i = 0; i < n; i++, pc += 6) {
          KB[i].t = (int16_t)(SB[pc] | SB[pc + 1] << 8); KB[i].x = (int8_t)SB[pc + 2];
          KB[i].po = SB[pc + 3]; KB[i].lift = SB[pc + 4]; KB[i].hop = SB[pc + 5];
        }
        for (int i = np - 1; i >= 0; i--) {
          int k = SB[p0 + i] >> 3, fl = SB[p0 + i] & 7;
          x = POP();
          if (k >= n) continue;
          if (fl == 0) KB[k].t = (int16_t)x; else if (fl == 1) KB[k].x = (int8_t)x;
          else if (fl == 2) KB[k].po = (uint8_t)x; else if (fl == 3) KB[k].lift = (uint8_t)x; else KB[k].hop = (uint8_t)x;
        }
        KB_n = n; break;
      }
      case OP_SFMT: {
        int n = U8();
        x = POP();
        for (int i = n - 1; i >= 0; i--) a[i] = i < 8 ? POP() : 0;
        snprintf(SFB, sizeof SFB, vstr(x), (int)(n > 0 ? a[0] : 0), (int)(n > 1 ? a[1] : 0));
        PUSH(-2); break;
      }
      default:
        y = POP(); x = POP();
        switch (op) {
          case OP_ADD: PUSH((int32_t)((uint32_t)x + (uint32_t)y)); break;
          case OP_SUB: PUSH((int32_t)((uint32_t)x - (uint32_t)y)); break;
          case OP_MUL: PUSH((int32_t)((uint32_t)x * (uint32_t)y)); break;
          case OP_DIV: PUSH(y == 0 || (y == -1 && x == INT32_MIN) ? 0 : x / y); break;
          case OP_MOD: PUSH(y == 0 || (y == -1 && x == INT32_MIN) ? 0 : x % y); break;
          case OP_AND: PUSH(x & y); break;
          case OP_OR: PUSH(x | y); break;
          case OP_XOR: PUSH(x ^ y); break;
          case OP_SHL: PUSH((int32_t)((uint32_t)x << (y & 31))); break;
          case OP_SHR: PUSH(x >> (y & 31)); break;
          case OP_LT: PUSH(x < y); break;
          case OP_LE: PUSH(x <= y); break;
          case OP_GT: PUSH(x > y); break;
          case OP_GE: PUSH(x >= y); break;
          case OP_EQ: PUSH(x == y); break;
          case OP_NE: PUSH(x != y); break;
          default: return;
        }
    }
  }
#undef POP
#undef PUSH
#undef U8
}

// =================================================================== the unwrap (a new toy!)
static const char *const TOY_NAME[TOY_COUNT] = {"BALL", "BUBBLES", "KITE", "SANDBOX", "SWING", "TRAMPOLINE", "SCOOTER", "POOL",
  "HAMMOCK", "BAND", "TREEHOUSE", "TANDEM", "BOAT", "TELESCOPE", "BALLOON", "ROBOT", "PARTY!", "1 YEAR!"};
// the toys as 12x12 2-bit icons (generated by tools/story/toyicons.py): 0 none, 1 black, 2 colour A, 3 colour B
static const uint8_t TOY_ICON[TOY_COUNT][36] = {
  {0,85,0,5,170,80,26,170,164,31,170,164,111,170,169,106,170,169,127,255,253,106,170,169,26,170,164,26,170,164,5,170,80,0,85,0}, // BALL
  {0,1,80,0,7,4,5,68,36,28,21,80,16,36,0,16,144,0,5,68,0,0,4,0,0,16,0,0,64,0,1,0,0,5,0,0}, // BUBBLES
  {0,20,0,0,105,0,1,170,64,6,170,144,21,85,84,7,255,208,1,255,64,0,125,0,0,20,0,0,4,0,0,16,0,0,4,0}, // KITE
  {0,0,64,0,0,64,0,0,64,5,84,64,26,169,16,21,85,16,6,164,116,6,164,116,6,164,116,5,84,84,255,255,255,255,255,255}, // SANDBOX
  {85,85,85,106,170,169,85,85,85,4,0,16,4,0,16,4,0,16,4,0,16,4,0,16,4,0,16,21,85,84,31,255,244,21,85,84}, // SWING
  {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,85,85,85,127,255,253,106,170,169,85,85,85,16,0,4,16,0,4,84,0,21}, // TRAMPOLINE
  {0,1,84,0,0,64,0,0,64,0,0,64,0,0,64,0,0,64,0,0,64,0,0,64,85,85,80,106,170,164,85,85,84,29,0,116}, // SCOOTER
  {0,85,0,1,255,64,1,195,64,1,255,64,0,85,0,85,85,85,106,170,169,106,170,169,106,170,169,106,170,169,106,170,169,85,85,85}, // POOL
  {80,0,5,144,0,9,144,0,9,148,0,25,145,0,73,145,255,73,144,125,9,144,20,9,144,0,9,144,0,9,144,0,9,80,0,5}, // HAMMOCK
  {64,0,1,16,0,4,4,0,16,1,0,64,21,85,84,127,255,253,102,102,101,105,166,153,102,102,101,106,170,169,127,255,253,21,85,84}, // BAND
  {0,20,0,0,125,0,1,255,64,7,255,208,21,85,84,26,150,164,26,150,164,21,85,84,0,20,0,0,36,0,0,36,0,0,105,0}, // TREEHOUSE
  {0,0,0,5,0,80,1,0,16,5,85,80,6,2,16,25,86,84,127,65,253,115,65,205,127,65,253,21,0,84,0,0,0,0,0,0}, // TANDEM
  {0,16,0,0,20,0,0,29,0,0,31,64,0,31,208,0,31,244,0,21,84,0,16,0,85,85,85,26,170,164,6,170,144,1,85,64}, // BOAT
  {0,0,5,0,0,29,0,0,105,0,1,164,0,6,144,0,26,64,0,105,0,0,84,0,0,80,0,1,16,0,4,16,0,16,16,0}, // TELESCOPE
  {1,85,0,6,170,64,27,234,144,27,170,144,26,170,144,26,170,144,6,170,64,1,169,0,0,84,0,0,16,0,0,4,0,0,16,0}, // BALLOON
  {0,20,0,0,125,0,5,85,80,6,170,144,6,125,144,6,170,144,5,85,80,86,170,149,70,85,145,6,170,144,5,85,80,5,0,80}, // ROBOT
  {0,48,0,0,16,0,0,100,0,0,100,0,21,85,84,31,255,244,26,170,164,85,85,85,127,255,253,106,170,169,106,170,169,85,85,85}, // PARTY
  {3,0,192,1,0,64,1,0,64,21,85,84,26,170,164,31,255,244,85,85,85,106,170,169,127,255,253,106,170,169,106,170,169,85,85,85}, // ANNIV
};
static const uint8_t TOY_COL[TOY_COUNT][2] = {{HX(0xFF0000), HX(0xFFFFFF)}, {HX(0x55AAFF), HX(0xFFFFFF)}, {HX(0xFF0000), HX(0x0055FF)}, {HX(0xFF0000), HX(0xFFAA00)}, {HX(0xAA5500), HX(0xFF0000)}, {HX(0x0055FF), HX(0xFF0000)}, {HX(0xFF0000), HX(0xAAAAAA)}, {HX(0x0055FF), HX(0xFF0000)}, {HX(0xAA5500), HX(0xFF0000)}, {HX(0xFF0000), HX(0xFFFFFF)}, {HX(0xAA5500), HX(0xFF0000)}, {HX(0xFF0000), HX(0xAAAAAA)}, {HX(0xFF0000), HX(0xFFFFFF)}, {HX(0x0055FF), HX(0xFFFFFF)}, {HX(0x5500FF), HX(0xFFFFFF)}, {HX(0xAAAAAA), HX(0xFF0000)}, {HX(0xFF55AA), HX(0xFFFF00)}, {HX(0xFF0000), HX(0xFFFF00)}};
// the toy, big: (x, y) = its bottom centre, every icon pixel an sc x sc block
static NI void toy_icon(int toy, int x, int y, int sc) {
  const uint8_t *d = TOY_ICON[toy];
  uint8_t pal[4] = {0, K, TOY_COL[toy][0], TOY_COL[toy][1]};
  gfx_set_scale(sc, x - 6 * sc, y - 12 * sc);
  for (int j = 0; j < 12; j++)
    for (int i = 0; i < 12; i++) {
      int v = (d[j * 3 + (i >> 2)] >> (6 - 2 * (i & 3))) & 3;
      if (v) g_px(i, j, pal[v]);
    }
  gfx_set_scale(1, 0, 0);
}
static NI void st_unwrap(int toy) {
  int x = X(50);
  // 0..1200 the gift drops onto the clock and slides down to the stage
  int gx = x, gy_ = S.gy, open = 0;
  int ty = S.g.y + S.g.h;  // lands on the panel's lower edge first
  if (S.t < 700) { gx = S.g.x + S.g.w / 2; gy_ = lerp(-10, ty, a_m16(P(0, 700), P(0, 700))); }
  else if (S.t < 1000) { gx = S.g.x + S.g.w / 2; gy_ = ty - a_hop(P(700, 1000), 10); }
  else if (S.t < 1500) { int32_t u = P(1000, 1500); gx = lerp(S.g.x + S.g.w / 2, x, u); gy_ = lerp(ty, S.gy, a_m16(u, u)); }
  int32_t ou = P(2400, 3000);
  open = a_m16(30, ou);
  bool shown = S.t >= 2600;
  // the gift bumps the clock
  for (int k = 0; k < 4; k++) fx(k, 0, wob(700, k == 1 || k == 2 ? 8 : 4), 0);
  if (DRAW && S.t < 3200) p_gift(gx, gy_, 3, open);
  // both run to it and tug the ribbon
  Key D[] = {{0, -100, P_RUN, 0, 0}, {1500, -100, P_RUN, 0, 0}, {2200, 12, P_RUN, 0, 0}, {2400, 12, P_UP | KF_R, 0, 0}, {3000, 12, P_JUMP, 0, 20}, {3400, 12, P_DANCE, 0, 0}};
  Key C[] = {{0, 120, P_RUN, 0, 0}, {1600, 120, P_RUN, 0, 0}, {2300, 88, P_RUN, 0, 0}, {2400, 88, P_UP | KF_L, 0, 0}, {3100, 88, P_JUMP, 0, 20}, {3500, 88, P_DANCE, 0, 0}};
  // "try it": a few toys get a real try
  int try_t = 3800;
  if (toy == TOY_BALL || toy == TOY_TRAMPOLINE || toy == TOY_SCOOTER) { D[5].po = P_UP | KF_R; }
  Box d = TRACK(true, D);
  Box c = TRACK(false, C);
  if (shown) {
    int32_t g = E(2600, 3300);
    int big = S.W > 200 ? 5 : 4;
    int sc = g < 30000 ? big - 2 : g < 55000 ? big - 1 : big;
    int ix = x, iy = S.gy - 2 - a_m16(10, g);
    if (S.t >= try_t) {
      switch (toy) {
        case TOY_KITE: case TOY_BALLOON: iy -= a_m16(14, P(try_t, TL)) + a_abs(sn(900, 4)); ix += sn(1500, 10); break;
        case TOY_BALL: case TOY_TRAMPOLINE: iy -= a_abs(sn(700, 18)); break;
        case TOY_SCOOTER: case TOY_TANDEM: case TOY_BOAT: ix = x + sn(2400, (S.R - S.L) / 16); break;  // a short drive: never over the pair
        default: iy -= a_abs(sn(800, 6)); break;
      }
    }
    if (DRAW) {
      toy_icon(toy, ix, iy, sc);
      sparkle(ix, iy - 8 * sc, 6, 10 * sc, (S.tr / 300) & 1 ? C_YEL : WH);
    }
  }
  if (DRAW && S.t > 2600) {  // confetti
    for (int k = 0; k < 14; k++) { int32_t ph = (S.tr + k * 230) % 3200; int cx = rndn(k * 19 + 4, S.W - 20) + 10 + sn_at(ph, 1000, 6), cy = S.top + 4 + (int)ph / 18;
      if (cy < S.gy) g_rect(cx, cy, 3, 3, k % 4 == 0 ? C_RED : k % 4 == 1 ? C_BLUE : k % 4 == 2 ? C_YEL : C_GRN); }
  }
  (void)d; (void)c;
  // the banner: NEW TOY! + its name, big
  if (FRONT && S.t >= 2600) {
    int by = S.top + 2;
    int bw = a_min(S.W - 8, 190), bx = (S.W - bw) / 2;
    if (S.rnd) { int l = a_max(a_vis_l(by), a_vis_l(by + 46)) + 4, r = a_min(a_vis_r(by), a_vis_r(by + 46)) - 4; bx = l; bw = r - l; }
    int pulse = (S.tr / 250) & 1;
    g_rect(bx, by, bw, 48, K); g_rect(bx + 2, by + 2, bw - 4, 44, pulse ? C_RED : C_DRED);
    g_rect(bx + 2, by + 2, bw - 4, 2, C_YEL); g_rect(bx + 2, by + 44, bw - 4, 2, C_YEL);
    word(S.W / 2, by + 5, "NEW TOY!", 3, C_YEL);
    word(S.W / 2, by + 29, TOY_NAME[toy], 2, WH);
  } else if (FRONT && S.t >= 700 && S.t < 2600) {
    word(S.W / 2, S.top + 6, "A PRESENT!", 2, C_YEL);
  }
  say(true, 1600, 2400, "FOR US?");
}


// =================================================================== the catalogue + selection
enum {
  X_DAY = 1u << 0, X_NIGHT = 1u << 1, X_OUT = 1u << 2, X_HOME = 1u << 3, X_GARDEN = 1u << 4, X_BEACH = 1u << 5,
  X_WINTER = 1u << 6, X_FOREST = 1u << 7, X_RAIN = 1u << 8, X_DRY = 1u << 9, X_SNOWY = 1u << 10, X_WARM = 1u << 11,
  X_KITE = 1u << 12, X_BUBBLES = 1u << 13, X_TRAMP = 1u << 14, X_SCOOTER = 1u << 15, X_ROBOT = 1u << 16, X_MUSIC = 1u << 17,
  X_NOPHONE = 1u << 18, X_LOWBAT = 1u << 19, X_MORNING = 1u << 20, X_BEDS = 1u << 21, X_XMAS = 1u << 22, X_HALLOW = 1u << 23,
  X_VALEN = 1u << 24, X_EASTER = 1u << 25, X_FIRE = 1u << 26, X_FLAG = 1u << 27, X_STEPHI = 1u << 28, X_STEPLO = 1u << 29,
  X_WINDY = 1u << 30, X_BUGS = 1u << 31,
};

static uint32_t context(void) {
  const World *w = S.w; const Plan *p = S.p;
  uint32_t c = 0;
  bool night = p->act == ACT_SLEEP || p->act == ACT_MOONROOF || (p->phase == PH_NIGHT && (w->minute_of_day >= 22 * 60 || w->minute_of_day < 330));
  c |= night ? X_NIGHT : 0;
  if (p->act != ACT_SLEEP) c |= X_DAY;  // awake (outdoors at night too: full moon, New Year's Eve, telescope)
  if (p->act == ACT_SLEEP) c |= X_BEDS;
  c |= p->scene == SC_HOME ? X_HOME : X_OUT;
  static const uint32_t SCN[5] = {X_GARDEN, X_BEACH, X_WINTER, X_FOREST, X_HOME};
  c |= SCN[p->scene];
  if (w->wx == WX_RAIN || w->wx == WX_STORM) c |= X_RAIN; else c |= X_DRY;
  if (w->wx == WX_SNOW || p->scene == SC_WINTER) c |= X_SNOWY;
  if (w->temp_c >= 12 && p->season != SEASON_WINTER) c |= X_WARM;
  if (has_toy(w, TOY_KITE) && (w->wind_ms >= 3 || p->act == ACT_TOY) && !(p->act == ACT_TOY && p->toy == TOY_KITE)) c |= X_KITE;  // not beside the kite act's own kite
  if (has_toy(w, TOY_BUBBLES)) c |= X_BUBBLES;
  // not while the toy act already has that toy on stage: the story would bring a second trampoline / scooter
  if (has_toy(w, TOY_TRAMPOLINE) && !(p->act == ACT_TOY && p->toy == TOY_TRAMPOLINE)) c |= X_TRAMP;
  if (has_toy(w, TOY_SCOOTER) && !(p->act == ACT_TOY && p->toy == TOY_SCOOTER)) c |= X_SCOOTER;
  // the robot story walks a robot in: only where the acts layer has none on stage (outdoors it always may)
  if ((has_toy(w, TOY_ROBOT) || w->holiday == HOL_RUR) && !p->robot) c |= X_ROBOT;
  if (w->music) c |= X_MUSIC;
  if (!w->phone) c |= X_NOPHONE;
  if (w->battery_pct < 20 && !w->charging) c |= X_LOWBAT;
  if (w->minute_of_day < 11 * 60) c |= X_MORNING;
  if (p->act == ACT_XMAS || p->act == ACT_MIKULAS || (w->mon == 12 && w->mday >= 6)) c |= X_XMAS;
  if (w->holiday == HOL_HALLOWEEN || p->act == ACT_HALLOWEEN) c |= X_HALLOW;
  if (w->holiday == HOL_VALENTINE) c |= X_VALEN;
  if (w->holiday == HOL_EASTER) c |= X_EASTER;
  if (w->holiday == HOL_NYE || p->act == ACT_FIREWORKS || p->act == ACT_JULY4 || p->act == ACT_CANADA || p->act == ACT_PARTY || p->act == ACT_ANNIV) c |= X_FIRE;
  if (p->act == ACT_FLAGS_CZ || p->act == ACT_JULY4 || p->act == ACT_CANADA) c |= X_FLAG;
  if (w->steps_pct >= 110 && w->minute_of_day >= 12 * 60) c |= X_STEPHI;
  if (w->steps_pct < 50 && w->minute_of_day >= 13 * 60) c |= X_STEPLO;
  if (w->wind_ms >= 7) c |= X_WINDY;
  if (w->temp_c >= 10 && (p->season == SEASON_SPRING || p->season == SEASON_SUMMER || w->mon == 9)) c |= X_BUGS;
  return c;
}
static bool valid(const Story *s, uint32_t c) {
  return (c & s->need) == s->need && !(c & s->deny) && (!s->any || (c & s->any));
}

// The general stories: each glance takes the first story, in its own hashed order, that was not played in
// the last W glances. The walk is continued one step per new glance (so consecutive glances never repeat
// within W); after a restart or a context change it is replayed from a 64-glance anchor with one block of
// warm-up. Cached per glance, so every frame of a glance agrees.
static struct { uint32_t g, salt; int ng, rn, pick; bool ok; uint8_t ring[10]; } GW;
static void gw_step(uint32_t x, int ng, uint32_t salt) {
  int W = a_min(10, ng - 1);
  uint32_t h = hash32(x * 2654435761u + salt);
  int off = (int)(h % (uint32_t)ng), pick = off;
  for (int i = 0; i < ng; i++) {
    int c = (off + i) % ng;
    bool used = false;
    for (int k = 0; k < a_min(GW.rn, W); k++) if (GW.ring[(GW.rn - 1 - k) % 10] == c) { used = true; break; }
    if (!used) { pick = c; break; }
  }
  GW.ring[GW.rn % 10] = (uint8_t)pick;
  if (++GW.rn >= 20) GW.rn -= 10;  // once full, stays in 10..19 (same slots mod 10)
  GW.pick = pick; GW.g = x;
}
static int gen_pick(uint32_t g, const uint8_t *gen, int ng, uint32_t salt) {
  if (!(GW.ok && GW.ng == ng && GW.salt == salt && (g == GW.g || g == GW.g + 1))) {
    uint32_t A = (g / 64) * 64, x = A >= 64 ? A - 64 : 0;
    GW.rn = 0; GW.ng = ng; GW.salt = salt; GW.ok = true;
    for (; x < g; x++) gw_step(x, ng, salt);
    GW.g = g - 1;
  }
  if (g == GW.g + 1) gw_step(g, ng, salt);
  return gen[GW.pick];
}
// which story plays on glance g (deterministic). Context stories get every k-th glance.
static int choose_raw(uint16_t g, uint32_t c);
// The choice only changes with the glance or the context: cache it, because choose_raw reads the whole
// catalogue from flash (68 resource reads) and the player runs three times per frame.
static int choose(uint16_t g, uint32_t c) {
  static uint32_t k_g = 0xFFFFFFFFu, k_c;
  static int k_id;
  if (k_g != g || k_c != c) { k_g = g; k_c = c; k_id = choose_raw(g, c); }
  return k_id;
}
static int choose_raw(uint16_t g, uint32_t c) {
  uint8_t gen[N_STORIES], spc[N_STORIES], hol[N_STORIES], nw[N_STORIES];
  int ng = 0, ns = 0, nh = 0, nn = 0;
  const int today = S.w ? S.w->holiday : 0;
  for (int i = 0; i < N_STORIES; i++) {
    if (STORY_HOL[i] && STORY_HOL[i] != today) continue;  // a holiday story plays only on its day
    Story e;
    story_entry(i, &e);
    if (!valid(&e, c)) continue;
    if (STORY_HOL[i]) { hol[nh++] = (uint8_t)i; continue; }
    if (STORY_NEW[i]) nw[nn++] = (uint8_t)i;
    if ((e.lenf >> 12) & CTX) spc[ns++] = (uint8_t)i; else gen[ng++] = (uint8_t)i;
  }
  // 1.1: the very first glance after a new pack arrives plays the pack's first story (the thank-you one)
  if (nn && S.w && S.w->pack_glance == 1 && S.w->celebrate < 0) return nw[0];
  // 1.1: on a holiday every other glance is one of its own stories, in turn
  if (nh && g % 2 == 0) return hol[(g / 2) % nh];
  // the newest pack gets every other glance for its first 14 days, so people actually meet the new stories;
  // stepped with a stride coprime to nn, so every new story comes round before any repeats
  if (nn && S.w && S.w->pack_days >= 0 && S.w->pack_days < 14 && g % 2 == 1) {
    uint32_t stride = 1;
    static const uint8_t P[] = {7, 11, 13, 17, 19, 23, 29, 31};
    for (unsigned k = 0; k < sizeof P; k++) if (nn % P[k]) { stride = P[k]; break; }
    return nw[(uint32_t)((g / 2) * stride + (uint32_t)S.w->pack_days * 5u) % (uint32_t)nn];
  }
  if (ns) {
    int k = a_max(3, (11 + ns - 1) / ns);
    if (g % k == 0) return spc[(g / k) % ns];
  }
  if (!ng) return ns ? spc[g % ns] : N_STORIES - 1;
  static uint32_t c_key = 0xFFFFFFFFu, c_ctx;
  static int c_id;
  if (c_key != g || c_ctx != c) { c_key = g; c_ctx = c; c_id = gen_pick(g, gen, ng, c & 0xFF); }
  return c_id;
}

static void setup(int W, int H, bool round, const World *w, const Plan *p, const SceneInfo *si, int ph) {
  S.W = W; S.H = H; S.rnd = round; S.w = w; S.p = p; S.si = si; S.ph = ph;
  actor_frame(W, H, round);
  hud_layout(W, H, round, &S.g);
  S.gy = si->gy > 0 ? si->gy : H * 86 / 100;
  S.top = si->top > 0 ? si->top : S.g.bottom + 2;
  int lv = a_max(a_vis_l(S.gy - 6), a_vis_l(S.gy - 50)), rv = a_min(a_vis_r(S.gy - 6), a_vis_r(S.gy - 50));
  S.left = si->left > 0 ? si->left : lv + 4;
  S.right = si->right > 0 ? si->right : rv - 4;
  S.L = S.left + 20; S.R = S.right - 20;
  if (S.R < S.L + 40) { S.L = W / 2 - 50; S.R = W / 2 + 50; }
  S.exl = a_min(a_vis_l(S.gy - 50), a_vis_l(S.gy)) - 26;
  S.exr = a_max(a_vis_r(S.gy - 50), a_vis_r(S.gy)) + 26;
  S.hang = round ? S.g.tab_y + S.g.tab_h : S.g.y + S.g.h;
  int32_t el = w->t_ms - w->look_ms;
  if (el < 0) el = 0;
  if (el > 30000) el = 30000;  // a glance lasts seconds; keeps S.tr * 65536 and "S.tr + offset" inside int32
  S.tr = el;
  int an = w->anim_ms > 500 ? w->anim_ms : TL;
  S.t = (int32_t)a_min((int)((int64_t)el * TL / an), TL);
  S.d.on = S.c.on = false;
  S.ctx = context();
  uint32_t h = hash32((uint32_t)w->glance * 2246822519u + 7u);
  S.v = (uint8_t)(h >> 8);
  S.mir = (h >> 3) & 1;
  S.umb = (S.ctx & X_RAIN) && (S.ctx & X_OUT) && !(S.ctx & X_NIGHT);
  {  // the line changes per glance (and with the minute for live data); phrase_pick reads flash, so cache it
    static uint32_t k_key = 0xFFFFFFFFu;
    static char k_line[64];
    static bool k_null;
    uint32_t key = (uint32_t)w->glance << 16 ^ (uint32_t)w->minute_of_day << 1 ^ (uint32_t)(w->celebrate & 0xFF) << 12;
#ifdef HOST_STUB
    k_key = key + 1;  // host tools render many states per process: never reuse
#endif
    if (key != k_key) {
      const char *l = phrase_pick(w, p);
      k_key = key; k_null = !l;
      if (l) { strncpy(k_line, l, sizeof k_line - 1); k_line[sizeof k_line - 1] = 0; }
    }
    S.line = k_null ? NULL : k_line;
  }
}
static int s_cur = -1;  // the story playing this glance (-1 = unwrap / none)
int story_current(void) { return s_cur; }
static void run(void) {
  s_cur = -1;
  if (S.w->celebrate >= 0 && S.w->celebrate < TOY_COUNT) { S.umb = false; S.mir = false; st_unwrap(S.w->celebrate); return; }
  int id = choose(S.w->glance, S.ctx);
#ifdef STORY_HOST
  { const char *e = getenv("STORY"); if (e) id = atoi(e) % N_STORIES; }
  { const char *e = getenv("STORY_NAME"); if (e) for (int i = 0; i < N_STORIES; i++) if (!strcmp(STORY_NAMES[i], e)) id = i; }
  if (getenv("NOCHARS")) return;  // store art: the scene's glance props without any story
#endif
  s_cur = id;
  if (!script_load(id)) return;
  if (SB_flags & NOUMB) S.umb = false;
  vm_run();
}

void story_prepare(int W, int H, bool round, const World *w, const Plan *p, SceneInfo *si) {
  setup(W, H, round, w, p, si, PH_PREP);
  run();
}
void story_draw(int W, int H, bool round, const World *w, const Plan *p, SceneInfo *si) {
  setup(W, H, round, w, p, si, PH_DRAW);
  run();
  actor_2x_end();
  // tell the scene / acts where the heads are (bubbles of other layers)
  if (S.d.on) { int hx, hy; head_of(&S.d, &hx, &hy); si->head_dog_x = (int16_t)hx; si->head_dog_y = (int16_t)hy; }
  if (S.c.on) { int hx, hy; head_of(&S.c, &hx, &hy); si->head_cat_x = (int16_t)hx; si->head_cat_y = (int16_t)hy; }
}
void story_front(int W, int H, bool round, const World *w, const Plan *p, const SceneInfo *si) {
  setup(W, H, round, w, p, si, PH_FRONT);
  run();
  actor_2x_end();
}

#ifdef STORY_HOST
// host tools: which story a glance plays, and its name
int story_id_for(const World *w, const Plan *p, const SceneInfo *si) { setup(200, 228, false, w, p, si, PH_FRONT); return w->celebrate >= 0 ? -1 : choose(w->glance, S.ctx); }
int story_count(void) { return N_STORIES; }
const char *story_name(int i) { return i >= 0 && i < N_STORIES ? STORY_NAMES[i] : "unwrap"; }
#endif
