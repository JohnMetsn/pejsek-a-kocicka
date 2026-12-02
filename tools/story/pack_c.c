// Pack C (1.1 "Tack!"): 14 new stories about nature, seasons, weather, night and little adventures.
// Same C subset as stories.c (compiled by stc.py). Props: src/c/props_c.inc.
//@prop pc_branch 3
//@prop pc_nest 5
//@prop pc_frog 4
//@prop pc_leaves 3
//@prop pc_igloo 3
//@prop pc_fire 2
//@prop pc_owl 4
//@prop pc_rainbow 4
//@prop pc_constel 4
//@prop pc_wave 4
#define C_GOLD HX(0xFFAA00)
#define C_SAND HX(0xFFAA55)

STORY(c_nest, X_DAY | X_OUT | X_BUGS, X_GARDEN | X_FOREST, X_RAIN | X_SNOWY | X_NIGHT, NEW)
STORY(c_frog, X_DAY | X_OUT | X_WARM, X_GARDEN | X_FOREST, X_SNOWY, NEW)
STORY(c_leaves, X_DAY | X_OUT | X_DRY | X_WARM, X_GARDEN | X_FOREST, X_BUGS | X_SNOWY, NEW)
STORY(c_igloo, X_DAY | X_OUT | X_SNOWY, 0, 0, NEW)
STORY(c_flake, X_DAY | X_OUT | X_SNOWY, 0, 0, NEW)
STORY(c_hat, X_DAY | X_OUT | X_WINDY, 0, X_RAIN | X_NIGHT, NEW)
STORY(c_campfire, X_DAY | X_OUT, X_FOREST | X_GARDEN, X_RAIN | X_SNOWY, NEW)
STORY(c_binoc, X_DAY | X_OUT, 0, X_RAIN | X_NIGHT, NEW)
STORY(c_owl, X_NIGHT, 0, 0, NEW)
STORY(c_rainbow, X_DAY | X_OUT | X_RAIN, 0, X_NIGHT, NEW)
STORY(c_surf, X_DAY | X_BEACH, 0, 0, NEW | NOUMB)
STORY(c_thunder, X_DAY | X_RAIN, 0, 0, NEW | NOUMB)
STORY(c_snail, X_DAY | X_OUT | X_WARM, X_GARDEN | X_FOREST, X_SNOWY, NEW)
STORY(c_stars, X_NIGHT | X_OUT, 0, X_BEDS | X_FIRE, NEW)

// --- C1. NEST: three eggs on a branch hatch one by one, the chicks beg doggy, mum brings a worm
static void st_c_nest(void) {
  int dir = S.mir ? 1 : -1, ny = S.gy - 72;
  int nx = dir < 0 ? a_vis_l(ny) + 40 : a_vis_r(ny) - 40;
  int n = (S.t >= 1500) + (S.t >= 2100) + (S.t >= 2700);
  int wig = n < 3 && S.t >= 1050 + 600 * n ? (blink(70) ? 1 : -1) : 0;
  static const Key D[] = {{0, 120, P_WALK, 0, 0}, {1100, 68, P_WALK, 0, 0}, {1300, 68, P_STAND | KF_L, 0, 0}, {2900, 68, P_UP | KF_L, 0, 0}, {4200, 68, P_STAND | KF_L, 0, 0}, {4800, 68, P_WAVE | KF_L, 0, 0}};
  static const Key C[] = {{0, 120, P_WALK, 0, 0}, {300, 120, P_WALK, 0, 0}, {1500, 94, P_WALK, 0, 0}, {1700, 94, P_UP | KF_L, 0, 0}, {4700, 94, P_DANCE, 0, 0}};
  if (DRAW) {
    pc_branch(nx - dir * 34, ny, dir);
    pc_nest(nx, ny + 1, n, wig, S.t >= 2800 && S.t < 5000 && blink(170));
    if (S.t >= 3900) {  // mum flies in with a worm and lands on the branch
      int32_t u = P(3900, 4600);
      int lx = nx - dir * 25, bx = lerp(dir < 0 ? S.exr : S.exl, lx, u), by = bez(ny - 20, ny - 44, ny + 1, u);
      bool fly = u < 65536, lf = dir < 0;
      p_bird(bx, by, lf, fly && blink(110));
      if (S.t < 5000) { int wx = bx + (lf ? -22 : 14); g_rect(wx - 1, by - 15, 9, 4, K); g_rect(wx, by - 14, 7, 2, C_PINK); }
    }
  }
  TRACK(true, D); TRACK(false, C);
  wordf(1500, 2800, nx, ny - 40, "CRACK!", 2, WH);
  wordf(2900, 3800, nx, ny - 40, "PEEP!", 2, C_YEL);
  say(true, 3000, 4100, "SORRY, NO WORMS!");
  say(false, 4700, TL, "MUM'S HOME!");
}

