// Acts (beta 2): what Doggy and Kitty do in the still frame, drawn at 2x (actor.h) with chunky props.
// Every act has several still variants. V changes every 4 minutes and after every glance; it moves the pair
// across the stage, onto the scene's platforms and between poses. While a glance plays (World.look) the
// story owns the characters: the acts draw only their props and hand over to story_draw / story_front.
// Integer / fixed-point maths only (TRIG-unit angles, 64-bit products).
#include "story.h"
#include "story_ids.h"

#define K C_BLACK
#define WH C_WHITE
#define C_RED HX(0xFF0000)
#define C_DRED HX(0xAA0000)
#define C_ORA HX(0xFF5500)
#define C_GOLD HX(0xFFAA00)
#define C_YEL HX(0xFFFF00)
#define C_BLU HX(0x0055FF)
#define C_DBLU HX(0x0000AA)
#define C_NAVY HX(0x000055)
#define C_BRN HX(0xAA5500)
#define C_DBRN HX(0x550000)
#define C_GRY HX(0xAAAAAA)
#define C_DGRY HX(0x555555)
#define C_GRN HX(0x00AA00)
#define C_DGRN HX(0x005500)
#define C_PURP HX(0x5500FF)
#define C_MAG HX(0xAA00AA)
#define C_PINK HX(0xFF0055)
#define C_CYAN HX(0x00AAFF)
#define C_SEB HX(0x0055AA)  // Swedish blue

#define B2(x, y) actor_2x_begin((x), (y))
#define E2() actor_2x_end()

// ---------------------------------------------------------------- frame context (single-threaded drawing)
typedef struct { int16_t x0, x1, y; } Plat;
// all frame state in one struct: one base address instead of a GOT entry per variable (smaller -fPIE code)
static struct {
  int W, H, GY, L, R, TOP, V, NP, TX0, TX1, TY, RBX, NOC, MD;  // MD: mirror of mr() (+1 / -1)
  int32_t T;
  bool RND, CH, DF, KF;       // CH: draw the characters (false while a story plays)
  const World *WO;
  const Plan *PL;
  SceneInfo *SI;
  Box DB, KB;                 // where the dog / the cat are in this frame (w = 0: not placed)
  SprId DID, KID;
  Plat PLS[8];                // platforms; TX0..TX1 @ TY = the table in use
  int16_t OC[12][2];          // x ranges taken on the stage (characters, big props): the robot keeps out
} F;                          // RBX: the robot's reserved spot (R.U.R. day), 0 = find a gap
#define W F.W
#define H F.H
#define GY F.GY
#define L F.L
#define R F.R
#define TOP F.TOP
#define V F.V
#define NP F.NP
#define TX0 F.TX0
#define TX1 F.TX1
#define TY F.TY
#define RBX F.RBX
#define NOC F.NOC
#define MD F.MD
#define T F.T
#define RND F.RND
#define CH F.CH
#define DF F.DF
#define KF F.KF
#define WO F.WO
#define PL F.PL
#define SI F.SI
#define DB F.DB
#define KB F.KB
#define DID F.DID
#define KID F.KID
#define PLS F.PLS
#define OC F.OC
__attribute__((noinline)) static int xs(int pm) { return L + (int)((int32_t)(R - L) * pm / 1000); }  // stage x at per mille pm
static void occ(int x0, int x1) { if (NOC < 12) { OC[NOC][0] = (int16_t)x0; OC[NOC][1] = (int16_t)x1; NOC++; } }

#define XS(pm) xs(pm)
#define ST(x) ((RND ? 30 : 0) + (x))  // the scenes' 200 px stage (centred on round screens)
#define RAD(mrad) ang_mrad(mrad)
static inline int RN(int i, int n) { return (int)(((int32_t)rnd16(i) * n) >> 16); }
static int sa(int32_t a, int amp) { return (int)(((int64_t)amp * isin(a) + 32768) >> 16); }
static int ca(int32_t a, int amp) { return (int)(((int64_t)amp * icos(a) + 32768) >> 16); }
static int sn(int32_t k, int32_t ph, int amp) { return sa(ang_t(T, k) + ph, amp); }
static int ph16(int32_t period, int32_t off) { return (int)((((T % period) * 65536) / period + off) & 0xFFFF); }
static int isq(int32_t v) {
  int32_t r = 0, b = 1L << 30;
  if (v <= 0) return 0;
  while (b > v) b >>= 2;
  while (b) { if (v >= r + b) { v -= r + b; r = (r >> 1) + b; } else r >>= 1; b >>= 2; }
  return (int)r;
}
// round(b * sqrt(1 - (i/a)^2)): half-height of an ellipse column
static int ell(int i, int a, int b) { return (isq((int32_t)4 * b * b * (a * a - i * i)) + a) / (2 * a); }

// ---------------------------------------------------------------- the stage
static int kennel(void) {  // the garden dog house (scenes.c), x centre or 0
  return (PL->scene == SC_GARDEN && WO->worn_hours >= 24 && PL->act != ACT_HANGING) ? ST(163) : 0;
}
static void stage(void) {
  ClockGeo g;
  hud_layout(W, H, RND, &g);
  GY = SI->gy;
  TOP = SI->top ? SI->top : g.bottom + 4;
  L = SI->left ? SI->left : a_vis_l(GY) + 4;
  R = SI->right ? SI->right : a_vis_r(GY) - 4;
  int kx = kennel();
  if (kx && R > kx - 14) R = kx - 14;  // 24 px wide
  NP = 0;
  for (int i = 0; i < SI->n_plat && i < 6; i++) { PLS[NP].x0 = SI->plat[i].x0; PLS[NP].x1 = SI->plat[i].x1; PLS[NP++].y = SI->plat[i].y; }
  if (!NP && PL->scene == SC_HOME) PLS[NP++] = (Plat){(int16_t)ST(98), (int16_t)ST(146), (int16_t)(GY - 34)};  // the table
  DB.w = KB.w = 0; NOC = 0; RBX = 0;
  if (PL->robot && WO->holiday == HOL_RUR) { R -= 42; RBX = R + 22; }  // R.U.R. day: the robot gets its own spot
  V = (int)(((unsigned)(WO->minute_of_day / 4 + WO->glance + WO->mday * 3) + (unsigned)WO->nudge) & 0x7FFF);
}

// ---------------------------------------------------------------- characters
// put a character at 2x with its feet on (cx, gy); kept inside the stage / the circle
static Box put(SprId id, int cx, int gy, bool flip) {
  const Sprite *s = spr(id);
  int hw = s->w, lift = (id == SP_CAT_SIT || id == SP_CAT_LIE || id == SP_DOG_LIE) ? -2 : 0, y0 = gy - lift - 2 * s->h;
  int l = a_max(a_vis_l(y0), a_vis_l(gy - 1)) + 2, r = a_min(a_vis_r(y0), a_vis_r(gy - 1)) - 2;
  if (gy > GY - 6) { l = a_max(l, L); r = a_min(r, R); }
  cx = a_clamp(cx, l + hw, a_max(l + hw, r + 1 - hw));
  Box b = actor_box(id, cx, gy, lift);
  if (CH) actor(id, cx, gy, flip, lift);
  int16_t hx, hy;
  actor_head(id, b, flip, &hx, &hy);
  hy += (id == SP_DOG_LIE || id == SP_CAT_LIE) ? 26 : id == SP_DOG_SIT ? 12 : id == SP_CAT_SIT ? 4 : 0;
  occ(b.x, b.x + b.w);
  if (id <= SP_DOG_LIE) { DB = b; DF = flip; DID = id; SI->head_dog_x = hx; SI->head_dog_y = hy; }
  else { KB = b; KF = flip; KID = id; SI->head_cat_x = hx; SI->head_cat_y = hy; }
  return b;
}
// where a character would be (sets DB / KB), without drawing it
static Box where(SprId id, int cx, int gy, bool flip) { bool c = CH; CH = false; Box b = put(id, cx, gy, flip); CH = c; return b; }
// a dog and a cat on the ground at stage positions (per mille), facing each other
static void pair(SprId d, int dp, SprId k, int kp) {
  int dx = XS(dp), kx = XS(kp);
  put(d, dx, GY, dx > kx); put(k, kx, GY, kx > dx);
}
// a rect / line in the last placed character's own sprite pixels (mirrored with it), at 2x; characters only
static void crect(bool dog, int ox, int oy, int w, int h, uint8_t c) {
  if (!CH) return;
  Box b = dog ? DB : KB;
  int sw = b.w / 2;
  g_rect(b.x + 2 * ((dog ? DF : KF) ? sw - ox - w : ox), b.y + 2 * oy, 2 * w, 2 * h, c);
}
static void cline(bool dog, int x0, int y0, int x1, int y1, uint8_t c) {
  if (!CH) return;
  Box b = dog ? DB : KB;
  bool f = dog ? DF : KF;
  int sw = b.w / 2;
  B2(b.x, b.y); g_line(f ? sw - 1 - x0 : x0, y0, f ? sw - 1 - x1 : x1, y1, c); E2();
}
// the raised paw of an ARMUP pose (screen px)
static void hand(bool dog, int *x, int *y) {
  Box b = dog ? DB : KB;
  int o = dog ? 29 : 27;
  *x = (dog ? DF : KF) ? b.x + b.w - 1 - o : b.x + o;
  *y = b.y + (dog ? 18 : 2);
}

// ---------------------------------------------------------------- platforms (table, bench, shelf, roof...)
static bool pok(int i, int h) { const Plat *p = &PLS[i]; return p->y - h >= TOP && p->y < GY - 6 && p->x1 - p->x0 >= 14; }
// the k-th platform where a character of height h fits under the HUD, -1 = none
static int ppick(int k, int h) {
  int n = 0, i;
  for (i = 0; i < NP; i++) n += pok(i, h);
  if (!n) return -1;
  k %= n;
  for (i = 0; i < NP; i++) if (pok(i, h) && !k--) return i;
  return -1;
}
// the cat sits on a platform (k-th), else on the ground at pm; faces left when right of the middle
static void cat_up(int k, int pm) {
  int i = ppick(k, 44);
  if (i >= 0) { int x = (PLS[i].x0 + PLS[i].x1) / 2; put(SP_CAT_SIT, x, PLS[i].y, x > W / 2); }
  else put(SP_CAT_SIT, XS(pm), GY, XS(pm) > W / 2);
}
// the table: the scene's platform 8..50 px above the ground nearest to pm, else a 2x table of our own
static void table(int pm) {
  int best = -1, c = XS(pm), bd = 9999;
  for (int i = 0; i < NP; i++) {
    const Plat *p = &PLS[i];
    int d = a_abs((p->x0 + p->x1) / 2 - c);
    if (p->y >= GY - 50 && p->y <= GY - 8 && p->x1 - p->x0 >= 24 && d < bd) { bd = d; best = i; }
  }
  if (best >= 0) { TX0 = PLS[best].x0; TX1 = PLS[best].x1; TY = PLS[best].y; occ(TX0, TX1); return; }
  TX0 = c - 30; TX1 = c + 29; TY = GY - 24; occ(TX0, TX1);
  B2(TX0, TY);
  g_box(0, 0, 30, 3, C_BRN); g_rect(2, 3, 2, 9, C_DBRN); g_rect(26, 3, 2, 9, C_DBRN);
  E2();
}

// ---------------------------------------------------------------- small props (logical px: call inside B2)
static void circle(int cx, int cy, int r, uint8_t col) {
  int x = r, y = 0, e = 1 - r;
  while (x >= y) {
    g_px(cx + x, cy + y, col); g_px(cx - x, cy + y, col); g_px(cx + x, cy - y, col); g_px(cx - x, cy - y, col);
    g_px(cx + y, cy + x, col); g_px(cx - y, cy + x, col); g_px(cx + y, cy - x, col); g_px(cx - y, cy - x, col);
    y++;
    if (e < 0) e += 2 * y + 1; else { x--; e += 2 * (y - x) + 1; }
  }
}
// Z's at screen (x, y), 2x font, rising to the right
static void zzz(int x, int y, int n) {
  for (int k = 0; k < n; k++) g_text("Z", x + k * 9, y - k * 13, 2 + (k == 2), WH, K);
}
static void ball(int x, int y, int r) {  // the 4-colour ball (integer quadrant test)
  static const uint8_t COLS[4] = {HX(0xFF0000), HX(0xFFAA00), HX(0x0055FF), HX(0x00AA00)};
  int32_t sp = ang_t(T, 5000), c = icos(sp), s = isin(sp);
  int lim = r * r + 1;
  for (int j = -r; j <= r; j++)
    for (int i = -r; i <= r; i++) {
      if (i * i + j * j > lim) continue;
      int32_t xr = i * c - j * s, yr = i * s + j * c;
      g_px(x + i, y + j, COLS[yr >= 0 ? (xr >= 0 ? 0 : 1) : (xr < 0 ? 2 : 3)]);
    }
  circle(x, y, r + 1, K);
}
static void note(int x, int y, uint8_t col) {
  g_rect(x, y, 3, 2, col); g_rect(x + 2, y - 5, 1, 6, col); g_rect(x + 3, y - 5, 2, 1, col); g_px(x + 4, y - 4, col);
}
static void cup(int x, int y, uint8_t c) { g_box(x, y - 4, 4, 4, c); g_px(x + 4, y - 3, K); g_px(x + 4, y - 2, K); }
static void steam(int x, int y) { for (int j = 0; j < 4; j++) g_px(x + (j & 1), y - j, C_DGRY); }
static void egg(int x, int y, uint8_t col) {  // small egg, 5x7
  g_rect(x - 1, y - 4, 3, 9, K); g_rect(x - 2, y - 3, 5, 7, K); g_rect(x - 3, y - 2, 7, 5, K);
  g_rect(x - 1, y - 3, 3, 7, col); g_rect(x - 2, y - 2, 5, 5, col); g_rect(x - 2, y, 5, 1, WH);
}
static void heart(int x, int y, int s, uint8_t col) {  // top centre (x, y), size s
  g_disc(x - s / 2, y + s / 2, (s + 1) / 2, col); g_disc(x + s / 2, y + s / 2, (s + 1) / 2, col);
  for (int j = 0; j <= s + 1; j++) g_rect(x - s + j, y + s / 2 + j, 2 * (s - j) + 1, 1, col);
}
static void pumpkin(int x, int y, bool glow) {  // y = bottom
  y -= 6;
  g_disc(x, y, 6, C_ORA); g_disc(x - 4, y, 5, C_ORA); g_disc(x + 4, y, 5, C_ORA);
  g_line(x - 2, y - 5, x - 2, y + 5, C_DRED); g_line(x + 2, y - 5, x + 2, y + 5, C_DRED);
  g_rect(x - 1, y - 8, 2, 3, C_DGRN);
  uint8_t g = glow ? C_YEL : K;
  g_rect(x - 4, y - 2, 2, 2, g); g_rect(x + 3, y - 2, 2, 2, g); g_rect(x - 3, y + 2, 7, 1, g);
}
static void hare(int x0, int y0, int dir) {  // running hare on (x, y), outlined so it reads on the path
  for (int k = 0; k < 5; k++) {
    int x = x0 + (k == 0) - (k == 1), y = y0 + (k == 2) - (k == 3);
    uint8_t b = k < 4 ? K : C_BRN, d = k < 4 ? K : C_DBRN, w = k < 4 ? K : WH;
    g_rect(x - 4, y - 7, 9, 5, b); g_rect(x + 2 * dir - 1, y - 9, 3, 3, b);
    g_rect(x + 2 * dir, y - 15, 1, 6, b); g_rect(x + 3 * dir, y - 14, 1, 5, d);
    g_disc(x - 5 * dir, y - 5, 1, w);
    g_rect(x - 4, y - 2, 2, 2, b); g_rect(x + 3, y - 2, 2, 2, b);
  }
  g_px(x0 + 3 * dir, y0 - 8, K);
}
static void snowman(int x, int base, int parts) {
  static const uint8_t SH = HX(0x5555AA);
  if (parts >= 1) { g_disc(x, base - 7, 7, WH); circle(x, base - 7, 7, SH); }
  if (parts >= 2) { g_disc(x, base - 18, 5, WH); circle(x, base - 18, 5, SH); g_px(x, base - 19, K); g_px(x, base - 16, K); }
  if (parts >= 3) { g_disc(x, base - 26, 4, WH); circle(x, base - 26, 4, SH); g_px(x - 1, base - 27, K); g_px(x + 2, base - 27, K); g_rect(x + 1, base - 25, 4, 1, C_ORA); }
  if (parts >= 4) { g_rect(x - 4, base - 31, 9, 2, K); g_rect(x - 3, base - 35, 7, 4, K); g_line(x - 5, base - 19, x - 10, base - 23, C_BRN); g_line(x + 5, base - 19, x + 10, base - 23, C_BRN); }
}
static void robot(int x, int gy, bool wave_arm) {
  int y = gy - 26;
  g_box(x - 6, y + 8, 12, 12, C_GRY); g_box(x - 5, y, 10, 8, C_GRY);
  g_rect(x - 3, y + 2, 2, 2, C_RED); g_rect(x + 1, y + 2, 2, 2, C_RED); g_rect(x - 2, y + 5, 4, 1, K);
  g_line(x, y, x, y - 4, K); g_disc(x, y - 5, 1, C_RED); g_rect(x - 4, y + 11, 8, 3, C_BLU);
  g_line(x - 6, y + 10, x - 10, wave_arm ? y + 2 : y + 18, K); g_line(x + 6, y + 10, x + 10, y + 18, K);
  g_rect(x - 4, y + 20, 3, 6, C_DGRY); g_rect(x + 1, y + 20, 3, 6, C_DGRY); g_rect(x - 5, y + 25, 4, 1, K); g_rect(x + 1, y + 25, 4, 1, K);
}
static void umbrella(int x, int y, int hy, bool beach) {  // canopy top centre (x, y) screen, handle down to hy
  B2(x, y);
  for (int j = 0; j < 8; j++) {
    int hw = 3 + j * 16 / 7;
    for (int i = -hw; i <= hw; i++) g_px(i, j, (beach && ((i + 40) / 5) % 2) ? WH : C_RED);
  }
  g_rect(-19, 8, 39, 1, K);
  for (int k = -2; k <= 2; k++) g_line(0, 0, k * 8, 7, beach ? K : C_DRED);
  g_rect(0, -2, 1, 2, K); g_rect(0, 9, 1, a_max(0, (hy - y) / 2 - 9), K);
  E2();
}
static void bucket(int x, int y, uint8_t water) {  // bottom centre
  g_box(x - 5, y - 8, 10, 8, C_BLU); g_rect(x - 4, y - 7, 8, 1, water); g_line(x - 5, y - 8, x, y - 12, K); g_line(x, y - 12, x + 5, y - 8, K);
}
static void paper(int x, int y) {
  g_box(x, y, 10, 8, WH);
  for (int j = 0; j < 3; j++) g_rect(x + 2, y + 2 + j * 2, 6, 1, C_DBLU);
}
static void candle(int x, int y) {
  g_box(x - 2, y - 8, 4, 8, WH); g_rect(x - 3, y - 1, 6, 1, C_BRN);
  g_rect(x - 1, y - 11, 2, 3, C_ORA); g_px(x, y - 12, C_YEL); g_px(x - 1, y - 10, C_YEL);
}
static void present(int x, int y, int w, uint8_t c) { g_box(x, y - 6, w, 6, c); g_rect(x + w / 2, y - 6, 1, 6, WH); g_rect(x, y - 4, w, 1, WH); g_rect(x + w / 2 - 1, y - 7, 3, 1, WH); }
static void hat(bool dog, uint8_t c) {  // party hat on the head
  for (int j = 0; j < 6; j++) crect(dog, dog ? 6 - j / 2 : 7 - j / 2, -1 - (5 - j), 1 + (j / 2) * 2, 1, j == 2 ? C_YEL : c);
}

