// 1.1 story pack B: 14 everyday stories (daily life, games, music, clock gags, toys). Same C subset as
// stories.c (compiled by stc.py). Props: src/c/props_b.inc.
//@prop pb_hat 2
//@prop pb_eyes 4
//@prop pb_can 3
//@prop pb_flower 4
//@prop pb_easel 3
//@prop pb_accord 3
//@prop pb_chair 3
//@prop pb_boat 3
//@prop pb_sand 2
//@prop pb_bells 2
//@prop pb_ice 2
//@prop pb_lying 4

STORY(b_domino, X_DAY, 0, 0, NEW)
STORY(b_swing, X_DAY, 0, 0, NEW)
STORY(b_eyes, X_DAY, 0, 0, NEW)
STORY(b_alarm, X_DAY, 0, 0, NEW)
STORY(b_magic, X_DAY, 0, 0, NEW)
STORY(b_lick, X_DAY | X_SNOWY, 0, 0, CTX | NEW)
STORY(b_picnic, X_DAY | X_OUT | X_DRY, 0, X_SNOWY | X_NIGHT, NEW)
STORY(b_flower, X_DAY | X_OUT, X_GARDEN | X_FOREST, X_SNOWY | X_NIGHT | X_RAIN, NEW)
STORY(b_portrait, X_DAY, 0, X_RAIN, NEW)
STORY(b_accord, X_DAY, 0, X_RAIN, NEW)
STORY(b_chairs, X_DAY | X_HOME, 0, 0, NEW)
STORY(b_gum, X_DAY, 0, 0, NEW)
STORY(b_boat, X_DAY | X_OUT | X_RAIN, 0, X_SNOWY, CTX | NEW)
STORY(b_rope, X_DAY, 0, X_RAIN, NEW)

// --- B1. DOMINOES: kitty bonks the first digit and the whole clock topples like dominoes; the last digit
// falls off the panel into doggy's paws, he throws it back and they all stand up again
static void st_b_domino(void) {
  static const int8_t O[5] = {0, 1, 4, 2, 3};
  int s = S.mir ? -1 : 1, f = S.mir ? 3 : 0, l = 3 - f;
  int gx = a_clamp(DX(l) + s * 30, S.left + 18, S.right - 18);
  Box d = put(true, IN(2000, 4000) ? SP_DOG_ARMUP : SP_DOG_STAND, gx, S.gy, !S.mir, 0);
  int cy = d.y + 6 - DBOT(), ex = gx - DX(l);
  for (int k = 4; k >= 0; k--) {
    int i = O[S.mir ? 4 - k : k], t0 = 1100 + k * 260, tb = 4100 + (3 - k) * 180, dx = 0, dy = 0;
    if (k == 2) dy = wob(t0, -6);
    else if (k < 4) {
      if (IN(t0, t0 + 130)) dx = s * 6;
      else if (IN(t0 + 130, tb)) { dy = -120; if (DRAW) pb_lying(i, S.g.dig_x[i] - (S.mir ? 16 : 0), DBOT() - (3 - k) * 4, s); }
      else dy = wob(tb, -5);
    }
    else if (S.t < 3300) { int32_t u = P(t0, t0 + 600); dx = a_m16(ex, u); dy = a_m16(cy, a_m16(u, u)); }
    else { int32_t u = E(3300, 4100); dx = lerp(ex, 0, u); dy = lerp(cy, 0, u) - a_hop(u, 40); }
    fx(i, dx, dy, 0);
  }
  int kx = DX(f) - s * 4, cl = 0;
  SprId cs = SP_CAT_STAND;
  if (S.t < 700) { kx = lerp(S.mir ? S.exr : S.exl, kx, P(0, 700)); cs = sp(false, P_RUN, true); }
  else if (S.t < 1500) { cl = a_hop(P(700, 1500), S.gy - S.g.dig_y - 66); cs = SP_CAT_JUMP; }
  else if (S.t >= 4600) cs = sp(false, P_DANCE, false);
  put(false, cs, kx, S.gy, S.mir, cl);
  wordf(1150, 2500, S.W / 2, S.top + 4, "CLICK-CLACK!", 2, C_YEL);
  say(false, 4700, TL, "AGAIN! AGAIN!");
}

