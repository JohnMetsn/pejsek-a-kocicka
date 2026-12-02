// Doggy & Kitty scenes (beta 2): sky, weather, landscape and rooms behind the characters, plus the front layer
// (fog, storm flash, quiet-time curtains). Repainted for the reflective Time 2 panel: dark / saturated large
// areas, light colours only as accents, and every area textured.
// Layout: everything is placed relative to the ground line G (SceneInfo.gy) and to a 200 px "stage" that is
// centred on the round screen (s_ox), so Emery and Gabbro share one composition.
#include "world.h"

#define K C_BLACK
#define WH C_WHITE
// palette (how they read on the Time 2 panel: blues, reds, dark greens, browns stay strong)
#define NAVY HX(0x000055)
#define DBLU HX(0x0000AA)
#define BLU HX(0x0000FF)
#define MBLU HX(0x0055FF)
#define SBLU HX(0x0055AA)
#define CYAN HX(0x00AAFF)
#define LBLU HX(0x55AAFF)
#define TURQ HX(0x00AAAA)
#define TEAL HX(0x005555)
#define DGRN HX(0x005500)
#define GRN HX(0x00AA00)
#define LGRN HX(0x55AA00)
#define MOSS HX(0x55AA55)
#define MAR HX(0x550000)
#define BRN HX(0xAA5500)
#define RED HX(0xFF0000)
#define DRED HX(0xAA0000)
#define ORA HX(0xFF5500)
#define PCH HX(0xFFAA00)
#define YEL HX(0xFFFF00)
#define GRY HX(0x555555)
#define LGRY HX(0xAAAAAA)
#define PUR HX(0x5500AA)
#define OLV HX(0x555500)
#define ICE HX(0xAAAAFF)
#define VIO HX(0x5555FF)
#define PLUM HX(0x550055)

// ---------------------------------------------------------------- fixed-point helpers
static inline int rd(int32_t m) { return rdiv(m, 1000); }                     // milli-px -> px (Math.round)
static inline int32_t pm(int n, int per_mille) { return (int32_t)n * per_mille; }
static inline int rp(int n, int per_mille) { return rd(pm(n, per_mille)); }
static inline int32_t rndm(int i, int n) { return (int32_t)(((int64_t)rnd16(i) * n * 1000) >> 16); }
static inline int rn(int i, int n) { return (int)(((int64_t)rnd16(i) * n) >> 16); }
static inline int32_t sinm(int32_t a, int32_t amp) { return (int32_t)(((int64_t)isin(a) * amp) >> 16); }
static inline int32_t cosm(int32_t a, int32_t amp) { return (int32_t)(((int64_t)icos(a) * amp) >> 16); }
static inline int32_t pmod(int32_t v, int32_t m) { v %= m; return v < 0 ? v + m : v; }

static int32_t s_t;  // animation clock (ms) of the frame being drawn
static inline int sn(int32_t k_milli, int32_t ph, int amp) { return rd(sinm(ang_t(s_t, k_milli) + ph, amp * 1000)); }
static bool s_round, s_dim, s_ink;  // s_dim: night palette (dark room / night outdoors); s_ink: draw all in black (outlines)
static int s_ox, s_top;      // stage x offset; first free y under the HUD
static bool storm_flash(void) { return s_t % 3000 < 250; }
// t * rate (rate in milli-units per second) as milli-units, wrapped to [0, mod)
static int32_t tr(int32_t rate, int32_t mod) { return (int32_t)(((int64_t)s_t * rate / 1000) % mod); }
static int phase_px(int32_t rate, int span) { return (int)(((int64_t)s_t * rate / 1000) % span); }

// ---------------------------------------------------------------- night palette + primitives
static uint8_t cm(uint8_t c) {
  if (s_ink) return K;
  if (!s_dim || !c || c == K) return c;
  int r = (c >> 4) & 3, g = (c >> 2) & 3, b = c & 3;
  if (r <= 1 && g <= 1 && b <= 1) return c;  // already dark: keep, so night keeps its contrast
  r >>= 1; g >>= 1; b = (b + 1) >> 1;
  if (b < 1) b = 1;
  return (uint8_t)(0xC0 | r << 4 | g << 2 | b);
}
static void R(int x, int y, int w, int h, uint8_t c) { g_rect(x, y, w, h, cm(c)); }
static void P(int x, int y, uint8_t c) { g_px(x, y, cm(c)); }
static void L(int x0, int y0, int x1, int y1, uint8_t c) { g_line(x0, y0, x1, y1, cm(c)); }
static void D(int x, int y, int r, uint8_t c) { g_disc(x, y, r, cm(c)); }
static void B(int x, int y, int w, int h, uint8_t f) { R(x, y, w, h, f); g_box(x, y, w, h, 0); }
// ordered dither: n = 2 checker (50 %), n = 4 sparse (25 %), anchored to the screen so patterns tile
static void DT(int x, int y, int w, int h, uint8_t c, int n) {
  c = cm(c);
  for (int j = y; j < y + h; j++)
    for (int i = x + pmod(((j & 1) ? n / 2 : 0) - x, n); i < x + w; i += n) g_px(i, j, c);
}
static inline int X(int sx) { return s_ox + sx; }  // stage x -> screen x
static void Lm(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint8_t c) { L(rd(x0), rd(y0), rd(x1), rd(y1), c); }
static void ring(int32_t cx, int32_t cy, int32_t r_m, int n, int step_mrad, uint8_t c) {
  for (int k = 0; k < n; k++) {
    int32_t a = ang_mrad(k * step_mrad);
    P(rd(cx + cosm(a, r_m)), rd(cy + sinm(a, r_m)), c);
  }
}
static int isq(int32_t v) {
  int32_t r = 0;
  while ((r + 1) * (r + 1) <= v) r++;
  return (int)r;
}
// filled isosceles triangle: apex (x, y), height h, half width at the base hw
static void tri(int x, int y, int h, int hw, uint8_t c, uint8_t edge) {
  for (int r = 0; r <= h; r++) {
    int w = h ? hw * r / h : hw;
    R(x - w, y + r, 2 * w + 1, 1, c);
    if (edge) P(x + w, y + r, edge);
  }
}

// rounded rock with a flat top at y0 (rows above y0 are cut off), shaded right, highlit left; stops at yb
static void boulder(int cx, int y0, int rx, int ry, int yb, uint8_t c, uint8_t hi) {
  int cy = y0 + ry - 4;
  for (int y = y0; y < yb && y <= cy + ry; y++) {
    int dy = y - cy, hw = rx * isq(ry * ry - dy * dy) / ry;
    R(cx - hw, y, 2 * hw + 1, 1, c);
    DT(cx + hw / 3, y, hw - hw / 3, 1, K, 4);
    if (dy < 0) R(cx - hw + 1, y, 2, 1, hi);
    P(cx - hw, y, K); P(cx + hw, y, K);
  }
  R(cx - rx * 7 / 10, y0, rx * 7 / 5, 1, hi);
  L(cx + 3, y0 + 3, cx, y0 + 8, K); L(cx, y0 + 8, cx + 4, y0 + 13, K);
}

// ---------------------------------------------------------------- sky
static uint8_t sk(uint8_t c) {  // the plan's pastel skies, deepened for the panel
  switch (c) {
    case HX(0xAAFFFF): return LBLU;
    case HX(0x55AAFF): return MBLU;
    case HX(0xFFFFAA): return PCH;
    case HX(0xFFAAAA): return HX(0xFF5555);
    case HX(0xFF5555): return HX(0xFF0055);
    case HX(0xFFAA55): return ORA;
    case HX(0x5555AA): return PUR;
    case HX(0xAAAAAA): return HX(0x5555AA);
    case HX(0xAAAAFF): return VIO;
    case HX(0xFFFFFF): return LBLU;
    default: return c;
  }
}
static void sky(int W, int bot, const Plan *p) {
  uint8_t c[3];
  for (int i = 0; i < 3; i++) c[i] = sk(p->sky[i]);
  if (c[0] == c[1] && c[0] == MBLU) c[0] = BLU;
  int top = s_top - 10, b1 = top + (bot - top) / 3, b2 = top + 2 * (bot - top) / 3;
  g_rect(0, 0, W, b1, c[0]);
  g_rect(0, b1, W, b2 - b1, c[1]);
  g_rect(0, b2, W, bot - b2, c[2]);
  for (int k = 0; k < 2; k++) {
    int b = k ? b2 : b1;
    uint8_t up = c[k], lo = c[k + 1];
    if (up == lo) continue;
    for (int d = 1; d <= 4; d++) {
      DT(0, b - d, W, 1, lo, d <= 2 ? 2 : 4);
      DT(0, b + d - 1, W, 1, up, d <= 2 ? 4 : 8);
    }
  }
}

static void cloud(int x, int y, uint8_t c, uint8_t sh) {
  static const int8_t P4[5][3] = {{0, 0, 4}, {6, -3, 6}, {13, -1, 5}, {19, 1, 3}, {8, 1, 5}};
  for (int k = 0; k < 5; k++) D(x + P4[k][0], y + P4[k][1], P4[k][2], c);
  R(x - 3, y + 3, 25, 3, sh);
  DT(x - 2, y + 2, 23, 1, sh, 2);
}

static void sun(int x, int y) {
  int32_t a0 = ang_t(s_t, 150);
  for (int k = 0; k < 12; k++) {
    int32_t a = k * 0x10000 / 12 + a0, r1 = 13000 + (k % 2) * 3000;
    L(x + rd(cosm(a, 10000)), y + rd(sinm(a, 10000)), x + rd(cosm(a, r1)), y + rd(sinm(a, r1)), ORA);
  }
  D(x, y, 8, PCH);
  D(x, y, 6, YEL);
  R(x - 3, y - 4, 3, 2, WH);
}

// the right phase (0..999, 0 = new, 500 = full) against the background colour
static void moon(int x, int y, int ph, uint8_t bg) {
  g_disc(x, y, 6, YEL);
  g_px(x - 2, y - 2, PCH); g_px(x + 1, y + 2, PCH); g_px(x + 2, y - 1, PCH);
  int d = ph - 500; if (d < 0) d = -d;
  int off = rdiv((1000 - 2 * d) * 12, 1000) * (ph < 500 ? -1 : 1);
  if (off > -12 && off < 12) g_disc(x + off, y, 6, bg);
  if (ph < 30 || ph > 970) { g_disc(x, y, 6, bg); ring(x * 1000, y * 1000, 6000, 13, 500, VIO); }
}

static void stars(int W, int bot) {
  int skip = (int)((s_t / 500) % 7);
  for (int k = 0; k < 34; k++) {
    int x = rn(k, W), y = s_top - 6 + rn(k + 3, bot - s_top);
    if (k % 7 == skip) continue;
    g_px(x, y, k % 5 ? WH : YEL);
    if (k % 6 == 0) { g_px(x - 1, y, LBLU); g_px(x + 1, y, LBLU); g_px(x, y - 1, LBLU); g_px(x, y + 1, LBLU); }
  }
}

// sun by day, low sun at dawn/dusk (sinking behind the horizon hz), moon and stars at night
static void celest(int W, int hz, const World *w, const Plan *p) {
  int x = s_round ? 190 : 150, y = s_round ? 118 : 98;
  if (p->phase == PH_NIGHT) {
    stars(W, hz);
    if (p->big_moon) {  // full moon over the roof, clear of the garden tree on both screens
      int mx = s_round ? 170 : 146, my = s_round ? 128 : 104;
      g_disc(mx, my, 16, PCH);
      g_disc(mx, my, 15, YEL);
      static const int8_t CR[4][3] = {{-5, -4, 3}, {4, 3, 2}, {-2, 6, 2}, {6, -6, 1}};
      for (int k = 0; k < 4; k++) g_disc(mx + CR[k][0], my + CR[k][1], CR[k][2], HX(0xAAAA55));
    } else moon(x, y, w->moon_pm, sk(p->sky[0]));
    return;
  }
  if (p->overcast) return;
  if (p->phase == PH_DAWN || p->phase == PH_DUSK) {
    int sx = X(p->phase == PH_DAWN ? 96 : 146);
    D(sx, hz - 3, 11, ORA); D(sx, hz - 3, 8, PCH); D(sx, hz - 3, 5, YEL);
    for (int k = 1; k < 4; k++) DT(sx - 20 - k * 6, hz - 3 - k * 4, 40 + k * 12, 1, PCH, 4);
    return;
  }
  sun(x, y);
}