// --- C2. FROG: it pops out of the pond, hops onto doggy's head (or umbrella), then PLOP! back in
static void st_c_frog(void) {
  int px = X(54), lx = px + 14;
  static const Key D[] = {{0, -100, P_WALK, 0, 0}, {900, 24, P_WALK, 0, 0}, {1100, 24, P_STAND | KF_R, 0, 0}, {4600, 24, P_WAVE | KF_R, 0, 0}};
  static const Key C[] = {{0, 88, P_SIT | KF_L, 0, 0}, {2400, 88, P_UP | KF_L, 0, 0}, {3800, 88, P_SIT | KF_L, 0, 0}};
  if (DRAW) {  // the pond: dark water in a black rim, a ripple, a lily pad
    static const int8_t HW[7] = {14, 22, 26, 28, 26, 22, 14};
    for (int j = 0; j < 7; j++) { g_rect(px - HW[j] - 1, S.gy - 3 + j, 2 * HW[j] + 2, 1, K); if (j > 0 && j < 6) g_rect(px - HW[j] + 1, S.gy - 3 + j, 2 * HW[j] - 2, 1, j < 3 ? C_NAVY : C_BLUE); }
    g_disc(lx, S.gy + 1, 5, K); g_disc(lx, S.gy + 1, 4, C_GRN); g_rect(lx, S.gy - 2, 5, 3, C_NAVY);
  }
  Box d = TRACK(true, D);
  TRACK(false, C);
  int hx = d.x + (S.d.flip ? d.w * 3 / 10 : d.w * 7 / 10), hy = d.y + 2;
  if (S.umb) { hx = d.x + d.w / 2 + (S.d.flip ? -4 : 4); hy -= 25; }
  int fx = lx, fy = S.gy, jump = 0;
  bool left = X(24) < px;
  if (S.t >= 1600 && S.t < 2100) { int32_t u = P(1600, 2100); fx = lerp(lx, hx, u); fy = lerp(S.gy, hy, u) - a_hop(u, 40); jump = 1; }
  else if (S.t >= 2100 && S.t < 3800) { fx = hx; fy = hy; left = !left; }
  else if (S.t >= 3800) { int32_t u = P(3800, 4300); fx = lerp(hx, px, u); fy = lerp(hy, S.gy, u) - a_hop(u, 30); jump = 1; }
  if (DRAW && S.t >= 800 && S.t < 4300) pc_frog(fx, fy, left, jump);
  if (DRAW) drops(px, S.gy - 2, 4300, 10, C_SKY);
  wordf(900, 1600, lx, S.gy - 52, "RIBBIT!", 2, WH);
  say(false, 2400, 3700, "NICE HAT!");
  wordf(4300, 4900, px, S.gy - 40, "PLOP!", 2, WH);
  say(true, 4800, TL, "HE LIKED ME!");
}