// --- B2. SWING: a digit comes down on two ropes and kitty swings on it; doggy pushes, she flies off
static void st_b_swing(void) {
  int i = pick_digit(), s = S.mir ? -1 : 1;
  int amp = S.t < 1400 ? 0 : S.t < 4200 ? 6 + a_m16(18, P(1400, 4000)) : 0;
  int sw = S.t < 4200 ? sn(1300, amp) : a_m16(s * 24, 65536 - P(4200, 5600)) + wob(5600, 3);
  int dy = a_m16(110, E(0, 900) - E(4400, 5400)) - a_abs(sw) / 3;
  fx(i, sw, dy, 0);
  int x0 = S.g.dig_x[i], tx = x0 + sw, ty = S.g.dig_y + dy;
  if (DRAW && dy > 4) {
    g_line(x0 + 3, S.g.dig_y + 4, tx + 3, ty, K); g_line(x0 + 4, S.g.dig_y + 4, tx + 4, ty, C_BRN);
    g_line(x0 + 20, S.g.dig_y + 4, tx + 20, ty, K); g_line(x0 + 21, S.g.dig_y + 4, tx + 21, ty, C_BRN);
  }
  int seat = S.gy - ty, cx = tx + 12, cl = seat;
  SprId cs = SP_CAT_SIT;
  if (S.t < 900) { cx = lerp(S.mir ? S.exr : S.exl, DX(i) - s * 20, P(0, 900)); cl = 0; cs = sp(false, P_RUN, true); }
  else if (S.t < 1400) { int32_t u = P(900, 1400); cx = lerp(DX(i) - s * 20, cx, u); cl = a_m16(seat, u) + a_hop(u, 24); cs = SP_CAT_JUMP; }
  else if (S.t >= 4200) { int32_t u = P(4200, 5100); cx = lerp(DX(i) + s * 24, DX(i) + s * 64, u); cl = a_max(0, a_m16(seat, 65536 - u) + a_hop(u, 50)); cs = S.t < 5100 ? SP_CAT_JUMP : SP_CAT_STAND; }
  int dgx = DX(i) - s * 30;
  put(true, S.t >= 1400 && S.t < 4200 && blink(650) ? SP_DOG_ARMUP : SP_DOG_STAND, dgx, S.gy, S.mir, 0);
  put(false, cs, cx, S.gy, S.mir, cl);
  int wx = DX(i) + (DX(i) < S.W / 2 ? 80 : -80);
  wordf(1800, 3100, wx, S.gy - 96, "HIGHER!", 2, WH);
  wordf(3300, 4300, wx, S.gy - 96, "TOO HIGH!", 2, C_YEL);
  say(true, 4500, TL, "TIME FLIES!");
}

// --- B3. CLOCK EYES: the colon turns into two googly eyes that follow them around... and then you
static void st_b_eyes(void) {
  static const Key C[] = {{0, -20, P_WALK, 0, 0}, {2000, 32, P_WALK, 0, 0}, {2100, 32, P_UP | KF_R, 0, 0}, {2700, 32, P_STAND | KF_R, 0, 0}, {3000, 18, P_WALK, 0, 0}, {3400, 18, P_STAND | KF_R, 0, 0}};
  static const Key D[] = {{0, 120, P_WALK, 0, 0}, {500, 120, P_WALK, 0, 0}, {2200, 72, P_WALK, 0, 0}, {2300, 72, P_UP | KF_L, 0, 0}, {3000, 86, P_WALK, 0, 0}, {3400, 86, P_STAND | KF_L, 0, 0}, {3700, 86, P_WAVE, 0, 0}, {4300, 86, P_STAND | KF_L, 0, 0}};
  Box c = TRACK(false, C), d = TRACK(true, D);
  bool on = IN(300, 5700);
  int cx = DXc(4), ey = S.top + 18;
  int32_t u = E(300, 800) - E(5200, 5700);
  if (on) fx(4, 0, -120, 0);
  int tx = (S.t < 2400 || IN(2700, 3000)) ? c.x + c.w / 2 : d.x + d.w / 2;
  int look = S.t >= 4200 ? 0 : (tx - cx) / 12;
  int lid = S.t < 1100 ? 12 - (int)(S.t - 800) / 25 : S.t >= 4950 ? (int)(S.t - 4950) / 20 : IN(3900, 4050) ? 12 : IN(2900, 3500) ? 5 : 0;
  if (DRAW && on) {
    if (IN(800, 5200)) pb_eyes(cx, ey, look, lid);
    else for (int k = 0; k < 2; k++) { int x = lerp(cx - 4, cx - 13 + k * 18, u), y = lerp(S.g.dig_y + 8 + k * 16, ey - 4, u); g_rect(x - 1, y - 1, 10, 10, K); g_rect(x, y, 8, 8, C_RED); }
  }
  wordf(2100, 2600, S.W / 2, S.gy - 100, "?!", 3, C_YEL);
  say(true, 2700, 4000, "IS IT LOOKING AT US?");
  say(false, 4400, TL, "NO. AT YOU.");
}