// ---------------------------------------------------------------- flags (mirror: the hoist is on the right)
static void cz_flag(int x, int y, int w, int h, bool mir) {  // white over red, blue wedge from the hoist to the middle
  g_rect(x, y, w, h / 2, WH); g_rect(x, y + h / 2, w, h - h / 2, C_RED);
  int half = w / 2;
  for (int i = 0; i < half; i++) {
    int d = (h * i + half) / (2 * half);
    g_rect(mir ? x + w - 1 - i : x + i, y + d, 1, h - 2 * d, C_DBLU);
  }
}
static void us_flag(int x, int y, int w, int h, bool mir) {  // 13 stripes red first, navy canton over 7 stripes, 2/5 wide
  for (int j = 0; j < 13; j++) g_rect(x, y + j * h / 13, w, (j + 1) * h / 13 - j * h / 13, j % 2 ? WH : C_RED);
  int cw = (w * 2 + 2) / 5, ch = 7 * h / 13, cx = mir ? x + w - cw : x;
  g_rect(cx, y, cw, ch, C_NAVY);
  for (int j = 1; j < ch - 1; j += 2)
    for (int i = 1 + ((j >> 1) & 1); i < cw - 1; i += 2) g_px(cx + i, y + j, WH);
}
static const uint8_t MAPLE[7] = {0x08, 0x1C, 0x5D, 0x7F, 0x3E, 0x1C, 0x08};
static void ca_flag(int x, int y, int w, int h, bool mir) {  // red | white | red 1:2:1, red maple leaf
  int q = (w + 2) / 4;
  (void)mir;
  g_rect(x, y, q, h, C_RED); g_rect(x + q, y, w - 2 * q, h, WH); g_rect(x + w - q, y, q, h, C_RED);
  int mx = x + (w - 7 + 1) / 2, my = y + (h - 7 + 1) / 2;
  for (int j = 0; j < 7; j++) for (int i = 0; i < 7; i++) if (MAPLE[j] & (0x40 >> i)) g_px(mx + i, my + j, C_RED);
}
static void se_flag(int x, int y, int w, int h, bool mir) {  // blue, yellow Nordic cross off-centre to the hoist: 5:2:9 x 4:2:4
  int vx = (w * 5 + 8) / 16, vw = (w * 2 + 8) / 16;
  g_rect(x, y, w, h, C_SEB);
  g_rect(mir ? x + w - vx - vw : x + vx, y, vw, h, C_GOLD); g_rect(x, y + (h * 4 + 5) / 10, w, (h * 2 + 5) / 10, C_GOLD);
}
typedef void (*FlagFn)(int, int, int, int, bool);
static const FlagFn FLAGS[4] = {cz_flag, us_flag, ca_flag, se_flag};
// flag sizes: house (1x), bunting (1x), hand (2x)
static const uint8_t FS[4][3][2] = {{{24, 16}, {12, 8}, {12, 8}}, {{25, 13}, {13, 13}, {17, 13}}, {{24, 12}, {16, 8}, {16, 8}}, {{24, 15}, {16, 10}, {16, 10}}};
static void flag(int kind, int size, int x, int y, bool mir) {
  int w = FS[kind][size][0], h = FS[kind][size][1];
  FLAGS[kind](x, y, w, h, mir);
  g_rect(x, y - 1, w, 1, K); g_rect(x, y + h, w, 1, K); g_rect(mir ? x - 1 : x + w, y - 1, 1, h + 2, K);
}
// the house roof ridge (scene info, or the beta-1 garden house)
static void house(int *hx, int *hw, int *hb) {
  *hx = SI->house_w ? SI->house_x : (W * 4 + 50) / 100;
  *hw = SI->house_w ? SI->house_w : (W * 34 + 50) / 100;
  *hb = SI->house_w ? SI->house_base : (H * 74 + 50) / 100;
}
static void apex(int *ax, int *ay) {
  int hx, hw, hb;
  house(&hx, &hw, &hb);
  *ax = hx + hw / 2; *ay = hb - (hw * 55 + 50) / 100 - (hw * 50 + 50) / 100;
}
// a flag on a pole on the roof ridge (always below the HUD) and bunting across the garden
static void flags_scene(int kind, bool pole) {
  int hx, hw, hb, bw = FS[kind][1][0], by = TOP + 8, n = (W + 8) / 22 + 1;
  house(&hx, &hw, &hb);
  int px = hx + hw + 6, top = by + 18;  // a flagpole beside the house, under the bunting
  if (pole && hb - top > FS[kind][0][1] + 8) {
    g_rect(px, top, 2, hb - top, K); g_rect(px - 1, top - 2, 4, 2, C_GOLD);
    flag(kind, 0, px + 2, top + 1, false);
  }
  for (int k = 0; k < n; k++) {
    int x = 4 + k * (W - 8 - bw) / (n - 1), y = by + 1 + sa((int32_t)k * 32768 / (n - 1), 4);
    if (x < a_vis_l(y) + 2 || x + bw > a_vis_r(y) - 2) continue;
    flag(kind, 1, x, y, false);
  }
  g_line(0, by, W, by, K);
}
// a small flag on a stick in a raised paw, flying away from the face
static void hand_flag(bool dog, int kind) {
  if (!CH) return;
  int x, y, w = FS[kind][2][0];
  bool f = dog ? DF : KF;
  hand(dog, &x, &y);
  B2(x, y);
  g_rect(0, -14, 1, 16, C_DBRN);
  flag(kind, 2, f ? -w : 1, -14, f);
  E2();
}
// fireworks: chunky bursts in the sky band between the HUD and the roofs
static void firework(int x, int y, int ph, uint8_t col) {
  if (ph > 52000) return;
  if (ph < 6000) { int yy = y + 40 - ph * 400 / 65536; for (int j = 0; j < 8; j++) g_rect(x, yy + j * 4, 2, 2, j < 2 ? WH : C_GOLD); return; }
  int r = 6 + ph * 24 / 65536, fall = (int)((int64_t)ph * ph * 8 >> 32);
  for (int k = 0; k < 16; k++) {
    int32_t a = k * 4096;
    g_rect(x + ca(a, r) - 1, y + sa(a, r) + fall - 1, 3, 3, col);
    g_rect(x + ca(a, r - 5), y + sa(a, r - 5) + fall, 2, 2, ph < 30000 ? WH : col);
  }
}
static void fireworks(int n) {
  static const int8_t FX[4] = {22, 74, 50, 36};
  static const uint16_t SD[4] = {0, 21627, 43254, 9830};
  static const uint8_t COL[4] = {HX(0xFF0000), HX(0x0055FF), HX(0xFFAA00), HX(0x00FF00)};
  int band = a_max(8, GY - 96 - TOP);
  for (int i = 0; i < n; i++) {
    int ph = WO->look ? ph16(2000, SD[i]) : 14000 + i * 9000;
    int x = W * FX[i] / 100, y = TOP + 26 + (i * band / 3) % band;
    firework(a_clamp(x, a_vis_l(y) + 28, a_vis_r(y) - 28), y, ph, COL[i]);
  }
}

// ---------------------------------------------------------------- outdoor acts
static void a_ball(void) {
  int v = V % 4, x = 0, y = 0;
  switch (v) {
    case 0: pair(SP_DOG_ARMUP, 150, SP_CAT_ARMUP, 850); hand(true, &x, &y); x = (x + KB.x + KB.w / 2) / 2; y -= 28; break;
    case 1: pair(SP_DOG_SIT, 760, SP_CAT_ARMUP, 230); hand(false, &x, &y); y -= 8; break;
    case 2: put(SP_DOG_LIE, XS(330), GY, false); x = DB.x + DB.w + 8; y = GY - 8; cat_up(V / 4, 860); break;
    default: put(SP_CAT_STAND, XS(880), GY, true); put(SP_DOG_WALK, XS(540), GY, true); x = DB.x - 12; y = GY - 8; break;
  }
  if (CH) { B2(x, y); ball(0, 0, 3); E2(); }
}

static void scarves(void) {
  if (DID != SP_DOG_LIE) crect(true, 5, 9 + (DID == SP_DOG_SIT ? 6 : 0), 7, 2, C_RED);
  if (KID != SP_CAT_LIE) crect(false, 3, 9 + (KID == SP_CAT_SIT ? 2 : 0), 9, 2, C_BLU);
}
static void a_snow(void) {
  int v = V % 3, x, y;
  int sx = a_min(ST(v == 1 ? 88 : 176), R - 24);  // open snow: right of the house door or right of the pond
  occ(sx - 22, sx + 22);
  // the snowman story builds its own snowman: hide this one meanwhile, so there are never two
  if (!(WO->look && story_current() == SID_SNOWMAN)) { B2(sx, GY); snowman(0, 0, PL->snow_parts ? PL->snow_parts : 4); E2(); }
  if (v == 0) { put(SP_DOG_ARMUP, ST(40), GY, false); put(SP_CAT_STAND, ST(128), GY, true); hand(true, &x, &y); if (CH) { g_disc(x + 8, y - 12, 5, WH); circle(x + 8, y - 12, 5, HX(0x5555AA)); } }
  else if (v == 1) { put(SP_DOG_STAND, ST(116), GY, true); put(SP_CAT_ARMUP, ST(160), GY, true); }
  else {
    where(SP_DOG_LIE, ST(52), GY, false);
    if (CH) for (int k = 0; k < 2; k++) { B2(DB.x + 10 + k * 24, GY - 22); circle(0, 0, 6, HX(0x5555AA)); E2(); }
    put(SP_DOG_LIE, ST(52), GY, false);
    put(SP_CAT_SIT, ST(126), GY + 4, true);  // on the pond
  }
  scarves();
}

static void a_umbrella(void) {
  int v = V % 3, x, y;
  if (v == 0) {
    put(SP_DOG_STAND, XS(380), GY, false); put(SP_CAT_STAND, DB.x + DB.w / 2 + 30, GY, true);
    if (CH) umbrella(DB.x + DB.w / 2 + 14, DB.y - 22, DB.y + 26, false);
  } else if (v == 1) {
    put(SP_CAT_ARMUP, XS(680), GY, true); put(SP_DOG_SIT, KB.x - 14, GY, false);
    hand(false, &x, &y);
    if (CH) umbrella(x, y - 22, y, false);
  } else {
    occ(XS(260) - 44, XS(260) + 44);
    B2(XS(260), GY + 2); for (int i = -22; i <= 22; i++) { int e = ell(i, 22, 3); g_rect(i, -e, 1, 2 * e + 1, C_BLU); } E2();
    put(SP_DOG_ARMUP, XS(260), GY - 10, false);
    if (CH) for (int k = 0; k < 6; k++) g_rect(DB.x - 10 + k * 11, GY - 14 - (k % 3) * 6 - (k == 2 || k == 3) * 6, 4, 4, C_CYAN);
    put(SP_CAT_STAND, XS(800), GY, true);
    if (CH) umbrella(KB.x + KB.w / 2, KB.y - 20, KB.y + 30, false);
  }
}

static void shades(void) { if (KID == SP_CAT_LIE) { crect(false, 20, 19, 5, 1, K); crect(false, 21, 20, 3, 1, K); } }
// the scene's platforms by index (beach: rock, castle, pier; forest: log, rock), else the ground at pm
static void on_plat_or(int i, SprId id, int pm, bool flip) {
  if (i < NP && pok(i, 44)) put(id, (PLS[i].x0 + PLS[i].x1) / 2, PLS[i].y, flip); else put(id, XS(pm), GY, flip);
}
static void a_beach(void) {  // the scene has the parasol (stage 78), the towel (84..116) and the castle
  int v = V % 3;
  if (v == 0) {
    put(SP_CAT_LIE, ST(100), GY - 2, false); shades();
    int sy = a_max(SI->surf_y ? SI->surf_y : GY - 54, TOP + 54), sx = a_clamp(ST(40), a_vis_l(sy) + 34, a_vis_r(sy) - 34);
    put(SP_DOG_ARMUP, sx, sy - 3, false);
    if (CH) {
      B2(sx, sy); g_rect(-15, -2, 30, 2, C_RED); g_rect(-14, -2, 28, 1, WH); g_rect(-15, 0, 30, 1, K);
      for (int i = -18; i < 18; i += 3) g_px(i, 1, WH);
      E2();
    }
  } else if (v == 1) {
    put(SP_DOG_SIT, ST(102), GY, false);
    on_plat_or(2, SP_CAT_SIT, 900, true);
  } else {
    put(SP_DOG_LIE, ST(100), GY - 2, true);
    on_plat_or(0, SP_CAT_SIT, 150, false);
  }
}

static void a_forest(void) {
  int v = V % 3;
  if (v == 0) {
    put(SP_CAT_WALK, XS(150), GY, false); put(SP_DOG_WALK, XS(500), GY, false);
    occ(XS(860) - 12, XS(860) + 12);
    B2(XS(860), GY); hare(0, 0, 1); E2();
  } else if (v == 1) {
    put(SP_CAT_SIT, XS(200), GY, false);
    B2(KB.x + KB.w + 18, GY);  // basket with mushrooms
    g_rect(-7, -6, 14, 6, C_BRN); g_rect(-7, -6, 14, 1, K); g_line(-6, -6, -3, -11, K); g_line(-3, -11, 3, -11, K); g_line(3, -11, 6, -6, K);
    for (int k = 0; k < 3; k++) { g_rect(-5 + k * 4, -8, 3, 2, C_RED); g_px(-4 + k * 4, -8, WH); }
    E2();
    put(SP_DOG_STAND, XS(780), GY, true);
    for (int k = 0; k < 2; k++) {
      B2(DB.x - 6 - k * 14, GY); g_rect(-1, -4, 2, 4, WH); g_rect(-3, -6, 7, 2, C_RED); g_rect(-2, -7, 5, 1, C_RED); g_px(-1, -6, WH); g_px(2, -5, WH); E2();
    }
  } else {
    on_plat_or(0, SP_CAT_SIT, 200, false);
    put(SP_DOG_LIE, XS(770), GY, true);
    if (CH) zzz(DB.x + 4, DB.y + 18, 2);
  }
}

