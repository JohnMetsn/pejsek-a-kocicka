// 1.1 story pack B (everyday stories: games, music, clock gags, toys): its C props. Included by story.c.
// All 2x like the characters (Z/ZE) with black outlines. Declared as //@prop lines in tools/story/pack_b.c.

// a magician's top hat, brim centre at (x, y): black crown with a grey shine and a red band
static void pb_hat(int x, int y) {
  Z(x, y);
  g_rect(-9, -2, 19, 4, K); g_rect(-8, -1, 17, 2, C_DGRY);
  g_rect(-7, -22, 15, 21, K); g_rect(-6, -21, 13, 19, C_DGRY);
  g_rect(-4, -19, 2, 11, C_GRY);
  g_rect(-6, -7, 13, 3, C_RED);
  ZE();
}

// two googly eyes side by side (1x, they sit in the clock panel), centre (x, y); pupils look dx (-3..3),
// lid 0 = open .. 9 = shut
static void pb_eyes(int x, int y, int dx, int lid) {
  dx = a_clamp(dx, -4, 4); lid = a_clamp(lid, 0, 12);
  for (int k = -1; k <= 1; k += 2) {
    int ex = x + k * 9;
    g_rect(ex - 8, y - 13, 17, 27, K); g_rect(ex - 7, y - 12, 15, 25, WH);
    int px = ex - 4 + dx, py = y - 5 + (dx ? 3 : 0);
    g_rect(px, py, 9, 11, C_RED); g_rect(px + 2, py + 2, 5, 7, K); g_rect(px + 2, py + 2, 2, 2, WH);
    if (lid) { g_rect(ex - 7, y - 12, 15, lid * 2, C_PINK); g_rect(ex - 7, y - 12 + lid * 2, 15, 2, K); }
  }
}

// a watering can held by its handle at (x, y); f = 1 spout to the right, -1 to the left
static void pb_can(int x, int y, int f) {
  Z(x, y);
  g_rect(-5, 0, 11, 8, K); g_rect(-4, 1, 9, 6, C_GRN); g_rect(-4, 1, 9, 1, HX(0x55FF55));
  g_rect(-3, -3, 7, 2, K);                                       // handle
  for (int j = 0; j < 5; j++) g_rect(f > 0 ? 5 + j : -7 - j, 4 - j, 3, 2, K);  // spout
  g_rect(f > 0 ? 9 : -12, -2, 4, 3, K); g_rect(f > 0 ? 10 : -11, -1, 2, 1, C_GRY);
  ZE();
}

// the magic flower: a stem from the ground (x, gy) up h screen px with two leaves; bloom radius r (0 = bud)
static void pb_flower(int x, int gy, int h, int r) {
  int ty = gy - h;
  g_rect(x - 2, ty, 5, h, K); g_rect(x - 1, ty, 3, h, C_GRN);
  for (int k = 1; k <= 2; k++) if (h > 20 * k) {
    int ly = gy - h * k / 3, s = k == 1 ? 1 : -1;
    g_disc(x + s * 7, ly, 5, K); g_disc(x + s * 7, ly, 4, C_GRN);
  }
  if (r < 3) { g_disc(x, ty, 4, K); g_disc(x, ty, 3, C_DGRN); return; }
  for (int k = 0; k < 16; k++) { int32_t a = (k & 7) * 8192; g_disc(x + a_m16(r, icos(a)), ty + a_m16(r, isin(a)), r / 2 + (k < 8), k < 8 ? K : C_YEL); }
  g_disc(x, ty, r * 5 / 8, K); g_disc(x, ty, r * 5 / 8 - 1, C_BRN);
}

// an easel with a canvas on the ground at x; front = 0: we see the back of the canvas, 1: the portrait (of you)
static void pb_easel(int x, int gy, int front) {
  Z(x, gy);
  g_line(-8, 0, -3, -20, K); g_line(8, 0, 3, -20, K); g_line(-7, 0, -2, -20, C_ORA); g_line(7, 0, 2, -20, C_ORA);
  g_rect(-11, -10, 23, 3, K);
  g_rect(-10, -27, 21, 18, K);
  g_rect(-9, -26, 19, 16, front ? WH : C_BRN);
  if (!front) { g_rect(-7, -24, 15, 12, HX(0xFFFFAA)); ZE(); return; }
  g_disc(0, -18, 6, K); g_disc(0, -18, 5, HX(0xFFAA55));
  g_rect(-5, -25, 11, 3, C_DBRN);
  g_rect(-3, -20, 2, 2, K); g_rect(2, -20, 2, 2, K);
  g_rect(-3, -16, 7, 1, K); g_px(-4, -17, K); g_px(4, -17, K);
  ZE();
}

// an accordion held at (x, y) (bellows centre); hw = half the bellows width in screen px (6 .. 60)
static void pb_accord(int x, int y, int hw) {
  hw = a_clamp(hw, 6, 70);
  g_rect(x - hw, y - 12, 2 * hw, 24, K);
  int n = hw / 4 + 1;
  for (int k = 0; k < 2 * n; k++) g_rect(x - hw + k * hw / n, y - 11, a_max(1, hw / n - 1), 22, k & 1 ? C_DRED : C_RED);
  for (int s = -1; s <= 1; s += 2) {
    int bx = x + s * hw - (s < 0 ? 10 : 0);
    g_rect(bx, y - 15, 10, 30, K); g_rect(bx + 1, y - 14, 8, 28, s < 0 ? WH : C_DGRY);
    for (int j = 0; j < 4; j++) g_rect(bx + (s < 0 ? 2 : 3), y - 11 + j * 7, s < 0 ? 6 : 3, 3, s < 0 ? K : WH);
  }
}