static void sky_life(int W, int hz, const Plan *p) {  // drifting clouds and birds
  bool wet = p->rain || p->storm || p->snowing;
  uint8_t c = wet ? LGRY : WH, sh = wet ? GRY : LGRY;
  int n = p->overcast ? 4 : 2;
  for (int k = 0; k < n; k++) {
    int x = rd(pmod(tr(2500 + k * 700, (W + 70) * 1000) + k * 83000, (W + 70) * 1000)) - 35;
    int y = s_top + 6 + (k * 13) % (hz - s_top - 20 > 8 ? hz - s_top - 20 : 8);
    cloud(x, y, c, sh);
  }
  if (p->phase == PH_NIGHT || wet) return;
  for (int k = 0; k < 3; k++) {
    int x = rd(pmod(tr(9000, (W + 30) * 1000) + k * 23000, (W + 30) * 1000)) - 15, y = s_top + 14 + k * 5 + sn(3000, k * 9000, 1);
    int f = ((s_t / 250) + k) & 1;
    L(x, y, x + 2, y - 1 - f, K); L(x + 2, y - 1 - f, x + 3, y, K); L(x + 3, y, x + 5, y - 1 - f, K); L(x + 5, y - 1 - f, x + 7, y, K);
  }
}

// ---------------------------------------------------------------- landscape pieces
static void hills(int W, int y0, int amp, int per, int ph, int bot, uint8_t c, uint8_t hi) {
  for (int x = 0; x < W; x++) {
    int y = y0 - rd(sinm((int32_t)((int64_t)x * 65536 / per) + ph, amp * 1000));
    R(x, y, 1, bot - y, c);
    if (hi) P(x, y, hi);
  }
}

static void spruce(int x, int base, int h, uint8_t col, uint8_t hi, bool snow) {
  R(x - 1, base - 3, 3, 4, MAR);
  for (int k = 0; k < 4; k++) {
    int yb = base - 2 - k * h / 5, th = h * 2 / 5, wb = (4 - k) * h / 10 + 2;
    for (int r = 0; r <= th; r++) {
      int hw = wb * r / th, yy = yb - th + r;
      R(x - hw, yy, 2 * hw + 1, 1, col);
      if (hi && hw > 1) P(x + hw, yy, hi);
      if (snow && (r == th || r == th - 1) && hw > 1) { R(x - hw, yy, hw, 1, WH); P(x + hw - 1, yy, ICE); }
    }
    if (snow) P(x, yb - th, WH);
  }
}

static void grass_tex(int x0, int x1, int y0, int y1, uint8_t dk, uint8_t hi, int seed) {
  for (int y = y0 + 2, row = 0; y < y1; y += 3, row++) {
    int step = 5 + (row % 3);
    for (int x = x0 + rn(seed + row, step); x < x1; x += step) {
      int v = (x * 7 + row * 13) % 5;
      if (v == 0) { P(x, y, dk); P(x + 1, y - 1, dk); P(x + 2, y, dk); }
      else if (v == 1) { P(x, y, hi); P(x, y - 1, hi); }
      else if (v == 2) P(x + 1, y, dk);
    }
  }
}

static void flower(int x, int y, uint8_t c) {
  P(x, y - 1, c); P(x - 1, y, c); P(x + 1, y, c); P(x, y + 1, c); P(x, y, YEL); P(x, y + 2, DGRN);
}

static void smoke(int x, int y, bool wind) {
  int32_t lx = 0, ly = 0, a0 = ang_t(s_t, 3000);
  for (int a = 0; a < 30; a++) {
    int32_t r = 1000 + a * 3000 / 30, yy = y * 1000 - a * 24000 / 30;
    int32_t xx = x * 1000 + cosm(ang_mrad(a * 800) + a0, r) + a * (wind ? 18000 : 6000) / 30;
    if (a) Lm(lx, ly, xx, yy, a < 15 ? GRY : LGRY);
    lx = xx; ly = yy;
  }
}

static void window_pane(int x, int y, int w, int h, bool lit, bool snow) {
  R(x - 4, y, 4, h, GRN); R(x + w, y, 4, h, GRN);  // shutters
  for (int j = y + 1; j < y + h; j += 3) { R(x - 3, j, 2, 1, DGRN); R(x + w + 1, j, 2, 1, DGRN); }
  bool dim = s_dim;
  if (lit) s_dim = false;  // a lit window glows at night
  B(x, y, w, h, lit ? YEL : SBLU);
  if (lit) DT(x + 1, y + h / 2, w - 2, h / 2 - 1, PCH, 2);
  else { L(x + 2, y + h - 3, x + w - 3, y + 2, LBLU); L(x + 3, y + h - 3, x + w - 3, y + 3, CYAN); }
  s_dim = dim;
  R(x + w / 2, y, 1, h, BRN); R(x, y + h / 2, w, 1, BRN);
  g_box(x, y, w, h, 0);
  R(x - 2, y + h, w + 4, 3, BRN);  // flower box
  if (snow) R(x - 2, y + h - 1, w + 4, 1, WH);
  else for (int k = 0; k < w; k += 3) { P(x + k, y + h - 1, k % 2 ? RED : PCH); P(x + k + 1, y + h - 2, GRN); }
}

// Čapek's house: white walls with a blue base, red tiled roof (or snow), chimney rising out of the roof slope,
// window with shutters, plank door at ground level. Proportions kept for the acts: wall .55w, roof .5w.
static int s_door_x;
static void house(int x, int base, int w, bool snow, bool lit, int *smx, int *smy) {
  int wh = rp(w, 550), rh = rp(w, 500);
  int top = base - wh, apex = top - rh, cx = x + w / 2, span = w / 2 + 3;
  // chimney first: the roof covers its foot, so it always sits ON the slope
  int ccx = x + rp(w, 680), ct = apex + rh * (ccx - cx) / span - 10, cb = apex + rh * (ccx + 8 - cx) / span + 2;
  R(ccx, ct, 8, cb - ct, DRED);
  for (int y = ct + 2, r = 0; y < cb; y += 3, r++) {
    R(ccx, y, 8, 1, MAR);
    P(ccx + 2 + (r & 1) * 3, y + 1, MAR); P(ccx + 2 + (r & 1) * 3, y + 2, MAR);
  }
  g_rect(ccx, ct, 1, cb - ct, K); g_rect(ccx + 7, ct, 1, cb - ct, K);
  R(ccx - 1, ct - 2, 10, 2, K);
  if (snow) R(ccx - 1, ct - 3, 10, 1, WH);
  // walls
  R(x, top, w, wh, WH);
  for (int k = 0; k < 18; k++) P(x + 2 + rn(k + 200, w - 4), top + 3 + rn(k + 230, wh - 9), LGRY);
  DT(x, top + 1, w, 2, LGRY, 2);
  R(x, base - 6, w, 6, SBLU);
  DT(x, base - 6, w, 6, DBLU, 4);
  R(x, base - 6, w, 1, NAVY);
  g_rect(x, top, 1, wh, K); g_rect(x + w - 1, top, 1, wh, K);
  // roof
  for (int y = 0; y <= rh; y++) {
    int hw = span * y / rh, yy = apex + y, x0 = cx - hw, ww = 2 * hw + 1;
    if (snow) {
      R(x0, yy, ww, 1, WH);
      if (y % 4 == 3) DT(x0 + 1, yy, ww - 2, 1, ICE, 4);
    } else {
      int ph = ((y / 4) & 1) * 2;
      R(x0, yy, ww, 1, y % 4 == 0 ? MAR : DRED);
      if (y % 4 == 1) for (int i = x0 + 1 + pmod(ph - x0, 4); i < x0 + ww - 1; i += 4) R(i, yy, 2, 1, RED);
      if (y % 4 == 3) for (int i = x0 + pmod(ph + 3 - x0, 4); i < x0 + ww; i += 4) P(i, yy, MAR);
    }
  }
  L(cx, apex - 1, cx - span - 1, top, K);
  L(cx, apex - 1, cx + span + 1, top, K);
  R(x - 4, top, w + 8, 2, MAR);
  g_rect(x - 4, top + 2, w + 8, 1, K);
  if (snow) {  // snow lip and icicles
    R(x - 4, top, w + 8, 2, WH);
    for (int k = 0; k < w + 6; k += 4) {
      int l = 2 + (k * 7) % 5;
      L(x - 2 + k, top + 3, x - 2 + k, top + 2 + l, LBLU);
      P(x - 2 + k, top + 3, WH);
    }
  }
  // round attic window
  int ay = apex + rh * 6 / 10;
  bool dim = s_dim;
  if (lit) s_dim = false;
  D(cx, ay, 4, K); D(cx, ay, 3, lit ? YEL : SBLU);
  s_dim = dim;
  R(cx - 3, ay, 7, 1, BRN); R(cx, ay - 3, 1, 7, BRN);
  // window, door, step, climbing rose
  window_pane(x + rp(w, 120) + 3, top + 8, 14, 14, lit, snow);
  int dx = x + rp(w, 600);
  B(dx, base - 23, 13, 23, BRN);
  for (int i = dx + 3; i < dx + 12; i += 3) R(i, base - 22, 1, 21, MAR);
  g_rect(dx + 3, base - 19, 7, 4, lit ? YEL : NAVY);  // little door window
  R(dx + 10, base - 11, 2, 2, PCH);
  R(dx - 2, base - 24, 17, 1, K);
  R(dx - 2, base, 17, 2, GRY); R(dx - 2, base, 17, 1, LGRY);
  if (!snow)
    for (int k = 0; k < 7; k++) {
      int vx = x + w - 6 + (k & 1), vy = base - 6 - k * 4;
      P(vx, vy, DGRN); P(vx - 1, vy - 1, GRN); P(vx + 1, vy - 2, GRN);
      if (k % 2) P(vx - 1, vy - 2, RED);
    }
  s_door_x = dx + 6;
  *smx = ccx + 4; *smy = ct - 3;
}

static void fence(int x0, int x1, int base, bool snow) {
  R(x0, base - 10, x1 - x0, 2, BRN); R(x0, base - 8, x1 - x0, 1, MAR);
  R(x0, base - 5, x1 - x0, 2, BRN); R(x0, base - 3, x1 - x0, 1, MAR);
  for (int x = x0; x < x1; x += 5) {
    R(x, base - 13, 3, 13, BRN);
    R(x, base - 13, 1, 13, PCH);
    R(x + 2, base - 12, 1, 12, MAR);
    P(x + 1, base - 14, BRN); P(x, base - 13, K); P(x + 2, base - 13, K); P(x + 1, base - 15, K);
    if (snow) { R(x, base - 15, 3, 2, WH); P(x + 1, base - 16, WH); }
  }
}

