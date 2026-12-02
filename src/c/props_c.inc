// Pack C props (1.1): nature, seasons, weather, night and little adventures. Included by story.c.
// All 2x like the characters unless noted; black outlines so they read at a 1-second glance.
#define PC_LEAF HX(0xFFAA00)
#define PC_SAND HX(0xFFAA55)

// a filled half ellipse standing on y (rx x ry), only the lowest h rows; 1 px black outline. Screen px.
static void pc_dome_(int x, int y, int rx, int ry, int h, uint8_t c) {
  for (int j = 0; j <= ry && j <= h; j++) {
    int w = rx;
    while (w > 0 && (int64_t)w * w * ry * ry + (int64_t)j * j * rx * rx > (int64_t)rx * rx * ry * ry) w--;
    g_rect(x - w - 1, y - j, 2 * w + 3, 1, K);
    if (j < ry && j < h) g_rect(x - w, y - j, 2 * w + 1, 1, c);
  }
}

// a list of shapes at 2x around (x, y): w == 0 draws a disc of radius h; flip mirrors it (drawn facing right)
typedef struct { int8_t x, y, w, h; uint8_t c; } PcR;
static void pc_rl_(int x, int y, const PcR *r, int n, int flip) {
  Z(x, y);
  for (int i = 0; i < n; i++, r++) {
    int rx = flip ? -r->x - (r->w ? r->w - 1 : 0) : r->x;
    if (r->w) g_rect(rx, r->y, r->w, r->h, r->c); else g_disc(rx, r->y, r->h, r->c);
  }
  ZE();
}
#define PCN(a) ((int)(sizeof a / sizeof a[0]))

// a leafy branch growing in from the screen edge (dir -1 = left edge, 1 = right) to x, at y (its top). Screen px.
static void pc_branch(int x, int y, int dir) {
  int e = dir < 0 ? a_vis_l(y) - 2 : a_vis_r(y) + 2, x0 = a_min(e, x), x1 = a_max(e, x);
  g_rect(x0, y, x1 - x0, 6, K); g_rect(x0, y + 1, x1 - x0, 3, C_BRN);
  for (int k = 0; k < 3; k++) {
    int lx = x0 + 6 + k * (x1 - x0 - 12) / 2, ly = y + ((k & 1) ? 8 : -3);
    g_disc(lx, ly, 5, K); g_disc(lx, ly, 4, C_GRN); g_px(lx - 1, ly - 2, HX(0x55FF55));
  }
}

// the leaf pile: a heap of autumn leaves h px high on the ground (x = centre, y = ground). Screen px.
static void pc_leaves(int x, int y, int h) {
  if (h <= 1) return;
  pc_dome_(x, y, 30, h, h, C_BRN);
  for (int k = 0; k < 60; k++) {
    int lx = x - 26 + rndn(k * 13 + 1, 53), ly = y - 1 - rndn(k * 7 + 3, a_max(1, h - 2));
    int j = y - ly, w = 30 - 30 * j / a_max(1, h) - 2;  // keep inside the heap
    if (lx < x - w || lx > x + w - 3) continue;
    g_rect(lx, ly, 4, 2, (k & 3) == 0 ? C_RED : (k & 3) == 1 ? C_ORA : (k & 3) == 2 ? PC_LEAF : C_DBRN);
  }
}
// an igloo of snow blocks (x = centre, y = ground), only the lowest h px built; door = the dark doorway
static void pc_igloo(int x, int y, int h) {
  if (h <= 0) return;
  pc_dome_(x, y, 32, 30, h, WH);
  for (int r = 1; r * 7 < a_min(h, 30); r++) {  // block courses, staggered joints
    int yy = y - r * 7, w = 32 - (r * r * 7 * 7) / 60;
    g_rect(x - w + 1, yy, 2 * w - 1, 1, C_GRY);
    for (int k = -3; k <= 3; k++) { int bx = x + k * 10 + (r & 1) * 5; if (bx > x - w + 3 && bx < x + w - 3) g_rect(bx, yy + 1, 1, 6, C_GRY); }
  }
  if (h >= 16) { g_disc(x, y - 10, 9, K); g_rect(x - 9, y - 10, 19, 10, K); g_disc(x, y - 10, 7, C_NAVY); g_rect(x - 7, y - 10, 15, 10, C_NAVY); }
}