// --- B4. ALARM CLOCK: doggy naps, a digit rings like an alarm clock, then hops down and rings on his nose
static void st_b_alarm(void) {
  int i = pick_digit(), s = S.mir ? -1 : 1;
  int gx = X(45);
  bool up = S.t >= 3700;
  Box d = put(true, !up ? SP_DOG_LIE : S.t < 4300 ? SP_DOG_JUMP : SP_DOG_STAND, gx, S.gy, S.mir, up && S.t < 4300 ? a_hop(P(3700, 4300), 30) : 0);
  bool ring = IN(600, 1800) || IN(2600, 4200);
  int jx = ring ? (int)((S.tr / 40) & 1) * 4 - 2 : 0;
  int tdx = gx - DX(i), tdy = S.gy - 32 - DBOT();
  int dx = 0, dy = ring ? -a_abs(sn(240, 4)) : 0;
  if (IN(2600, 3600)) { int32_t u = P(2600, 3600); dx = a_m16(tdx, u); dy = a_m16(tdy, u) - a_abs(sn(330, 24)); }
  else if (IN(3600, 4200)) { dx = tdx; dy = tdy - a_abs(sn(260, 12)); }
  else if (IN(4200, 5000)) { int32_t u = E(4200, 5000); dx = lerp(tdx, 0, u); dy = lerp(tdy, 0, u) - a_hop(u, 30); }
  fx(i, dx + jx, dy, ring ? C_YEL : 0);
  if (DRAW && ring) pb_bells(S.g.dig_x[i] + dx + jx, S.g.dig_y + dy);
  static const Key C[] = {{0, 85, P_STAND | KF_L, 0, 0}, {2600, 85, P_UP | KF_L, 0, 0}, {3700, 85, P_DANCE, 0, 0}};
  TRACK(false, C);
  wordf(600, 1700, DX(i), S.top + 4, "RING RING!", 2, C_YEL);
  if (FRONT && S.t < 2600) zzz(d.x + d.w / 2 + s * 4, d.y - 4);
  say(true, 1900, 2700, "FIVE MORE MINUTES...");
  say(true, 4300, 5200, "I'M UP! I'M UP!");
  say(false, 5200, TL, "GOOD MORNING, SUNSHINE!");
}