// --- C3. LEAF PILE: kitty dives in (leaves fly), then doggy belly-flops and flattens it
static void st_c_leaves(void) {
  int px = X(55), h = S.t < 1700 ? 22 : S.t < 4100 ? 15 : 4;
  static const Key C[] = {{0, -100, P_RUN, 0, 0}, {1300, 38, P_RUN, 0, 0}, {1700, 55, P_STAND | KF_HID, 0, 18}, {2700, 55, P_UP, 0, 0}, {3000, 70, P_RUN, 0, 12}, {3400, 86, P_WAVE | KF_L, 0, 0}};
  static const Key D[] = {{0, 16, P_SIT | KF_R, 0, 0}, {3200, 16, P_STAND | KF_R, 0, 0}, {3400, 16, P_RUN, 0, 0}, {3800, 38, P_RUN, 0, 0}, {4100, 55, P_LIE | KF_R, 1, 22}};
  if (DRAW) pc_leaves(px, S.gy, h);
  Box c = TRACK(false, C);
  TRACK(true, D);
  if (DRAW && S.t >= 2700 && S.c.on) { int lx = c.x + c.w / 2; g_rect(lx - 4, c.y - 3, 8, 5, K); g_rect(lx - 3, c.y - 2, 6, 3, C_RED); }
  if (DRAW) for (int b = 0; b < 2; b++) {  // leaves fly up out of the heap and flutter down
    int dt = S.t - (b ? 4100 : 1700), y = S.gy - (b ? 10 : 18);
    if (dt < 0 || dt > 2400) continue;
    for (int k = 0; k < 16; k++) {
      int vx = rndn(k * 5 + 1, 17) - 8, vy = 5 + rndn(k * 3 + 2, 7);
      int lx = px + vx * dt / 110 + sn_at(dt + k * 200, 700, 4), ly = a_min(S.gy - 2, y - vy * dt / 40 + dt * dt / 4000);
      g_rect(lx - 1, ly - 1, 6, 4, K); g_rect(lx, ly, 4, 2, (k & 3) == 0 ? C_RED : (k & 3) == 1 ? C_ORA : (k & 3) == 2 ? C_GOLD : C_BRN);
    }
  }
  wordf(1700, 2400, px, S.gy - 92, "FWOOSH!", 2, WH);
  say(false, 3000, 3900, "AGAIN! AGAIN!");
  wordf(4100, 4700, px, S.gy - 92, "FWUMP!", 2, C_YEL);
  say(true, 4700, TL, "BEST. DAY. EVER.");
}

// --- C4. IGLOO: block by block, TA-DA!, kitty moves in first
static void st_c_igloo(void) {
  // built right of the middle: clear of both places where the winter act keeps its snowman
  int ix = S.left + (S.right - S.left) * 66 / 100, h = S.t < 300 ? 0 : a_min(31, a_m16(5, P(300, 3000)) * 7 + 3);
  int ip = (ix - S.L) * 100 / a_max(1, S.R - S.L);
  if (S.mir) ip = 100 - ip;
  int sd = S.mir ? -1 : 1, dp = ip - sd * 34, cp = ip + sd * 30;
  Key D[] = {{0, (int8_t)dp, P_WAVE, 0, 0}, {3000, (int8_t)dp, P_DANCE, 0, 0}, {3600, (int8_t)dp, P_WALK, 0, 0}, {4000, (int8_t)(dp + sd * 8), P_STAND, 0, 0}};
  Key C[] = {{0, (int8_t)cp, P_WAVE, 0, 0}, {3000, (int8_t)cp, P_DANCE, 0, 0}, {3500, (int8_t)cp, P_WALK, 0, 0}, {4000, (int8_t)ip, P_WALK | KF_HID, 0, 0}, {4600, (int8_t)ip, P_SIT, 0, 0}};
  if (DRAW) pc_igloo(ix, S.gy, h);
  TRACK(true, D); TRACK(false, C);
  if (DRAW && IN(400, 3000)) {  // a block flies up onto the wall, from each builder in turn
    int k = (S.t - 400) / 650, side = (k & 1) ? 1 : -1;
    int32_t u = P(400 + k * 650, 900 + k * 650);
    int bx = lerp(ix + side * 50, ix + side * 12, u), by = lerp(S.gy - 40, S.gy - h - 4, u) - a_hop(u, 16);
    g_rect(bx - 6, by - 4, 12, 8, K); g_rect(bx - 5, by - 3, 10, 6, WH); g_rect(bx - 5, by + 2, 10, 1, C_GRY);
  }
  wordf(3000, 3700, ix, S.gy - 76, "TA-DA!", 2, C_YEL);
  say(true, 4000, 4800, "CAN I COME IN?");
  say(false, 4800, TL, "ONLY WITH COCOA.");
}