// ---------------------------------------------------------------- toys (1x props: shelf at home, garden)
static void toy_px(int t, int x, int b) {  // x = left, b = bottom row; at most 8 x 10
  switch (t) {
    case TOY_BALL:  // the 4-colour ball the pair play with
      for (int j = -3; j <= 3; j++)
        for (int i = -3; i <= 3; i++)
          if (i * i + j * j <= 10) P(x + 3 + i, b - 3 + j, j < 0 ? (i < 0 ? RED : PCH) : (i < 0 ? MBLU : GRN));
      P(x + 2, b - 5, WH); break;
    case TOY_BUBBLES: L(x + 1, b, x + 3, b - 4, BRN); ring((x + 4) * 1000, (b - 6) * 1000, 2000, 8, 785, CYAN);
      P(x + 6, b - 9, WH); P(x + 1, b - 8, LBLU); P(x + 7, b - 6, LBLU); break;
    case TOY_KITE:
      for (int i = 0; i < 4; i++) { R(x + 4 - i, b - 9 + i, i + 1, 1, RED); R(x + 4, b - 9 + i, i + 1, 1, MBLU); }
      for (int i = 0; i < 3; i++) { R(x + 2 + i, b - 5 + i, 3 - i, 1, MBLU); R(x + 4, b - 5 + i, 3 - i, 1, RED); }
      P(x + 4, b - 2, K); P(x + 3, b - 1, PCH); P(x + 5, b, PCH); break;
    case TOY_SANDBOX: R(x, b - 6, 6, 1, MBLU); R(x + 1, b - 5, 4, 5, BLU); P(x + 2, b - 4, LBLU);
      L(x + 6, b - 8, x + 6, b - 3, BRN); R(x + 5, b - 2, 3, 2, RED); break;
    case TOY_SWING: L(x, b, x + 2, b - 9, BRN); L(x + 7, b, x + 5, b - 9, BRN); R(x + 1, b - 9, 6, 1, BRN);
      R(x + 3, b - 8, 1, 5, GRY); R(x + 5, b - 8, 1, 5, GRY); R(x + 2, b - 3, 4, 1, RED); break;
    case TOY_TRAMPOLINE: R(x, b - 4, 8, 2, NAVY); R(x, b - 4, 8, 1, MBLU); P(x, b - 3, RED); P(x + 7, b - 3, RED);
      R(x + 1, b - 2, 1, 2, K); R(x + 6, b - 2, 1, 2, K); break;
    case TOY_SCOOTER: R(x + 1, b - 2, 6, 1, RED); R(x + 6, b - 9, 1, 7, GRY); R(x + 4, b - 9, 4, 1, K);
      R(x, b - 1, 2, 2, K); R(x + 6, b - 1, 2, 2, K); break;
    case TOY_POOL: D(x + 3, b - 3, 3, RED); P(x + 1, b - 5, WH); P(x + 5, b - 1, WH); P(x + 6, b - 4, WH);
      R(x + 2, b - 4, 3, 2, TEAL); break;
    case TOY_HAMMOCK: R(x, b - 8, 1, 8, BRN); R(x + 7, b - 8, 1, 8, BRN);
      L(x + 1, b - 7, x + 3, b - 4, PCH); L(x + 4, b - 4, x + 6, b - 7, PCH); R(x + 2, b - 4, 4, 1, GRN); break;
    case TOY_BAND: R(x, b - 5, 8, 5, RED); R(x, b - 6, 8, 1, WH);
      for (int i = 0; i < 8; i += 2) P(x + i, b - 3 + (i & 2) / 2, PCH);
      L(x + 1, b - 9, x + 3, b - 7, BRN); L(x + 7, b - 9, x + 5, b - 7, BRN); break;
    case TOY_TREEHOUSE: R(x + 3, b - 4, 2, 4, BRN); D(x + 4, b - 6, 3, GRN); R(x + 2, b - 7, 4, 3, DRED); P(x + 3, b - 6, YEL); break;
    case TOY_TANDEM: R(x, b - 2, 3, 3, LGRY); P(x + 1, b - 1, K); R(x + 5, b - 2, 3, 3, LGRY); P(x + 6, b - 1, K);
      R(x + 1, b - 3, 6, 1, RED); R(x + 2, b - 5, 1, 2, RED); R(x + 4, b - 5, 1, 2, RED); R(x + 1, b - 6, 3, 1, GRY); R(x + 4, b - 6, 2, 1, GRY);
      R(x + 7, b - 7, 1, 4, RED); P(x + 6, b - 7, K); break;
    case TOY_BOAT: R(x, b - 2, 8, 1, BRN); R(x + 1, b - 1, 6, 1, MAR); R(x + 4, b - 9, 1, 7, K);
      for (int i = 0; i < 5; i++) R(x + 5, b - 8 + i, (i + 2) / 2, 1, WH);
      R(x + 1, b - 6, 3, 3, RED); break;
    case TOY_TELESCOPE: L(x, b - 5, x + 6, b - 8, MBLU); L(x, b - 4, x + 6, b - 7, MBLU); P(x + 7, b - 8, PCH);
      L(x + 3, b - 5, x + 1, b, K); L(x + 3, b - 5, x + 5, b, K); break;
    case TOY_BALLOON: D(x + 3, b - 6, 3, RED); R(x + 3, b - 9, 1, 6, PCH); P(x + 1, b - 4, K); P(x + 5, b - 4, K);
      R(x + 2, b - 2, 3, 2, BRN); break;
    case TOY_ROBOT: R(x + 1, b - 8, 6, 4, LGRY); P(x + 2, b - 6, RED); P(x + 5, b - 6, RED); P(x + 4, b - 9, RED);
      R(x + 2, b - 4, 4, 3, GRY); R(x + 2, b - 1, 1, 1, K); R(x + 5, b - 1, 1, 1, K); break;
    default: break;
  }
}
// pass k of an outlined icon: 0..3 the black outline (shifted copies), 4 the icon
static void toy_k(int t, int x, int b, int k) {
  s_ink = k < 4;
  toy_px(t, x + (k == 0) - (k == 1), b + (k == 2) - (k == 3));
  s_ink = false;
}
static void toy(int t, int x, int b) { for (int k = 0; k < 5; k++) toy_k(t, x, b, k); }
static bool toy_shown(const World *w, const Plan *p, int t) {  // owned, and not in play right now
  return has_toy(w, (ToyId)t) && !(p->act == ACT_TOY && (int)p->toy == t) && !(t == TOY_BALL && p->act == ACT_BALL);
}

// ---------------------------------------------------------------- outdoor scenes
static int s_W, s_H;
static int chord_l(int y) {  // first visible x of row y
  if (!s_round) return 0;
  int dy = 2 * y + 1 - s_H;
  return (s_W - isq((int32_t)s_W * s_W - (int32_t)dy * dy) + 1) / 2;
}
// a platform the characters can hop onto; clipped to what is visible at its surface and 50 px above it
static void plat(SceneInfo *si, int x0, int x1, int y) {
  if (si->n_plat >= 6) return;
  int l = chord_l(y) > chord_l(y - 50) ? chord_l(y) : chord_l(y - 50);
  if (x0 < l + 1) x0 = l + 1;
  if (x1 > s_W - 2 - l) x1 = s_W - 2 - l;
  si->plat[si->n_plat].x0 = (int16_t)x0; si->plat[si->n_plat].x1 = (int16_t)x1; si->plat[si->n_plat].y = (int16_t)y;
  si->n_plat++;
}

static void deciduous(int x, int base, int cy, int r, Season s, bool swing) {
  R(x - 2, cy, 5, base - cy, BRN); R(x + 1, cy, 2, base - cy, MAR); R(x - 4, base - 1, 9, 1, MAR);
  L(x, cy + 6, x - r + 3, cy - 2, BRN); L(x, cy + 4, x + r - 4, cy - 4, BRN);
  if (s == SEASON_WINTER) {
    L(x, cy, x - 4, cy - r, BRN); L(x + 1, cy, x + 5, cy - r + 2, BRN); L(x - 2, cy - 5, x - r, cy - 8, BRN);
  } else {
    uint8_t c = s == SEASON_AUTUMN ? BRN : GRN, dk = s == SEASON_AUTUMN ? DRED : DGRN, hi = s == SEASON_AUTUMN ? HX(0xAAAA00) : LGRN;
    static const int8_t C5[5][3] = {{0, -4, 10}, {-8, 2, 8}, {8, 1, 8}, {-3, 6, 7}, {4, -9, 7}};
    for (int k = 0; k < 5; k++) D(x + C5[k][0] * r / 12, cy + C5[k][1] * r / 12, C5[k][2] * r / 12, c);
    DT(x - r, cy - r, 2 * r, 2 * r, dk, 4);
    for (int k = 0; k < 10; k++) P(x - r + 3 + rn(k + 90, 2 * r - 6), cy - r + 3 + rn(k + 95, r), hi);
    for (int k = 0; k < 6; k++) {  // apples, blossom
      int ax = x - r + 4 + rn(k + 70, 2 * r - 8), ay = cy - r / 2 + rn(k + 75, r);
      if (s == SEASON_SUMMER) { R(ax, ay, 2, 2, RED); P(ax, ay, WH); }
      else if (s == SEASON_AUTUMN) { R(ax, ay, 2, 2, ORA); P(ax + 1, ay, YEL); }
      else if (s == SEASON_SPRING) { P(ax, ay, WH); P(ax + 1, ay + 1, HX(0xFF55AA)); }
    }
  }
  if (swing) {
    int sx = x - r + 4, sy = cy + r / 2;
    R(sx, sy, 1, 20, LGRY); R(sx + 9, sy, 1, 20, LGRY); R(sx - 1, sy + 20, 12, 2, RED);
  }
}

static void rain(int W, int H) {
  for (int k = 0; k < 70; k++) {
    int32_t x = rndm(k, W), y = pmod((int32_t)((((int64_t)rnd16(k + 9) * H * 1000) >> 16) + (int64_t)s_t * 90 % (H * 1000)), H * 1000);
    L(rd(x), rd(y), rd(x) - 1, rd(y) + 4, k % 3 ? LBLU : WH);
  }
}

static void snowfall(int W, int H) {
  for (int k = 0; k < 60; k++) {
    int32_t x = pmod(rndm(k, W) + sinm(ang_t(s_t, 1000) + ang_mrad(k * 1000), 3000) + W * 1000, W * 1000);
    int32_t y = pmod((int32_t)((((int64_t)rnd16(k + 30) * H * 1000) >> 16) + (int64_t)s_t * 14 % (H * 1000)), H * 1000);
    g_px(rd(x), rd(y), WH);
    if (k % 3 == 0) { g_px(rd(x) + 1, rd(y), WH); g_px(rd(x), rd(y) + 1, ICE); }
  }
}

static void butterfly(int x, int y, uint8_t c) {
  P(x, y, K); P(x, y + 1, K);
  if (isin(ang_t(s_t, 14000)) > 0) { R(x - 2, y - 1, 2, 2, c); R(x + 1, y - 1, 2, 2, c); P(x - 2, y + 1, c); P(x + 2, y + 1, c); }
  else { P(x - 1, y, c); P(x + 1, y, c); }
}

// the ground line / walkable range at gy
static void stage_info(int W, int H, SceneInfo *si) {
  int G = si->gy;
  if (s_round) {
    int dy = 2 * G + 1 - H, ch = isq((int32_t)W * W - (int32_t)dy * dy);
    si->left = (int16_t)((W - ch) / 2 + 3); si->right = (int16_t)((W + ch) / 2 - 4);
  } else { si->left = 3; si->right = (int16_t)(W - 4); }
}