static void radio(int x, int gy) {
  occ(x - 16, x + 16);
  B2(x, gy);
  g_box(-8, -12, 16, 12, C_RED); g_disc(-3, -6, 3, K); g_disc(-3, -6, 1, C_GRY); g_rect(2, -9, 4, 1, K); g_rect(2, -6, 4, 1, K);
  g_line(5, -12, 8, -19, K);
  E2();
}
static void notes(int x, int y) {
  B2(x, y);
  for (int k = 0; k < 4; k++) note(k * 9, -(k % 2) * 6 - k * 2, k % 2 ? K : C_DBLU);
  E2();
}
static void a_dance(void) {
  int v = V % 3;
  if (v == 0) {
    radio(a_min(XS(930), R - 16), GY);
    put(SP_DOG_ARMUP, XS(260), GY, false); put(SP_CAT_ARMUP, XS(640), GY - 8, true);
    notes(XS(330), KB.y - 4);
  } else if (v == 1) {
    radio(XS(70), GY);
    int i = ppick(V / 3, 44);
    if (i >= 0) put(SP_CAT_ARMUP, (PLS[i].x0 + PLS[i].x1) / 2, PLS[i].y, true); else put(SP_CAT_WALK, XS(760), GY - 10, true);
    put(SP_DOG_WALK, XS(420), GY, false);
    notes(XS(200), DB.y - 10);
  } else {
    radio(XS(70), GY);
    put(SP_DOG_SIT, XS(240), GY, false); put(SP_CAT_WALK, XS(720), GY - 8, true);
    notes(XS(480), KB.y - 8);
  }
}

static void a_lazy(void) {
  int v = V % 3;
  if (v == 0) { put(SP_DOG_LIE, XS(250), GY, false); put(SP_CAT_LIE, XS(770), GY, true); if (CH) zzz(DB.x + 40, DB.y + 18, 3); }
  else if (v == 1) { put(SP_DOG_LIE, XS(450), GY, false); put(SP_CAT_SIT, DB.x + 24, GY - 14, true); if (CH) zzz(DB.x + 54, DB.y + 18, 2); }
  else { put(SP_DOG_SIT, XS(520), GY, true); put(SP_CAT_SIT, DB.x + DB.w + 14, GY, false); }
}

static void tub(int x, bool front) {  // centre x; back rim, or front with foam
  occ(x - 36, x + 36);
  B2(x, GY);
  if (!front) { g_rect(-17, -12, 34, 2, C_DBRN); E2(); return; }
  g_rect(-17, -11, 34, 11, C_BRN);
  for (int i = -13; i < 17; i += 5) g_rect(i, -10, 1, 10, C_DBRN);
  g_rect(-17, -8, 34, 1, C_DGRY); g_rect(-17, -3, 34, 1, C_DGRY);
  g_rect(-18, -12, 36, 1, K); g_rect(-17, -1, 34, 1, K);
  for (int j = 0; j < 8; j++) g_disc(-14 + j * 4, -12 - (j % 2), 2, WH);
  E2();
}
static void foam(bool dog) { for (int j = 0; j < 3; j++) crect(dog, (dog ? 4 : 3) + j * 3, -1 + (j & 1), 3, 2, WH); }
static void a_washtub(void) {
  int v = V % 3, x, y, tx = XS(v == 0 ? 380 : v == 1 ? 640 : 500);
  tub(tx, false);
  if (v == 0) { put(SP_DOG_SIT, tx, GY - 12, false); foam(true); }
  else if (v == 1) { put(SP_CAT_SIT, tx, GY - 10, true); foam(false); }
  else { put(SP_DOG_SIT, tx - 14, GY - 12, false); put(SP_CAT_SIT, tx + 17, GY - 10, true); foam(true); foam(false); }
  tub(tx, true);
  if (v == 0) {
    put(SP_CAT_STAND, tx + 34 + 34, GY, true);
    if (CH) { B2(KB.x - 6, KB.y + 14); g_box(0, 0, 6, 11, C_GRY); for (int j = 0; j < 4; j++) g_rect(1, 2 + j * 2, 4, 1, C_DGRY); E2(); }
  } else if (v == 1) {
    put(SP_DOG_ARMUP, tx - 34 - 30, GY, false); hand(true, &x, &y);
    if (CH) { B2(x, y); bucket(2, 0, C_CYAN); for (int k = 0; k < 3; k++) g_rect(8 + k * 2, 1 + k * 3, 1, 2, C_CYAN); E2(); }
  }
}

static void a_hanging(void) {  // the scene draws only the line (stage 100..184, gabbro ..222, y H*.54)
  int v = V % 3, lx0 = ST(100), lx1 = RND ? 222 : 184, ly = H * 54 / 100;
  static const uint8_t CC[4] = {HX(0xFF0000), HX(0x0055FF), HX(0xFFFFFF), HX(0x00AA00)};
  for (int k = 0; k < 4; k++) {  // laundry between the two
    int cx = lx0 + 6 + k * (lx1 - lx0 - 12) / 3;
    if ((v == 0 && k == 1) || (v == 0 && k == 3) || (v == 1 && k == 2) || (v == 2 && k == 1)) continue;
    B2(cx, ly);
    if (k % 2) { g_box(-4, 0, 9, 7, CC[k]); g_box(-6, 0, 3, 3, CC[k]); g_box(4, 0, 3, 3, CC[k]); }
    else { g_box(-3, 0, 3, 7, CC[k]); g_box(-3, 6, 5, 2, CC[k]); }
    g_rect(-1, -1, 2, 2, C_BRN);
    E2();
  }
  for (int k = 0; k < 2; k++) {
    bool dog = k == 0;
    if ((v == 1 && !dog) || (v == 2 && dog)) continue;
    int at = v == 0 ? (dog ? 330 : 830) : 500;
    SprId id = dog ? SP_DOG_STAND : SP_CAT_STAND;
    put(id, lx0 + (lx1 - lx0) * at / 1000, ly - 2 + 2 * spr(id)->h, !dog);
    Box b = dog ? DB : KB;
    if (CH) for (int i = 0; i < 2; i++) {
      int px = b.x + (dog ? 6 + i * 12 : 4 + i * 18);
      g_rect(px, ly - 4, 4, 9, C_BRN); g_rect(px, ly - 4, 4, 1, K);
      g_rect(b.x + 10 + i * 12, b.y + b.h + 4 + i * 6, 2, 4, C_BLU);
    }
  }
  if (v == 1) put(SP_CAT_ARMUP, XS(150), GY, false);
  if (v == 2) put(SP_DOG_SIT, XS(150), GY, false);
}

static void a_easter(void) {
  int v = V % 3, x, y, bx = RND ? 222 : 184, by = H * 54 / 100 - 14;  // the tree's crown
  static const uint8_t EC[6] = {HX(0xFF0000), HX(0x0055FF), HX(0xFFAA00), HX(0xAA00AA), HX(0x00AA00), HX(0xFF5500)};
  for (int k = 0; k < 6; k++) {  // painted eggs hanging in the tree
    int32_t a = RAD(k * 1047 + 300);
    int ex = bx + ca(a, 11), ey = by + sa(a, 9) + 4;
    if (ex > a_vis_r(ey) - 4) continue;
    g_line(ex, ey - 6, ex, ey - 9, K); egg(ex, ey, EC[k]);
  }
  int kx = XS(v == 0 ? 480 : 500);
  occ(kx - 18, kx + 18);
  B2(kx, GY);  // the basket of eggs
  for (int k = 0; k < 4; k++) egg(-6 + k * 4, -8 - (k % 2) * 2, EC[(k * 2 + 1) % 6]);
  g_rect(-9, -5, 18, 5, C_BRN); for (int k = 0; k < 5; k++) g_line(-8 + k * 4, -5, -6 + k * 4, -1, C_DBRN);
  g_rect(-9, -5, 18, 1, K); g_rect(-9, -1, 18, 1, K);
  E2();
  if (v == 0) {
    put(SP_CAT_ARMUP, XS(880), GY, true); hand(false, &x, &y);
    if (CH) { B2(x, y - 4); egg(0, 0, C_RED); E2(); }
    put(SP_DOG_WALK, XS(150), GY, false);
    // the pomlazka (braided willow whip) with ribbons
    cline(true, 13, 13, 21, 3, C_BRN); cline(true, 21, 3, 22, 8, C_RED); cline(true, 21, 3, 24, 7, C_BLU); cline(true, 21, 3, 25, 5, C_GOLD);
    B2(XS(320), GY); hare(0, 0, 1); E2();
  } else if (v == 1) {
    put(SP_CAT_SIT, XS(230), GY, false);
    put(SP_DOG_ARMUP, XS(780), GY, true); hand(true, &x, &y);
    if (CH) { B2(x, y - 4); egg(0, 0, C_BLU); E2(); }
  } else {
    put(SP_DOG_SIT, XS(200), GY, false); put(SP_CAT_SIT, XS(800), GY, true);
    B2(R - 10, GY); hare(0, 0, -1); E2();
  }
}

static void a_flags(int kind) {
  int v = V % 3, x, y;
  if (kind && WO->minute_of_day >= 20 * 60) fireworks(3);  // in the sky, behind the flags
  flags_scene(kind, v != 1);  // v 1: the dog carries the big flag, so the pole stays bare
  if (kind == 1) {  // July 4: the grill
    occ(XS(v == 2 ? 200 : 820) - 18, XS(v == 2 ? 200 : 820) + 18);
    B2(XS(v == 2 ? 200 : 820), GY);
    g_rect(-9, -12, 18, 4, C_DGRY); g_rect(-9, -12, 18, 1, K); g_rect(-7, -8, 1, 8, K); g_rect(6, -8, 1, 8, K);
    g_rect(-6, -13, 4, 2, C_DRED); g_rect(1, -13, 4, 2, C_DRED);
    for (int k = 0; k < 3; k++) g_disc(-3 + k * 3, -17 - k * 3, 1 + k / 2, C_GRY);
    E2();
  }
  if (kind == 2 && !WO->look) {  // Canada: maple leaves
    for (int k = 0; k < 5; k++) {
      int lx = XS(100 + k * 200), ly = TOP + 20 + RN(k + 5, a_max(1, GY - 70 - TOP));
      B2(lx, ly);
      for (int j = 0; j < 7; j++) for (int i = 0; i < 7; i++) if (MAPLE[j] & (0x40 >> i)) g_px(i, j, k % 2 ? C_RED : C_ORA);
      E2();
    }
  }
  if (v == 0) {
    pair(SP_DOG_ARMUP, kind == 1 ? 180 : 220, SP_CAT_ARMUP, kind == 1 ? 560 : 780);
    hand_flag(true, kind); hand_flag(false, kind);
  } else if (v == 1) {
    put(SP_CAT_WALK, XS(220), GY, false); put(SP_DOG_ARMUP, XS(560), GY, false);
    hand(true, &x, &y);
    if (CH) { B2(x, y); g_rect(0, -26, 1, 30, C_DBRN); flag(kind, 2, 1, -26, false); E2(); }
    if ((kind == 0 || kind == 3) && CH) {  // balloons for the 28th of October and the Swedish National Day
      static const uint8_t BCS[2][3] = {{HX(0xFF0000), HX(0xFFFFFF), HX(0x0055FF)}, {HX(0x0055AA), HX(0xFFAA00), HX(0x0055AA)}};
      const uint8_t *BC = BCS[kind == 3];
      int cx = KB.x + KB.w / 2;
      for (int k = 0; k < 3; k++) { int bx = cx - 14 + k * 14, byy = KB.y - 30 - (k % 2) * 8; g_line(cx, KB.y + 16, bx, byy, K); g_disc(bx, byy, 7, BC[k]); circle(bx, byy, 7, K); }
    }
  } else {
    int i = ppick(V / 3, 44);
    if (i >= 0) put(SP_CAT_ARMUP, (PLS[i].x0 + PLS[i].x1) / 2, PLS[i].y, false); else put(SP_CAT_ARMUP, XS(720), GY, true);
    put(SP_DOG_ARMUP, XS(kind == 1 ? 520 : kind == 3 ? 150 : 300), GY, false);
    hand_flag(true, kind); hand_flag(false, kind);
  }
}

static void a_valentine(void) {
  int v = V % 3, x, y;
  static const uint8_t HC[3] = {HX(0xFF0000), HX(0xFF0055), HX(0xAA0000)};
  for (int k = 0; k < 6; k++) {
    int hy = TOP + 6 + RN(k + 2, a_max(1, GY - 90 - TOP)) - (WO->look ? (int)((T / 40 + k * 30) % 40) : 0);
    int hx = a_clamp(XS(80 + k * 170), a_vis_l(hy) + 12, a_vis_r(hy) - 12);
    if (hy < TOP) continue;
    B2(hx, hy); heart(0, 0, 3 + k % 2, HC[k % 3]); E2();
  }
  if (v == 0) {
    pair(SP_DOG_ARMUP, 330, SP_CAT_STAND, 660); hand(true, &x, &y);
    if (CH) { g_line(x, y, x + 6, y - 22, K); B2(x + 6, y - 36); heart(0, 0, 5, C_RED); E2(); }
  } else if (v == 1) {
    pair(SP_DOG_SIT, 280, SP_CAT_SIT, 720);
    B2(XS(500), GY - 48); heart(0, 0, 7, C_RED); E2();
  } else {
    cat_up(V / 3, 760);
    put(SP_DOG_ARMUP, XS(260), GY, false); hand(true, &x, &y);
    if (CH) { B2(x, y - 16); heart(0, 0, 4, C_RED); E2(); }
  }
}

static void ghost(void) {  // the doggy under a sheet
  if (!CH) return;
  B2(DB.x, DB.y);
  for (int j = 0; j < 23; j++) { int hw = a_min(9, (30 + j * 6 + 5) / 10); g_rect(9 - hw, 2 + j, hw * 2, 1, WH); g_px(8 - hw, 2 + j, K); g_px(9 + hw, 2 + j, K); }
  g_rect(7, 1, 4, 1, K);
  for (int i = -9; i <= 9; i += 3) g_px(9 + i, 24 + ((i / 3) % 2 ? 1 : 0), K);
  g_rect(6, 7, 2, 3, K); g_rect(11, 7, 2, 3, K); g_rect(8, 12, 3, 2, K);
  E2();
}
static void witch_hat(void) { for (int j = 0; j < 7; j++) crect(false, 7 - j, -7 + j, j * 2 + 1, 1, K); crect(false, -1, 0, 17, 1, K); crect(false, 5, -2, 5, 1, C_PURP); }
static void a_halloween(void) {
  int v = V % 3;
  occ(XS(v == 1 ? 520 : 60) - 20, XS(v == 1 ? 520 : 60) + 20);
  B2(XS(v == 1 ? 520 : 60), GY); pumpkin(0, 0, true); E2();
  B2(XS(v == 1 ? 960 : 950), GY - 2); pumpkin(0, 0, v != 2); E2();
  for (int k = 0; k < 3; k++) {  // bats
    int bx = XS(200 + k * 300) + (WO->look ? sn(1500, RAD(k * 2000), 10) : 0), by = TOP + 14 + k * 9;
    int fl = (T / 150 + k) % 2 ? -2 : 1;
    B2(bx, by);
    g_line(-6, fl, -1, 0, K); g_line(1, 0, 6, fl, K); g_line(-5, fl + 1, -2, 1, K); g_line(2, 1, 5, fl + 1, K);
    g_rect(-1, -1, 3, 3, K); g_px(-1, -2, K); g_px(1, -2, K);
    E2();
  }
  if (v == 0) {
    put(SP_DOG_STAND, XS(330), GY, false); ghost();
    put(SP_CAT_STAND, XS(680), GY, true); witch_hat();
  } else if (v == 1) {
    put(SP_DOG_SIT, XS(330), GY, false);
    put(SP_CAT_STAND, XS(720), GY - 44, true); witch_hat();
    if (CH) { B2(KB.x - 10, KB.y + KB.h - 6); g_line(0, 0, 26, 0, C_BRN); g_line(0, 1, 26, 1, C_BRN); for (int j = -2; j <= 2; j++) g_line(26, 0, 32, j * 2, C_GOLD); E2(); }
  } else {
    put(SP_CAT_ARMUP, XS(260), GY - 8, false); witch_hat();
    put(SP_DOG_STAND, XS(620), GY, true); ghost();
  }
}

static void a_fireworks(void) {
  int v = V % 3, x, y;
  fireworks(4);
  if (v == 0) pair(SP_DOG_ARMUP, 250, SP_CAT_ARMUP, 750);
  else if (v == 1) { put(SP_DOG_SIT, XS(380), GY, false); put(SP_CAT_SIT, DB.x + DB.w + 16, GY, false); }
  else {
    put(SP_CAT_ARMUP, XS(280), GY, false); put(SP_DOG_SIT, XS(720), GY, true);
    hand(false, &x, &y);
    if (CH) { B2(x, y - 2); g_line(0, 0, 0, 6, K); for (int k = 0; k < 8; k++) { int32_t a = k * 8192; g_px(ca(a, 4), sa(a, 4) - 2, k % 2 ? WH : C_GOLD); } g_px(0, -2, WH); E2(); }
  }
}