// a kitchen chair standing on gy, centre x; f = which side its back is on (1 right, -1 left)
static void pb_chair(int x, int gy, int f) {
  Z(x, gy);
  int bx = f > 0 ? 5 : -8;
  g_rect(-9, -12, 19, 4, K); g_rect(-8, -9, 4, 9, K); g_rect(5, -9, 4, 9, K); g_rect(bx, -27, 4, 16, K);
  g_rect(-8, -11, 17, 2, C_ORA); g_rect(-7, -9, 2, 8, C_ORA); g_rect(6, -9, 2, 8, C_ORA); g_rect(bx + 1, -26, 2, 15, C_ORA);
  ZE();
}

// a folded paper boat, keel centre at (x, y), tilt -2..2
static void pb_boat(int x, int y, int tilt) {
  Z(x, y);
  for (int j = 0; j < 7; j++) g_rect(tilt - j - 1, -13 + j, 2 * j + 3, 1, K);      // sail outline
  for (int j = 0; j < 5; j++) g_rect(-11 + j, -6 + j, 23 - 2 * j, 1, K);           // hull outline
  for (int j = 1; j < 6; j++) g_rect(tilt - j, -13 + j, 2 * j + 1, 1, WH);
  for (int j = 1; j < 4; j++) g_rect(-10 + j, -6 + j, 21 - 2 * j, 1, WH);
  g_rect(-11, -6, 23, 1, K);
  ZE();
}

// a picnic sandwich (a triangle cut, seen from the side), centre-bottom (x, y)
static void pb_sand(int x, int y) {
  Z(x, y);
  for (int j = 0; j < 5; j++) g_rect(-j - 1, -6 + j, 2 * j + 3, 1, K);
  g_rect(-6, -2, 13, 3, K);
  for (int j = 1; j < 5; j++) g_rect(-j, -6 + j, 2 * j + 1, 1, j == 2 ? C_GRN : j == 3 ? C_RED : HX(0xFFAA55));
  g_rect(-5, -1, 11, 1, HX(0xFFAA55));
  ZE();
}

// alarm-clock bells on a ringing digit whose top-left corner is (x, y), with shake lines
static void pb_bells(int x, int y) {
  for (int k = 0; k < 2; k++) { int bx = x + 2 + k * 20; g_disc(bx, y - 1, 5, K); g_disc(bx, y - 1, 4, C_ORA); g_rect(x - 7 + k * 34, y + 6, 4, 2, WH); g_rect(x - 7 + k * 34, y + 18, 4, 2, WH); }
  g_rect(x + 11, y - 7, 3, 6, K);
}


// three icicles hanging under a frozen digit (left x, bottom y); the middle one is long (tip at x + 12, y + 14)
static void pb_ice(int x, int y) {
  for (int k = 0; k < 3; k++) {
    int n = k == 1 ? 7 : 4, ix = x + 4 + k * 8;
    for (int j = 0; j < n; j++) { int w = 6 - j * 5 / n; g_rect(ix + 3 - w / 2 - 1, y + j * 2, w + 2, 3, K); g_rect(ix + 3 - w / 2, y + j * 2, w, 2, j < 2 ? WH : C_CYAN); }
  }
}

// a clock digit fallen on its side like a domino (the HUD's own 6x10 font at 4 px, same outline and shadow):
// digit index i (0-3) of the current time, (x, y) = bottom-left of the lying digit, dir 1 = its top points right
extern bool g_clock_24h;
static const uint8_t PB_DIG[10][10] = {
  {0x1E, 0x3F, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x3F, 0x1E}, {0x0C, 0x1C, 0x3C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x3F, 0x3F},
  {0x1E, 0x3F, 0x33, 0x03, 0x07, 0x0E, 0x1C, 0x38, 0x3F, 0x3F}, {0x1E, 0x3F, 0x33, 0x03, 0x0E, 0x0F, 0x03, 0x33, 0x3F, 0x1E},
  {0x33, 0x33, 0x33, 0x33, 0x3F, 0x3F, 0x03, 0x03, 0x03, 0x03}, {0x3F, 0x3F, 0x30, 0x3E, 0x3F, 0x03, 0x03, 0x33, 0x3F, 0x1E},
  {0x1E, 0x3E, 0x30, 0x3E, 0x3F, 0x33, 0x33, 0x33, 0x3F, 0x1E}, {0x3F, 0x3F, 0x03, 0x07, 0x0E, 0x0C, 0x1C, 0x18, 0x18, 0x18},
  {0x1E, 0x3F, 0x33, 0x33, 0x1E, 0x3F, 0x33, 0x33, 0x3F, 0x1E}, {0x1E, 0x3F, 0x33, 0x33, 0x3F, 0x1F, 0x03, 0x03, 0x1F, 0x1E}};
static void pb_lying(int i, int x, int y, int dir) {
  int hh = S.w->minute_of_day / 60 % 24, mm = S.w->minute_of_day % 60;
  if (!g_clock_24h) { hh %= 12; if (!hh) hh = 12; }
  int v = i <= 0 ? hh / 10 : i == 1 ? hh % 10 : i == 2 ? mm / 10 : mm % 10;
  if (i <= 0 && !v && !g_clock_24h) return;
  for (int pass = 1; pass < 3; pass++)
    for (int r = 0; r < 10; r++)
      for (int c = 0; c < 6; c++)
        if (PB_DIG[v][r] & (0x20 >> c)) {
          int px = x + 4 * (dir > 0 ? 9 - r : r), py = y - 24 + 4 * (dir > 0 ? c : 5 - c);
          if (pass == 1) g_rect(px - 1, py - 1, 6, 6, K);
          else g_rect(px, py, 4, 4, WH);
        }
}