// a rainbow arc standing on y, centre x, outer radius r (screen px); only x <= reveal is drawn (sweeps in)
static void pc_rainbow(int x, int y, int r, int reveal) {
  static const uint8_t BC[7] = {K, C_RED, C_ORA, C_YEL, C_GRN, C_BLUE, K};
  static const uint8_t BW[7] = {1, 3, 3, 3, 3, 3, 1};
  int ro = r;
  for (int b = 0; b < 7; b++) {
    int ri = ro - BW[b];
    for (int dy = 0; dy < ro; dy++) {
      int xo = ro, xi = 0;
      while (xo > 0 && xo * xo + dy * dy > ro * ro) xo--;
      if (dy < ri) { xi = ri; while (xi > 0 && xi * xi + dy * dy > ri * ri) xi--; }
      int ax = x - xo, aw = xo - xi, bx = x + xi + 1;
      if (ax < reveal) g_rect(ax, y - dy, a_min(aw, reveal - ax), 1, BC[b]);
      if (bx < reveal) g_rect(bx, y - dy, a_min(aw, reveal - bx), 1, BC[b]);
    }
    ro = ri;
  }
}

// a big wave rolling towards dir (1 = right): the crest at x, h px high, the body trailing behind. Screen px.
static void pc_wave(int x, int y, int h, int dir) {
  if (h <= 2) return;
  for (int i = 0; i < 72; i += 2) {  // the body: tall at the crest, a long low tail behind it, foam on top
    int hh = h * (72 - i) * (72 - i) / 5184, cx = x - dir * (i + 4);
    if (hh < 2) continue;
    g_rect(cx - 1, y - hh - 1, 3, hh + 2, K);
    g_rect(cx - 1, y - hh, 3, hh + 1, i < 20 ? C_BLUE : C_NAVY);
    g_rect(cx - 1, y - hh, 3, 1, WH);
  }
  int cr = h / 3 + 2, cy = y - h + cr;  // the curling lip with a white foam cap
  g_disc(x, cy, cr + 1, K); g_disc(x, cy, cr, C_BLUE); g_rect(x - cr + 1, cy - cr, 2 * cr - 1, 2, WH);
  g_rect(x - dir * 6 - 1, cy, 3, y - cy + 1, K); g_rect(x - dir * 6, cy, 1, y - cy, C_BLUE);
  g_rect(x + dir * (cr + 3) - 1, cy - cr + ((S.tr / 150) & 1) * 3, 3, 3, WH);
}

// a blackbird nest on (x, y) = its bottom centre: 3 blue eggs, n of them hatched into yellow chicks
// (beaks open wide when open != 0); the next egg to hatch is shifted by wig px (it rocks)
static const PcR PC_EGG[] = {{0, -6, 0, 3, K}, {0, -6, 0, 2, HX(0x55FFFF)}, {-1, -7, 1, 1, WH}};
static const PcR PC_CHICK[] = {{0, -8, 0, 3, K}, {0, -8, 0, 2, C_YEL}, {-1, -8, 1, 1, K}, {1, -8, 1, 1, K}};
static const PcR PC_BEAK[2][4] = {{{-1, -12, 3, 2, K}, {0, -11, 1, 1, C_ORA}, {0, -11, 1, 1, C_ORA}, {0, -11, 1, 1, C_ORA}},
  {{-2, -14, 5, 4, K}, {-1, -13, 1, 3, C_ORA}, {1, -13, 1, 3, C_ORA}, {0, -12, 1, 2, C_RED}}};
static const PcR PC_BOWL[] = {{-9, -5, 19, 5, K}, {-7, 0, 15, 2, K}, {-8, -4, 17, 3, C_BRN}, {-6, -1, 13, 1, C_BRN},
  {-7, -4, 3, 1, C_DBRN}, {0, -3, 4, 1, C_DBRN}, {5, -4, 3, 1, PC_LEAF}, {-3, -2, 3, 1, PC_LEAF}};
static void pc_nest(int x, int y, int n, int wig, int open) {
  for (int k = 0; k < 3; k++) {
    int ex = x + (k - 1) * 10;
    if (k < n) { pc_rl_(ex, y, PC_CHICK, PCN(PC_CHICK), 0); pc_rl_(ex, y, PC_BEAK[open != 0], 4, 0); }
    else pc_rl_(ex + (k == n ? wig * 2 : 0), y, PC_EGG, PCN(PC_EGG), 0);
  }
  pc_rl_(x, y, PC_BOWL, PCN(PC_BOWL), 0);
}

// a green frog, (x, y) = its feet, facing right unless left; jump = hind legs stretched out (mid-leap)
static const PcR PC_FROG[] = {{0, -3, 0, 4, K}, {-5, -3, 11, 4, K}, {0, -3, 0, 3, C_GRN}, {-4, -3, 9, 3, C_GRN}, {-2, -1, 5, 1, HX(0xAAFF55)},
  {-2, -7, 0, 2, K}, {2, -7, 0, 2, K}, {-2, -7, 0, 1, WH}, {2, -7, 0, 1, WH}, {-1, -7, 1, 1, K}, {3, -7, 1, 1, K}, {1, -4, 3, 1, K}};