static void scene_garden(int W, int H, const World *w, const Plan *p, SceneInfo *si) {
  const int G = si->gy, hz = G - 70, hb = G - 12;
  const Season s = p->season;
  sky(W, hz, p);
  if (!p->rain) celest(W, hz, w, p);
  sky_life(W, hz, p);
  // far: blue ridge, village church, spruce row, meadow
  hills(W, hz - 12, 6, 170, 9000, hz + 2, TEAL, SBLU);
  int chx = X(122);
  R(chx, hz - 22, 9, 10, TEAL); tri(chx + 4, hz - 34, 12, 3, TEAL, 0); R(chx + 4, hz - 37, 1, 3, TEAL); P(chx + 4, hz - 19, p->phase == PH_NIGHT ? YEL : SBLU);
  for (int k = 0; k < 14; k++) spruce(k * W / 13 + 3, hz + 1 - (k % 3) * 2, 12 + (k % 4) * 3, DGRN, GRN, s == SEASON_WINTER);
  const uint8_t far = s == SEASON_AUTUMN ? OLV : s == SEASON_WINTER ? TEAL : LGRN;
  const uint8_t near = s == SEASON_WINTER ? DGRN : GRN, tuft = s == SEASON_AUTUMN ? BRN : DGRN, hi = s == SEASON_WINTER ? LGRY : LGRN;
  R(0, hz, W, hb - hz, far);
  DT(0, hz, W, hb - hz, near, 4);
  for (int k = 0; k < 8; k++) {  // patchwork fields on the far slope, bushes, haystacks
    static const uint8_t FCOL[4] = {HX(0x555500), HX(0x00AA00), HX(0x55AA00), HX(0xAA5500)};
    uint8_t c = s == SEASON_WINTER ? (k & 1 ? TEAL : DGRN) : FCOL[(k + (s == SEASON_AUTUMN)) % 4];
    int fx = k * W / 7 - 12 + rn(k + 900, 10);
    R(fx, hz + 1, W / 7 + 14, 11, c);
    for (int y = hz + 2; y < hz + 12; y += 2) R(fx + (y - hz) % 3, y, W / 7 + 10, 1, c == GRN ? DGRN : c == OLV ? BRN : c == BRN ? MAR : GRN);
  }
  R(0, hz + 12, W, 1, DGRN);
  for (int k = 0; k < 9; k++) { int bx = rn(k + 920, W), by = hz + 13; D(bx, by, 3 + k % 2, DGRN); P(bx - 1, by - 2, GRN); P(bx + 1, by - 3, near); }
  if (s == SEASON_SUMMER || s == SEASON_AUTUMN)
    for (int k = 0; k < 2; k++) { int hx = X(140 + k * 22), hy = hz + 24 + k * 3; tri(hx, hy - 9, 9, 6, PCH, BRN); DT(hx - 5, hy - 6, 11, 6, BRN, 4); }
  hills(W, hb - 2, 3, 90, 0, hb + 2, near, 0);
  R(0, hb, W, H - hb, near);
  grass_tex(0, W, hb, H, tuft, hi, 7);
  grass_tex(0, W, hz + 2, hb, near, tuft, 3);
  // vegetable bed at the front left: dark soil rows with cabbages
  int vx = X(122);
  R(vx - 2, G + 4, 50, 1, BRN); R(vx, G + 5, 46, 12, MAR);
  for (int y = G + 6; y < G + 17; y += 3) DT(vx, y, 46, 1, BRN, 2);
  for (int r = 0; r < 2; r++)
    for (int k = 0; k < 6; k++) {
      int cx = vx + 4 + k * 8 + r * 3, cy = G + 8 + r * 5;
      if (s == SEASON_WINTER) { P(cx, cy, LGRY); continue; }
      if (r) { L(cx - 1, cy, cx - 2, cy - 3, GRN); L(cx + 1, cy, cx + 2, cy - 3, GRN); R(cx - 1, cy, 3, 2, ORA); continue; }
      D(cx, cy, 3, DGRN); D(cx, cy, 2, GRN); P(cx, cy - 1, LGRN); P(cx - 1, cy, LGRN);
    }
  // house (the acts use si->house_* for the flag pole, the moonroof kitty and the window)
  int hx = X(6), hw = 76, sx, sy;
  house(hx, hb, hw, false, p->phase == PH_NIGHT || p->phase == PH_DUSK, &sx, &sy);
  smoke(sx, sy, p->windy);
  si->house_x = hx; si->house_w = hw; si->house_base = hb;
  si->door_x = (int16_t)s_door_x;
  // path of stepping stones from the door
  for (int k = 0; k < 5; k++) {
    int px = s_door_x - 3 + k * 4 + (k & 1) * 2, py = hb + 4 + k * 5;
    R(px - 3, py, 8, 3, GRY); R(px - 2, py, 6, 1, LGRY); R(px - 3, py + 3, 8, 1, DGRN);
  }
  for (int k = 0; k < 6; k++) flower(hx + 4 + k * 5, hb + 2, k % 2 ? RED : PCH);  // bed along the wall
  // fence, clothesline to the tree, hedge, bench
  fence(hx + hw + 2, W, hb, false);
  int lx0 = rp(W, 500), lx1 = s_round ? rp(W, 855) : rp(W, 920), ly = rp(H, 540);
  deciduous(lx1, hb, ly - 14, 16, s, toy_shown(w, p, TOY_SWING));
  R(lx0, ly, 2, hb - ly, BRN); R(lx0 - 2, ly, 6, 1, MAR);
  int sw = rd(sinm(ang_t(s_t, 2000), 1000));
  for (int x = lx0; x <= lx1; x++) P(x, ly + rd(sinm((x - lx0) * 32768 / (lx1 - lx0), 4000)), K);
  if (p->act != ACT_HANGING && p->act < ACT_VALBORG) {  // 1.1 holidays: the laundry is in, the line is free for the party
    static const struct { int16_t f; uint8_t w, h; uint8_t col; } IT[5] = {
      {150, 7, 9, HX(0xFF0000)}, {320, 6, 7, HX(0x0055FF)}, {480, 6, 10, HX(0xFFAA00)}, {660, 5, 9, HX(0xFFFFFF)}, {820, 5, 6, HX(0x00AA00)}};
    bool wet = p->rain || p->snowing || p->phase == PH_NIGHT || w->wx == WX_RAIN || w->wx == WX_STORM || w->wx == WX_SNOW;
    for (int k = 0; k < 5; k++) {
      int ix = rd(lx0 * 1000 + (lx1 - lx0) * IT[k].f) + (wet ? 0 : sw), iy = ly + rd(sinm(IT[k].f * 32768 / 1000, 4000));
      if (wet) { R(ix, iy - 1, 2, 3, BRN); continue; }
      B(ix, iy + 1, IT[k].w, IT[k].h, IT[k].col);
      if (k == 0 || k == 2) { R(ix - 1, iy + 1, IT[k].w + 2, 3, IT[k].col); g_rect(ix - 1, iy + 1, IT[k].w + 2, 1, K); }
      R(ix + 1, iy, 1, 2, BRN); R(ix + IT[k].w - 2, iy, 1, 2, BRN);
      DT(ix + 1, iy + 3, IT[k].w - 2, IT[k].h - 3, k == 3 ? LGRY : MAR, 4);
    }
  }
  int hgx = X(84);  // hedge (platform + hiding place)
  R(hgx, hb - 14, 30, 15, GRN);
  R(hgx, hb - 15, 30, 1, K); g_rect(hgx - 1, hb - 14, 1, 15, K); g_rect(hgx + 30, hb - 14, 1, 15, K);
  DT(hgx, hb - 12, 30, 13, DGRN, 2);
  R(hgx, hb - 14, 30, 2, LGRN); DT(hgx, hb - 12, 30, 2, LGRN, 2);
  for (int k = 0; k < 9; k++) P(hgx + 2 + rn(k + 300, 26), hb - 10 + rn(k + 310, 9), LGRN);
  if (s == SEASON_SPRING || s == SEASON_SUMMER) for (int k = 0; k < 5; k++) P(hgx + 3 + k * 6, hb - 12 + (k * 5) % 9, WH);
  int bx = X(116);  // bench
  R(bx + 2, hb - 10, 2, 10, MAR); R(bx + 28, hb - 10, 2, 10, MAR);
  R(bx + 2, hb - 22, 2, 12, MAR); R(bx + 28, hb - 22, 2, 12, MAR);
  B(bx, hb - 22, 32, 3, BRN); B(bx, hb - 18, 32, 3, BRN);
  B(bx - 1, hb - 11, 34, 3, BRN); R(bx, hb - 11, 32, 1, PCH);
  // toys lying around (the world fills up over the days)
  if (toy_shown(w, p, TOY_KITE)) toy(TOY_KITE, hx + hw - 14, hb - 6);
  if (toy_shown(w, p, TOY_BAND)) toy(TOY_BAND, hx + 4, hb);
  if (toy_shown(w, p, TOY_SANDBOX)) toy(TOY_SANDBOX, X(76), G + 10);
  if (toy_shown(w, p, TOY_BALL)) toy(TOY_BALL, X(34), G + 9);
  if (toy_shown(w, p, TOY_POOL)) toy(TOY_POOL, bx + 12, hb - 11);
  if (toy_shown(w, p, TOY_SCOOTER)) toy(TOY_SCOOTER, X(108), hb + 1);
  if (toy_shown(w, p, TOY_TRAMPOLINE)) toy(TOY_TRAMPOLINE, X(98), G + 12);
  if (toy_shown(w, p, TOY_TELESCOPE)) toy(TOY_TELESCOPE, hx + 32, hb - 1);
  // flowers in the meadow, butterflies
  static const uint8_t FC[4] = {HX(0xFF0000), HX(0xFFAA00), HX(0x0055FF), HX(0xFFFFFF)};
  if (s != SEASON_WINTER)
    for (int k = 0; k < 18; k++) {
      int fx = rn(k + 120, W), fy = G + 1 + rn(k + 140, H - G - 4);
      if (fx > vx - 3 && fx < vx + 48 && fy > G + 3 && fy < G + 17) continue;
      if (fx > s_door_x - 8 && fx < s_door_x + 20) continue;
      flower(fx, fy, FC[k % 4]);
    }
  if (p->phase != PH_NIGHT && !p->rain) {
    butterfly(X(100) + sn(700, 0, 60), G - 30 + sn(1900, 0, 6), RED);
    butterfly(X(60) + sn(500, 9000, 30), G - 4 + sn(1700, 3000, 5), PCH);
  }
  if (p->rain) {
    rain(W, H);
    R(X(84), G + 8, 16, 2, SBLU); R(X(86), G + 8, 10, 1, LBLU);
    R(X(150), G + 14, 12, 2, SBLU); R(X(152), G + 14, 7, 1, LBLU);
    if (has_toy(w, TOY_BOAT)) toy(TOY_BOAT, X(88), G + 8);
  }
  if (p->snowing) snowfall(W, H);  // a holiday in the garden while it snows
  plat(si, hgx, hgx + 30, hb - 14);
  plat(si, bx - 1, bx + 33, hb - 11);
  si->hide_x = (int16_t)(hgx + 15);
  si->dx = (int16_t)X(70); si->cx = (int16_t)X(132);
}