// --- C5. SNOWFLAKES: kitty catches one on her tongue, doggy chases a big one until it lands on his nose
static void st_c_flake(void) {
  int tt = a_min(S.t, 3400), base = X(32);
  int fxa = base + sn_at(tt, 1500, 30), dx = base + sn_at(tt - 300, 1500, 30);
  bool run = S.t < 3400, lf = sn_at(tt - 300, 1500, 30) > sn_at(tt - 250, 1500, 30);
  int lift = a_hop(P(4000, 4400), 16);
  Box d = put(true, sp(true, run ? P_RUN : P_UP, run), dx, S.gy, lf, lift);
  static const Key C[] = {{0, 84, P_STAND | KF_L, 0, 0}, {700, 84, P_UP | KF_L, 0, 0}, {2000, 84, P_DANCE, 0, 0}, {3400, 84, P_STAND | KF_L, 0, 0}};
  Box c = TRACK(false, C);
  int nx = d.x + (S.d.flip ? 3 : d.w - 3), ny = d.y + 6;
  int fx = lerp(fxa, nx, P(2800, 3400)), fy = lerp(S.top + 4, ny, P(400, 3400));
  if (S.t >= 4000) { int32_t u = P(4000, 4800); fx = nx + a_m16(S.d.flip ? -70 : 70, u); fy = ny - a_m16(70, u); }
  int chx = c.x + c.w / 2;
  if (DRAW) for (int k = 0; k < 2; k++) {  // big snowflakes: six arms with a black edge
    if (k ? S.t >= 4800 : S.t >= 2000) continue;
    Z(k ? fx : lerp(chx + 34, chx, P(300, 2000)) + sn(900, 6), k ? fy : lerp(S.top + 4, c.y + 4, P(300, 2000)));
    g_rect(-5, -1, 11, 3, K); g_line(-3, -4, 3, 4, K); g_line(3, -4, -3, 4, K); g_line(-4, -4, 2, 4, K); g_line(4, -4, -2, 4, K);
    g_rect(-4, 0, 9, 1, WH); g_line(-2, -3, 2, 3, WH); g_line(2, -3, -2, 3, WH); g_px(0, 0, C_SKY);
    ZE();
  }
  wordf(2000, 2600, chx, c.y - 26, "GULP!", 2, WH);
  say(false, 2300, 3400, "MMM, VANILLA!");
  wordf(4000, 4700, nx, d.y - 30, "ACHOO!", 2, WH);
  say(true, 4700, TL, "BLESS ME!");
}