// --- B5. MAGIC: doggy the magician throws his top hat over a digit... abracadabra, the digit is gone!
// Again: it is back, and a bird flies out of the hat
static void st_b_magic(void) {
  int i = pick_digit(), s = S.mir ? -1 : 1;
  bool wave = IN(1600, 2200) || IN(3700, 4100);
  Box d = put(true, wave || IN(600, 900) ? SP_DOG_ARMUP : S.t >= 5300 ? sp(true, P_WAVE, false) : SP_DOG_STAND, X(18), S.gy, S.mir, 0);
  int hx = d.x + (S.mir ? d.w * 3 / 10 : d.w * 7 / 10), hy = d.y + 8;
  int cx = DX(i), cy = DBOT() + 3, ly = cy - 26, x = hx, y = hy;
  if (IN(800, 1600)) { int32_t u = E(800, 1600); x = lerp(hx, cx, u); y = lerp(hy, cy, u) - a_hop(u, 30); }
  else if (IN(1600, 4500)) {
    x = cx; y = cy;
    if (IN(2200, 3700)) y = lerp(cy, ly, E(2200, 2600)) + (S.t > 2600 ? sn(900, 2) - a_m16(ly - cy, -E(3300, 3700)) : 0);
    if (S.t >= 4100) y = lerp(cy, ly, E(4100, 4500));
  } else if (IN(4500, 5300)) { int32_t u = E(4500, 5300); x = lerp(cx, hx, u); y = lerp(ly, hy, u); }
  fx(i, 0, IN(1900, 3900) ? -120 : 0, 0);
  if (DRAW) {
    pb_hat(x, y);
    int px = d.x + (S.mir ? 0 : d.w), py = d.y + 22, wy = py - (wave ? 18 : 6);
    g_line(px, py, px + s * 12, wy, K); g_line(px + 1, py, px + s * 12 + 1, wy, K); g_rect(px + s * 12 - 1, wy - 2, 3, 3, WH);
    if (wave) sparkle(cx, S.g.dig_y + 20, 6, 22, C_YEL);
    if (IN(4200, 5600)) { int32_t u = P(4200, 5600); p_bird(lerp(cx, cx + s * 120, u), cy - a_m16(80, u), S.mir, blink(100)); }
  }
  static const Key C[] = {{0, 82, P_SIT | KF_L, 0, 0}, {2300, 82, P_UP | KF_L, 0, 0}, {3500, 82, P_SIT | KF_L, 0, 0}, {4500, 82, P_WAVE, 0, 0}};
  TRACK(false, C);
  wordf(1600, 2200, S.W / 2, S.top + 4, "ABRACADABRA!", 2, C_YEL);
  wordf(3700, 4100, S.W / 2, S.top + 4, "ABRACADABRA!", 2, C_YEL);
  say(false, 2500, 3500, "WHERE DID IT GO?!");
  say(false, 4700, TL, "BRAVO! ENCORE!");
}

// --- B6. DON'T LICK THE CLOCK: a frozen digit sags with icicles, kitty licks one and gets stuck;
// doggy pulls her free and the digit springs back
static void st_b_lick(void) {
  int i = pick_digit(), x = DX(i), s = S.mir ? -1 : 1;
  bool ice = S.t < 3800;
  int sag = a_m16(70, E(0, 1200)) + (IN(2900, 3800) ? 8 + ((S.tr / 120) & 1) * 3 : 0);
  if (S.t >= 3800) sag = a_m16(78, 65536 - E(3800, 4100)) + wob(4100, -8);
  fx(i, 0, sag, ice ? HX(0xAAFFFF) : 0);
  int ib = DBOT() + sag + 14;
  int reach = S.gy - ib - 52;
  int cl = 0, cx = x;
  SprId cs = SP_CAT_STAND;
  if (S.t < 1100) { cx = lerp(S.mir ? S.exr : S.exl, x, P(0, 1100)); cs = sp(false, P_WALK, true); }
  else if (IN(1500, 1800)) { cl = a_m16(reach, E(1500, 1800)); cs = SP_CAT_JUMP; }
  else if (IN(1800, 3800)) { cl = reach + (IN(2900, 3800) ? 0 : sn(900, 2)); cs = SP_CAT_ARMUP; }
  else if (IN(3800, 4100)) { cl = a_m16(reach, 65536 - P(3800, 4100)); cs = SP_CAT_JUMP; }
  else if (S.t >= 4100) { cx = x + s * 14; cs = S.t < 4800 ? SP_CAT_LIE : SP_CAT_SIT; }
  int gx = S.t < 2200 ? S.mir ? S.exl : S.exr : S.t < 2800 ? lerp(S.mir ? S.exl : S.exr, x - s * 2, P(2200, 2800)) : x - s * 2;
  if (S.t >= 4100) gx = x - s * 24;
  put(true, S.t >= 4100 ? (S.t < 4800 ? SP_DOG_LIE : SP_DOG_SIT) : IN(2800, 3800) ? SP_DOG_ARMUP : sp(true, P_RUN, true), gx, S.gy, S.t < 2800 ? !S.mir : S.mir, 0);
  Box c = put(false, cs, cx, S.gy, S.mir, cl);
  if (DRAW && ice) {
    pb_ice(S.g.dig_x[i], DBOT() + sag);
    if (S.t >= 1700) { g_rect(c.x + c.w / 2 - 2, ib - 1, 4, c.y - ib + 12, K); g_rect(c.x + c.w / 2 - 1, ib, 2, c.y - ib + 11, C_PINK); }
  }
  wordf(3800, 4500, x, S.top + 4, "SPROING!", 2, C_YEL);
  wordf(2000, 2900, x - s * 50, S.gy - 14, "I'M THTUCK!", 2, WH);
  say(true, 4500, TL, "DON'T LICK THE CLOCK!");
}