static void scene_beach(int W, int H, const World *w, const Plan *p, SceneInfo *si) {
  const int G = si->gy, hz = G - 84, sb = G - 36;
  sky(W, hz, p);
  celest(W, hz, w, p);
  sky_life(W, hz, p);
  // the sea: deep at the horizon, turquoise near the shore, moving wave texture
  int s1 = hz + 12, s2 = hz + 30;
  R(0, hz, W, s1 - hz, DBLU); R(0, s1, W, s2 - s1, SBLU); R(0, s2, W, sb - s2, TURQ);
  DT(0, s1 - 2, W, 2, SBLU, 2); DT(0, s2 - 2, W, 2, TURQ, 2);
  for (int y = hz + 2, r = 0; y < sb - 1; y += 3, r++) {
    uint8_t c = y < s1 ? MBLU : y < s2 ? CYAN : LBLU;
    int off = phase_px(4 + r % 3 * 2, 24), len = 3 + (y - hz) / 10;
    for (int x = -24 + (r * 9) % 24; x < W; x += 24) R(x + off, y, len, 1, c);
    if (y >= s2) for (int x = -24 + (r * 5) % 24; x < W; x += 24) P(x + off + 12, y + 1, WH);
  }
  // island with a lighthouse
  int ix = X(10);
  for (int x = 0; x < 34; x++) { int h = x * (34 - x) / 40; R(ix + x, hz - h, 1, h, TEAL); if (x % 3 == 0) P(ix + x, hz - h, GRN); }
  R(ix + 12, hz - 18, 5, 14, WH); R(ix + 12, hz - 14, 5, 3, RED); R(ix + 12, hz - 8, 5, 3, RED);
  R(ix + 11, hz - 20, 7, 2, K); R(ix + 13, hz - 22, 3, 2, p->phase == PH_NIGHT ? YEL : RED);
  if (p->phase == PH_NIGHT && (s_t / 600) % 2) { R(ix + 17, hz - 21, 12, 1, YEL); }
  // sailing boat
  int bxp = rd(pmod(tr(3000, (W + 40) * 1000), (W + 40) * 1000)) - 20, by = hz + 9 + sn(1500, 0, 1);
  R(bxp, by, 14, 2, BRN); R(bxp + 1, by + 2, 12, 1, MAR); R(bxp + 6, by - 14, 1, 14, K);
  for (int i = 0; i < 12; i++) { R(bxp + 7, by - 13 + i, i / 2 + 1, 1, WH); R(bxp + 5 - i / 3, by - 12 + i, i / 3 + 1, 1, RED); }
  // breaking wave line
  int32_t a0 = ang_t(s_t, 2000);
  for (int x = 0; x < W; x++) {
    int y = sb - 1 + rd(sinm((int32_t)((int64_t)x * 65536 * 1000 / 56549) + a0, 1500));
    P(x, y, WH); P(x, y + 1, (x & 1) ? LBLU : WH); P(x, y + 2, BRN);
  }
  // sand: warm base, dense grain, wet strip
  R(0, sb + 2, W, H - sb, PCH);
  R(0, sb + 2, W, 3, BRN); DT(0, sb + 5, W, 2, BRN, 2);
  DT(0, sb + 7, W, H - sb - 7, BRN, 4);
  for (int k = 0; k < 50; k++) P(rn(k, W), sb + 8 + rn(k + 3, H - sb - 8), k % 3 ? ORA : WH);
  for (int y = sb + 10, r = 0; y < H; y += 5, r++)
    for (int x = (r * 17) % 30; x < W; x += 30) { R(x, y, 5, 1, BRN); P(x - 1, y - 1, BRN); P(x + 5, y - 1, BRN); }
  for (int k = 0; k < 6; k++) { int fx = X(96) + k * 7, fy = sb + 6 + k * 2 + (k & 1); P(fx, fy, MAR); P(fx + 2, fy + 1, MAR); }
  for (int k = 0; k < 5; k++) { int gx = X(4) + k * 5 + (k & 1), gy = H - 6 - (k % 3) * 2; L(gx, gy + 5, gx - 2, gy, GRN); L(gx + 1, gy + 5, gx + 2, gy - 1, LGRN); }
  // pier on the right (platform)
  int px = X(156), py = G - 46;
  for (int k = 0; k < 5; k++) { R(px + 3 + k * 12, py + 3, 3, sb - py, MAR); R(px + 3 + k * 12, py + 3, 1, sb - py, BRN); }
  B(px, py, 60, 4, BRN);
  for (int x = px + 4; x < px + 60; x += 5) R(x, py + 1, 1, 2, MAR);
  R(px, py, 60, 1, PCH);
  R(px + 4, py - 10, 2, 10, MAR); R(px + 4, py - 10, 56, 2, BRN);
  for (int k = 1; k < 5; k++) R(px + 4 + k * 12, py - 8, 1, 8, MAR);
  // rocks (platform + hiding place) with seaweed and a crab
  int rx = X(12);
  boulder(rx + 30, G - 12, 14, 12, G + 3, GRY, LGRY);
  boulder(rx + 20, G - 22, 22, 18, G + 3, GRY, LGRY);
  for (int k = 0; k < 6; k++) L(rx + 4 + k * 6, G + 2, rx + 3 + k * 6, G - 3 - (k % 3), DGRN);
  int crx = X(60) + sn(600, 0, 10);
  R(crx, G + 6, 6, 3, RED); P(crx - 1, G + 5, RED); P(crx + 6, G + 5, RED); P(crx + 1, G + 5, K); P(crx + 4, G + 5, K);
  P(crx - 1, G + 9, DRED); P(crx + 6, G + 9, DRED);
  // umbrella and towel
  int ux = X(78), ub = G - 2;
  R(ux, ub - 34, 1, 34, K);
  for (int y = 0; y < 9; y++) {
    int hw = rdiv(17 * y, 9) + 2;
    for (int xx = -hw; xx <= hw; xx++) P(ux + xx, ub - 42 + y, (((xx + 25) / 5) % 2) ? RED : PCH);
    P(ux - hw - 1, ub - 42 + y, K); P(ux + hw + 1, ub - 42 + y, K);
  }
  R(ux - 19, ub - 33, 39, 1, K);
  for (int k = 0; k < 32; k++) R(X(84) + k, G - 4, 1, 5, ((k / 4) % 2) ? MBLU : RED);
  R(X(84), G + 1, 32, 1, K); DT(X(84), G - 4, 32, 5, NAVY, 8);
  // sand castle (platform), bucket and spade
  int cx = X(120), ct = G - 16;
  R(cx, ct, 32, 18, ORA); DT(cx, ct, 32, 18, BRN, 4);
  R(cx - 2, ct - 8, 9, 26, ORA); R(cx + 25, ct - 8, 9, 26, ORA);
  for (int k = 0; k < 3; k++) { R(cx - 2 + k * 3, ct - 10, 2, 2, ORA); R(cx + 25 + k * 3, ct - 10, 2, 2, ORA); }
  R(cx + 12, ct + 8, 8, 10, MAR); D(cx + 15, ct + 8, 4, MAR);
  R(cx + 1, ct - 4, 3, 3, MAR); R(cx + 28, ct - 4, 3, 3, MAR);
  R(cx, ct, 32, 1, PCH); R(cx + 2, ct - 18, 1, 8, K); R(cx + 3, ct - 18, 5, 3, RED);
  toy(TOY_SANDBOX, X(156) + 4, G + 4);
  {  // rowing boat pulled up on the sand
    int ox = X(140), oy = G + 7;
    for (int r = 0; r < 6; r++) R(ox + r, oy + r, 34 - 2 * r, 1, r < 2 ? RED : BRN);
    R(ox + 3, oy + 3, 28, 1, MAR); g_rect(ox, oy - 1, 34, 1, K);
    L(ox + 20, oy - 1, ox + 30, oy - 5, PCH); P(ox + 6, oy + 2, WH);
  }
  D(X(42), G + 10, 5, K);  // beach ball: red, white and blue segments
  for (int j = -4; j <= 4; j++)
    for (int i = -4; i <= 4; i++)
      if (i * i + j * j <= 17) P(X(42) + i, G + 10 + j, i < -1 ? RED : i > 1 ? MBLU : WH);
  P(X(40), G + 7, WH);
  for (int k = 0; k < 6; k++) {  // shells and starfish
    int sx = X(20) + rn(k + 400, 160), sy = G + 4 + rn(k + 410, 12);
    if (k % 2) { P(sx, sy, ORA); P(sx - 1, sy + 1, ORA); P(sx + 1, sy + 1, ORA); P(sx - 1, sy - 1, ORA); P(sx + 1, sy - 1, ORA); }
    else { R(sx, sy, 3, 2, WH); P(sx + 1, sy, LGRY); }
  }
  plat(si, rx + 4, rx + 36, G - 22);
  plat(si, cx, cx + 32, ct);
  plat(si, px, px + 44, py);
  si->hide_x = (int16_t)(rx + 20);
  si->dx = (int16_t)X(64); si->cx = (int16_t)X(104);
  si->surf_y = (int16_t)((hz + sb + 1) / 2 + 6); si->sea_top = hz; si->sea_bot = sb;
}

static void scene_winter(int W, int H, const World *w, const Plan *p, SceneInfo *si) {
  const int G = si->gy, hz = G - 70, hb = G - 12;
  sky(W, hz, p);
  if (!p->snowing) celest(W, hz, w, p);
  sky_life(W, hz, p);
  hills(W, hz - 10, 6, 150, 20000, hz + 4, VIO, ICE);
  for (int k = 0; k < 12; k++) spruce(k * W / 11 + 6, hz + 2 - (k % 2) * 3, 16 + (k % 3) * 4, DGRN, TEAL, true);
  hills(W, hz + 2, 3, 70, 0, H, WH, 0);
  for (int b = 0; b < 6; b++) {  // drifts: blue shadow under each crest
    int yb = hz + 8 + b * (H - hz - 8) / 6;
    for (int x = 0; x < W; x++) {
      int y = yb + rd(sinm((int32_t)x * 65536 / (50 + b * 13) + b * 11000, 2000));
      P(x, y, VIO); if ((x + b) % 2) P(x, y + 1, ICE); if ((x + b) % 4 == 0) P(x, y + 2, ICE);
    }
  }
  int hx = X(6), hw = 76, sx, sy;
  house(hx, hb, hw, true, true, &sx, &sy);
  smoke(sx, sy, p->windy);
  si->house_x = hx; si->house_w = hw; si->house_base = hb;
  si->door_x = (int16_t)s_door_x;
  for (int k = 0; k < 3; k++) spruce(X(104 + k * 30), hb - 8 - (k & 1) * 3, 26 + (k & 1) * 6, DGRN, GRN, true);
  fence(hx + hw + 2, X(150), hb, true);
  deciduous(X(190), hb, hb - 46, 14, SEASON_WINTER, false);
  for (int k = 0; k < 3; k++) { int bx = X(184) + k * 7, by = hb - 52 + k * 5; R(bx - 5, by, 6, 1, WH); }
  // woodpile under snow (platform + hiding place)
  int wx = X(86);
  for (int r = 0; r < 3; r++)
    for (int k = 0; k < 5 - (r == 2); k++) {
      int lx = wx + 2 + k * 6 + r * 3, ly = hb - 4 - r * 6;
      D(lx, ly, 3, BRN); D(lx, ly, 1, PCH); P(lx, ly, MAR);
    }
  R(wx, hb - 18, 32, 3, WH); R(wx + 2, hb - 19, 28, 1, WH); DT(wx, hb - 16, 32, 1, ICE, 2);
  for (int k = 0; k < 6; k++) L(wx + 3 + k * 5, hb - 15, wx + 3 + k * 5, hb - 13 + (k % 2), LBLU);
  // snowy bench
  int bx = X(122);
  R(bx + 2, hb - 10, 2, 10, MAR); R(bx + 26, hb - 10, 2, 10, MAR);
  R(bx + 2, hb - 22, 2, 12, MAR); R(bx + 26, hb - 22, 2, 12, MAR);
  B(bx, hb - 20, 30, 3, BRN); B(bx - 1, hb - 11, 32, 3, BRN);
  R(bx - 1, hb - 13, 32, 2, WH); R(bx, hb - 22, 30, 2, WH);
  // bullfinches on the fence
  for (int b = 0; b < 3; b++) {
    int fx = hx + hw + 12 + b * 17, fy = hb - 18 + (b & 1);
    R(fx, fy, 4, 3, RED); R(fx, fy - 1, 3, 1, K); P(fx + 3, fy - 1, GRY); P(fx - 1, fy + 1, K);
  }
  for (int k = 0; k < 2; k++) {
    int ux = X(160 + k * 14), uy = hb - 4 + k * 2;
    D(ux, uy, 6, DGRN); DT(ux - 5, uy - 3, 11, 8, GRN, 4); D(ux - 1, uy - 4, 4, WH); R(ux - 5, uy - 1, 4, 1, WH); P(ux + 3, uy - 2, RED);
  }
  // frozen pond, footprints, sled, snowballs
  int pcx = X(134), pcy = G + 7;
  for (int r = -5; r <= 5; r++) {
    int hw = 36 * isq(36 - r * r) / 6;
    R(pcx - hw, pcy + r, 2 * hw, 1, r < -3 ? VIO : SBLU);
  }
  DT(pcx - 30, pcy - 3, 60, 7, LBLU, 4);
  for (int k = 0; k < 4; k++) L(pcx - 24 + k * 14, pcy - 2 + (k & 1) * 2, pcx - 16 + k * 14, pcy - 3 + (k & 1) * 2, WH);
  for (int k = 0; k < 10; k++) { int fx = X(30) + k * 9, fy = G - 2 + (k % 2) * 3; R(fx, fy, 3, 2, VIO); P(fx + 1, fy, ICE); }
  int lx = X(30);
  L(lx - 2, G + 12, lx + 20, G + 12, K); L(lx + 20, G + 12, lx + 22, G + 9, K);
  B(lx, G + 6, 20, 4, RED); R(lx + 1, G + 6, 18, 1, ORA);
  L(lx, G + 7, lx - 6, G + 2, K);
  static const int8_t SB[3][2] = {{0, 0}, {6, 0}, {3, -4}};
  for (int k = 0; k < 3; k++) { D(X(176) + SB[k][0], G + 2 + SB[k][1], 2, WH); P(X(177) + SB[k][0], G + 3 + SB[k][1], ICE); }
  if (p->snowing) snowfall(W, H);
  plat(si, wx, wx + 32, hb - 18);
  plat(si, bx - 1, bx + 31, hb - 13);
  si->hide_x = (int16_t)(wx + 16);
  si->dx = (int16_t)X(70); si->cx = (int16_t)X(150);
}