static void a_moonroof(void) {
  int v = V % 3, hx, hw, hb, ax, ay;
  house(&hx, &hw, &hb); apex(&ax, &ay);
  int wt = hb - (hw * 55 + 50) / 100, ry = a_max(TOP + 44, ay + 4);
  int ox = (RND ? 222 : 184) - 4, oy = H * 54 / 100 + 2;  // an owl in the tree
  B2(ox, oy);  // round body, ear tufts, big eyes, beak, on a branch
  g_rect(-7, 2, 15, 1, C_DBRN);
  g_disc(0, -4, 5, K); g_disc(0, -4, 4, C_BRN);
  g_rect(-4, -9, 2, 2, K); g_rect(3, -9, 2, 2, K);
  g_rect(-3, -6, 2, 2, WH); g_rect(2, -6, 2, 2, WH); g_px(-2, -5, K); g_px(2, -5, K);
  g_rect(0, -4, 1, 2, C_ORA); g_rect(-4, -4, 1, 4, C_DBRN); g_rect(4, -4, 1, 4, C_DBRN); g_px(-1, -1, C_GOLD); g_px(1, -1, C_GOLD);
  g_rect(-2, 1, 2, 1, C_GOLD); g_rect(1, 1, 2, 1, C_GOLD);
  E2();
  for (int j = 0; j < 5; j++) {  // fireflies
    int fx = XS(100 + j * 200), fy = GY - 30 - RN(j + 30, 40) + (WO->look ? sn(2000, RAD(j * 1000), 4) : 0);
    g_rect(fx, fy, 2, 2, C_YEL); g_rect(fx - 2, fy, 2, 2, C_GOLD);
  }
  if (v == 0 && ry < wt - 2) {  // kitty on the roof near the eave, doggy asleep behind the window
    int rx = ax + (int)((int32_t)(ry - ay) * (hw / 2 + 3) / a_max(1, wt - ay));
    put(SP_CAT_SIT, rx, ry, false);
    g_text("Z", hx + 14, hb - 42, 2, C_GOLD, K);  // behind the window
    return;
  }
  if (v == 2) { put(SP_DOG_LIE, XS(350), GY, false); if (CH) zzz(DB.x + 40, DB.y + 18, 2); put(SP_CAT_SIT, XS(720), GY, false); }
  else { put(SP_DOG_SIT, XS(380), GY, false); put(SP_CAT_SIT, DB.x + DB.w + 18, GY, false); }
}

static void capek(int x) {  // Mr Capek visiting: cap, round glasses, pipe
  B2(x, GY);
  g_rect(-5, -30, 10, 22, C_DGRY); g_rect(-4, -8, 3, 8, K); g_rect(1, -8, 3, 8, K); g_rect(-5, -30, 10, 1, K);
  g_disc(0, -35, 5, HX(0xFFAA55)); g_rect(-6, -41, 12, 3, C_DGRY); g_rect(-6, -39, 3, 1, C_DGRY);
  for (int ex = -2; ex <= 2; ex += 4) { g_px(ex - 1, -36, K); g_px(ex + 1, -36, K); g_px(ex, -37, K); g_px(ex, -35, K); }
  g_line(3, -32, 8, -30, C_BRN); g_rect(7, -32, 2, 2, C_BRN);
  E2();
}
static void a_party(bool anniv) {
  int v = V % 3;
  static const uint8_t PC[4] = {HX(0xFF0000), HX(0xFFAA00), HX(0x0055FF), HX(0x00AA00)};
  int py = TOP + 2;
  g_line(0, py - 1, W, py - 1, K);
  for (int xx = 0; xx < W; xx += 10) { uint8_t c = PC[(xx / 10) % 4]; for (int j = 0; j < 7; j++) g_rect(xx + j / 2, py + j, 8 - j / 2 * 2, 1, c); }
  for (int k = 0; k < 10; k++) {
    int cy = TOP + 14 + RN(k + 7, a_max(1, GY - 70 - TOP)) + (WO->look ? (int)((T / 30 + k * 13) % 30) : 0);
    g_rect(a_clamp(XS(RN(k, 1000)), a_vis_l(cy) + 4, a_vis_r(cy) - 8), cy, 4, 4, PC[k % 4]);
  }
  int R0 = R, cx = XS(940);
  if (anniv) R = XS(860);
  // the banner
  const char *l1 = anniv ? "1 YEAR" : "100 DAYS!", *l2 = anniv ? "TOGETHER" : NULL;
  int lw = a_max(g_text_w(l1, 2), l2 ? g_text_w(l2, 2) : 0) + 12, lh = l2 ? 38 : 22, lx = W / 2 - lw / 2, ly = py + 12;
  g_rect(lx, ly, lw, lh, K); g_rect(lx + 2, ly + 2, lw - 4, lh - 4, C_DRED); g_rect(lx + 2, ly + 2, lw - 4, 1, C_RED);
  g_text(l1, W / 2 - g_text_w(l1, 2) / 2, ly + 4, 2, WH, 0);
  if (l2) g_text(l2, W / 2 - g_text_w(l2, 2) / 2, ly + 20, 2, WH, 0);
  if (anniv) { capek(cx); occ(cx - 12, cx + 12); }
  // the cake on a small table
  int tx = XS(v == 2 ? 300 : 500);
  occ(tx - 24, tx + 24);
  B2(tx, GY);
  g_box(-12, -11, 24, 2, C_BRN); g_rect(-10, -9, 2, 9, C_DBRN); g_rect(8, -9, 2, 9, C_DBRN);
  g_box(-8, -19, 16, 8, C_PINK); g_rect(-7, -16, 14, 2, WH);
  for (int j = 0; j < (anniv ? 1 : 3); j++) { int cx = anniv ? 0 : -4 + j * 4; g_rect(cx, -23, 1, 4, WH); g_px(cx, -24, C_ORA); }
  E2();
  if (v == 0) { put(SP_DOG_ARMUP, tx - 52, GY, false); put(SP_CAT_ARMUP, tx + 52, GY, true); }
  else if (v == 1) { put(SP_DOG_STAND, tx - 36, GY, false); put(SP_CAT_SIT, XS(900), GY, true); }
  else { put(SP_DOG_WALK, XS(800), GY - 6, true); put(SP_CAT_WALK, tx + 54, GY, false); }
  hat(true, C_RED); hat(false, C_BLU);
  R = R0;
}

// ---------------------------------------------------------------- home acts
static void a_breakfast(void) {
  int v = V % 3, x, y;
  table(500);
  int tc = (TX0 + TX1) / 2;
  if (v == 0) {
    put(SP_DOG_SIT, TX0 - 16, GY, false); put(SP_CAT_SIT, TX1 + 16, GY, true);
    B2(tc, TY); cup(-10, 0, WH); cup(5, 0, C_BLU); g_box(-3, -3, 6, 3, C_GOLD); E2();
  } else if (v == 1) {
    put(SP_CAT_SIT, TX1 - 12, TY, true); put(SP_DOG_ARMUP, TX0 - 20, GY, false);
    hand(true, &x, &y);
    if (CH) { B2(x, y); cup(-1, 0, WH); steam(1, -5); E2(); }
    B2(tc - 6, TY); cup(0, 0, C_BLU); E2();
  } else {
    put(SP_DOG_LIE, TX0 - 35, GY, false); put(SP_CAT_SIT, TX1 + 16, GY, true);
    if (CH) zzz(DB.x + 40, DB.y + 18, 2);
    B2(tc, TY); cup(4, 0, C_BLU); steam(6, -5); g_rect(-9, -1, 8, 1, WH); E2();
  }
}

static void pot(int x, int y) {
  g_box(x - 7, y - 8, 14, 8, C_RED); g_rect(x - 9, y - 6, 2, 2, K); g_rect(x + 7, y - 6, 2, 2, K);
  g_rect(x - 6, y - 9, 12, 1, K); g_rect(x - 1, y - 10, 2, 1, K); steam(x - 3, y - 11); steam(x + 3, y - 12);
}
static void a_cook(void) {
  int v = V % 3, x, y;
  table(500);
  int tc = (TX0 + TX1) / 2;
  B2(tc, TY); pot(0, 0); E2();
  if (v == 0) {
    put(SP_DOG_ARMUP, TX0 - 12, GY, false); hand(true, &x, &y);
    if (CH) g_line(x, y, tc - 6, TY - 12, C_BRN), g_line(x + 1, y, tc - 5, TY - 12, C_BRN);
    put(SP_CAT_STAND, TX1 + 18, GY, true);
  } else if (v == 1) {
    put(SP_CAT_ARMUP, TX0 - 14, GY, false); hand(false, &x, &y);
    if (CH) { g_line(x, y, x - 6, y + 12, C_BRN); g_line(x + 1, y, x - 5, y + 12, C_BRN); g_rect(x - 9, y + 11, 6, 3, C_BRN); }
    put(SP_DOG_ARMUP, TX1 + 20, GY, true); hand(true, &x, &y);
    if (CH) { B2(x, y); g_box(-4, -4, 9, 4, WH); E2(); }
  } else {
    put(SP_DOG_SIT, TX0 - 16, GY, false); put(SP_CAT_SIT, TX1 + 16, GY, true);
    B2(tc, TY); g_box(-16, -3, 7, 3, WH); g_box(9, -3, 7, 3, WH); E2();
  }
}

static void lids(void) {  // tired eyes
  int ey = KID == SP_CAT_SIT ? 9 : 7;
  if (KID == SP_CAT_LIE) return;
  crect(false, 1, ey, 3, 1, C_PURP); crect(false, 10, ey, 3, 1, C_PURP);
}
static void a_tired(void) {
  int v = V % 3;
  if (v == 0) {
    put(SP_DOG_SIT, XS(280), GY, false);
    B2(DB.x + DB.w + 6, GY); cup(0, 0, WH); steam(2, -5); E2();
    put(SP_CAT_SIT, XS(740), GY, true); lids();
  } else if (v == 1) {
    put(SP_DOG_LIE, XS(200), GY, true);
    if (CH) zzz(DB.x + 4, DB.y + 18, 2);
    cat_up(V / 3, 820); lids();
  } else {
    table(560);
    put(SP_DOG_SIT, TX1 + 16, GY, true);
    B2(TX1 - 12, TY); cup(0, 0, WH); steam(2, -5); E2();
    put(SP_CAT_LIE, TX0 - 30, GY, false);
  }
}

static void blanket(int bx, uint8_t c) { B2(bx + 16, GY - 13); g_rect(0, -1, 22, 8, c); g_rect(0, -1, 22, 1, WH); g_rect(22, -1, 1, 8, K); E2(); }
static void a_sleep(void) {  // the scene's beds: mattress bedNx+1..+60, pillow on the left
  int v = V % 3;
  int b1 = SI->bed1x ? SI->bed1x : ST(22), b2 = SI->bed2x ? SI->bed2x : ST(108);
  bool dog1 = v != 1;
  put(SP_DOG_LIE, (dog1 ? b1 : b2) + 34, SI->bedy ? SI->bedy + 4 : GY - 7, true);
  blanket(dog1 ? b1 : b2, dog1 ? C_RED : C_BLU);
  if (CH) zzz(DB.x + 4, DB.y + 12, 3);
  int i = v == 2 ? ppick(0, 30) : -1;
  if (i >= 0) put(SP_CAT_SIT, (PLS[i].x0 + PLS[i].x1) / 2, PLS[i].y, false);
  else {
    put(SP_CAT_LIE, (dog1 ? b2 : b1) + 28, SI->bedy ? SI->bedy + 4 : GY - 7, true);
    blanket(dog1 ? b2 : b1, dog1 ? C_BLU : C_RED);
  }
  if (CH) zzz(KB.x + 4, KB.y + (i >= 0 ? 0 : 14), 2);
}

static void a_floorwash(void) {
  int v = V % 3, x, y;
  for (int xx = L; xx < R; xx += 6) g_rect(xx, GY + 3 + (xx / 6) % 2, 3, 1, C_CYAN);
  if (v == 0) {
    B2(XS(300), GY); g_rect(-18, -1, 36, 2, C_GRY); E2();
    put(SP_DOG_LIE, XS(300), GY - 2, false);
    put(SP_CAT_STAND, XS(820), GY, true);
    B2(KB.x - 14, GY); bucket(0, 0, C_CYAN); E2();
    for (int j = 0; j < 4; j++) { B2(DB.x - 4 + j * 12, GY - 2 - (j % 2) * 3); circle(0, 0, 2, WH); E2(); }
  } else if (v == 1) {
    put(SP_CAT_SIT, XS(230), GY, false);
    B2(KB.x + KB.w + 8, GY); g_box(-4, -3, 9, 3, C_BRN); for (int i = -3; i < 5; i += 2) g_px(i, 0, C_GOLD); E2();
    put(SP_DOG_ARMUP, XS(740), GY, true); hand(true, &x, &y);
    if (CH) { B2(x, y); bucket(0, 0, C_CYAN); E2(); }
  } else {
    put(SP_DOG_SIT, XS(240), GY, false); cat_up(V / 3, 840);
    B2(DB.x + DB.w + 12, GY); bucket(0, 0, C_CYAN); E2();
    for (int j = 0; j < 5; j++) { int sx = XS(120 + j * 190), sy = GY + 4; g_rect(sx - 4, sy, 9, 1, WH); g_rect(sx, sy - 4, 1, 9, WH); }
  }
}

static void a_letter(void) {
  int v = V % 3, x, y;
  if (v == 0) {
    table(500);
    put(SP_CAT_SIT, TX0 - 14, GY, false); put(SP_DOG_SIT, TX1 + 16, GY, true);
    B2(TX0 + 2, TY - 2); paper(0, -6); g_line(9, -12, 6, -6, C_DBLU); E2();
  } else if (v == 1) {
    put(SP_DOG_ARMUP, XS(300), GY, false); hand(true, &x, &y);
    if (CH) { B2(x - 4, y - 18); paper(0, 0); E2(); }
    put(SP_CAT_SIT, XS(730), GY, true);
  } else {
    put(SP_DOG_LIE, XS(330), GY, false);
    B2(DB.x + DB.w + 4, GY); paper(0, -8); g_line(10, -12, 7, -5, C_DBLU); E2();
    cat_up(V / 3, 850);
    B2(DB.x - 22, GY); g_box(0, -6, 10, 6, WH); g_line(0, -6, 5, -3, K); g_line(5, -3, 9, -6, K); g_rect(7, -5, 2, 2, C_RED); E2();
  }
}

static void a_storm(void) {
  int v = V % 3, x, y;
  table(560);
  if (v != 2) { B2(TX0 + 12, TY); candle(0, 0); E2(); }
  if (v == 0) {
    put(SP_CAT_ARMUP, TX0 - 46, GY, false); put(SP_DOG_STAND, KB.x + KB.w + 2, GY, false);
  } else if (v == 1) {
    put(SP_DOG_SIT, TX0 - 56, GY, false); put(SP_CAT_SIT, DB.x + DB.w + 12, GY, true);
    int bx = DB.x - 4, bw = KB.x + KB.w + 4 - bx;
    if (CH) { g_rect(bx, GY - 22, bw, 22, C_DRED); for (int i = 0; i < bw; i += 8) g_rect(bx + i, GY - 22, 4, 22, C_RED); g_rect(bx, GY - 22, bw, 2, K); }
  } else {
    cat_up(V / 3, 850);
    put(SP_DOG_ARMUP, TX0 - 22, GY, false); hand(true, &x, &y);
    if (CH) { B2(x, y + 6); candle(0, 0); E2(); }
  }
}

static void tree(int x, int b) {  // 1x Christmas tree, b = base
  for (int k = 0; k < 7; k++) {
    int yy = b - 10 - k * 10, w = 26 - k * 3;
    for (int j = 0; j < 11; j++) g_rect(x - w + j * 6 / 10, yy - j, 2 * w - j * 12 / 10, 1, k % 2 ? C_DGRN : C_GRN);
  }
  B2(x, b); g_box(-4, -5, 8, 5, C_DRED); E2();
  static const uint8_t LC[4] = {HX(0xFF0000), HX(0x0055FF), HX(0xFFFFFF), HX(0xFFAA00)};
  for (int k = 0; k < 18; k++) {
    int ly = b - 76 + RN(k + 3, 64), lx = x - 20 + RN(k, 40);
    if (a_abs(lx - x) * 10 < 230 - (b - 10 - ly) * 3) g_rect(lx, ly, 3, 3, LC[k % 4]);
  }
  int ty = b - 84;
  g_rect(x - 3, ty, 7, 1, C_GOLD); g_rect(x, ty - 3, 1, 7, C_GOLD); g_rect(x - 1, ty - 1, 3, 3, C_YEL);
}
static void wall_garland(bool leaves) {
  static const uint8_t LC[3] = {HX(0xFF5500), HX(0xFFAA00), HX(0xAA0000)};
  int gb = TOP + 6;
  for (int xx = 0; xx < W; xx++) {
    int yy = gb + sa((int32_t)xx * 3 * 32768 / W, 4);
    g_rect(xx, yy, 1, 2, leaves ? C_BRN : C_DGRN);
    if (xx % 9 == 0) {
      if (leaves) { g_rect(xx - 1, yy + 2, 4, 4, LC[(xx / 9) % 3]); g_px(xx, yy + 6, LC[(xx / 9) % 3]); }
      else g_rect(xx, yy + 2, 3, 3, ((T / 500 + xx / 9) % 2) ? C_RED : C_GOLD);
    }
  }
}
static void a_xmas(void) {
  int v = V % 3, x, y, tx = a_max(L + 28, ST(v == 1 ? 30 : 26));
  wall_garland(false);
  tree(tx, GY - 2);
  B2(tx, GY); present(-22, 0, 8, C_RED); present(-12, 0, 6, C_BLU); present(10, 0, 8, C_PURP); E2();
  int cx = ST(v == 2 ? 120 : 72);  // the carp in the tub (Czech Christmas)
  occ(cx - 20, cx + 20); occ(tx - 26, tx + 26);
  B2(cx, GY);
  g_box(-10, -8, 20, 8, C_GRY); g_rect(-9, -7, 18, 3, C_BLU); g_rect(-3, -7, 7, 2, HX(0x555500)); g_px(4, -7, K); g_px(-4, -7, HX(0x555500));
  E2();
  if (v == 0) {
    put(SP_CAT_ARMUP, tx + 36, GY, true); hand(false, &x, &y);
    if (CH) { g_disc(x + 2, y - 4, 4, C_RED); g_rect(x + 1, y - 9, 2, 2, C_GOLD); }
    put(SP_DOG_ARMUP, ST(150), GY, true); hand(true, &x, &y);
    if (CH) { B2(x - 3, y); present(0, 0, 7, C_RED); E2(); }
  } else if (v == 1) {
    put(SP_DOG_SIT, ST(108), GY, false); put(SP_CAT_SIT, DB.x + DB.w + 46, GY, true);
    B2(DB.x + DB.w + 10, GY); present(0, 0, 8, C_GOLD); E2();
  } else {
    put(SP_DOG_STAND, cx + 50, GY, true);
    put(SP_CAT_SIT, tx + 4, GY, false);
  }
}