// --- C6. HAT: a gust takes doggy's straw hat, he chases it, it lands on kitty
static void st_c_hat(void) {
  static const Key D[] = {{0, 26, P_STAND | KF_R, 0, 0}, {1100, 26, P_UP | KF_R, 0, 0}, {1300, 26, P_RUN, 0, 0}, {2500, 52, P_RUN, 0, 0}, {2800, 60, P_UP, 0, 18}, {3600, 62, P_STAND | KF_R, 0, 0}};
  static const Key C[] = {{0, 88, P_SIT | KF_L, 0, 0}, {3000, 88, P_STAND | KF_L, 0, 0}, {4300, 88, P_WAVE | KF_L, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  int ax = d.x + (S.d.flip ? d.w * 3 / 10 : d.w * 7 / 10), ay = d.y + 5, bx = c.x + c.w / 2, by = c.y + 4;
  int hx = ax, hy = ay;
  if (S.t >= 1000) { int32_t u = P(1000, 3600); hx = bez(ax, X(64), bx, u) + a_m16(sn(700, 8), 65536 - u); hy = bez(ay, S.top - 30, by, u); }
  if (S.t >= 3600) { hx = bx; hy = by; }
  if (DRAW) {
    Z(hx, hy);  // a straw hat with a red band
    g_rect(-7, -2, 15, 3, K); g_rect(-6, -1, 13, 1, C_GOLD); g_rect(-4, -6, 9, 5, K); g_rect(-3, -5, 7, 2, C_GOLD); g_rect(-3, -3, 7, 1, C_RED);
    ZE();
    for (int k = 0; k < 3; k++) if (IN(800 + k * 120, 1700 + k * 120)) g_rect(lerp(X(-20), X(120), P(800 + k * 120, 1700 + k * 120)), S.gy - 96 + k * 14, 26, 2, WH);
  }
  wordf(1000, 1700, X(40), S.gy - 112, "WHOOSH!", 2, WH);
  say(true, 1700, 2700, "MY HAT!");
  say(false, 4200, TL, "IT SUITS ME BETTER.");
}

// --- C7. CAMPFIRE: marshmallows on sticks; doggy's catches fire, PFF!, crispy
static void st_c_campfire(void) {
  int fx = X(50);
  static const Key D[] = {{0, 22, P_SIT | KF_R, 0, 0}, {1800, 22, P_UP | KF_R, 0, 0}, {3200, 22, P_SIT | KF_R, 0, 0}};
  static const Key C[] = {{0, 78, P_SIT | KF_L, 0, 0}, {4700, 78, P_WAVE | KF_L, 0, 0}};
  if (DRAW) pc_fire(fx, S.gy);
  Box d = TRACK(true, D), c = TRACK(false, C);
  int sd = S.d.flip ? -1 : 1, sc = S.c.flip ? -1 : 1;
  int ax = d.x + (sd > 0 ? d.w - 6 : 6), ay = d.y + d.h / 2, tx = fx - sd * 12, ty = S.gy - 34;
  if (IN(1800, 3200)) { ax = d.x + d.w / 2; ay = d.y + 22; tx = ax - sd * 30 + sn(320, 6); ty = d.y + 8 + sn(450, 6); }  // held away from himself
  int bx = c.x + (sc > 0 ? c.w - 6 : 6), by = c.y + c.h / 2, ux = fx - sc * 12, uy = S.gy - 30;
  if (DRAW) {
    g_line(ax, ay, tx, ty, K); g_line(ax, ay + 1, tx, ty + 1, C_BRN);
    g_line(bx, by, ux, uy, K); g_line(bx, by + 1, ux, uy + 1, C_BRN);
    if (S.t < 4800) { g_rect(tx - 4, ty - 4, 9, 7, K); g_rect(tx - 3, ty - 3, 7, 5, S.t < 1800 ? WH : S.t < 3000 ? C_ORA : C_DGRY); }
    if (IN(1800, 3000)) { g_rect(tx - 4, ty - 14 + blink(90), 9, 11, C_RED); g_rect(tx - 2, ty - 10, 5, 6, C_YEL); }
    g_rect(ux - 4, uy - 4, 9, 7, K); g_rect(ux - 3, uy - 3, 7, 5, S.t < 2500 ? WH : C_GOLD);
  }
  say(true, 1900, 3000, "IT'S ON FIRE!");
  wordf(3000, 3600, tx, ty - 26, "PFF!", 2, WH);
  say(false, 3500, 4800, "CRISPY IS A FLAVOUR.");
  say(true, 4900, TL, "MMM! CRISPY!");
}

// --- C8. BINOCULARS: doggy birdwatches; kitty steps in front and the lenses fill with her eyes
static void st_c_binoc(void) {
  static const Key D[] = {{0, 26, P_STAND | KF_R, 0, 0}, {3600, 26, P_STAND | KF_R, 0, 0}, {4000, 10, P_LIE | KF_R, 0, 14}, {5200, 10, P_SIT | KF_R, 0, 0}};
  static const Key C[] = {{0, 120, P_WALK, 0, 0}, {1500, 120, P_WALK, 0, 0}, {2300, 46, P_STAND | KF_L, 0, 0}, {4000, 46, P_WAVE | KF_L, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  if (DRAW && S.t < 3600) { int bx = d.x + (S.d.flip ? 0 : d.w - 9), by = d.y + 5; g_rect(bx - 1, by - 1, 11, 7, K); g_rect(bx, by, 4, 5, C_DGRY); g_rect(bx + 5, by, 4, 5, C_DGRY); }
  if (DRAW && IN(600, 3600)) {  // the binocular view: a bird far away, then two giant kitty eyes (one blink)
    int what = S.t < 2400 ? 0 : IN(3000, 3200) ? 2 : 1, vx = S.W / 2, vy = S.top + 26;
    for (int k = -1; k <= 1; k += 2) g_disc(vx + k * 19, vy, 24, K);
    for (int k = -1; k <= 1; k += 2) {
      int cx = vx + k * 19;
      g_disc(cx, vy, 19, what ? WH : C_SKY);
      if (what == 1) { g_disc(cx + 2, vy + 2, 11, K); g_disc(cx + 2, vy + 2, 10, C_GRN); g_disc(cx + 2, vy + 2, 5, K); g_rect(cx - 2, vy - 3, 3, 3, WH); }
      if (what == 2) { g_rect(cx - 12, vy + 1, 25, 3, K); g_rect(cx - 14, vy - 1, 3, 3, K); g_rect(cx + 12, vy - 1, 3, 3, K); }
    }
    if (!what) p_bird(vx - 19 + sn(2400, 6), vy + 6, false, blink(160));
  }
  say(true, 700, 2200, "A RARE BIRD...");
  say(true, 2500, 3500, "A WILD KITTY?!");
  wordf(3600, 4200, d.x + d.w / 2, d.y - 24, "!", 3, C_YEL);
  say(false, 4300, TL, "HELLO, BIRDWATCHER.");
}

// --- C9. OWL: HOO! from the branch (or the window, or the moonlit tree's own owl); everyone jumps
static void st_c_owl(void) {
  bool home = S.p->scene == SC_HOME, roof = S.p->act == ACT_MOONROOF, beds = S.p->act == ACT_SLEEP;
  int dir = S.mir ? 1 : -1, oy = S.gy - 76, ox = dir < 0 ? a_vis_l(oy) + 30 : a_vis_r(oy) - 30;
  if (roof) { ox = (S.rnd ? 222 : 184) - 4; oy = S.H * 54 / 100 + 3; dir = 1; }
  if (home) { ox = (S.rnd ? 30 : 0) + 64; oy = S.gy - 74; }
  int fx = ox, fy = oy;
  bool fly = !roof && !home && S.t < 1200;
  if (fly) { int32_t u = P(0, 1200); fx = lerp(dir < 0 ? S.exr : S.exl, ox, u); fy = bez(oy - 4, oy - 14, oy, u); }
  if (DRAW) {
    if (!roof && !home) pc_branch(ox, oy, dir);
    pc_owl(fx, fy, IN(1500, 4300), fly && blink(100));
  }
  if (beds) {
    int b1 = bedx(0), b2 = bedx(1);
    if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
    if (S.t < 1500) { sleeper(true, b1, S.gy - 8, C_BLUE); sleeper(false, b2, S.gy - 8, C_PURP); }
    else { sitter(true, IN(1500, 2700) ? SP_DOG_ARMUP : SP_DOG_SIT, b1, S.gy, C_BLUE); sitter(false, IN(1500, 2700) ? SP_CAT_ARMUP : SP_CAT_SIT, b2, S.gy, C_PURP); }
  } else {
    static const Key D[] = {{0, 36, P_SIT, 0, 0}, {1500, 36, P_SIT, 0, 0}, {1800, 36, P_UP, 0, 16}, {3000, 36, P_STAND, 0, 0}};
    static const Key C[] = {{0, 66, P_SIT, 0, 0}, {1500, 66, P_SIT, 0, 0}, {1800, 66, P_UP, 0, 16}, {3000, 66, P_STAND, 0, 0}};
    TRACK(true, D); TRACK(false, C);
  }
  int wx = ox - dir * 52;
  wordf(1500, 2400, wx, oy - 4, "HOO!", 2, WH);
  wordf(2600, 3500, wx, oy - 4, "HOO HOO!", 2, C_YEL);
  say(false, 3300, 4400, "WHO? ME?");
  say(true, 4500, TL, "HE'S THE NIGHT SHIFT.");
}

// --- C10. RAINBOW: it appears after the rain, they run to reach it, it is always a bit further
static void st_c_rainbow(void) {
  int r = 64, cx = X(104) + a_m16(S.mir ? -80 : 80, E(3000, 4300));
  int rev = S.t < 1600 ? lerp(cx - r - 2, cx + r + 2, P(300, 1600)) : S.W + 300;
  static const Key D[] = {{0, 6, P_STAND | KF_R, 0, 0}, {1400, 6, P_UP | KF_R, 0, 0}, {1800, 6, P_RUN, 0, 0}, {3200, 58, P_RUN, 0, 0}, {3500, 60, P_STAND | KF_R, 0, 0}, {4400, 60, P_SIT | KF_R, 0, 0}};
  static const Key C[] = {{0, 26, P_STAND | KF_R, 0, 0}, {1200, 26, P_UP | KF_R, 0, 0}, {2000, 26, P_RUN, 0, 0}, {3300, 78, P_RUN, 0, 0}, {3600, 80, P_UP | KF_R, 0, 0}};
  if (DRAW && S.t >= 300) pc_rainbow(cx, S.gy - 4, r, rev);
  TRACK(true, D); TRACK(false, C);
  say(false, 1300, 2400, "A RAINBOW!");
  say(true, 3500, 4400, "ALMOST...");
  say(false, 4500, TL, "IT'S ALWAYS OVER THERE!");
}

// --- C11. SURF: doggy rides a big wave on a board, wipes out onto the sand; kitty scores it
static void st_c_surf(void) {
  int dir = S.mir ? -1 : 1, wy = S.si->surf_y ? S.si->surf_y + 14 : S.gy - 20;
  int wx = lerp(X(-15), X(66), P(200, 3600)), h = a_m16(28, P(200, 800));
  if (S.t >= 3600) h = a_m16(28, 65536 - P(3600, 4100));
  if (DRAW) pc_wave(wx, wy, h, dir);
  int bx, by, lift = 0;
  SprId id = SP_DOG_ARMUP;
  if (S.t < 3600) { bx = wx - dir * 8; by = wy - h + 2; }
  else { int32_t u = P(3600, 4300); bx = lerp(X(60), X(80), u); by = lerp(wy - 28, S.gy, u); lift = a_hop(u, 30); id = u < 65536 ? SP_DOG_JUMP : SP_DOG_LIE; }
  if (DRAW && S.t < 3600) { g_rect(bx - 17, by - 1, 34, 6, K); g_rect(bx - 16, by, 32, 4, C_RED); g_rect(bx - 16, by + 1, 32, 1, WH); }
  if (DRAW && S.t >= 3600) { int ux = X(91), uy = a_min(S.gy, lerp(wy - 50, S.gy, P(3600, 4200))); g_rect(ux - 4, uy - 36, 8, 36, K); g_rect(ux - 3, uy - 35, 6, 34, C_RED); g_rect(ux - 1, uy - 35, 1, 34, WH); }
  Box d = put(true, id, bx, by, dir < 0, lift);
  static const Key C[] = {{0, 12, P_STAND | KF_R, 0, 0}, {4300, 12, P_UP | KF_R, 0, 0}};
  Box c = TRACK(false, C);
  if (FRONT && S.t >= 4300 && S.t < 5200) dizzy(d.x + d.w / 2, d.y);
  say(true, 1500, 3300, "COWABUNGA!");
  wordf(4300, 5100, c.x + c.w / 2, c.y - 24, "10/10!", 2, C_YEL);
  say(true, 5000, TL, "TOTALLY MEANT THAT.");
}

// --- C12. THUNDER: a flash, BOOM!, the clock jumps and kitty leaps into doggy's arms
static void st_c_thunder(void) {
  bool home = S.p->scene == SC_HOME;
  int sh = IN(1300, 3600) ? (blink(60) ? 2 : -2) : 0, x0 = X(30);
  Box d = put(true, sp(true, IN(1250, 3600) ? P_UP : P_STAND, false), x0 + sh, S.gy, S.mir, 0);
  int L = S.gy - d.y - 8, cx = X(74), lift = 0;
  SprId id = SP_CAT_STAND;
  if (S.t >= 1300) { int32_t u = P(1300, 1700); cx = lerp(X(74), x0 + sh, u); lift = lerp(0, L, u) + a_hop(u, 30); id = u < 65536 ? SP_CAT_JUMP : S.t < 3600 ? SP_CAT_ARMUP : SP_CAT_SIT; }
  if (S.t >= 1700 && id == SP_CAT_SIT) lift = L + 6;
  put(false, id, cx, S.gy, !S.mir, lift);
  if (DRAW && IN(1150, 1650) && blink(70)) {  // the flash: a zigzag bolt in the sky (indoors: in the window)
    int ix = (S.rnd ? 30 : 0) + 48, iy = S.gy - 106, bx = home ? ix + 14 : X(80), y0 = home ? iy + 2 : S.top + 2, y1 = home ? iy + 30 : S.gy - 66;
    if (home) g_rect(ix, iy, 32, 32, WH);
    int px = bx, py = y0;
    for (int k = 1; k <= 4; k++) {
      int nx = bx + ((k & 1) ? 9 : -3) - k * 2, ny = y0 + (y1 - y0) * k / 4;
      for (int o = -2; o <= 2; o++) g_line(px + o, py, nx + o, ny, o == -1 || o == 0 ? C_YEL : K);
      px = nx; py = ny;
    }
  }
  for (int k = 0; k < 4; k++) fx(k, IN(1200, 2000) ? ((k & 1) ? 2 : -2) : 0, wob(1200, (k & 1) ? 6 : -6), IN(1200, 1450) ? C_YEL : 0);
  wordf(1200, 2100, S.W / 2, S.top + 4, "BOOM!", 3, C_YEL);
  say(true, 2300, 3700, "IT'S JUST THUNDER.");
  say(false, 3900, TL, "I KNEW THAT.");
}

// --- C13. SNAIL RACE: READY... GO! doggy cheers, naps, and misses kitty's snail winning
static void st_c_snail(void) {
  int fl = X(56);
  static const Key D[] = {{0, 22, P_STAND | KF_R, 0, 0}, {500, 22, P_WAVE | KF_R, 0, 0}, {2200, 22, P_STAND | KF_R, 0, 0}, {2500, 22, P_LIE | KF_R, 0, 0}, {4400, 22, P_SIT | KF_R, 0, 0}};
  static const Key C[] = {{0, 82, P_SIT | KF_L, 0, 0}, {4200, 82, P_DANCE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  int s1 = lerp(X(12), fl - 10, P(400, 6000)), s2 = lerp(X(14), fl + 6, P(400, 4500));
  if (DRAW) {
    g_rect(fl - 1, S.gy - 30, 3, 40, K);
    g_rect(fl + 1, S.gy - 31, 18, 10, K);  // the chequered finish flag
    for (int k = 0; k < 8; k++) if ((k & 1) == (k >> 2)) g_rect(fl + 2 + (k & 3) * 4, S.gy - 30 + (k >> 2) * 4, 4, 4, WH);
    for (int k = 0; k < 2; k++) {  // the racers: shell, foot, feelers (doggy's red, kitty's blue)
      int e = 7 + blink(k ? 430 : 500), sg = S.mir ? -1 : 1, sc = k ? C_BLUE : C_RED;
      Z(k ? s2 : s1, S.gy + 1 + k * 8);
      g_rect(sg > 0 ? -6 : -e, -3, e + 6, 3, K); g_rect(sg > 0 ? -5 : -e + 1, -2, e + 4, 1, C_SAND);
      g_rect(e * sg - (sg > 0), -7, 1, 4, K); g_rect((e - 2) * sg - (sg > 0), -6, 1, 3, K);
      g_disc(-1, -6, 5, K); g_disc(-1, -6, 4, sc); g_disc(-1, -6, 2, K); g_disc(-1, -6, 1, sc); g_px(-3, -8, WH);
      ZE();
    }
  }
  if (FRONT && IN(2700, 4400)) zzz(d.x + d.w / 2, d.y - 4);
  wordf(100, 1100, S.W / 2, S.gy - 96, "READY... GO!", 2, WH);
  say(true, 1000, 2200, "GO, SPEEDY, GO!");
  wordf(4200, 5000, fl, S.gy - 64, "WINNER!", 2, C_YEL);
  say(true, 5000, TL, "WHO WON? I BLINKED.");
}

// --- C14. STARGAZING: doggy sees a bone, kitty sees a fish
static void st_c_stars(void) {
  // one patch of sky: doggy joins the stars into a bone, kitty into a fish, and in the end it is both (a fishbone)
  int cy = S.top + 24, cx = S.W / 2 - (S.rnd ? 30 : 16);
  if (DRAW && S.t >= 300) {
    pc_constel(cx, cy, 0, S.t < 1500 ? 0 : S.t < 3100 ? (S.t - 1350) / 150 : S.t < 4600 ? 0 : 9);
    pc_constel(cx, cy, 1, S.t < 3100 ? 0 : (S.t - 2950) / 150);
  }
  int L = S.L + (S.R - S.L) * 28 / 100, R = S.L + (S.R - S.L) * 72 / 100;
  dog(IN(1500, 3000) ? P_UP : P_SIT, L, false, 0);
  cat(IN(3100, 4600) ? P_UP : P_SIT, R, true, 0);
  say(true, 1600, 3000, "LOOK, A BONE!");
  say(false, 3200, 4600, "NO, A FISH!");
  say(true, 4700, TL, "A FISHBONE, THEN.");
}