static void scene_forest(int W, int H, const World *w, const Plan *p, SceneInfo *si) {
  const int G = si->gy, hz = G - 84, fl = G - 36;
  const Season s = p->season;
  const bool snow = s == SEASON_WINTER;
  sky(W, hz, p);
  celest(W, hz, w, p);
  sky_life(W, hz, p);
  hills(W, hz - 8, 5, 130, 30000, hz + 4, SBLU, 0);
  for (int k = 0; k < 16; k++) spruce(k * W / 15, hz + 4 - (k % 3) * 3, 18 + (k % 4) * 4, TEAL, 0, snow);
  R(0, hz + 4, W, fl - hz, TEAL);
  for (int k = 0; k < 11; k++) {
    int x = k * W / 10 + rn(k + 600, 12) - 6;
    spruce(x, fl + 4, 34 + rn(k + 610, 16), DGRN, GRN, snow);
  }
  // forest floor: moss, a winding path, leaves
  R(0, fl, W, H - fl, DGRN);
  DT(0, fl, W, H - fl, GRN, 4);
  grass_tex(0, W, fl, H, TEAL, LGRN, 11);
  for (int y = fl; y < H; y++) {
    int wv = 8 + (y - fl) * 6 / 5, x = X(100) - wv / 2 + rd(sinm((int32_t)y * 1100, 7000));
    R(x, y, wv, 1, BRN);
    P(x - 1, y, MAR); P(x + wv, y, MAR);
    if (y % 3 == 0) P(x + rn(y, wv), y, PCH);
    if (y % 4 == 1) P(x + rn(y + 50, wv), y, MAR);
  }
  if (snow) DT(0, fl, W, H - fl, WH, 4);
  if (s == SEASON_AUTUMN) for (int k = 0; k < 40; k++) P(rn(k + 700, W), fl + rn(k + 720, H - fl), k % 2 ? ORA : PCH);
  // big framing trunks on both sides
  for (int sd = 0; sd < 2; sd++) {
    int tx = sd ? X(194) : X(-4);
    R(tx, hz - 30, 12, fl + 6 - hz + 30, MAR);
    R(tx + 2, hz - 30, 3, fl + 6 - hz + 30, BRN);
    for (int y = hz - 26; y < fl; y += 7) { P(tx + 6, y, K); P(tx + 8, y + 3, K); P(tx + 5, y + 4, BRN); }
  }
  // stream on the right with stones
  for (int y = fl + 2; y < H; y++) {
    int x = X(168) + (y - fl) / 3 + rd(sinm((int32_t)y * 2000, 2000));
    R(x, y, 14 + (y - fl) / 6, 1, SBLU);
    if ((y + phase_px(20, 8)) % 8 == 0) R(x + 3 + (y & 3), y, 3, 1, WH);
    else if (y % 3 == 0) P(x + 6 + (y % 5), y, LBLU);
  }
  // fallen log (platform)
  int lx = X(14), ly = G - 14;
  B(lx, ly, 42, 10, BRN);
  for (int x = lx + 3; x < lx + 40; x += 5) { R(x, ly + 2, 3, 1, MAR); P(x + 1, ly + 6, MAR); }
  D(lx + 42, ly + 5, 5, PCH); ring((lx + 42) * 1000, (ly + 5) * 1000, 3000, 10, 628, BRN); g_disc(lx + 42, ly + 5, 1, cm(MAR));
  R(lx, ly, 42, 1, snow ? WH : MOSS); DT(lx + 2, ly + 1, 30, 1, GRN, 2); R(lx + 1, ly + 8, 40, 1, MAR);
  R(lx + 30, ly - 3, 3, 3, WH); R(lx + 28, ly - 5, 7, 2, RED); P(lx + 30, ly - 5, WH);
  // big mossy rock (platform)
  int rx = X(126);
  boulder(rx + 16, G - 20, 21, 16, G + 2, GRY, LGRY);
  R(rx + 2, G - 20, 28, 2, snow ? WH : GRN); DT(rx + 1, G - 18, 22, 3, snow ? WH : MOSS, 2);
  // fern bush (hiding place)
  int fx = X(80);
  for (int k = 0; k < 7; k++) {
    int32_t a = ang_mrad(-2900 + k * 420);
    int ex = fx + rd(cosm(a, 18000)), ey = G - 4 + rd(sinm(a, 22000));
    L(fx, G - 2, ex, ey, GRN);
    for (int j = 1; j < 5; j++) { int qx = fx + (ex - fx) * j / 5, qy = G - 2 + (ey - G + 2) * j / 5; P(qx - 1, qy - 1, LGRN); P(qx + 1, qy - 1, DGRN); }
  }
  // mushrooms, berries, flowers
  static const int16_t MU[4][2] = {{66, 6}, {112, 10}, {160, 2}, {40, -6}};
  for (int m = 0; m < 4; m++) {
    int mx = X(MU[m][0]), my = G + MU[m][1];
    R(mx - 1, my - 3, 3, 4, WH);
    if (m % 2 == 0) { R(mx - 3, my - 5, 7, 2, RED); R(mx - 2, my - 6, 5, 1, RED); P(mx - 2, my - 5, WH); P(mx + 1, my - 6, WH); P(mx + 2, my - 5, WH); }
    else { R(mx - 3, my - 5, 7, 2, BRN); R(mx - 2, my - 6, 5, 1, BRN); P(mx - 1, my - 6, PCH); }
  }
  for (int k = 0; k < 8; k++) {
    int bx = X(20) + rn(k + 800, 150), by = fl + 6 + rn(k + 810, H - fl - 10);
    if (bx > X(90) && bx < X(120)) continue;
    if (k % 2) { P(bx, by, RED); P(bx + 1, by + 1, RED); P(bx - 1, by + 1, DRED); P(bx, by - 1, GRN); }
    else flower(bx, by, k % 4 ? WH : MBLU);
  }
  if (p->phase != PH_NIGHT) butterfly(X(110) + sn(600, 0, 40), fl - 6 + sn(1500, 0, 6), MBLU);
  if (p->rain) rain(W, H);
  plat(si, lx, lx + 42, ly);
  plat(si, rx, rx + 32, G - 20);
  si->hide_x = (int16_t)fx;
  si->dx = (int16_t)X(82); si->cx = (int16_t)X(128);
}

// ---------------------------------------------------------------- home
// window geometry (also used by the front layer)
static void home_window(int G, int *wx, int *wy) { *wx = X(44); *wy = G - 108; }
#define HWW 36
#define HWH 36

static void home_view(int wx, int wy, const World *w, const Plan *p, bool night) {
  const int iw = HWW - 4, ih = HWH - 4, ix = wx + 2, iy = wy + 2;
  const bool wN = night || p->phase == PH_NIGHT, wD = !wN && (p->phase == PH_DUSK || p->phase == PH_DAWN);
  const bool wG = !wN && (w->wx == WX_RAIN || w->wx == WX_SNOW || w->wx == WX_CLOUD);
  bool dim = s_dim;
  s_dim = false;  // the view outside stays bright (moonlight)
  uint8_t bg = wN ? NAVY : wD ? ORA : wG ? HX(0x5555AA) : CYAN;
  g_rect(ix, iy, iw, ih, bg);
  if (wD) { g_rect(ix, iy, iw, 8, PUR); DT(ix, iy + 8, iw, 3, PUR, 2); }
  if (wN) {
    moon(ix + 22, iy + 9, w->moon_pm, NAVY);
    for (int k = 0; k < 7; k++) g_px(ix + 2 + rn(k, iw - 4), iy + 2 + rn(k + 2, 16), WH);
  } else if (wD) { g_disc(ix + 16, iy + ih - 8, 6, PCH); g_disc(ix + 16, iy + ih - 8, 4, YEL); }
  else if (!wG) { g_disc(ix + 24, iy + 7, 4, YEL); cloud(ix + 2, iy + 12, WH, LGRY); }
  else cloud(ix + 4, iy + 8, LGRY, GRY);
  // the garden outside: hill, a spruce and the fence
  for (int x = 0; x < iw; x++) g_rect(ix + x, iy + ih - 7 - (x * (iw - x)) / 90, 1, 8 + (x * (iw - x)) / 90, w->wx == WX_SNOW ? (wN ? ICE : WH) : wN ? TEAL : GRN);
  spruce(ix + 6, iy + ih - 6, 14, wN ? TEAL : DGRN, 0, w->wx == WX_SNOW || p->season == SEASON_WINTER);
  if (w->wx == WX_SNOW || w->wx == WX_RAIN) {
    const bool sn_ = w->wx == WX_SNOW;
    for (int k = 0; k < 12; k++)
      g_px(ix + rn(k, iw), iy + rd(pmod(rndm(k + 4, ih) + tr(sn_ ? 6000 : 40000, ih * 1000), ih * 1000)), sn_ ? WH : LBLU);
  }
  if (p->storm) {  // storm in the window: dark, driving rain, lightning (the flash itself is in scene_front)
    g_rect(ix, iy, iw, ih, wN ? NAVY : GRY);
    for (int k = 0; k < 26; k++)
      g_px(ix + rn(k, iw), iy + rd(pmod(rndm(k + 5, ih) + tr(60000, ih * 1000), ih * 1000)), LBLU);
    if (storm_flash()) {
      g_line(ix + 20, iy, ix + 14, iy + 12, YEL);
      g_line(ix + 14, iy + 12, ix + 19, iy + 13, YEL);
      g_line(ix + 19, iy + 13, ix + 12, iy + ih - 1, YEL);
    }
  }
  s_dim = dim;
}

static void bed(int x, int G, uint8_t blanket, uint8_t check) {  // 68 wide; mattress top at G - 11
  R(x, G - 26, 5, 28, BRN); D(x + 2, G - 26, 3, BRN); R(x + 1, G - 26, 1, 26, PCH);  // head board
  R(x + 64, G - 18, 4, 20, BRN); R(x + 65, G - 18, 1, 18, PCH);                      // foot board
  B(x + 4, G - 6, 61, 6, BRN);
  R(x + 5, G - 11, 59, 5, WH);
  R(x + 6, G - 15, 12, 5, WH); g_box(x + 6, G - 15, 12, 5, 0);  // pillow
  R(x + 20, G - 12, 44, 7, blanket);
  for (int i = x + 22; i < x + 64; i += 6) R(i, G - 12, 2, 7, check);
  R(x + 20, G - 9, 44, 1, check);
  R(x + 20, G - 12, 44, 1, K);
}