static void mitre(void) {  // St Nicholas: white robe, red mitre, golden crozier
  int sw = DB.w / 2;
  crect(true, 5, 10, 9, 13, WH); crect(true, 5, 10, 1, 13, K); crect(true, 13, 10, 1, 13, K); crect(true, 9, 11, 1, 12, C_GOLD);
  for (int r = 0; r < 8; r++) { int hw = r * 5 / 8; crect(true, 7 - hw, -8 + r, hw * 2 + 1, 1, C_RED); }
  crect(true, 7, -6, 1, 6, C_GOLD); crect(true, 5, -4, 5, 1, C_GOLD);
  cline(true, sw + 1, -4, sw + 1, 24, C_GOLD); cline(true, sw + 1, -4, sw + 3, -6, C_GOLD); cline(true, sw + 3, -6, sw + 4, -4, C_GOLD);
}
static void wings(void) {
  for (int j = 0; j < 5; j++) { crect(false, 1 - j, 9 + j, 2 + j / 2, 1, C_GOLD); crect(false, 12 + j / 2, 9 + j, 2 + j / 2, 1, C_GOLD); }
}
static void a_mikulas(void) {
  int v = V % 3;
  if (v == 0) { pair(SP_DOG_STAND, 320, SP_CAT_STAND, 680); mitre(); wings(); }
  else if (v == 1) {
    int i = ppick(V / 3, 44);
    if (i >= 0) put(SP_CAT_STAND, (PLS[i].x0 + PLS[i].x1) / 2, PLS[i].y, false); else put(SP_CAT_STAND, XS(250), GY, false);
    wings();
    put(SP_DOG_STAND, XS(720), GY, true); mitre();
    B2(DB.x - 12, GY);  // the sack: round bottom, tied neck, flared top
    g_disc(0, -7, 7, K); g_disc(0, -7, 6, C_BRN); g_rect(-3, -17, 6, 5, K); g_rect(-2, -16, 4, 4, C_BRN);
    g_rect(-5, -20, 10, 4, K); g_rect(-4, -19, 8, 2, C_BRN); g_rect(-3, -14, 6, 1, C_GOLD); g_px(-3, -9, C_GOLD); g_px(-2, -10, C_GOLD);
    E2();
  } else {
    put(SP_DOG_STAND, XS(300), GY, false); mitre();
    put(SP_CAT_ARMUP, XS(720), GY, true);  // a little devil (cert)
    crect(false, 2, -2, 1, 3, K); crect(false, 12, -2, 1, 3, K); crect(false, 1, -3, 1, 1, K); crect(false, 13, -3, 1, 1, K);
    cline(false, 4, 18, -2, 14, C_RED); crect(false, -3, 12, 2, 2, C_RED);
  }
}

static void a_thanks(void) {
  int v = V % 3, x, y;
  wall_garland(true);
  table(v == 1 ? 600 : 500);
  int tc = (TX0 + TX1) / 2;
  B2(tc, TY);  // the feast
  g_disc(-8, -2, 3, C_GOLD); g_rect(-11, -1, 7, 1, C_BRN); g_box(5, -3, 6, 3, C_GOLD);
  if (v != 1) { g_rect(-6, -1, 12, 1, WH); g_disc(0, -5, 5, C_BRN); g_disc(-4, -3, 3, C_BRN); g_rect(4, -11, 1, 4, WH); g_rect(6, -11, 1, 4, WH); }
  E2();
  if (v == 0) { put(SP_DOG_SIT, TX0 - 16, GY, false); put(SP_CAT_SIT, TX1 + 16, GY, true); }
  else if (v == 1) {
    put(SP_DOG_ARMUP, TX0 - 22, GY, false); hand(true, &x, &y);
    if (CH) { B2(x, y); g_rect(-7, 0, 14, 1, WH); g_disc(0, -4, 5, C_BRN); g_rect(4, -10, 1, 4, WH); E2(); }
    put(SP_CAT_SIT, TX1 + 16, GY, true);
  } else {
    put(SP_DOG_LIE, TX0 - 35, GY, false); put(SP_CAT_SIT, TX1 + 16, GY, true);
    if (CH) zzz(DB.x + 38, DB.y + 18, 2);
  }
}

// ---------------------------------------------------------------- 1.1: Swedish days, St Patrick's Day, Lunar New Year
static const uint8_t FL4[4] = {HX(0xFF0000), HX(0xFFFF00), HX(0xFFFFFF), HX(0x0055FF)};  // wildflowers
// Props as rect lists {x, y, w, h, colour index} (data is smaller than code): rl() at 2x inside B2, mirrored by MD
// about the prop's own origin (ox, oy); crl() on a character (its sprite px, mirrored with it).
enum { Q_K, Q_WH, Q_RED, Q_DRED, Q_ORA, Q_GOLD, Q_YEL, Q_SEB, Q_GRN, Q_DGRN, Q_PINK, Q_DGRY, Q_DBRN, Q_ALM };
static const uint8_t QC[14] = {C_BLACK, C_WHITE, HX(0xFF0000), HX(0xAA0000), HX(0xFF5500), HX(0xFFAA00), HX(0xFFFF00), HX(0x0055AA),
  HX(0x00AA00), HX(0x005500), HX(0xFF0055), HX(0x555555), HX(0x550000), HX(0xFFAA55)};
typedef int8_t Q[5];
static void rl(const Q *r, int n, int ox, int oy) {
  for (; n-- > 0; r++) g_rect(ox + (MD < 0 ? 1 - (*r)[0] - (*r)[2] : (*r)[0]), oy + (*r)[1], (*r)[2], (*r)[3], QC[(*r)[4]]);
}
static void crl(bool dog, const Q *r, int n, int x, int y) { for (; n-- > 0; r++) crect(dog, x + (*r)[0], y + (*r)[1], (*r)[2], (*r)[3], QC[(*r)[4]]); }
static const Q Q_HATS[12] = {  // the St Patrick's top hat; the Swedish student cap
  {0, -8, 9, 7, Q_K}, {-2, -2, 13, 3, Q_K}, {1, -7, 7, 6, Q_GRN}, {-1, -1, 11, 1, Q_DGRN}, {1, -2, 7, 1, Q_K}, {4, -2, 1, 1, Q_GOLD},
  {0, -5, 9, 4, Q_K}, {0, -2, 11, 3, Q_K}, {1, -4, 7, 3, Q_WH}, {0, -1, 10, 1, Q_K}, {1, -2, 7, 1, Q_K}, {4, -2, 1, 1, Q_GOLD}};
static const Q Q_LANT[14] = {  // a red lantern; a paper moon's cap and face
  {-2, 0, 5, 2, Q_GOLD}, {-4, 2, 9, 7, Q_K}, {-3, 1, 7, 9, Q_K}, {-3, 2, 7, 7, Q_RED}, {-1, 2, 1, 7, Q_DRED}, {1, 2, 1, 7, Q_DRED}, {-2, 9, 5, 2, Q_GOLD}, {0, 11, 1, 3, Q_GOLD},
  {-1, 0, 3, 1, Q_K}, {-1, 4, 1, 1, Q_K}, {1, 4, 1, 1, Q_K}, {-1, 6, 1, 1, Q_K}, {1, 6, 1, 1, Q_K}, {0, 7, 1, 1, Q_K}};
static const Q Q_BERRY[17] = {  // a bowl of strawberries and a strawberry cake
  {-13, -3, 10, 3, Q_K}, {-12, -2, 8, 1, Q_WH}, {-12, -5, 2, 2, Q_RED}, {-12, -6, 1, 1, Q_GRN}, {-10, -6, 2, 2, Q_RED}, {-10, -7, 1, 1, Q_GRN},
  {-8, -5, 2, 2, Q_RED}, {-8, -6, 1, 1, Q_GRN}, {-6, -6, 2, 2, Q_RED}, {-6, -7, 1, 1, Q_GRN},
  {2, -6, 11, 6, Q_K}, {3, -5, 9, 4, Q_WH}, {3, -4, 9, 1, Q_PINK}, {3, -8, 2, 2, Q_RED}, {6, -8, 2, 2, Q_RED}, {9, -8, 2, 2, Q_RED}, {11, -8, 2, 2, Q_RED}};
static const Q Q_CRAY[5] = {{-2, -2, 6, 3, Q_K}, {-1, -1, 4, 1, Q_RED}, {-3, -3, 2, 2, Q_RED}, {-3, 0, 2, 1, Q_RED}, {3, -1, 2, 1, Q_DRED}};
static const Q Q_LUSSE[6] = {{-1, -5, 6, 4, Q_K}, {0, -4, 4, 1, Q_GOLD}, {1, -3, 3, 1, Q_GOLD}, {0, -2, 4, 1, Q_GOLD}, {0, -4, 1, 1, Q_DBRN}, {3, -2, 1, 1, Q_DBRN}};
static const Q Q_WAND[4] = {{0, -10, 1, 11, Q_K}, {-3, -13, 7, 1, Q_GOLD}, {0, -16, 1, 7, Q_GOLD}, {-1, -14, 3, 3, Q_YEL}};
static const Q Q_BAKE[8] = {  // the flour bag; rolled-out dough
  {-4, -8, 9, 8, Q_K}, {-3, -7, 7, 6, Q_WH}, {-2, -11, 5, 4, Q_K}, {-1, -10, 3, 2, Q_WH}, {-1, -8, 3, 1, Q_K}, {-3, -5, 7, 2, Q_SEB},
  {-9, -3, 16, 3, Q_K}, {-8, -2, 14, 1, Q_ALM}};
static const Q Q_SEMLA[9] = {{-3, -4, 7, 4, Q_K}, {-2, -3, 5, 2, Q_GOLD}, {-4, -7, 9, 3, Q_K}, {-3, -6, 7, 2, Q_WH}, {-2, -5, 1, 1, Q_ALM},
  {-2, -9, 5, 3, Q_K}, {-1, -8, 3, 1, Q_GOLD}, {-1, -9, 1, 1, Q_WH}, {1, -9, 1, 1, Q_WH}};
static const Q Q_POT[13] = {  // the gold heap (then the black pot), the rim and feet
  {-6, -14, 13, 4, Q_K}, {-4, -16, 9, 2, Q_K}, {-5, -13, 11, 3, Q_GOLD}, {-3, -15, 7, 2, Q_GOLD},
  {-4, -13, 1, 1, Q_YEL}, {-2, -15, 1, 1, Q_YEL}, {0, -13, 1, 1, Q_YEL}, {2, -15, 1, 1, Q_YEL}, {4, -13, 1, 1, Q_YEL},
  {-7, -10, 15, 2, Q_DGRY}, {-5, -1, 2, 2, Q_K}, {4, -1, 2, 2, Q_K}, {-3, -6, 1, 1, Q_DGRY}};
static const Q Q_DRAGON[24] = {
  {-12, -13, 4, 14, Q_K}, {-11, -12, 2, 12, Q_GOLD}, {-8, -14, 15, 12, Q_K}, {-7, -13, 13, 10, Q_RED},       // mane, head
  {5, -10, 8, 8, Q_K}, {6, -9, 6, 6, Q_RED}, {10, -8, 1, 1, Q_K}, {-7, -3, 19, 4, Q_K}, {-6, -2, 17, 2, Q_GOLD},  // snout, jaw
  {5, -3, 1, 1, Q_WH}, {7, -3, 1, 1, Q_WH}, {9, -3, 1, 1, Q_WH}, {11, -3, 1, 1, Q_WH},                          // teeth
  {-2, -17, 7, 7, Q_K}, {-1, -16, 5, 5, Q_WH}, {2, -15, 2, 2, Q_K}, {-7, -19, 2, 6, Q_GOLD}, {-4, -20, 2, 4, Q_GOLD},  // eye, horns
  {-5, 1, 2, 2, Q_WH}, {-2, 1, 2, 2, Q_WH}, {1, 1, 2, 2, Q_WH}, {4, 1, 2, 2, Q_WH}, {7, 1, 2, 2, Q_WH}, {-11, 0, 3, 1, Q_K}};
static const Q Q_LNY[14] = {  // the firecracker string; a red envelope
  {0, 0, 1, 14, Q_K}, {-3, 2, 3, 2, Q_RED}, {-1, 2, 1, 1, Q_GOLD}, {1, 5, 3, 2, Q_RED}, {1, 5, 1, 1, Q_GOLD}, {-3, 8, 3, 2, Q_RED}, {-1, 8, 1, 1, Q_GOLD},
  {1, 11, 3, 2, Q_RED}, {1, 11, 1, 1, Q_GOLD}, {-3, 14, 3, 2, Q_RED}, {-1, 14, 1, 1, Q_GOLD},
  {-3, -8, 6, 8, Q_K}, {-2, -7, 4, 6, Q_RED}, {-1, -5, 2, 2, Q_GOLD}};
// the top of a character's head in its own sprite px (left end x, top row y); false = no head wear now
static bool headtop(bool dog, int *x, int *y) {
  SprId id = dog ? DID : KID;
  *x = id == SP_DOG_LIE ? 24 : dog ? 3 : 2;
  *y = id == SP_DOG_LIE ? 15 : id == SP_DOG_SIT ? 8 : id == SP_CAT_SIT ? 5 : dog ? 2 : 3;
  return CH && id != SP_CAT_LIE && (dog ? DB.w : KB.w);
}
enum { HW_FLOWERS, HW_CANDLES, HW_STAR, HW_PAPER, HW_TOPHAT, HW_CAP };
static void headwear(bool dog, int kind) {
  int x, y;
  if (!headtop(dog, &x, &y)) return;
  if (kind <= HW_CANDLES) {  // a wreath: midsummer flowers, or lingonberry leaves with four lit candles (Lucia)
    if (kind) for (int i = 0; i < 4; i++) { int cx = x + 1 + i * 2; crect(dog, cx - 1, y - 6, 3, 5, K); crect(dog, cx, y - 5, 1, 4, WH); crect(dog, cx, y - 7, 1, 2, C_YEL); crect(dog, cx, y - 8, 1, 1, C_ORA); }
    crect(dog, x - 1, y - 2, 11, 3, K); crect(dog, x, y - 1, 9, 1, kind ? C_DGRN : C_GRN);
    for (int i = 0; i < 5; i++) crect(dog, x + i * 2, y - 2 + (i & 1), 1, 1, kind ? C_RED : FL4[(i + dog) % 4]);
  } else if (kind <= HW_PAPER) {  // a cone: the star boy's tall white hat with gold stars, or a party paper hat
    int n = kind == HW_STAR ? 11 : 7;
    crect(dog, x + 4, y - n - 1, 1, 1, K);
    for (int j = 0; j < n; j++) {
      int hw = j * 3 / n, yy = y - n + j;
      crect(dog, x + 3 - hw, yy, 2 * hw + 3, 1, K);
      crect(dog, x + 4 - hw, yy, 2 * hw + 1, 1, kind == HW_STAR ? WH : (j / 2) % 2 ? C_YEL : dog ? C_BLU : C_PINK);
    }
    if (kind == HW_STAR) { crect(dog, x + 4, y - 8, 1, 1, C_GOLD); crect(dog, x + 3, y - 4, 1, 1, C_GOLD); crect(dog, x + 5, y - 3, 1, 1, C_GOLD); }
  } else {  // a brimmed hat: the green St Patrick's top hat, or the white Swedish student cap (Valborg)
    crl(dog, Q_HATS + (kind == HW_TOPHAT ? 0 : 6), 6, x, y);
  }
}
// a white gown with a red sash (Lucia and the star boy); standing poses only
static void gown(bool dog) {
  SprId id = dog ? DID : KID;
  if (id == SP_DOG_SIT || id == SP_DOG_LIE || id == SP_CAT_SIT || id == SP_CAT_LIE) return;
  int cx = dog ? 8 : 6;
  for (int j = 0; j < 9; j++) { int hw = 2 + j / 3; crect(dog, cx - hw - 1, 10 + j, 2 * hw + 3, 1, K); crect(dog, cx - hw, 10 + j, 2 * hw + 1, 1, WH); }
  crect(dog, cx - 4, 19, 9, 1, K); crect(dog, cx - 2, 13, 5, 1, C_RED);
}
// a dab of cream or flour on the doggy's nose
static void nose_dab(void) {
  int oy = DID == SP_DOG_SIT ? 6 : 0;
  if (DID != SP_DOG_LIE) { crect(true, 14, 2 + oy, 4, 4, K); crect(true, 15, 3 + oy, 2, 2, WH); }
}
// a table of our own (garden), 2x, with an optional cloth; sets TX0..TX1 @ TY
static void table_own(int c, uint8_t cloth) {
  TX0 = c - 30; TX1 = c + 29; TY = GY - 24; occ(TX0, TX1);
  B2(TX0, TY);
  g_box(0, 0, 30, 3, C_BRN); g_rect(2, 3, 2, 9, C_DBRN); g_rect(26, 3, 2, 9, C_DBRN);
  if (cloth) { g_box(-1, 0, 32, 5, cloth); for (int i = 1; i < 30; i += 4) g_rect(i, 1, 2, 3, cloth == WH ? C_PINK : WH); }
  E2();
}
static void sit_pair(void) { put(SP_DOG_SIT, TX0 - 16, GY, false); put(SP_CAT_SIT, TX1 + 16, GY, true); }  // at the table
static void plate(int x, int w) { g_rect(x - w, -1, 2 * w, 1, WH); g_px(x - w - 1, -1, K); g_px(x + w, -1, K); }
// a sagging string across the sky band: moon-faced paper lanterns (0), red lanterns (1), green pennants (2)
static void garland(int y0, int kind) {
  static const uint8_t PEN[3] = {HX(0x00AA00), HX(0xFFFFFF), HX(0x55AA00)};
  int step = kind == 2 ? 14 : 30;
  for (int x = 0; x < W; x++) g_px(x, y0 + sa((int32_t)x * 32768 / W, 8), K);
  for (int k = 0, x = W / 2 - (W / 2 / step) * step; x < W; x += step, k++) {
    int y = y0 + sa((int32_t)x * 32768 / W, 8), sw = WO->look ? sn(1800, k * 9000, 1) : 0;
    if (x < a_vis_l(y + 24) + 9 || x > a_vis_r(y + 24) - 9) continue;
    if (kind == 2) { for (int j = 0; j < 9; j++) g_rect(x - 5 + j / 2, y + j, 11 - j / 2 * 2, 1, PEN[k % 3]); continue; }
    B2(x + sw, y);
    MD = 1;
    if (!kind) { g_disc(0, 5, 4, K); g_disc(0, 5, 3, k % 2 ? C_GOLD : C_YEL); }  // kraftskiva: a smiling paper moon
    rl(Q_LANT + (kind ? 0 : 8), kind ? 8 : 6, 0, 0);  // Lunar New Year: a red lantern with gold caps and a tassel
    E2();
  }
}
// sparks rising (bonfire, firecrackers): logical px inside B2, above (0, 0)
static void sparks(int n, int spread, int rise) {
  for (int k = 0; k < n; k++) {
    int ph = (int)((T / 30 + k * 23) % rise);
    g_px((k * 7) % (2 * spread + 1) - spread + sn(2500, k * 7000, 2), -ph, k % 3 ? C_YEL : WH);
  }
}