// --- B7. PICNIC: a line of ants marches in and carries their sandwich away
static void st_b_picnic(void) {
  int bx = X(50), s = S.mir ? -1 : 1, sx = bx;
  if (S.t >= 3000) sx = lerp(bx, X(150), P(3000, 5600));
  if (DRAW) {
    g_rect(bx - 37, S.gy - 7, 74, 9, K);
    for (int k = 0; k < 8; k++) for (int j = 0; j < 2; j++) g_rect(bx - 36 + k * 9, S.gy - 6 + j * 4, 9, 4, (k + j) & 1 ? WH : C_RED);
    pb_sand(sx, S.gy - 6 - (S.t >= 3000 ? 3 + ((S.tr / 150) & 1) : 0));
    for (int k = 0; k < 6; k++) {
      int ax = S.t < 3000 ? lerp(X(150), bx - s * 14 + s * k * 7, P(700 + k * 120, 2700 + k * 60)) : sx - s * 16 + s * k * 7;
      int ay = S.t >= 3000 || ax != bx ? S.gy - 3 - (S.t >= 3000 && ax > bx - 40 && ax < bx + 40 ? 4 : 0) : S.gy;
      g_rect(ax - 3, ay - 4, 8, 4, K); g_rect(ax + s * 5 - 1, ay - 5, 4, 4, K);
      g_px(ax - 2, ay + (blink(90) ? 0 : 1), K); g_px(ax + 2, ay + (blink(90) ? 1 : 0), K);
    }
  }
  static const Key D[] = {{0, 20, P_SIT | KF_R, 0, 0}, {3100, 20, P_UP | KF_R, 0, 0}, {4400, 20, P_STAND | KF_R, 0, 0}};
  static const Key C[] = {{0, 80, P_SIT | KF_L, 0, 0}, {3000, 80, P_SIT | KF_L, 0, 0}, {3350, 88, P_JUMP, 0, 16}, {3400, 88, P_STAND | KF_L, 0, 0}, {4400, 88, P_WAVE, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  say(true, 3200, 4400, "HEY! OUR LUNCH!");
  say(false, 4500, TL, "THEY SAID THANKS!");
}

// --- B8. MAGIC FLOWER: kitty waters a tiny sprout and it shoots up to the clock and blooms (BOING!)
static void st_b_flower(void) {
  int s = S.mir ? -1 : 1, fx_ = DXc(4);
  int h = 6 + a_m16(S.gy - S.hang - 30, E(1900, 3200));
  int r = S.t < 3200 ? 0 : a_m16(16, E(3200, 3500)) + wob(3500, 2);
  int kx = S.t < 800 ? lerp(S.mir ? S.exr : S.exl, fx_ - s * 34, P(0, 800)) : fx_ - s * 34;
  Box c = put(false, sp(false, S.t < 800 ? P_WALK : S.t >= 3300 && S.t < 4300 ? P_UP : P_STAND, S.t < 800), kx, S.gy, S.mir, 0);
  if (DRAW) {
    pb_flower(fx_, S.gy, h, r);
    if (S.t < 3300 || S.t >= 4300) {
      int hx = c.x + (S.mir ? 2 : c.w - 2), hy = c.y + 18;
      pb_can(hx, hy, s);
      if (IN(900, 1900)) for (int k = 0; k < 3; k++) { int ph = (int)((S.tr + k * 140) % 420); g_rect(hx + s * 24 + s * ph / 60, hy - 2 + ph / 6, 2, 3, C_SKY); }
    }
  }
  fx(4, 0, wob(3300, -9), 0);
  fx(1, 0, wob(3350, -5), 0); fx(2, 0, wob(3350, -5), 0);
  static const Key D[] = {{0, 120, P_WALK, 0, 0}, {1200, 120, P_WALK, 0, 0}, {2000, 88, P_STAND | KF_L, 0, 0}, {3300, 88, P_STAND | KF_L, 0, 0}, {3650, 88, P_STAND | KF_L, 0, 14}};
  TRACK(true, D);
  wordf(3300, 4000, fx_ + s * 56, S.top + 20, "BOING!", 2, C_YEL);
  say(false, 1000, 1900, "GROW, LITTLE ONE!");
  say(true, 4300, TL, "MAYBE LESS WATER?");
}

// --- B9. PORTRAIT: doggy paints you (hold still!) and turns the canvas round to show you
static void st_b_portrait(void) {
  int s = S.mir ? -1 : 1, ex = X(56);
  bool front = S.t >= 3300;
  if (DRAW) pb_easel(ex, S.gy, front);
  int gx = ex - s * 34;
  Box d = put(true, front ? sp(true, P_WAVE, false) : IN(400, 3200) && blink(300) ? SP_DOG_ARMUP : SP_DOG_STAND, gx, S.gy, S.mir, 0);
  if (DRAW && !front) {
    int px = d.x + (S.mir ? 0 : d.w), py = d.y + 20, bx = ex - s * 18, by = S.gy - 36 + sn(500, 6);
    g_line(px, py, bx, by, K); g_line(px, py + 1, bx, by + 1, C_BRN);
    g_rect(bx - 2, by - 2, 4, 4, (S.tr / 500) % 3 == 0 ? C_RED : (S.tr / 500) % 3 == 1 ? C_BLUE : C_YEL);
  }
  if (DRAW && IN(3300, 4000)) sparkle(ex, S.gy - 36, 6, 26, C_YEL);
  static const Key C[] = {{0, 120, P_WALK, 0, 0}, {1600, 120, P_WALK, 0, 0}, {2600, 90, P_STAND | KF_L, 0, 0}, {3300, 90, P_UP | KF_L, 0, 0}, {4000, 90, P_STAND | KF_L, 0, 0}};
  TRACK(false, C);
  say(true, 500, 1900, "HOLD STILL, PLEASE.");
  wordf(3300, 4000, ex, S.top + 4, "TA-DA!", 3, C_YEL);
  say(true, 4100, 5000, "IT'S YOU!");
  say(false, 5000, TL, "LOVE THE SMILE!");
}

// --- B10. ACCORDION: doggy plays a polka, kitty dances, then she pulls the far end... HONK!
static void st_b_accord(void) {
  int s = S.mir ? -1 : 1;
  bool down = S.t >= 3900;
  Box d = put(true, down ? (S.t < 4700 ? SP_DOG_LIE : SP_DOG_SIT) : SP_DOG_STAND, X(24), S.gy, S.mir, 0);
  int kx = S.t < 3000 ? X(84) : S.t < 3800 ? lerp(X(84), X(104), E(3000, 3800)) : X(104);
  Box c = put(false, S.t < 3000 ? sp(false, P_DANCE, false) : S.t < 3800 ? SP_CAT_ARMUP : S.t < 4400 ? SP_CAT_JUMP : sp(false, P_WAVE, false), kx, S.gy, !S.mir, IN(3800, 4400) ? a_hop(P(3800, 4400), 16) : 0);
  if (DRAW && !down) {
    int ax = d.x + (S.mir ? 4 : d.w - 4), ay = d.y + 30, hw = 12 + a_abs(sn(900, 8));
    if (S.t >= 3000) { int bx = c.x + (S.mir ? c.w : 0); hw = a_max(12, a_abs(bx - ax) / 2 - 10); }
    pb_accord(ax + s * (hw + 10), ay, hw);
    if (S.t < 3000) for (int k = 0; k < 3; k++) { int ph = (int)((S.tr + k * 450) % 1350); p_note(ax + s * 20 + sn_at(ph + k * 300, 700, 8), ay - 20 - ph / 18, k == 1 ? C_YEL : WH); }
  }
  if (DRAW && down) { pb_accord(d.x + (S.mir ? -14 : d.w + 14), S.gy - 15, 6); if (S.t > 4700) dizzy(d.x + d.w / 2, d.y - 4); }
  wordf(3900, 4600, X(50), S.top + 6, "HONK!", 3, C_YEL);
  say(false, 1000, 2600, "POLKA TIME!");
  say(true, 4800, TL, "THAT WAS A HIGH NOTE.");
}

// --- B11. MUSICAL CHAIRS: two players, one chair. The music stops... and doggy sits on kitty
static void st_b_chairs(void) {
  int x = X(50), s = S.mir ? -1 : 1;
  if (DRAW) pb_chair(x, S.gy, s);
  bool play = S.t < 3000;
  int32_t a = (int32_t)((S.tr * 65536 / 1700) & 0xFFFF);
  int ox = a_m16(46, icos(a));
  bool kl = isin(a) > 0;
  if (play) {
    put(true, sp(true, P_WALK, true), x - ox, S.gy, !kl, 0);
    put(false, sp(false, P_WALK, true), x + ox, S.gy, kl, 0);
  } else {
    int32_t u = P(3000, 3400), v = P(4500, 4950);
    Box d = put(true, u < 65536 ? SP_DOG_JUMP : SP_DOG_SIT, lerp(x - ox, x - s * 2, u), S.gy, S.mir, a_m16(22, u) + a_hop(u, 20));
    int top = S.gy - d.y - 16;
    put(false, v == 0 ? SP_CAT_STAND : v < 65536 ? SP_CAT_JUMP : SP_CAT_SIT, lerp(x + ox, d.x + d.w / 2 + s * 4, v), S.gy, S.mir, a_m16(top, v) + a_hop(v, 30));
  }
  if (DRAW && play) for (int k = 0; k < 4; k++) { int ph = (int)((S.tr + k * 400) % 1600); p_note(x - 60 + k * 40 + sn_at(ph, 800, 6), S.gy - 70 - ph / 25, k & 1 ? C_YEL : WH); }
  wordf(2900, 3400, x, S.top + 6, "STOP!", 3, C_YEL);
  say(true, 3400, 4500, "THIS SEAT IS TAKEN!");
  wordf(5000, TL, x, S.gy - 16, "SO IS THIS ONE.", 2, WH);
}

// --- B12. BUBBLE GUM: doggy blows a giant bubble, kitty pokes it: POP! (pink hat)
static void st_b_gum(void) {
  int s = S.mir ? -1 : 1;
  Box d = put(true, SP_DOG_STAND, X(36), S.gy, S.mir, 0);
  int kx = S.t < 2800 ? X(86) : lerp(X(86), X(70), E(2800, 3300));
  put(false, IN(3300, 3700) ? SP_CAT_ARMUP : sp(false, IN(2800, 3300) ? P_WALK : P_STAND, IN(2800, 3300)), kx, S.gy, !S.mir, 0);
  int mx = d.x + (S.mir ? 2 : d.w - 2), my = d.y + 13;
  int r = S.t < 600 ? 0 : 2 + a_m16(17, E(600, 3000)) + sn(700, 1);
  if (DRAW && r > 0 && S.t < 3600) {
    int bx = mx + s * (r - 2);
    g_disc(bx, my, r + 1, K); g_disc(bx, my, r, C_PINK); g_disc(bx - r / 3, my - r / 3, r / 4, WH);
  }
  if (DRAW && S.t >= 3600) {
    int hx = d.x + (S.mir ? d.w * 3 / 10 : d.w * 7 / 10);
    g_disc(hx, d.y + 4, 10, K); g_disc(hx, d.y + 4, 9, C_PINK); g_rect(hx - 9, d.y + 4, 4, 9, K); g_rect(hx - 8, d.y + 4, 2, 8, C_PINK); g_rect(hx + 5, d.y + 4, 4, 7, K); g_rect(hx + 6, d.y + 4, 2, 6, C_PINK);
    drops(mx + s * 16, my, 3600, 10, C_PINK);
  }
  wordf(3600, 4200, mx + s * 16, S.top + 6, "POP!", 3, C_PINK);
  say(false, 4300, TL, "NICE NEW HAT!");
}

// --- B13. PAPER BOAT: kitty launches it in a puddle, doggy blows it across... too hard
static void st_b_boat(void) {
  int s = S.mir ? -1 : 1, px = X(55);
  if (DRAW) {
    g_rect(px - 38, S.gy - 4, 76, 6, K); g_rect(px - 34, S.gy - 6, 68, 3, K);
    g_rect(px - 36, S.gy - 3, 72, 4, C_NAVY); g_rect(px - 32, S.gy - 5, 64, 2, C_BLUE);
    for (int k = 0; k < 3; k++) { int ph = (int)((S.tr + k * 333) % 1000), rx = px - 24 + rndn(k * 7 + (int)((S.tr + k * 333) / 1000), 48); g_rect(rx - ph / 100, S.gy - 3, 2 + ph / 50, 1, C_SKY); }
  }
  static const Key C[] = {{0, 24, P_STAND | KF_R, 0, 0}, {400, 24, P_STAND | KF_R, 0, 0}, {1000, 38, P_WALK, 0, 0}, {1300, 38, P_STAND | KF_R, 0, 0}, {1600, 60, P_RUN, 0, 0}, {2300, 92, P_RUN, 0, 0}, {2400, 92, P_STAND | KF_L, 0, 0}};
  static const Key D[] = {{0, 2, P_STAND | KF_R, 0, 0}, {1800, 2, P_STAND | KF_R, 0, 0}, {3300, 2, P_UP | KF_R, 0, 0}, {3700, 2, P_STAND | KF_R, 0, 0}};
  Box c = TRACK(false, C), d = TRACK(true, D);
  int hx = c.x + c.w / 2, hy = S.umb ? c.y - 24 : c.y + 2;
  int bx = c.x + (S.mir ? 0 : c.w), by = c.y + 22, tl = 0;
  if (S.t >= 1300 && S.t < 3300) { bx = lerp(X(38), X(66), E(1800, 3300)); by = S.gy - 4 + sn(700, 1); tl = sn(900, 2); }
  else if (IN(3300, 4200)) { int32_t u = P(3300, 4200); bx = lerp(X(66), hx, u); by = lerp(S.gy - 4, hy, u) - a_hop(u, 60); tl = 2 * s; }
  else if (S.t >= 4200) { bx = hx; by = hy + sn(1000, 1); }
  if (DRAW) {
    pb_boat(bx, by, tl);
    if (IN(1800, 3700)) for (int k = 0; k < 3; k++) g_rect(d.x + (S.mir ? -8 : d.w + 4) + s * ((int)(S.tr / 60 + k * 5) % 16), d.y + 14 + k * 5, 6, 2, WH);
  }
  wordf(3300, 3900, X(50), S.top + 6, "FWOOOSH!", 2, WH);
  say(false, 1200, 2200, "SET SAIL!");
  say(true, 4300, TL, "OOPS. WRONG PORT.");
}

// --- B14. SKIPPING ROPE: kitty skips and counts, doggy jumps in... a bit late. Knotted!
static void st_b_rope(void) {
  int s = S.mir ? -1 : 1;
  bool knot = S.t >= 3800;
  int32_t a = (int32_t)(((S.tr % 520) * 65536 / 520) & 0xFFFF);
  int jl = a_max(0, a_m16(16, icos(a)));
  int kx = X(36);
  int gx = S.t < 2400 ? S.mir ? S.exl : S.exr : S.t < 3000 ? lerp(S.mir ? S.exl : S.exr, X(56), P(2400, 3000)) : X(56);
  Box c = put(false, knot ? SP_CAT_SIT : jl > 2 ? SP_CAT_JUMP : SP_CAT_STAND, kx, S.gy, S.mir, knot ? 0 : jl);
  Box d = put(true, knot ? SP_DOG_SIT : S.t < 3000 ? sp(true, P_RUN, S.t >= 2400) : jl > 2 && S.t < 3600 ? SP_DOG_JUMP : SP_DOG_STAND, gx, S.gy, !S.mir, knot || S.t < 3000 || S.t >= 3600 ? 0 : jl);
  int l = S.t >= 3000 ? a_min(c.x, d.x) - 4 : c.x - 6, r = S.t >= 3000 ? a_max(c.x + c.w, d.x + d.w) + 4 : c.x + c.w + 6;
  int hy = c.y + 20;
  if (DRAW && !knot) {
    int ic = icos(a);
    p_rope(l, hy, r, hy, ic > 0 ? a_m16(S.gy - hy + 2, ic) : a_m16(hy - a_min(c.y, S.t >= 3000 ? d.y : c.y) + 12, ic), C_RED);
  }
  if (DRAW && knot) for (int k = 0; k < 3; k++) p_rope(l + 4, S.gy - 30 + k * 9, r - 4, S.gy - 34 + k * 11, k == 1 ? -8 : 7, C_RED);
  static char buf[8];
  snprintf(buf, sizeof buf, "%d", (int)(S.tr / 520) + 1);
  wordf(300, 2400, c.x + c.w / 2, c.y - 34, buf, 3, C_YEL);
  wordf(3800, 4300, X(46), S.top + 6, "TWANG!", 2, C_YEL);
  say(false, 4300, 5200, "YOU JUMPED LATE!");
  say(true, 5200, TL, "IT'S KNOT MY FAULT!");
}