static const PcR PC_FROGLEG[2][2] = {{{-5, 0, 3, 1, K}, {3, 0, 3, 1, K}}, {{-8, -3, 4, 2, K}, {-9, -1, 3, 2, K}}};
static void pc_frog(int x, int y, int left, int jump) {
  pc_rl_(x, y, PC_FROGLEG[jump != 0], 2, left);
  pc_rl_(x, y, PC_FROG, PCN(PC_FROG), left);
}

static const PcR PC_FIRE[] = {{-10, -1, 0, 2, K}, {-5, -1, 0, 2, K}, {0, -1, 0, 2, K}, {5, -1, 0, 2, K}, {10, -1, 0, 2, K},
  {-10, -1, 0, 1, C_GRY}, {-5, -1, 0, 1, C_GRY}, {0, -1, 0, 1, C_GRY}, {5, -1, 0, 1, C_GRY}, {10, -1, 0, 1, C_GRY},
  {-7, -4, 14, 3, K}, {-6, -3, 12, 1, C_BRN}, {0, -9, 0, 5, C_RED}};
static const PcR PC_FLAME[3][4] = {{{-2, -18, 4, 9, C_RED}, {-4, -14, 2, 4, C_RED}, {-1, -14, 3, 6, C_ORA}, {0, -8, 0, 3, C_YEL}},
  {{-1, -17, 4, 9, C_RED}, {3, -14, 2, 4, C_RED}, {-1, -13, 3, 6, C_ORA}, {0, -8, 0, 3, C_YEL}},
  {{-2, -16, 4, 8, C_RED}, {-4, -12, 2, 4, C_RED}, {0, -12, 3, 5, C_ORA}, {0, -7, 0, 3, C_YEL}}};
// a campfire (x = centre, y = ground): a ring of stones, a log and a flickering flame
static void pc_fire(int x, int y) {
  pc_rl_(x, y, PC_FIRE, PCN(PC_FIRE), 0);
  pc_rl_(x, y, PC_FLAME[(S.tr / 120) % 3], 4, 0);
}

// a small owl, (x, y) = its feet; wide = big round alarmed eyes (else sleepy shut ones); flap = wings out (flying)
static const PcR PC_OWL[] = {{0, -6, 0, 6, K}, {-6, -10, 13, 9, K}, {0, -6, 0, 5, C_BRN}, {-5, -9, 11, 7, C_BRN}, {0, -3, 0, 3, PC_SAND},
  {-6, -13, 3, 3, K}, {4, -13, 3, 3, K}, {0, -8, 1, 3, C_ORA}, {-3, 0, 2, 1, C_ORA}, {2, 0, 2, 1, C_ORA}};
static const PcR PC_OWLWING[] = {{-12, -10, 8, 5, K}, {5, -10, 8, 5, K}, {-11, -9, 6, 3, C_BRN}, {6, -9, 6, 3, C_BRN}};
static const PcR PC_OWLEYE[2][6] = {{{-5, -9, 4, 1, K}, {2, -9, 4, 1, K}, {-5, -10, 1, 1, K}, {5, -10, 1, 1, K}, {-5, -9, 4, 1, K}, {2, -9, 4, 1, K}},
  {{-3, -9, 0, 3, K}, {3, -9, 0, 3, K}, {-3, -9, 0, 2, C_YEL}, {3, -9, 0, 2, C_YEL}, {-3, -9, 1, 1, K}, {3, -9, 1, 1, K}}};
static void pc_owl(int x, int y, int wide, int flap) {
  if (flap) pc_rl_(x, y, PC_OWLWING, PCN(PC_OWLWING), 0);
  pc_rl_(x, y, PC_OWL, PCN(PC_OWL), 0);
  pc_rl_(x, y, PC_OWLEYE[wide != 0], 6, 0);
}

// a constellation at (x, y), 2x: which 0 = the bone (5 lines), 1 = the fish (7 lines); n lines drawn so far
static void pc_constel(int x, int y, int which, int n) {
  static const int8_t ST[2][12] = {{-17, -4, -17, 4, -12, 0, 12, 0, 17, -4, 17, 4}, {-21, 0, -6, -8, -6, 8, 11, 0, 21, -7, 21, 7}};
  static const uint8_t LN[2][14] = {{0, 2, 1, 2, 2, 3, 3, 4, 3, 5}, {0, 1, 1, 3, 3, 2, 2, 0, 3, 4, 4, 5, 5, 3}};
  const int8_t *s = ST[which & 1];
  const uint8_t *l = LN[which & 1];
  Z(x, y);
  for (int i = 0; i < a_min(n, which ? 7 : 5); i++) g_line(s[2 * l[2 * i]], s[2 * l[2 * i] + 1], s[2 * l[2 * i + 1]], s[2 * l[2 * i + 1] + 1], C_SKY);
  for (int k = 0; k < 6; k++) p_star(s[2 * k], s[2 * k + 1], (k & 1) ? WH : C_YEL, 1 + ((S.tr / 200 + k + which) % 3 == 0));
  ZE();
}