// MIDSOMMAR: the maypole, flower crowns, strawberries
static void maypole(int x) {
  int h = (GY - TOP - 28) / 2, by = -h + 7;  // logical; the top stays under the holiday ribbon
  occ(x - 12, x + 12);
  B2(x, GY);
  g_rect(-2, -h, 5, h, K); g_rect(-1, -h + 1, 3, h - 1, C_GRN);
  for (int j = -h + 2; j < -2; j += 3) { g_px(j & 1, j, C_DGRN); g_px(1 - (j & 1), j + 1, FL4[(j + 99) % 4]); }
  for (int s = -1; s <= 1; s += 2) {  // the two wreaths hanging from the cross bar, ribbons streaming
    int cx = s * 11, cy = by + 9;
    circle(cx, cy, 6, K); circle(cx, cy, 5, C_DGRN); circle(cx, cy, 4, C_GRN); circle(cx, cy, 3, K);
    g_line(s * 14, by + 2, s * 16 + sn(2000, s * 9000, 2), by + 22, C_SEB); g_line(s * 13, by + 2, s * 15 + sn(2000, s * 9000, 2), by + 22, C_YEL);
  }
  g_rect(-15, by - 1, 31, 4, K); g_rect(-14, by, 29, 2, C_GRN);
  for (int i = -13; i < 15; i += 3) g_px(i, by + (i & 1), FL4[(i + 40) % 4]);
  g_rect(-1, -h - 3, 3, 3, K); g_px(0, -h - 2, C_YEL);
  g_line(1, -h + 1, 7, -h + 4, C_SEB); g_line(1, -h + 2, 7, -h + 5, C_YEL);
  for (int k = 0; k < 7; k++) { int fx = -9 + k * 3; g_rect(fx, -2 - (k & 1), 1, 2 + (k & 1), C_DGRN); g_px(fx, -3 - (k & 1), FL4[k % 4]); }  // wildflowers at the foot
  E2();
}
static void strawberries(void) {  // a cake and a bowl of strawberries on the table
  B2((TX0 + TX1) / 2, TY); MD = 1; rl(Q_BERRY, 17, 0, 0); E2();
}
static void a_midsommar(void) {
  int v = V % 3, x, y, mx = XS(v == 0 ? 500 : v == 1 ? 260 : 740);
  maypole(mx);
  if (v) { table_own(XS(v == 1 ? 780 : 250), WH); strawberries(); }
  if (v == 0) { put(SP_DOG_ARMUP, mx - 48, GY, false); put(SP_CAT_ARMUP, mx + 46, GY, true); }  // dancing round the pole
  else if (v == 1) {
    put(SP_DOG_ARMUP, mx + 44, GY, false); hand(true, &x, &y);
    if (CH) { B2(x, y); for (int k = 0; k < 4; k++) { g_line(0, 2, -2 + k * 2, -5, C_DGRN); g_rect(-3 + k * 2, -7 - (k & 1), 2, 2, FL4[k]); } E2(); }  // a bouquet
    put(SP_CAT_SIT, TX1 + 16, GY, true);
  } else { put(SP_CAT_SIT, TX1 + 16, GY, false); put(SP_DOG_LIE, mx + 52, GY, true); }
  headwear(true, HW_FLOWERS); headwear(false, HW_FLOWERS);
}

// VALBORG: the spring bonfire
static void bonfire(int x) {
  occ(x - 30, x + 30);
  B2(x, GY);
  for (int i = -16; i <= 16; i++) { int e = ell(i, 16, 8); g_rect(i, -e, 1, e + 1, i & 1 ? C_DBRN : C_BRN); g_px(i, -e - 1, K); }  // the brushwood pile
  static const uint8_t FC[3] = {HX(0xFF0000), HX(0xFF5500), HX(0xFFFF00)};
  for (int l = 0; l < 3; l++) {
    int h = 30 - l * 8, wm = 11 - l * 3;
    for (int j = 0; j < h; j++) {
      int w = wm * (h - j) / h + ((j * 7 + l * 3) % 4 == 0), wb = sa(ang_t(T, 7000) + j * 5000 + l * 20000, 1 + j / 10);
      g_rect(-w + wb, -5 - j, 2 * w + 1, 1, FC[l]);
    }
  }
  for (int k = 0; k < 7; k++) g_line(-14 + k * 5, -1 - (k & 1) * 3, -9 + k * 3, -9 - (k % 3) * 2, k & 1 ? K : C_DBRN);  // branches sticking out
  B2(x, GY - 70); sparks(12, 12, 24); E2();
  E2();
}
static void a_valborg(void) {
  int v = V % 3, bx = XS(v == 1 ? 560 : 480);
  bonfire(bx);
  if (v == 0) { put(SP_DOG_ARMUP, bx - 58, GY, false); put(SP_CAT_ARMUP, bx + 54, GY, true); if (CH) notes(KB.x - 14, KB.y - 4); }
  else if (v == 1) { put(SP_DOG_SIT, bx - 56, GY, false); put(SP_CAT_STAND, bx + 52, GY, true); }
  else { put(SP_CAT_SIT, bx - 52, GY, false); put(SP_DOG_LIE, bx + 64, GY, true); }
  headwear(false, HW_CAP);
}

// KRAFTSKIVA: moon lanterns, paper hats, crayfish
static void crayfish(int x, int y, int d) {  // logical, facing d
  MD = d; rl(Q_CRAY, 5, x, y);
}
static void a_kraftskiva(void) {
  int v = V % 3, x, y;
  garland(TOP + 22, 0);
  table_own(XS(v == 1 ? 560 : v == 2 ? 440 : 500), C_RED);
  B2((TX0 + TX1) / 2, TY);
  plate(0, 13);
  for (int k = 0; k < 5; k++) crayfish(-9 + k * 4, -2 - (k & 1) * 2, k & 1 ? 1 : -1);
  g_rect(10, -6, 2, 5, C_CYAN); g_rect(-12, -6, 2, 5, C_CYAN);  // two little glasses
  E2();
  if (v == 0) sit_pair();
  else if (v == 1) {
    put(SP_DOG_ARMUP, TX0 - 22, GY, false); hand(true, &x, &y);
    if (CH) { B2(x, y - 2); crayfish(0, 0, -1); E2(); }
    put(SP_CAT_STAND, TX1 + 18, GY, true); if (CH) notes(TX1 - 10, KB.y - 6);
  } else {
    put(SP_CAT_ARMUP, TX1 + 18, GY, true); put(SP_DOG_SIT, TX0 - 16, GY, false);
  }
  headwear(true, HW_PAPER); headwear(false, HW_PAPER);
}

// LUCIA: candle crown, star boy, saffron buns, candlelight
static void a_lucia(void) {
  int v = V % 3, x, y;
  table(500);
  int tc = (TX0 + TX1) / 2;
  B2(tc, TY); plate(0, 7); MD = 1; rl(Q_LUSSE, 6, -6, 0); rl(Q_LUSSE, 6, 2, 0); rl(Q_LUSSE, 6, -2, -4); candle(-11, 0); candle(11, 0); circle(-11, -12, 4, C_GOLD); circle(11, -12, 4, C_GOLD); E2();  // saffron buns, candlelight
  if (v == 0) { put(SP_CAT_WALK, TX0 - 22, GY, false); put(SP_DOG_ARMUP, KB.x - 22, GY, false); }  // the procession
  else if (v == 1) { put(SP_CAT_STAND, TX1 + 20, GY, true); put(SP_DOG_ARMUP, TX0 - 20, GY, false); }
  else sit_pair();
  gown(false); gown(true);
  if (CH && DID == SP_DOG_ARMUP) {  // the star on a stick
    hand(true, &x, &y);
    B2(x, y); MD = 1; rl(Q_WAND, 4, 0, 0); E2();
  }
  headwear(true, HW_STAR);
  headwear(false, HW_CANDLES);
}

// KANELBULLENS DAG: baking cinnamon buns
static void bun_tray(int n) {  // logical, centred on (0, 0)
  g_rect(-n * 4 - 1, -1, n * 8 + 2, 1, C_DGRY); g_rect(-n * 4, -2, n * 8, 1, WH);
  for (int k = 0; k < n; k++) {  // golden knots with a dark cinnamon swirl and pearl sugar
    int bx = (2 * k - n + 1) * 7 / 2;
    g_disc(bx, -4, 3, K); g_disc(bx, -4, 2, C_GOLD); g_rect(bx - 1, -5, 2, 1, C_BRN); g_px(bx + 1, -4, C_BRN); g_px(bx - 1, -3, C_BRN); g_px(bx, -4, C_DBRN);
    g_px(bx - 1, -6, WH); g_px(bx + 2, -5, WH);
  }
}
static void a_kanelbulle(void) {
  int v = V % 3, x, y;
  table(500);
  int tc = (TX0 + TX1) / 2;
  MD = 1;
  B2(tc, TY);
  if (v != 1) bun_tray(3);
  else { rl(Q_BAKE + 6, 2, 0, 0); for (int i = -7; i < 6; i += 4) g_px(i, -2, C_BRN); }  // rolled-out dough with cinnamon
  E2();
  if (v) { B2(TX0 + 12 - (v == 1) * 6, TY); rl(Q_BAKE, 6, 0, 0); E2(); }  // the flour bag
  if (v == 0) {
    put(SP_DOG_ARMUP, TX1 + 22, GY, true); hand(true, &x, &y);
    if (CH) { B2(x + (DF ? -14 : 14), y + 6); bun_tray(2); steam(-3, -8); steam(2, -9); E2(); }
    put(SP_CAT_SIT, TX0 - 16, GY, false);
  } else if (v == 1) {
    put(SP_CAT_ARMUP, TX1 + 18, GY, true); hand(false, &x, &y);
    if (CH) { g_rect(x - 10, y - 2, 20, 4, K); g_rect(x - 9, y - 1, 18, 2, HX(0xFFAA55)); }  // rolling pin
    put(SP_DOG_SIT, TX0 - 16, GY, false); nose_dab();
  } else { put(SP_DOG_SIT, TX0 - 16, GY, false); put(SP_CAT_SIT, TX1 + 16, GY, true); nose_dab(); }
}

// SEMMELDAGEN: semlor with cream and almond paste
static void semla(int x) { MD = 1; rl(Q_SEMLA, 9, x, 0); }  // bun, almond paste, a thick layer of cream, the lid dusted with sugar
static void a_semla(void) {
  int v = V % 3, x, y;
  table(500);
  B2((TX0 + TX1) / 2, TY); plate(0, 12); semla(-8); semla(8); if (v != 1) semla(0); E2();
  if (v == 0) sit_pair();
  else if (v == 1) {
    put(SP_DOG_ARMUP, TX0 - 20, GY, false); hand(true, &x, &y);
    if (CH) { B2(x, y + 4); semla(0); E2(); }
    cat_up(V / 3, 860);
  } else { put(SP_DOG_LIE, TX0 - 36, GY, false); put(SP_CAT_SIT, TX1 + 16, GY, true); }
  nose_dab();
}

// ST PATRICK'S DAY: green bunting, shamrocks, green hats, a pot of gold
static void shamrock(int x, int y) {  // three round leaves, outlined
  static const int8_t LF[3][2] = {{-2, 0}, {2, 0}, {0, -2}};
  B2(x, y);
  g_line(0, 1, 1, 4, K); g_line(1, 1, 2, 4, K);
  for (int p = 0; p < 2; p++) for (int i = 0; i < 3; i++) g_disc(LF[i][0], LF[i][1], 2 - p, p ? C_GRN : K);
  E2();
}
static void a_patrick(void) {
  int v = V % 3, x, y, px = XS(v == 1 ? 640 : v == 2 ? 560 : 500);
  garland(TOP + 22, 2);
  for (int k = 0; k < 5; k++) {
    int sy = TOP + 44 + RN(k + 12, a_max(1, GY - 100 - TOP)) - (WO->look ? (int)((T / 50 + k * 30) % 30) : 0);
    shamrock(a_clamp(XS(80 + k * 210), a_vis_l(sy) + 10, a_vis_r(sy) - 10), sy);
  }
  if (v == 0) { put(SP_DOG_ARMUP, px - 50, GY, false); put(SP_CAT_ARMUP, px + 48, GY, true); }
  else if (v == 1) {
    put(SP_DOG_SIT, px + 44, GY, true);
    put(SP_CAT_ARMUP, px - 60, GY, false); hand(false, &x, &y);
    if (CH) { shamrock(x, y - 6); g_rect(x, y - 2, 2, 4, C_DGRN); }
  } else { cat_up(V / 3, 820); put(SP_DOG_STAND, XS(920), GY, true); }
  occ(px - 14, px + 14);
  B2(px, GY);  // the pot of gold
  MD = 1; rl(Q_POT, 9, 0, 0); g_disc(0, -5, 6, K); rl(Q_POT + 9, 4, 0, 0);
  E2();
  headwear(true, HW_TOPHAT); headwear(false, HW_TOPHAT);
}