static void scene_home(int W, int H, const World *w, const Plan *p, SceneInfo *si) {
  const bool night = p->night_home, eve = (p->evening || p->phase == PH_NIGHT || p->phase == PH_DUSK) && !night;
  const int G = si->gy, F = G - 18;
  s_dim = night;
  // wallpaper: deep blue with stripes and a little folk flower motif
  R(0, 0, W, F - 30, DBLU);
  for (int x = s_ox % 12; x < W; x += 12) R(x, 0, 1, F - 30, NAVY);
  for (int ty = 0, r = 0; ty < F - 36; ty += 12, r++)
    for (int tx = s_ox % 12 + ((r & 1) ? 6 : 0); tx < W; tx += 12) {
      int cx = tx + 3, cy = ty + 6;
      P(cx, cy - 1, RED); P(cx - 1, cy, RED); P(cx + 1, cy, RED); P(cx, cy, PCH); P(cx, cy + 1, DRED);
      P(cx - 2, cy + 2, GRN); P(cx + 2, cy + 2, GRN);
      P(cx + 6, cy - 6, MBLU); P(cx + 6, cy + 6, MBLU);
    }
  // wainscot of painted boards, dado rail, skirting
  R(0, F - 30, W, 30, TEAL);
  for (int x = s_ox % 8; x < W; x += 8) { R(x, F - 28, 1, 26, NAVY); R(x + 1, F - 28, 1, 26, SBLU); }
  R(0, F - 31, W, 3, BRN); R(0, F - 31, W, 1, PCH); R(0, F - 28, W, 1, K);
  R(0, F - 3, W, 3, MAR); R(0, F, W, 1, K);
  // floorboards
  R(0, F + 1, W, H - F, BRN);
  for (int y = F + 1, r = 0; y < H; y += 6, r++) {
    R(0, y + 5, W, 1, MAR);
    for (int x = pmod(r * 37 + s_ox, 56); x < W; x += 56) R(x, y, 1, 5, MAR);
    for (int k = 0; k < 6; k++) { int gx = rn(r * 7 + k, W); R(gx, y + 1 + (k % 3), 4 + k % 3, 1, k % 2 ? PCH : MAR); }
  }
  // mouse hole
  R(X(92), F - 6, 5, 6, K); P(X(91), F - 4, K); P(X(97), F - 4, K);
  // gabbro wings: rubber plant (left), coat hooks with scarf and hat (right)
  {
    int px = X(-16);
    B(px - 6, F - 12, 13, 13, ORA); R(px - 5, F - 11, 11, 2, DRED);
    R(px, F - 54, 1, 42, DGRN);
    for (int k = 0; k < 7; k++) {
      int lx = px + ((k & 1) ? 2 : -9), ly = F - 52 + k * 6;
      R(lx, ly, 8, 4, GRN); R(lx + 1, ly + 1, 6, 1, LGRN); P(lx + ((k & 1) ? 7 : 0), ly + 3, DGRN);
    }
    int hx = X(204);
    R(hx, G - 104, 22, 3, BRN); P(hx + 4, G - 101, K); P(hx + 15, G - 101, K);
    R(hx + 2, G - 100, 5, 30, RED); for (int y = G - 98; y < G - 70; y += 4) R(hx + 2, y, 5, 1, PCH);
    R(hx + 11, G - 99, 10, 5, GRN); R(hx + 9, G - 94, 14, 2, DGRN);
  }
  // window with curtains, sill and plants; jar shelf above
  int wx, wy;
  home_window(G, &wx, &wy);
  B(wx - 1, wy - 1, HWW + 2, HWH + 2, BRN);
  home_view(wx + 1, wy + 1, w, p, night);
  R(wx + HWW / 2, wy, 2, HWH, BRN); R(wx, wy + HWH / 2, HWW, 2, BRN);
  for (int sd = 0; sd < 2; sd++) {
    int cx = sd ? wx + HWW - 1 : wx - 6;
    R(cx, wy - 4, 7, HWH + 10, RED);
    for (int y = wy - 2; y < wy + HWH + 6; y += 2) { P(cx + 2, y, DRED); P(cx + 5, y + 1, DRED); }
    for (int y = wy; y < wy + HWH + 4; y += 6) P(cx + 3, y, WH);
    R(cx, wy + 22, 7, 2, PCH);
  }
  R(wx - 6, wy - 6, HWW + 12, 4, DRED);
  for (int x = wx - 6; x < wx + HWW + 6; x += 4) P(x + 2, wy - 2, DRED);
  B(wx - 4, wy + HWH, HWW + 8, 3, BRN); R(wx - 3, wy + HWH, HWW + 6, 1, PCH);
  B(wx + 4, wy + HWH - 6, 7, 6, ORA);  // geranium
  for (int k = 0; k < 4; k++) { P(wx + 5 + k, wy + HWH - 9 - (k & 1), GRN); P(wx + 4 + k * 2, wy + HWH - 11 - (k % 3), RED); }
  P(wx + 7, wy + HWH - 13, RED); P(wx + 8, wy + HWH - 12, HX(0xFF55AA));
  B(wx + 26, wy + HWH - 5, 6, 5, ORA); R(wx + 28, wy + HWH - 11, 3, 6, GRN); P(wx + 27, wy + HWH - 9, GRN); P(wx + 29, wy + HWH - 12, RED);
  int jy = G - 114;
  R(wx - 6, jy, 50, 2, BRN); R(wx - 6, jy + 2, 50, 1, K); P(wx - 2, jy + 3, K); P(wx + 38, jy + 3, K);
  static const uint8_t JC[5] = {HX(0xFF0000), HX(0xFFAA00), HX(0x00AA00), HX(0xAA0000), HX(0x0055FF)};
  for (int k = 0; k < 5; k++) {
    int jx = wx - 4 + k * 10;
    B(jx, jy - 7, 7, 7, LBLU); R(jx + 1, jy - 4, 5, 3, JC[k]); R(jx, jy - 8, 7, 2, k % 2 ? DRED : WH);
  }
  // dresser (kredenc): plate rack, counter (platform), cupboards; oil lamp on top
  int dx = X(2), dt = G - 100;
  B(dx - 2, dt, 40, 4, BRN); R(dx - 1, dt + 1, 38, 1, PCH);
  B(dx, dt + 3, 36, G - 64 - dt - 3, MAR);
  R(dx + 1, dt + 20, 34, 2, BRN);
  for (int k = 0; k < 3; k++) {
    int px = dx + 7 + k * 11, py = dt + 12;
    D(px, py, 5, WH); ring(px * 1000, py * 1000, 4000, 16, 400, MBLU); P(px, py, MBLU); R(px - 1, py + 5, 3, 3, K);
  }
  for (int k = 0; k < 5; k++) {  // cups and a jug on the lower rack
    int cx = dx + 3 + k * 7;
    if (k == 2) { B(cx - 1, dt + 23, 7, 11, MBLU); R(cx, dt + 26, 5, 1, WH); continue; }
    B(cx, dt + 29, 5, 5, k % 2 ? RED : PCH); P(cx + 5, dt + 31, K);
  }
  int ctr = G - 64;
  B(dx - 2, ctr, 40, 3, BRN); R(dx - 1, ctr, 38, 1, PCH);
  B(dx, ctr + 3, 36, F + 3 - ctr - 3, BRN);
  B(dx + 2, ctr + 5, 15, 6, BRN); B(dx + 19, ctr + 5, 15, 6, BRN);
  P(dx + 9, ctr + 7, PCH); P(dx + 26, ctr + 7, PCH);
  B(dx + 3, ctr + 14, 13, F - ctr - 16, MAR); B(dx + 20, ctr + 14, 13, F - ctr - 16, MAR);
  for (int k = 0; k < 2; k++) { int ox = dx + 9 + k * 17, oy = ctr + 14 + (F - ctr - 16) / 2; P(ox, oy - 2, PCH); P(ox - 2, oy, PCH); P(ox + 2, oy, PCH); P(ox, oy + 2, PCH); P(ox, oy, RED); }
  R(dx + 15, ctr + 26, 2, 2, PCH); R(dx + 19, ctr + 26, 2, 2, PCH);
  {  // a Swedish Dala horse (dalahast) on the dresser: red, outlined, folk-painted saddle and harness
    static const uint16_t DH[11] = {0x008, 0x01C, 0x01E, 0x01F, 0x7FC, 0xFFC, 0xFF8, 0x7F8, 0x738, 0x738, 0x738};
    int hx = dx + 4, hy = dt - 12;
    for (int pass = 0; pass < 5; pass++) {
      static const int8_t O[5][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {0, 0}};
      for (int j = 0; j < 11; j++) for (int i = 0; i < 12; i++) if (DH[j] & (0x800 >> i)) P(hx + i + O[pass][0], hy + j + O[pass][1], pass < 4 ? K : RED);
    }
    P(hx + 9, hy + 2, K); R(hx + 3, hy + 4, 4, 1, GRN); P(hx + 4, hy + 5, YEL); P(hx + 5, hy + 6, WH); P(hx + 6, hy + 5, MBLU); P(hx + 3, hy + 6, WH);
    R(hx + 8, hy + 3, 1, 2, YEL); P(hx + 7, hy + 1, MBLU);
  }
  int lx = dx + 24, lt = dt - 14;  // oil lamp
  R(lx, dt - 3, 9, 3, PCH); R(lx + 2, dt - 7, 5, 4, eve ? YEL : RED);
  R(lx + 3, lt, 3, 7, eve ? YEL : LGRY); g_box(lx + 2, lt, 5, 8, 0);
  if (eve) {
    s_dim = false;
    for (int k = 0; k < 8; k++) {  // a soft star of light around the lamp
      int32_t a = k * 0x2000 + 0x1000;
      for (int r = 7; r < 13 + (k & 1) * 4; r += 2) g_px(lx + 4 + rd(cosm(a, r * 1000)), lt + 3 + rd(sinm(a, r * 1000)), r < 10 ? YEL : PCH);
    }
    for (int dy = -5; dy <= 5; dy++) { int hw = isq(25 - dy * dy); DT(lx + 4 - hw, lt + 3 + dy, 2 * hw + 1, 1, YEL, 2); }
    g_px(lx + 4, lt + 2, WH);
  }
  // toy shelf: two tiers of 8, unlocked toys appear here
  int tx = X(94), ty = G - 92;
  R(tx, ty - 12, 66, 44, MAR);
  DT(tx, ty - 12, 66, 44, PLUM, 4);
  B(tx - 2, ty - 14, 70, 3, BRN);
  B(tx - 2, ty, 70, 3, BRN); R(tx - 1, ty, 68, 1, PCH);
  B(tx - 2, ty + 22, 70, 3, BRN); R(tx - 1, ty + 22, 68, 1, PCH);
  for (int k = 0; k < 2; k++) { L(tx + 4, ty + 3 + k * 22, tx + 8, ty + 7 + k * 22, K); L(tx + 62, ty + 3 + k * 22, tx + 58, ty + 7 + k * 22, K); }
  for (int k = 0; k < 5; k++)  // all outlines first, so neighbours never cut each other
    for (int t = 0; t < 16; t++)
      if (has_toy(w, (ToyId)t)) toy_k(t, tx + 1 + (t % 8) * 8, ty + (t / 8) * 22 - 1, k);
  // small framed picture and the pendulum clock right of the stove pipe
  B(X(162), G - 114, 13, 16, PCH);
  R(X(164), G - 112, 9, 6, CYAN); R(X(164), G - 106, 9, 6, GRN); R(X(166), G - 108, 3, 3, WH); P(X(167), G - 110, RED);
  int ckx = X(186), cky = G - 114;
  B(ckx, cky, 13, 36, BRN); R(ckx + 1, cky + 1, 11, 1, PCH);
  D(ckx + 6, cky + 7, 5, WH); g_disc(ckx + 6, cky + 7, 0, K);
  {
    int m = w->minute_of_day, hr = (m / 60) % 12;
    int32_t am = m % 60 * 0x10000 / 60 - 0x4000, ah = (hr * 60 + m % 60) * 0x10000 / 720 - 0x4000;
    L(ckx + 6, cky + 7, ckx + 6 + rd(cosm(am, 4000)), cky + 7 + rd(sinm(am, 4000)), K);
    L(ckx + 6, cky + 7, ckx + 6 + rd(cosm(ah, 3000)), cky + 7 + rd(sinm(ah, 3000)), DRED);
    int pend = sn(3141, 0, 3);
    B(ckx + 2, cky + 14, 9, 20, NAVY);
    L(ckx + 6, cky + 15, ckx + 6 + pend, cky + 27, PCH); D(ckx + 6 + pend, cky + 29, 2, YEL);
  }
  // bench under the window (platform)
  int bx = X(40);
  R(bx + 3, G - 46, 44, 14, GRN);
  for (int k = 0; k < 4; k++) R(bx + 5 + k * 11, G - 46, 1, 14, DGRN);
  for (int k = 0; k < 3; k++) { int hx = bx + 10 + k * 11, hy = G - 41; P(hx, hy, RED); P(hx + 2, hy, RED); R(hx, hy + 1, 3, 1, RED); P(hx + 1, hy + 2, RED); }
  R(bx + 3, G - 47, 44, 1, LGRN); g_box(bx + 3, G - 47, 44, 16, 0);
  B(bx, G - 31, 50, 4, GRN); R(bx + 1, G - 31, 48, 1, LGRN);
  R(bx + 3, G - 27, 3, F + 4 - G + 27, DGRN); R(bx + 44, G - 27, 3, F + 4 - G + 27, DGRN);
  B(bx + 4, G - 37, 10, 6, RED); DT(bx + 5, G - 36, 8, 4, PCH, 4);  // cushion
  // cat basket and dog bowl on the floor
  int kb = X(54);
  R(kb, G - 10, 24, 8, BRN);
  for (int x = kb; x < kb + 24; x += 2) { P(x, G - 9 + (x & 2) / 2, PCH); P(x + 1, G - 6 - (x & 2) / 2, MAR); }
  R(kb + 2, G - 12, 20, 2, RED); g_box(kb, G - 10, 24, 8, 0);
  B(X(30), G - 6, 10, 4, RED); R(X(31), G - 7, 8, 1, MAR); R(X(32), G - 8, 2, 1, PCH);
  // table with a checked tablecloth (platform) and a chair
  int tb = X(98), tt = G - 34;
  R(tb + 3, tt + 10, 3, F + 4 - tt - 10, BRN); R(tb + 42, tt + 10, 3, F + 4 - tt - 10, BRN);
  R(tb + 4, tt + 10, 1, F + 4 - tt - 10, MAR); R(tb + 43, tt + 10, 1, F + 4 - tt - 10, MAR);
  R(tb, tt, 48, 11, RED);
  for (int y = 0; y < 11; y++)
    for (int x = 0; x < 48; x++) {
      bool cx_ = (x / 3) & 1, cy_ = ((y + 1) / 3) & 1;
      if (cx_ && cy_) P(tb + x, tt + y, MAR); else if (cx_ || cy_) P(tb + x, tt + y, DRED);
    }
  for (int x = tb; x < tb + 48; x += 2) P(x, tt + 11, WH);
  R(tb, tt, 48, 1, PCH); g_rect(tb - 1, tt, 1, 11, K); g_rect(tb + 48, tt, 1, 11, K);
  int chx = X(150);
  R(chx + 8, G - 54, 3, F + 4 - G + 54, BRN); R(chx, G - 34, 2, F + 4 - G + 34, BRN);
  B(chx - 1, G - 26, 12, 3, BRN); R(chx, G - 29, 10, 3, RED);
  for (int y = G - 50; y < G - 30; y += 6) R(chx + 6, y, 5, 2, BRN);
  // stove: iron range with oven, fire window, brass rail, kettle; pipe up to the ceiling
  int sx = X(164), st = G - 44;
  R(sx + 13, 0, 7, st, GRY); R(sx + 14, 0, 2, st, LGRY); g_rect(sx + 13, 0, 1, st, K); g_rect(sx + 19, 0, 1, st, K);
  for (int y = st - 10; y > 0; y -= 26) { R(sx + 12, y, 9, 2, K); }
  B(sx, st + 3, 34, F + 3 - st - 3, GRY);
  DT(sx + 1, st + 4, 32, F - st - 4, K, 4);
  R(sx - 2, st, 38, 4, K); R(sx - 1, st, 36, 1, LGRY);
  B(sx + 4, st + 8, 16, 12, K);
  {
    uint8_t f1 = night ? DRED : ((s_t / 200) % 2 ? ORA : RED), f2 = night ? RED : YEL;
    s_dim = false;
    g_rect(sx + 6, st + 12, 12, 6, f1);
    for (int k = 0; k < 4; k++) g_px(sx + 7 + k * 3, st + 15 - ((s_t / 150 + k) % 3), f2);
    s_dim = night;
  }
  R(sx + 4, st + 11, 16, 1, GRY);
  B(sx + 23, st + 8, 8, 24, GRY); R(sx + 26, st + 14, 2, 2, PCH); R(sx + 26, st + 24, 2, 2, PCH);
  B(sx + 4, st + 23, 16, 7, GRY); R(sx + 10, st + 26, 4, 1, PCH);
  R(sx - 2, st + 5, 38, 1, PCH);
  int kx = sx + 4;  // kettle
  B(kx, st - 9, 12, 9, MBLU); R(kx + 1, st - 8, 10, 1, LBLU); R(kx + 3, st - 11, 6, 2, MBLU); R(kx + 5, st - 13, 2, 2, K);
  L(kx + 12, st - 6, kx + 15, st - 10, MBLU);
  if (!night) {
    int32_t a0 = ang_t(s_t, 3000), lx0 = 0, ly0 = 0;
    for (int a = 0; a < 14; a++) {
      int32_t xx = (kx + 16) * 1000 + cosm(ang_mrad(a * 900) + a0, 2000), yy = (st - 11) * 1000 - a * 1200;
      if (a) Lm(lx0, ly0, xx, yy, LGRY);
      lx0 = xx; ly0 = yy;
    }
  }
  B(sx + 22, st - 6, 10, 6, DRED); R(sx + 21, st - 6, 12, 1, K);  // pot
  // rag rug
  {
    static const uint8_t RC[6] = {HX(0xFF0000), HX(0x0055FF), HX(0xFFAA00), HX(0x00AA00), HX(0xAA0000), HX(0x0055AA)};
    int rx = X(44), ry = G - 7;
    for (int k = 0; k < 112; k += 4) R(rx + k, ry, 4, 13, RC[(k / 4) % 6]);
    DT(rx, ry, 112, 13, MAR, 4);
    R(rx, ry - 1, 112, 1, K); R(rx, ry + 13, 112, 1, K);
    for (int y = ry; y < ry + 13; y += 2) { P(rx - 1, y, WH); P(rx + 112, y, WH); }
  }
  // beds at night, moonlight on the floor
  const int b1 = X(18), b2 = X(104);
  if (night) {
    s_dim = false;
    DT(X(56), F + 2, 40, 4, VIO, 4);
    s_dim = true;
    bed(b1, G, RED, DRED);
    bed(b2, G, MBLU, SBLU);
  }
  // a mouse runs along the floor now and then
  int32_t mp = tr(80, 1000);
  if (mp < 350) {
    int mx = rd((int32_t)W * (1050 - mp * 3)), my = F + 4;
    R(mx, my - 2, 5, 3, LGRY); P(mx - 1, my - 1, K); P(mx + 1, my - 3, HX(0xFF55AA)); L(mx + 5, my, mx + 8, my - 1, K);
  }
  s_dim = false;
  si->bed1x = b1 + 4; si->bed2x = b2 + 4; si->bedy = G - 11;
  plat(si, dx - 2, dx + 38, ctr);
  plat(si, bx, bx + 50, G - 31);
  plat(si, tb, tb + 48, tt);
  si->hide_x = (int16_t)(bx + 25);
  si->door_x = 0;
  si->shelf_x = (int16_t)tx; si->shelf_y = (int16_t)ty; si->shelf_w = 66;
  si->dx = (int16_t)X(76); si->cx = (int16_t)X(124);
}