// LUNAR NEW YEAR: red lanterns, the dragon, oranges and gold coins, firecrackers
static void dragon(int x, int y, int d) {  // a lion-dance dragon head, jaw bottom at (x, y), the snout towards d
  MD = d; B2(x, y); rl(Q_DRAGON, 24, 0, 0); E2();
}
static void a_lunar(void) {
  int v = V % 3, x, y, ox = XS(v == 1 ? 500 : v == 2 ? 420 : 760);
  garland(TOP + 22, 1);
  {  // a string of firecrackers hanging from the lanterns, bursting
    int fx = a_vis_r(TOP + 60) - 22, fy = TOP + 34;
    MD = 1; B2(fx, fy); rl(Q_LNY, 11, 0, 0);
    B2(fx, fy + 36); sparks(10, 5, 12); E2();
  }
  occ(ox - 16, ox + 16);
  B2(ox, GY);  // mandarins and gold coins on a red plate
  g_rect(-9, -2, 18, 2, K); g_rect(-8, -2, 16, 1, C_RED);
  for (int k = 0; k < 4; k++) { int cx = -5 + k * 3 + (k == 3); g_disc(cx, -5 - (k == 1) * 3, 2, C_ORA); g_px(cx, -7 - (k == 1) * 3, C_GRN); }
  for (int k = 0; k < 2; k++) { g_disc(10 + k * 4, -2, 2, C_GOLD); g_px(10 + k * 4, -2, C_DBRN); }
  E2();
  if (v == 0) {  // the doggy dances the dragon, kitty claps along
    put(SP_DOG_WALK, ox - 70, GY, false);
    crect(true, 4, 9, 10, 10, C_RED); for (int i = 0; i < 4; i++) crect(true, 5 + i * 2, 11 + (i & 1) * 3, 1, 1, C_GOLD);
    if (CH) dragon(DB.x + (DF ? DB.w - 22 : 22), DB.y + 22, DF ? -1 : 1);
    put(SP_CAT_ARMUP, ox + 40, GY, true);
  } else if (v == 1) { put(SP_DOG_SIT, ox - 50, GY, false); put(SP_CAT_SIT, ox + 40, GY, true); }
  else {  // kitty in the dragon head, doggy with a red envelope
    put(SP_CAT_WALK, ox + 44, GY, true);
    if (CH) dragon(KB.x + KB.w - 14, KB.y + 18, -1);
    put(SP_DOG_ARMUP, ox - 48, GY, false); hand(true, &x, &y);
    if (CH) { MD = 1; B2(x, y); rl(Q_LNY + 11, 3, 0, 0); E2(); }  // a red envelope
  }
}

// ---------------------------------------------------------------- toys
static void bubble_ring(int x, int y, int r) { circle(x, y, r, WH); g_px(x - r / 2, y - r / 2, C_PURP); }
static void bubbles(int x, int y, int dir) {
  B2(x, y);
  for (int j = 0; j < 6; j++) {
    int bx = dir * (6 + j * 9) + (WO->look ? sn(2000, RAD(j * 1000), 3) : 0), by = -4 - (j * 7) % 22 - j * 2;
    bubble_ring(bx, by, 3 + j % 3);  // r 2 reads as a square
  }
  E2();
}
static void t_bubbles(int v) {
  int x, y;
  if (v == 0) {
    put(SP_CAT_ARMUP, XS(760), GY, true); put(SP_DOG_ARMUP, XS(260), GY, false);
    hand(false, &x, &y);
    if (CH) { g_line(x, y + 4, x - 8, y - 6, C_BRN); circle(x - 10, y - 10, 4, K); }
    bubbles(x - 14, y - 4, -1);
  } else if (v == 1) {
    put(SP_DOG_ARMUP, XS(240), GY, false); hand(true, &x, &y);
    if (CH) { g_line(x, y, x + 8, y - 8, C_BRN); circle(x + 10, y - 11, 4, K); }
    put(SP_CAT_SIT, XS(800), GY, true);
    bubbles(x + 12, y - 6, 1);
  } else {
    cat_up(V / 3, 780);
    put(SP_DOG_LIE, XS(260), GY, false);
    bubbles(KB.x - 4, KB.y + 10, -1);
  }
}
static void t_kite(int v) {
  int x, y, kx = XS(v == 1 ? 300 : 700), ky = TOP + 26;
  kx = a_clamp(kx, a_vis_l(ky) + 20, a_vis_r(ky) - 20);
  B2(kx, ky);
  for (int j = 0; j < 6; j++) { g_rect(-5 + j, j, 11 - 2 * j, 1, C_RED); g_rect(-5 + j, -j, 11 - 2 * j, 1, C_GOLD); }
  g_line(0, -6, 0, 6, K); g_line(-6, 0, 6, 0, K);
  for (int k = 1; k < 5; k++) g_rect(-k * 2, 6 + k * 3, 2, 2, k % 2 ? C_GOLD : C_RED);
  E2();
  if (v == 0) { put(SP_DOG_ARMUP, XS(280), GY, false); put(SP_CAT_STAND, XS(560), GY, true); hand(true, &x, &y); }
  else if (v == 1) { put(SP_CAT_ARMUP, XS(760), GY, true); put(SP_DOG_WALK, XS(420), GY, false); hand(false, &x, &y); }
  else { put(SP_CAT_SIT, XS(220), GY, false); put(SP_DOG_ARMUP, XS(560), GY, false); hand(true, &x, &y); }
  if (CH) { g_line(kx, ky + 12, x, y, K); g_line(kx + 1, ky + 12, x + 1, y, K); }
}
static void t_sandbox(int v) {
  int sx = XS(v == 2 ? 720 : 480), x, y;
  occ(sx - 38, sx + 38);
  B2(sx, GY);
  g_rect(-18, -5, 36, 5, C_GOLD); g_box(-19, -6, 38, 6, 0); g_rect(-19, -6, 38, 1, C_BRN); g_rect(-19, -1, 38, 1, C_BRN);
  for (int j = 0; j < 3; j++) { int h = j == 1 ? 10 : 7; g_box(-8 + j * 5, -5 - h, 5, h, C_GOLD); }
  g_rect(-1, -21, 1, 6, K); g_rect(0, -21, 4, 3, C_RED);
  g_box(10, -9, 5, 4, C_RED);
  E2();
  if (v == 0) { put(SP_DOG_SIT, sx - 60, GY, false); put(SP_CAT_ARMUP, sx + 56, GY, true); hand(false, &x, &y); if (CH) { g_rect(x - 4, y, 3, 14, C_BRN); g_rect(x - 6, y + 13, 7, 5, C_DGRY); } }
  else if (v == 1) { put(SP_CAT_SIT, sx - 58, GY, false); put(SP_DOG_STAND, sx + 58, GY, true); }
  else { put(SP_DOG_LIE, XS(220), GY, false); put(SP_CAT_SIT, sx - 56, GY, true); }
}
static void t_swing(int v) {
  int fx = XS(v == 1 ? 380 : 560), top = GY - 90;
  occ(fx - 46, fx + 46);
  B2(fx, GY);
  g_line(-22, 0, -16, -45, C_BRN); g_line(-21, 0, -15, -45, C_BRN); g_line(22, 0, 16, -45, C_BRN); g_line(21, 0, 15, -45, C_BRN);
  g_box(-18, -46, 36, 3, C_BRN);
  E2();
  int32_t a = RAD(v == 0 ? 450 : v == 1 ? -400 : 120);
  int sx = fx + sa(a, 60), sy = top + ca(a, 60);
  bool dog = v != 1;
  put(dog ? SP_DOG_SIT : SP_CAT_SIT, sx, sy + (dog ? 8 : 6), v == 1);
  B2(fx, top); g_line(-5, 0, (sx - fx) / 2 - 6, (sy - top) / 2, K); g_line(5, 0, (sx - fx) / 2 + 6, (sy - top) / 2, K); g_rect((sx - fx) / 2 - 7, (sy - top) / 2, 14, 2, C_RED); E2();
  if (v == 0) put(SP_CAT_ARMUP, fx - 78, GY, false);
  else if (v == 1) put(SP_DOG_ARMUP, fx + 80, GY, true);
  else put(SP_CAT_SIT, fx - 80, GY, false);
}
static void t_trampoline(int v) {
  int tx = XS(v == 1 ? 640 : 450), ty = GY - 10;
  occ(tx - 36, tx + 36);
  B2(tx, GY);
  static const int8_t LX[4] = {-15, -7, 7, 15};
  for (int i = 0; i < 4; i++) g_line(LX[i], -5, LX[i] * 11 / 10, 0, K);
  for (int i = -17; i <= 17; i++) { int yy = ell(i, 17, 3); g_px(i, -5 - yy, C_BLU); g_rect(i, -5 + yy - 1, 1, 2, C_DBLU); }
  g_rect(-16, -6, 33, 2, K);
  E2();
  if (v == 0) { put(SP_DOG_ARMUP, tx, ty - 34, false); put(SP_CAT_STAND, XS(900), GY, true); }
  else if (v == 1) { put(SP_CAT_ARMUP, tx, ty - 44, false); put(SP_DOG_SIT, XS(150), GY, false); }
  else { put(SP_DOG_STAND, tx - 16, ty - 6, false); put(SP_CAT_ARMUP, tx + 17, ty - 30, true); }
}
static void t_scooter(int v) {
  int dir = v == 1 ? -1 : 1, x = XS(v == 1 ? 460 : 560);
  if (v == 2) {  // parked
    B2(x, GY); g_rect(-12, -3, 24, 2, C_RED); g_disc(-10, -1, 2, K); g_disc(10, -1, 2, K); g_line(10, -3, 13, -22, K); g_line(11, -22, 15, -22, K); E2();
    put(SP_DOG_SIT, x - 54, GY, false); put(SP_CAT_SIT, x + 52, GY, true);
    return;
  }
  bool dog = v == 0;
  put(dog ? SP_CAT_WALK : SP_DOG_WALK, x - dir * 76, GY, dir < 0);
  put(dog ? SP_DOG_STAND : SP_CAT_STAND, x - dir * 4, GY - 8, dir < 0);
  B2(x, GY);
  g_rect(-12, -4, 24, 2, C_RED); g_disc(-10 * dir, -1, 2, K); g_disc(12 * dir, -1, 2, K);
  g_line(12 * dir, -4, 10 * dir, -24, K); g_line(8 * dir, -24, 12 * dir, -24, K);
  for (int j = 0; j < 3; j++) g_rect(dir > 0 ? -24 - j * 3 : 16 + j * 3, -16 + j * 5, 7, 1, C_GRY);
  E2();
}
static void pool_rim(int px, int rx, bool back) {
  occ(px - 2 * rx - 2, px + 2 * rx + 2);
  B2(px, GY - 6);
  for (int i = -rx; i <= rx; i++) {
    int yy = ell(i, rx, 7);
    if (back) { g_rect(i, -yy + 1, 1, yy * 2, C_BLU); g_px(i, -yy, ((i + 40) / 5) % 2 ? C_RED : WH); }
    else { g_rect(i, 0, 1, yy, C_BLU); g_rect(i, yy, 1, 2, ((i + 40) / 5) % 2 ? C_RED : WH); }
  }
  if (!back) for (int i = -rx + 10; i <= rx - 10; i += 12) g_rect(i, 2, 5, 1, C_CYAN);
  E2();
}
static void duck(int x, int y) { B2(x, y); g_rect(0, -3, 5, 3, C_GOLD); g_rect(3, -5, 2, 2, C_GOLD); g_px(5, -4, C_ORA); g_px(4, -5, K); E2(); }
static void t_pool(int v) {
  int px = XS(v == 0 ? 500 : v == 1 ? 380 : 740), rx = v == 2 ? 24 : 36;
  pool_rim(px, rx, true);
  if (v == 0) { put(SP_DOG_STAND, px - 18, GY + 4, false); put(SP_CAT_STAND, px + 22, GY + 4, true); }
  else if (v == 1) put(SP_DOG_STAND, px, GY + 4, false);
  else put(SP_CAT_STAND, px - 10, GY + 4, false);
  pool_rim(px, rx, false);
  duck(px + (v == 2 ? 22 : -50), GY - 8);
  if (v == 1) put(SP_CAT_SIT, px + 2 * rx + 20, GY, true);
  if (v == 2) put(SP_DOG_LIE, px - 2 * rx - 36, GY, false);
}
static void crown(int x, int cy, int r, int o) {  // a garden tree's crown in the season's colours (bare in winter)
  if (PL->season == SEASON_WINTER) {
    for (int k = -1; k <= 1; k++) { g_line(x, cy + r / 2, x + k * r * 2 / 3, cy - r / 2, C_BRN); g_line(x + 1, cy + r / 2, x + 1 + k * r * 2 / 3, cy - r / 2, C_BRN); }
    return;
  }
  uint8_t c = PL->season == SEASON_AUTUMN ? C_BRN : C_GRN, d = PL->season == SEASON_AUTUMN ? C_DRED : C_DGRN;
  g_disc(x, cy, r, c); g_disc(x - o, cy + r / 2, r * 5 / 8, d); g_disc(x + o, cy + r * 3 / 8, r * 5 / 8, c);
}
static void t_hammock(int v) {
  int c = XS(v == 1 ? 560 : 440), half = v == 1 ? 46 : 38, a = c - half, b = c + half, y = GY - 44;
  occ(a - 18, b + 18);
  for (int k = 0; k < 2; k++) {
    int x = k ? b : a;
    g_rect(x - 3, GY - 52, 6, 52, C_BRN); g_rect(x - 3, GY - 52, 1, 52, K); g_rect(x + 2, GY - 52, 1, 52, K);
    crown(x, a_max(GY - 64, TOP + 16), 16, 10);
  }
  if (v == 1) put(SP_DOG_LIE, c, y + 22, false); else put(SP_CAT_LIE, c, y + 22, v == 2);
  for (int x = a + 3; x <= b - 3; x++) {
    int yy = y + ((14 * isin((x - a) * 32768 / (b - a)) + 32768) >> 16);
    g_rect(x, yy, 1, 3, (x / 4) % 2 ? C_RED : WH); g_px(x, yy + 3, K);
  }
  if (CH && v != 1) zzz(c + 8, y - 6, 2);
  if (v == 0) put(SP_DOG_SIT, a - 50, GY, false);
  else if (v == 1) put(SP_CAT_SIT, a - 44, GY, false);
  else put(SP_DOG_LIE, b + 60, GY, true);
}
static void drum(int x) { occ(x - 14, x + 14); B2(x, GY); g_box(-7, -10, 14, 10, C_RED); g_rect(-7, -10, 14, 2, WH); for (int i = -6; i < 7; i += 4) g_line(i, -8, i + 2, -1, C_GOLD); E2(); }
static void trumpet(bool dog) {
  if (!CH) return;
  Box b = dog ? DB : KB;
  bool f = dog ? DF : KF;
  int x = f ? b.x - 2 : b.x + b.w + 2, y = b.y + (dog ? 18 : 18), d = f ? -1 : 1;
  B2(x, y); g_rect(d > 0 ? -6 : 0, 0, 7, 2, C_GOLD); g_rect(d > 0 ? 1 : -3, -2, 3, 6, C_GOLD); g_px(d > 0 ? 2 : -2, 1, K); E2();
}
static void t_band(int v) {
  if (v == 0) { put(SP_DOG_STAND, XS(240), GY, false); drum(DB.x + DB.w + 12); put(SP_CAT_STAND, XS(780), GY, true); trumpet(false); }
  else if (v == 1) { put(SP_CAT_STAND, XS(260), GY, false); drum(KB.x + KB.w + 12); put(SP_DOG_STAND, XS(760), GY, true); trumpet(true); }
  else { put(SP_DOG_SIT, XS(220), GY, false); drum(DB.x + DB.w + 12); put(SP_CAT_WALK, XS(760), GY - 6, true); trumpet(false); }
  notes(XS(380), a_min(DB.y, KB.y) - 6);
}
static void t_treehouse(int v) {
  int x = XS(v == 1 ? 380 : 640), fl = GY - 58, hx0 = x - 26, wx = x - 18, wy = fl - 38, ww = 30, wh = 24;
  int cy = a_max(fl - 64, TOP + 26);
  occ(hx0 - 4, hx0 + 74);
  crown(x, cy, 26, 22);
  g_rect(x - 5, fl, 10, GY - fl, C_BRN); g_rect(x - 5, fl, 1, GY - fl, K); g_rect(x + 4, fl, 1, GY - fl, K);
  g_rect(wx, wy, ww, wh, C_NAVY);
  if (v != 2) put(v == 1 ? SP_DOG_STAND : SP_CAT_STAND, wx + ww / 2, wy + (v == 1 ? 50 : 44), v == 1);  // looks out of the window
  // the house around the window
  g_rect(hx0, fl - 46, 52, wy - (fl - 46), C_BRN); g_rect(hx0, wy + wh, 52, fl + 12 - wy - wh, C_BRN);
  g_rect(hx0, wy, wx - hx0, wh, C_BRN); g_rect(wx + ww, wy, hx0 + 52 - wx - ww, wh, C_BRN);
  for (int j = 1; j < 9; j++) { int yy = fl - 46 + j * 5; if (yy < wy || yy >= wy + wh) g_rect(hx0, yy, 52, 1, C_DBRN); }
  g_box(hx0, fl - 46, 52, 59, 0); g_box(wx - 1, wy - 1, ww + 2, wh + 2, 0); g_box(wx - 2, wy - 2, ww + 4, wh + 4, 0);
  for (int j = 0; j < 12; j++) g_rect(x - j * 3 - 2, fl - 58 + j, j * 6 + 4, 1, C_RED);
  g_line(x - 37, fl - 46, x - 1, fl - 58, K); g_line(x, fl - 58, x + 36, fl - 46, K);
  // the ladder
  int lx = hx0 + 52 + 4;
  g_rect(lx, fl + 8, 2, GY - fl - 8, C_BRN); g_rect(lx + 12, fl + 8, 2, GY - fl - 8, C_BRN);
  for (int j = 0; j < 5; j++) g_rect(lx, fl + 12 + j * 9, 14, 2, C_BRN);
  if (v == 0) put(SP_DOG_ARMUP, lx + 7, GY - 22, false);
  else if (v == 1) put(SP_CAT_SIT, lx + 34, GY, true);
  else { put(SP_DOG_SIT, hx0 - 30, GY, false); put(SP_CAT_SIT, lx + 34, GY, true); }
}
static void bike_wheel(int x) { g_disc(x, 0, 6, K); g_disc(x, 0, 4, WH); g_line(x - 3, -3, x + 3, 3, K); g_line(x - 3, 3, x + 3, -3, K); }
static void t_tandem(int v) {
  int x = XS(v == 1 ? 450 : v == 2 ? 680 : 550), dir = v == 1 ? -1 : 1, y = GY - 12;
  if (v == 2) { put(SP_CAT_SIT, x - 18, y - 6, false); put(SP_DOG_SIT, x - 76, GY, false); }
  else { put(SP_CAT_STAND, x - 18 * dir, y - 4, dir < 0); put(SP_DOG_STAND, x + 16 * dir, y - 4, dir < 0); }
  occ(x - 40, x + 40);
  B2(x, y);
  bike_wheel(-14); bike_wheel(14);
  g_rect(-14, 0, 28, 1, C_RED); g_line(-6 * dir, 0, -8 * dir, -6, C_RED); g_line(6 * dir, 0, 4 * dir, -6, C_RED);
  g_line(14 * dir, 0, 16 * dir, -9, K); g_line(14 * dir, -9, 18 * dir, -9, K);
  E2();
}
static void t_boat(int v) {
  int rx = v == 0 ? 34 : 26, cx = XS(v == 1 ? 640 : v == 2 ? 360 : 500), cy = GY - 6;
  occ(cx - 2 * rx, cx + 2 * rx);
  B2(cx, cy); for (int i = -rx; i <= rx; i++) { int yy = ell(i, rx, 7); g_rect(i, -yy, 1, yy * 2 + 1, C_DBLU); } E2();
  int bx = cx + (v == 0 ? 0 : -4);
  if (v != 2) put(SP_DOG_STAND, bx - (v == 0 ? 16 : 0), cy + 4, false);
  if (v != 1) put(SP_CAT_STAND, bx + (v == 0 ? 18 : 0), cy + 4, true);
  B2(bx, cy - 2);
  g_rect(-17, -2, 34, 5, C_BRN); g_rect(-15, 3, 30, 1, K); g_rect(-17, -2, 34, 1, K); g_rect(-17, 1, 34, 1, C_DBRN);
  for (int j = 0; j < 4; j++) g_rect(-26 + j * 15, 5 + j % 2, 6, 1, C_CYAN);
  E2();
  if (v == 1) { if (CH) { g_line(DB.x + DB.w - 4, DB.y + 22, DB.x + DB.w + 26, DB.y - 6, C_BRN); g_line(DB.x + DB.w + 26, DB.y - 6, DB.x + DB.w + 30, cy + 6, K); } put(SP_CAT_SIT, cx - rx * 2 - 22, GY, false); }
  if (v == 2) { duck(cx + 40, cy); put(SP_DOG_SIT, cx + rx * 2 + 22, GY, true); }
}
static void t_telescope(int v) {
  int x = XS(v == 1 ? 640 : 440), ph = WO->look ? ph16(3333, 0) : 9000;
  occ(x - 14, x + 26);
  B2(x, GY);
  g_line(-6, 0, 0, -14, K); g_line(6, 0, 0, -14, K); g_line(0, 0, 0, -14, K);
  for (int j = 0; j < 4; j++) g_line(-5, -18 + j, 12, -26 + j, j == 0 || j == 3 ? K : C_DBLU);
  g_rect(11, -28, 2, 6, K); g_rect(-7, -19, 3, 4, K);
  E2();
  if (ph < 19661) {  // a shooting star
    int sx = XS(900) - (int)((int64_t)W * 16 / 10 * ph >> 16), sy = TOP + 10 + ph * 40 / 65536;
    for (int j = 0; j < 9; j++) g_rect(sx + j * 3, sy - j, 2, 2, j < 2 ? WH : j < 5 ? C_YEL : C_GOLD);
  }
  if (v == 0) { put(SP_DOG_STAND, x - 26, GY, false); put(SP_CAT_ARMUP, x + 64, GY, true); }
  else if (v == 1) { put(SP_CAT_STAND, x - 24, GY, false); put(SP_DOG_SIT, XS(160), GY, false); }
  else { put(SP_DOG_SIT, XS(130), GY, false); put(SP_CAT_SIT, XS(400), GY, false); }
}
static void t_balloon(int v) {
  int bx = XS(v == 1 ? 640 : v == 2 ? 520 : 380), by = v == 2 ? GY - 10 : a_max(GY - 54, TOP + 70);
  bx = a_clamp(bx, a_vis_l(by - 60) + 26, a_vis_r(by - 60) - 26);
  bool dog = v != 1;
  put(dog ? SP_DOG_STAND : SP_CAT_STAND, bx, by + (dog ? 18 : 12), false);
  B2(bx, by);
  for (int j = 0; j < 22; j++) {
    int hw = ell(j - 11, 12, 13);
    for (int i = -hw; i <= hw; i++) g_px(i, -33 + j, ((i + 20) / 5) % 2 ? C_RED : C_GOLD);
    g_px(-hw - 1, -33 + j, K); g_px(hw + 1, -33 + j, K);
  }
  g_line(-8, -12, -9, 0, K); g_line(8, -12, 9, 0, K);
  g_box(-9, 0, 18, 8, C_BRN); g_rect(-8, 3, 16, 1, C_DBRN);
  E2();
  if (v == 0) put(SP_CAT_ARMUP, XS(900), GY, true);
  else if (v == 1) put(SP_DOG_ARMUP, XS(160), GY, false);
  else put(SP_CAT_SIT, bx + 56, GY, true);
}

static void a_toy(void) {
  int v = V % 3;
  switch (PL->toy) {
    case TOY_BUBBLES: t_bubbles(v); break;
    case TOY_KITE: t_kite(v); break;
    case TOY_SANDBOX: t_sandbox(v); break;
    case TOY_SWING: t_swing(v); break;
    case TOY_TRAMPOLINE: t_trampoline(v); break;
    case TOY_SCOOTER: t_scooter(v); break;
    case TOY_POOL: t_pool(v); break;
    case TOY_HAMMOCK: t_hammock(v); break;
    case TOY_BAND: t_band(v); break;
    case TOY_TREEHOUSE: t_treehouse(v); break;
    case TOY_TANDEM: t_tandem(v); break;
    case TOY_BOAT: t_boat(v); break;
    case TOY_TELESCOPE: t_telescope(v); break;
    case TOY_BALLOON: t_balloon(v); break;
    case TOY_PARTY: a_party(false); break;
    case TOY_ANNIV: a_party(true); break;
    default: a_ball(); break;
  }
}

// ---------------------------------------------------------------- sky easter eggs (behind the pair, 1x scenery)
static void easter_eggs_back(void) {
  if (PL->scene != SC_GARDEN || PL->act == ACT_FIREWORKS || PL->act == ACT_JULY4 || PL->act == ACT_CANADA || PL->act == ACT_MOONROOF ||
      PL->act == ACT_VALBORG || PL->act == ACT_KRAFTSKIVA || PL->act == ACT_LUNAR) return;
  if (PL->phase == PH_NIGHT) {
    int e = rnd16(WO->minute_of_day / 30 + WO->mday * 11 + 600);
    if (e < 13107) {  // shooting star (the telescope has its own)
      if (PL->act == ACT_TOY && PL->toy == TOY_TELESCOPE) return;
      int ph = WO->look ? ph16(4000, 0) : 6000;
      if (ph < 16384) { int sx = XS(950) - (int)((int64_t)W * 2 * ph >> 16), sy = TOP + 6 + ph * 50 / 65536; for (int j = 0; j < 10; j++) g_rect(sx + j * 2, sy - j, 2, 2, j < 2 ? WH : C_YEL); }
    } else if (e < 17695) {  // UFO with a tractor beam
      int ux = W / 2 + (WO->look ? sn(700, 0, W / 3) : W / 5), uy = TOP + 14;
      B2(ux, uy);
      for (int j = 0; j < 12; j++) { int hw = 2 + j / 2; for (int i = -hw; i <= hw; i += 2) g_px(i + (j & 1), 3 + j * 2, C_YEL); }
      g_rect(-9, 0, 18, 3, C_GRY); g_rect(-11, 1, 22, 1, C_GRY); g_rect(-5, -3, 10, 3, C_CYAN);
      for (int i = -8; i <= 8; i += 4) g_px(i, 1, i % 8 ? C_RED : C_YEL);
      E2();
    }
    return;
  }
  int e = rnd16(WO->minute_of_day / 20 + WO->mday * 7 + 300), hx, hw, hb;
  house(&hx, &hw, &hb);
  if (e < 9830) {  // a snail on the fence rail
    B2(ST(96), GY - 27);
    g_rect(0, 0, 5, 2, HX(0xAA5555)); g_disc(1, -1, 2, C_BRN); g_px(1, -1, C_GOLD); g_px(4, -1, K); g_px(5, -2, K);
    E2();
  } else if (e < 16384 && WO->wx == WX_CLOUD) {  // rainbow standing on the horizon
    static const uint8_t RC[6] = {HX(0xFF0000), HX(0xFF5500), HX(0xFFAA00), HX(0x00AA00), HX(0x0055FF), HX(0x5500FF)};
    int cx = ST(130), cy = hb - 46;
    for (int k = 0; k < 6; k++) {
      int rx = 48 - k * 2, ry = a_min(40, cy - TOP - 2) - k * 2, prev = 0;
      if (ry < 4) break;
      for (int i = -rx; i <= rx; i++) { int yy = ell(i, rx, ry), hi = i <= 0 ? a_max(yy, prev) : yy, lo = i <= 0 ? yy : a_min(yy, prev); if (i == -rx) lo = hi = yy; g_rect(cx + i, cy - hi, 1, hi - lo + 1, RC[k]); prev = yy; }
    }
  } else if (e < 20971 && WO->mon >= 4 && WO->mon <= 6) {  // a stork's nest on the chimney
    int wh = (hw * 55 + 50) / 100, rh = (hw * 50 + 50) / 100, ccx = hx + hw * 7 / 10, apy = hb - wh - rh;
    int roofy = apy + rh * (2 * (ccx - hx - hw / 2) + 5) / (hw + 6), nx = ccx + 3, ny = roofy - 11;
    if (ny - 15 < TOP) return;
    g_rect(nx - 4, ny - 7, 8, 5, WH); g_rect(nx - 6, ny - 6, 4, 3, K); g_px(nx - 7, ny - 4, K);
    g_rect(nx + 2, ny - 13, 2, 7, WH); g_rect(nx + 2, ny - 15, 3, 3, WH); g_px(nx + 3, ny - 14, K);
    g_rect(nx + 5, ny - 14, 4, 1, C_RED); g_px(nx + 5, ny - 13, C_RED);
    g_rect(nx - 6, ny - 2, 13, 3, C_BRN); g_rect(nx - 4, ny - 1, 9, 1, C_DBRN);
  }
}

// ---------------------------------------------------------------- the robot, the hungry thought
static void robot_place(void) {
  // R.U.R.: the robot (2x) stands in the widest free gap of the stage
  int bx = L, bw = 0, x = L;
  for (;;) {  // sweep the taken ranges from the left
    int nx = R, ne = R;
    for (int i = 0; i < NOC; i++) if (OC[i][1] > x && OC[i][0] < nx) { nx = a_max(OC[i][0], x); ne = OC[i][1]; }
    if (nx - x > bw) { bw = nx - x; bx = x; }
    if (nx >= R) break;
    for (int i = 0; i < NOC; i++) if (OC[i][0] <= ne && OC[i][1] > ne) ne = OC[i][1];
    x = ne;
  }
  if (RBX) x = RBX;
  else if (bw < 40) return;  // no room today: the robot stays out of this still
  else x = a_clamp(bx + bw / 2, L + 20, R - 20);
  B2(x, GY); robot(0, 0, PL->robot_lives); E2();
}

static void think_hungry(void) {  // low battery: a thought cloud with a big bone (2x)
  int bw = 40, bh = 22, by = TOP + 16;
  int fx = SI->head_dog_x ? SI->head_dog_x : XS(300), fy = SI->head_dog_y > by + 60 ? SI->head_dog_y - 4 : by + 70;
  int bx = a_clamp(fx - bw, a_max(a_vis_l(by), a_vis_l(by + 50)) + 6, a_min(a_vis_r(by), a_vis_r(by + 50)) - 6 - 2 * bw);
  static const uint8_t D[5][3] = {{20, 30, 45}, {50, 25, 55}, {80, 30, 45}, {35, 70, 42}, {65, 70, 42}};
  int mx = (fx * 2 + bx + bw) / 3, my = (fy * 2 + by + 2 * bh) / 3;
  for (int pass = 0; pass < 2; pass++) {
    uint8_t c = pass ? WH : K;
    int g = pass ? 0 : 2;
    g_disc(fx, fy, 2 + g, c); g_disc(mx, my, 4 + g, c);
    B2(bx, by);
    for (int i = 0; i < 5; i++) g_disc(bw * D[i][0] / 100, bh * D[i][1] / 100, (bh * D[i][2] + 50) / 100 + g / 2, c);
    E2();
  }
  B2(bx + bw, by + 10);  // the big bone
  static const int8_t KN[4][2] = {{-10, -2}, {-10, 2}, {10, -2}, {10, 2}};
  for (int i = 0; i < 4; i++) g_disc(KN[i][0], KN[i][1], 3, K);
  g_rect(-9, -2, 19, 5, K);
  for (int i = 0; i < 4; i++) g_disc(KN[i][0], KN[i][1], 2, WH);
  g_rect(-9, -1, 19, 3, WH);
  E2();
}

// ---------------------------------------------------------------- module API
static void frame(int w, int h, bool round, const World *wo, const Plan *p) {
  W = w; H = h; RND = round; WO = wo; PL = p;
  T = wo->look ? wo->t_ms : 2600;  // still frames are deterministic
  actor_frame(w, h, round);
}

void act_prepare(int w, int h, bool round, const World *wo, const Plan *p, SceneInfo *si) {
  if (wo->look) story_prepare(w, h, round, wo, p, si);
}

static void act_run(const Plan *p);
void act_draw(int w, int h, bool round, const World *wo, const Plan *p, SceneInfo *si) {
  frame(w, h, round, wo, p);
  SI = si;
  CH = !wo->look;
  si->head_dog_x = si->head_dog_y = si->head_cat_x = si->head_cat_y = 0;
  stage();
  easter_eggs_back();
  act_run(p);
  if (p->robot) {
    robot_place();
    if (CH) { stage(); act_run(p); }  // draw the act again over the robot: it stands behind the pair and their props
  }
  gfx_set_scale(1, 0, 0);
  if (wo->look) story_draw(w, h, round, wo, p, si);
}
static void act_run(const Plan *p) {
  switch (p->act) {
    case ACT_BALL: a_ball(); break;
    case ACT_SNOW: a_snow(); break;
    case ACT_UMBRELLA: a_umbrella(); break;
    case ACT_BEACH: a_beach(); break;
    case ACT_BREAKFAST: a_breakfast(); break;
    case ACT_COOK: a_cook(); break;
    case ACT_TIRED: a_tired(); break;
    case ACT_SLEEP: a_sleep(); break;
    case ACT_FLOORWASH: a_floorwash(); break;
    case ACT_LETTER: a_letter(); break;
    case ACT_STORM: a_storm(); break;
    case ACT_FOREST: a_forest(); break;
    case ACT_DANCE: a_dance(); break;
    case ACT_LAZY: a_lazy(); break;
    case ACT_WASHTUB: a_washtub(); break;
    case ACT_HANGING: a_hanging(); break;
    case ACT_EASTER: a_easter(); break;
    case ACT_FLAGS_CZ: a_flags(0); break;
    case ACT_JULY4: a_flags(1); break;
    case ACT_CANADA: a_flags(2); break;
    case ACT_XMAS: a_xmas(); break;
    case ACT_MIKULAS: a_mikulas(); break;
    case ACT_VALENTINE: a_valentine(); break;
    case ACT_HALLOWEEN: a_halloween(); break;
    case ACT_THANKS: a_thanks(); break;
    case ACT_FIREWORKS: a_fireworks(); break;
    case ACT_MOONROOF: a_moonroof(); break;
    case ACT_PARTY: a_party(false); break;
    case ACT_ANNIV: a_party(true); break;
    case ACT_TOY: a_toy(); break;
    case ACT_VALBORG: a_valborg(); break;
    case ACT_SE_DAY: a_flags(3); break;
    case ACT_MIDSOMMAR: a_midsommar(); break;
    case ACT_KRAFTSKIVA: a_kraftskiva(); break;
    case ACT_KANELBULLE: a_kanelbulle(); break;
    case ACT_LUCIA: a_lucia(); break;
    case ACT_SEMLA: a_semla(); break;
    case ACT_PATRICK: a_patrick(); break;
    case ACT_LUNAR: a_lunar(); break;
    default: a_ball(); break;
  }
}

void act_front(int w, int h, bool round, const World *wo, const Plan *p, const SceneInfo *si) {
  frame(w, h, round, wo, p);
  if (wo->look) { story_front(w, h, round, wo, p, si); return; }
  if (p->hungry) think_hungry();
}