// ---------------------------------------------------------------- decorations behind the actors
static void decorate(int W, int H, bool round, const World *w, const Plan *p, const SceneInfo *si) {
  (void)H; (void)round;
  if (p->rain && p->scene == SC_GARDEN) {  // laundry basket brought in by the house
    int bx = si->house_x + si->house_w - 4, by = si->house_base;
    B(bx, by - 7, 14, 7, BRN);
    for (int x = bx + 1; x < bx + 13; x += 2) P(x, by - 4, PCH);
    R(bx + 2, by - 9, 3, 3, RED); R(bx + 6, by - 9, 3, 3, MBLU); R(bx + 9, by - 9, 3, 3, PCH);
  }
  if (p->act == ACT_HANGING) return;  // the pair hang on the line today
  if (p->scene == SC_GARDEN && w->worn_hours >= 24) {  // a dog house after the first day together
    int x = X(163), y = si->gy - 8;
    B(x - 12, y - 16, 24, 17, BRN);
    for (int i = x - 10; i < x + 12; i += 4) R(i, y - 15, 1, 15, MAR);
    for (int k = 0; k < 6; k++) R(x - 15 + k * 2, y - 17 - k * 2, 30 - k * 4, 2, k % 2 ? RED : DRED);
    L(x - 15, y - 17, x, y - 29, K); L(x + 15, y - 17, x, y - 29, K);
    D(x, y - 6, 5, K); R(x - 5, y - 6, 11, 7, K);
    B(x + 6, y - 2, 8, 3, RED);
  }
  if (p->season == SEASON_AUTUMN && p->scene != SC_HOME)  // falling leaves
    for (int k = 0; k < 16; k++) {
      int32_t x = pmod((int32_t)(rndm(k, W) + (int64_t)s_t * (6 + w->wind_ms * 3) % (W * 1000)), W * 1000);
      int32_t y = pmod((int32_t)((((int64_t)rnd16(k + 7) * 228 * 1000) >> 16) + (int64_t)s_t * 10 % 228000), 228000);
      Lm(x, y + 18000, x + 2000, y + 18000, k % 2 ? ORA : PCH);
    }
  if (p->season == SEASON_SPRING && p->scene == SC_GARDEN)  // blossom drifting
    for (int k = 0; k < 8; k++) P(X(150) + rn(k + 30, 40) - sn(900, k * 7000, 6), si->gy - 60 + rn(k + 40, 40), k % 2 ? WH : HX(0xFF55AA));
}

// ---------------------------------------------------------------- entry points
static void frame_start(int W, int H, bool round, const World *w) {
  s_t = w->t_ms < 0 ? 0 : w->t_ms;
  s_round = round;
  s_dim = false;
  s_ox = round ? 30 : 0;
  s_W = W; s_H = H;
  ClockGeo g;
  hud_layout(W, H, round, &g);
  s_top = g.bottom + 4;
}

void scene_draw(int W, int H, bool round, const World *w, const Plan *p, SceneInfo *si) {
  frame_start(W, H, round, w);
  si->gy = (int16_t)(round ? 224 : 214);
  si->top = (int16_t)s_top;
  si->n_plat = 0;
  si->hide_x = si->door_x = si->shelf_x = si->shelf_y = si->shelf_w = 0;
  si->house_x = si->house_w = si->house_base = 0;
  si->surf_y = si->sea_top = si->sea_bot = 0;
  si->bed1x = si->bed2x = si->bedy = 0;
  stage_info(W, H, si);
  // night outdoors: the same world in the night palette (sky, moon and stars stay bright)
  s_dim = p->scene != SC_HOME && p->phase == PH_NIGHT;
  switch (p->scene) {
    case SC_BEACH: scene_beach(W, H, w, p, si); break;
    case SC_WINTER: scene_winter(W, H, w, p, si); break;
    case SC_FOREST: scene_forest(W, H, w, p, si); break;
    case SC_HOME: scene_home(W, H, w, p, si); break;
    default: scene_garden(W, H, w, p, si); break;
  }
  si->bedy = si->bedy ? si->bedy : (int16_t)(si->gy - 11);
  decorate(W, H, round, w, p, si);
  s_dim = false;
}

void scene_front(int W, int H, bool round, const World *w, const Plan *p, const SceneInfo *si) {
  frame_start(W, H, round, w);
  if (p->fog && p->scene != SC_HOME)  // mist bands
    for (int k = 0; k < 3; k++) {
      int y = si->gy - 70 + k * 22;
      int32_t off = tr(4000 * (k + 1), 16000);
      for (int x = -16; x < W; x += 4) {
        int32_t v = x * 1000 + off;
        if ((v / 4000) % 4 != 0) { g_rect(rd(v), y, 3, 1, WH); g_px(rd(v) + 1, y + 1, LGRY); }
      }
    }
  if (p->scene != SC_HOME) return;
  if (p->storm && storm_flash())  // lightning: a sparse pale dither over the whole room
    for (int y = 0; y < H; y += 2)
      for (int x = (y & 2) ? 2 : 0; x < W; x += 4) g_px(x, y, HX(0xFFFFAA));
  if (w->quiet) {  // quiet time: curtains drawn over the window
    int wx, wy;
    home_window(si->gy, &wx, &wy);
    for (int k = 0; k < 19; k++) g_rect(wx + k * 2, wy, 2, HWH, k % 2 ? HX(0xFF0000) : HX(0xAA0000));
    for (int y = wy + 2; y < wy + HWH; y += 6) g_px(wx + 6 + (y % 12), y, WH);
  }
}
