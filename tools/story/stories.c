// The glance stories, in the C subset that tools/story/stc.py compiles to bytecode (resources/data/stories.bin).
// Each st_ function runs three times per frame (PREP, DRAW, FRONT) inside src/c/story.c's VM, calling the
// same C helpers as before. STORY(...) = scripted, CODED(...) = stays in C (story.c CODED[]).
// Catalogue: name, need, any, deny, flags (CTX = context slot).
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

STORY(chase, X_DAY, 0, 0, 0)
STORY(leapfrog, X_DAY, 0, X_BEDS, 0)
STORY(balloon, X_DAY, 0, X_WINDY, 0)
STORY(ball_digit, X_DAY, 0, 0, 0)
STORY(hang, X_DAY, 0, 0, 0)
STORY(bird, X_DAY | X_OUT, 0, 0, 0)
STORY(polish, X_DAY, 0, 0, 0)
STORY(knock, X_DAY, 0, 0, 0)
STORY(paint, X_DAY, 0, 0, 0)
STORY(colon, X_DAY, 0, 0, 0)
STORY(kite, X_DAY | X_OUT | X_KITE, 0, X_RAIN, CTX)
STORY(hide, X_DAY, 0, 0, 0)
STORY(fetch, X_DAY, 0, 0, 0)
STORY(dance, X_DAY, 0, 0, 0)
STORY(juggle, X_DAY, 0, 0, 0)
STORY(butterfly, X_DAY | X_OUT | X_BUGS, 0, X_RAIN | X_NIGHT, 0)
STORY(mouse, X_DAY, 0, 0, 0)
STORY(tower, X_DAY, 0, 0, 0)
STORY(race, X_DAY, 0, 0, 0)
STORY(hop, X_DAY, 0, 0, 0)
STORY(tug, X_DAY, 0, 0, 0)
STORY(cake, X_DAY, 0, 0, 0)
STORY(slide, X_DAY, X_HOME | X_WINTER | X_SNOWY, 0, CTX)
STORY(plane, X_DAY, 0, X_RAIN, 0)
STORY(bubbles, X_DAY | X_BUBBLES, 0, X_RAIN, 0)
STORY(tramp, X_DAY | X_OUT | X_TRAMP, 0, X_RAIN, CTX)
STORY(scooter, X_DAY | X_OUT | X_SCOOTER, 0, X_SNOWY, CTX)
STORY(robot, X_DAY | X_ROBOT, 0, 0, CTX)
STORY(puddle, X_DAY | X_OUT | X_RAIN, 0, 0, CTX)
STORY(umbfly, X_DAY | X_OUT, X_RAIN | X_WINDY, 0, CTX)
STORY(snowball, X_DAY | X_SNOWY, 0, 0, CTX)
STORY(snowman, X_DAY | X_SNOWY | X_OUT, 0, 0, CTX)
STORY(sea, X_DAY | X_BEACH, 0, 0, CTX | NOUMB)
STORY(castle, X_DAY | X_BEACH, 0, 0, CTX)
STORY(crab, X_DAY | X_BEACH, 0, 0, CTX)
STORY(mushroom, X_DAY | X_FOREST, 0, 0, CTX)
STORY(squirrel, X_DAY, X_FOREST | X_GARDEN, X_SNOWY, CTX)
STORY(fish, X_DAY, 0, 0, 0)
STORY(magnet, X_DAY, 0, 0, 0)
STORY(photo, X_DAY, 0, X_RAIN, 0)
STORY(sneeze, X_DAY, 0, 0, 0)
STORY(seesaw, X_DAY, 0, X_HOME, 0)
STORY(pancake, X_DAY | X_HOME, 0, 0, CTX)
STORY(pillow, X_DAY | X_HOME, 0, 0, CTX)
STORY(coffee, X_DAY | X_HOME | X_MORNING, 0, 0, CTX)
STORY(battery, X_LOWBAT | X_DAY, 0, 0, CTX)
STORY(tincan, X_NOPHONE | X_DAY, 0, 0, CTX)
STORY(victory, X_STEPHI | X_DAY, 0, 0, CTX)
STORY(jog, X_STEPLO | X_DAY, 0, 0, CTX)
STORY(sleepwalk, X_NIGHT | X_BEDS, 0, 0, 0)
STORY(snack, X_NIGHT | X_BEDS, 0, 0, 0)
STORY(snore, X_NIGHT | X_BEDS, 0, 0, 0)
STORY(peek, X_NIGHT | X_BEDS, 0, 0, 0)
STORY(star, X_NIGHT, 0, 0, 0)
STORY(sleepyclock, X_NIGHT, 0, 0, 0)
STORY(firefly, X_NIGHT | X_BUGS, 0, X_BEDS, 0)
STORY(dream, X_NIGHT | X_BEDS, 0, 0, 0)
STORY(blanket, X_NIGHT | X_BEDS, 0, 0, 0)
STORY(howl, X_NIGHT | X_BEDS, 0, 0, 0)
STORY(moth, X_NIGHT | X_BEDS, 0, 0, 0)
STORY(xmas, 0, X_XMAS, 0, CTX)
STORY(ghost, X_HALLOW, 0, 0, CTX)
STORY(valentine, X_VALEN, 0, 0, CTX)
STORY(rocket, X_FIRE, 0, 0, CTX)
STORY(flag, X_FLAG, 0, 0, CTX)
STORY(easter, X_EASTER, 0, 0, CTX)
STORY(swap, X_DAY, 0, 0, 0)
STORY(count, 0, 0, 0, 0)

// --- 1. CHASE: kitty dashes through, doggy after her; then the other way round
static void st_chase(void) {
  static const Key C[] = {{0, -100, P_RUN, 0, 0}, {1900, 120, P_RUN, 0, 0}, {2600, 120, P_RUN, 0, 0}, {4300, 72, P_RUN, 0, 0}, {4500, 72, P_STAND | KF_L, 0, 0}};
  static const Key D[] = {{0, -100, P_RUN, 0, 0}, {400, -100, P_RUN, 0, 0}, {2300, 120, P_RUN, 0, 0}, {2500, 120, P_RUN, 0, 0}, {3600, 50, P_RUN, 0, 0}, {3900, 28, P_RUN, 0, 10}, {4100, 28, P_STAND | KF_R, 0, 0}};
  Box c = TRACK(false, C), d = TRACK(true, D);
  if (DRAW && IN(300, 2400)) speed_lines(c.x + c.w / 2, S.gy, S.mir);
  if (DRAW && IN(2700, 3600)) speed_lines(d.x + d.w / 2, S.gy, !S.mir);
  (void)d;
  say(true, 4100, 5000, "TAG! YOU'RE IT!");
  says(false, 5000, TL);
}

// --- 2. LEAPFROG across the stage
static void st_leapfrog(void) {
  static const Key C[] = {{0, 0, P_WALK, 0, 0}, {700, 18, P_RUN, 0, 0}, {1300, 52, P_JUMP, 0, 26}, {1500, 52, P_SIT, 0, 0}, {2700, 52, P_SIT, 0, 0}, {2900, 60, P_RUN, 0, 0}, {3500, 102, P_RUN, 0, 26}, {3800, 102, P_UP, 0, 0}};
  static const Key D[] = {{0, 30, P_SIT, 0, 0}, {1600, 30, P_SIT, 0, 0}, {1800, 34, P_RUN, 0, 0}, {2500, 72, P_RUN, 0, 28}, {2700, 72, P_SIT, 0, 0}, {3600, 72, P_SIT, 0, 0}, {3800, 72, P_UP | KF_R, 0, 0}};
  TRACK(false, C); TRACK(true, D);
  say(false, 1100, 1900, "HOP!");
  say(true, 2200, 2900, "HOP!");
  says(true, 4000, TL);
}

// --- 3. BALLOON to the clock: it bumps a digit, which wobbles
static void st_balloon(void) {
  int i = pick_digit(), bx = DX(i);
  int kx = a_clamp(bx, S.L, S.R);
  Key C[] = {{0, -100, P_WALK, 0, 0}, {1400, 0, P_UP, 0, 0}, {6000, 0, P_UP, 0, 0}};
  C[1].x = C[2].x = (int8_t)(S.mir ? 100 - (kx - S.L) * 100 / a_max(1, S.R - S.L) : (kx - S.L) * 100 / a_max(1, S.R - S.L));
  static const Key D[] = {{0, 80, P_SIT, 0, 0}, {1800, 80, P_STAND, 0, 0}, {3300, 80, P_JUMP, 0, 0}, {3800, 80, P_STAND, 0, 18}, {4300, 80, P_WAVE, 0, 0}};
  Box c = TRACK(false, C);
  TRACK(true, D);
  int hand_x = c.x + c.w - 4, hand_y = c.y + 2;
  int top_y = DBOT() + 14;
  int32_t up = P(1600, 3200);
  int by, bxx;
  if (S.t < 1600) { bxx = hand_x; by = hand_y - 26; }
  else { bxx = lerp(hand_x, bx, up) + sn(700, 3); by = lerp(hand_y - 26, top_y, a_ease(up)); }
  int bump = 0;
  if (S.t >= 3200) { by = top_y + wob(3200, 6) + sn(1100, 2); bxx = bx + sn(1300, 4); bump = wob(3200, -7); }
  if (S.t >= 4200) { bxx = lerp(bxx, bx > S.W / 2 ? S.W + 24 : -24, E(4200, 5400)); by -= a_m16(by + 30, P(5000, 5800)); }
  fx(i, 0, bump, S.t >= 3200 && S.t < 4200 ? C_RED : 0);
  if (DRAW) p_balloon(bxx, by, (S.v & 1) ? C_RED : C_PURP, S.t < 1600 ? 13 : 8);
  if (DRAW && S.t < 1600) g_line(hand_x, hand_y, bxx, by + 26, K);
  wordf(3200, 3900, bx, DBOT() + 30, "BOINK!", 2, C_YEL);
  say(false, 4000, TL, "BYE, BALLOON!");
}

// --- 4. BALL off a digit: doggy throws, it bonks digit 3, kitty catches
static void st_ball_digit(void) {
  static const Key D[] = {{0, 15, P_STAND | KF_R, 0, 0}, {600, 15, P_UP | KF_R, 0, 0}, {1100, 15, P_STAND | KF_R, 0, 0}, {3400, 15, P_UP | KF_R, 0, 0}, {3800, 15, P_JUMP | KF_R, 0, 0}, {4200, 15, P_STAND | KF_R, 0, 16}};
  static const Key C[] = {{0, 85, P_STAND | KF_L, 0, 0}, {1700, 85, P_STAND | KF_L, 0, 0}, {1800, 78, P_RUN, 0, 0}, {2300, 78, P_UP | KF_L, 0, 0}, {2900, 78, P_UP | KF_L, 0, 0}, {3000, 78, P_STAND | KF_L, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  int i = 2 + (S.v & 1);
  int ax = d.x + (S.mir ? 4 : d.w - 4), ay = d.y + 2;
  int hx = DX(i), hy = DBOT() + 2;
  int cx = c.x + c.w / 2, cy = c.y;
  int x = -99, y = 0;
  if (IN(600, 1500)) { int32_t u = P(600, 1500); x = lerp(ax, hx, u); y = bez(ay, hy + 20, hy, u); }
  else if (IN(1500, 2400)) { int32_t u = P(1500, 2400); x = lerp(hx, cx, u); y = bez(hy, hy - 10, cy, u); }
  else if (IN(2400, 3000)) { x = cx; y = cy - 4; }
  else if (IN(3000, 3900)) { int32_t u = P(3000, 3900); x = lerp(cx, (d.x + d.w / 2 + cx) / 2, u); y = bez(cy, hy - 6, d.y - 12, u); }
  else if (IN(3900, 4300)) { int32_t u = P(3900, 4300); x = (d.x + d.w / 2 + cx) / 2 - a_m16(10, u); y = lerp(d.y - 12, S.gy - 6, u) - a_hop(u, 20); }
  else if (S.t >= 4300) { x = (d.x + d.w / 2 + cx) / 2 - 10 + a_m16(20, P(4300, 6000)); y = S.gy - 6; }
  fx(i, 0, wob(1500, -9), 0);
  if (DRAW && x > -99) p_ball(x, y);
  wordf(1500, 2100, hx, hy + 6, "BONK!", 2, C_YEL);
  say(false, 2400, 3100, "GOT IT!");
  say(true, 4400, TL, "GOOD THROW!");
}

// --- 5. HANG: kitty leaps up and hangs off the clock; doggy helps her down
static void st_hang(void) {
  int i = S.mir ? 2 : 1;
  int hx = DX(i);
  int liftc = (S.gy - S.hang - 42 + 2);  // cat ARMUP box top at the panel's lower edge
  int sway = IN(1700, 3700) ? sn(900, 6) : 0;
  int cx = hx, cl = 0, cpo = P_STAND;
  if (S.t < 900) { cx = lerp(S.exl, hx, P(0, 900)); cpo = P_RUN; }
  else if (S.t < 1200) cpo = P_SIT;
  else if (S.t < 1700) { cl = a_m16(liftc, a_ease(P(1200, 1700))); cpo = P_JUMP; }
  else if (S.t < 3700) { cl = liftc; cpo = P_UP; }
  else if (S.t < 4200) { cl = a_m16(liftc, 65536 - a_ease(P(3700, 4200))); cl = a_max(cl, 52 * (S.t < 4200)); cpo = P_JUMP; }
  else cpo = P_WAVE;
  if (S.t >= 4200) cx = hx + 30;
  int dxx = S.t < 2300 ? lerp(S.exr, hx + 40, P(1700, 2600)) : hx + 40 - a_m16(40, E(2600, 3400));
  if (S.t >= 3700) dxx = S.t < 4200 ? hx : lerp(hx, hx - 24, P(4200, 4600));
  int dpo = S.t < 2600 ? P_RUN : S.t < 3700 ? P_UP : P_STAND;
  Box d = put(true, sp(true, dpo, S.t < 3400), dxx, S.gy, S.t >= 1700 && S.t < 3400, 0);
  if (S.t >= 3700 && S.t < 4200) cl = a_max(cl, S.gy - d.y - 2 - 0);  // lands on the doggy's head first
  if (cl == liftc && cpo == P_UP) cx += sway;
  put(false, sp(false, cpo, cpo == P_RUN), cx, S.gy, false, cl);
  fx(i, 0, IN(1700, 3700) ? 2 + (sway > 2) : 0, 0);
  say(false, 1900, 3000, "WHEEE!");
  say(true, 2600, 3600, "HOLD ON!");
  says(false, 4400, TL);
}

// --- 6. BIRD lands on a digit (it dips), doggy hops, the bird leaves
static void st_bird(void) {
  int i = pick_digit();
  int tx = DX(i), ty = a_max(S.g.dig_y + 6, 24);
  int bx, by; bool fl = !S.mir;
  if (S.t < 2000) { int32_t u = P(0, 2000); int sx = S.mir ? -10 : S.W + 10; bx = lerp(sx, tx, u); by = lerp(S.top + 30, ty, a_ease(u)) + sn(500, 4); }
  else if (S.t < 3300) { bx = tx; by = ty; }
  else { int32_t u = P(3300, 4800); int ex = S.mir ? S.W + 20 : -20; bx = lerp(tx, ex, u); by = ty - a_m16(40, u) + sn(400, 3); fl = S.mir; }
  bool flap = S.t < 2000 || S.t >= 3300 ? blink(120) : false;
  static const Key D[] = {{0, 20, P_STAND, 0, 0}, {2100, 20, P_STAND, 0, 0}, {2300, 35, P_WALK, 0, 0}, {3000, 38, P_STAND, 0, 0}, {3300, 38, P_UP, 0, 22}, {3700, 38, P_STAND, 0, 0}};
  static const Key C[] = {{0, 80, P_STAND, 0, 0}, {2100, 80, P_UP, 0, 0}, {3300, 80, P_WAVE, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  fx(i, 0, S.t >= 2000 && S.t < 3300 ? 3 + wob(2000, 3) : wob(3300, -4), 0);
  if (DRAW && S.t < 4800) p_bird(bx, by, fl, flap);
  if (FRONT && IN(2200, 3200)) p_note(tx + 10, ty - 8 - (int)(S.t - 2200) / 80, WH);
  say(true, 3200, 3900, "HAF!");
  say(false, 4100, TL, "BYE, BIRDIE!");
}

// --- 7. POLISH: doggy climbs a ladder and polishes a dusty digit until it shines
static void st_polish(void) {
  int i = pick_digit(), x = DX(i);
  int top = S.hang + 4;
  int full = S.gy - top - 46;          // dog's feet when his nose is at the panel
  int dl = 0, dpo = P_WALK; int dx = x;
  if (S.t < 1000) { dx = lerp(S.exl, x - 26, P(0, 1000)); dpo = P_RUN; }
  else if (S.t < 1300) { dx = x - 26; dpo = P_STAND; }
  else if (S.t < 2200) { dx = x; dl = a_m16(full, P(1300, 2200)); dpo = blink(200) ? P_UP : P_STAND; }
  else if (S.t < 4300) { dx = x; dl = full; dpo = P_UP; }
  else if (S.t < 4700) { dx = x; dl = a_m16(full, 65536 - P(4300, 4700)); dpo = P_JUMP; }
  else { dx = x + 4; dpo = P_WAVE; }
  if (DRAW && S.t >= 1000) p_ladder(x, top, S.gy);
  if (DRAW && S.t < 1000) { int lx = dx; g_rect(lx - 30, S.gy - 60, 60, 4, K); g_rect(lx - 29, S.gy - 59, 58, 2, C_BRN); }
  Box d = put(true, sp(true, dpo, dpo == P_RUN), dx, S.gy, false, dl);
  static const Key C[] = {{0, 75, P_STAND, 0, 0}, {1300, 75, P_WALK, 0, 0}, {1900, 55, P_UP | KF_L, 0, 0}, {4700, 55, P_WAVE, 0, 0}};
  TRACK(false, C);
  bool done = S.t >= 3800;
  fx(i, 0, IN(2200, 4300) ? sn(300, 1) : 0, done ? WH : C_GRY);
  if (DRAW && IN(2200, 4300)) {  // the rag
    int rx = x + sn(400, 9), ry = DBOT() - 8 + sn(260, 3);
    g_rect(rx - 6, ry - 4, 12, 8, K); g_rect(rx - 5, ry - 3, 10, 6, C_YEL);
    g_line(d.x + d.w / 2, d.y + 2, rx, ry + 4, K);
  }
  if (DRAW && !done) for (int k = 0; k < 4; k++) g_rect(S.g.dig_x[i] + rndn(k * 3, S.g.dig_w), S.g.dig_y + rndn(k * 5 + 1, S.g.dig_h), 2, 2, C_DGRY);
  if (DRAW && done) sparkle(x, S.g.dig_y + S.g.dig_h / 2, 5, S.g.dig_w / 2 + 6, WH);
  say(true, 2300, 3500, "SCRUB SCRUB");
  say(false, 4600, TL, "SO SHINY!");
}

// --- 8. KNOCK: kitty bonks a digit, it drops onto the doggy, they lift it back
static void st_knock(void) {
  int i = pick_digit(), x = DX(i);
  int reach = S.gy - DBOT() - 42 - 4;
  int cl = 0, cpo = P_STAND, cx = x + 30;
  if (S.t < 800) { cx = lerp(S.exr, x + 30, P(0, 800)); cpo = P_RUN; }
  else if (S.t < 1300) { cx = lerp(x + 30, x, P(800, 1300)); cl = a_hop(P(800, 1300), reach); cpo = P_JUMP; if (S.t > 1050) cl = a_max(cl, reach - a_m16(reach, P(1050, 1300))); }
  else if (S.t < 1700) { cx = x - 34; cpo = P_SIT; }
  else { cx = x - 34; cpo = S.t < 4200 ? P_UP : P_WAVE; }
  if (S.t >= 1300 && S.t < 1700) cx = lerp(x, x - 34, P(1300, 1500));
  int dpo = P_STAND, dxx = lerp(S.exl, x, P(0, 1400));
  if (S.t < 1400) dpo = P_RUN;
  else if (S.t < 2000) dpo = P_UP;
  else if (S.t < 3600) dpo = P_UP;
  else dpo = P_STAND;
  // the digit: falls 1400..2000 onto the doggy's raised paws, wobbles, then pushed back up 2600..3600
  int catch_dy = (S.gy - 54) - DBOT() + 2;
  int dy = 0;
  if (S.t >= 1300 && S.t < 2000) { int32_t u = P(1300, 2000); dy = a_m16(catch_dy, a_m16(u, u)); }
  else if (S.t >= 2000 && S.t < 2600) dy = catch_dy + wob(2000, 5);
  else if (S.t >= 2600 && S.t < 3600) dy = a_m16(catch_dy, 65536 - a_ease(P(2600, 3600)));
  int dl = IN(2600, 3600) ? a_m16(catch_dy - 20 > 0 ? 20 : 0, isin(a_m16(32768, P(2600, 3600)))) : 0;
  Box d = put(true, sp(true, dpo, dpo == P_RUN), dxx, S.gy, false, dl);
  put(false, sp(false, cpo, cpo == P_RUN), cx, S.gy, cpo != P_RUN ? false : true, cl);
  fx(i, 0, dy, 0);
  if (DRAW && S.t >= 3600 && S.t < 4400) sparkle(x, S.g.dig_y + S.g.dig_h / 2, 4, 20, C_YEL);
  wordf(1250, 1700, x, S.top + 6, "OOPS!", 2, C_YEL);
  wordf(2000, 2500, d.x + d.w / 2, S.gy - 100, "OOF!", 2, WH);
  say(true, 4000, TL, "GOOD AS NEW!");
}

// --- 9. PAINT: a long roller paints the digits one by one
static void st_paint(void) {
  static const uint8_t COLS[4] = {HX(0xFF0000), HX(0xFF5500), HX(0x00AA00), HX(0xFF00AA)};
  uint8_t col = COLS[S.v & 3];
  int x0 = DX(0) - 6, x1 = DX(3) + 6;
  if (S.mir) { int t = x0; x0 = x1; x1 = t; }
  int rx = lerp(x0, x1, E(800, 4200));
  int dpo = IN(800, 4200) ? P_WALK : P_UP;
  int dxx = rx - (S.mir ? -14 : 14);
  if (S.t < 800) { dxx = lerp(S.mir ? S.exr : S.exl, dxx, P(0, 800)); rx = dxx + (S.mir ? -14 : 14); }
  Box d = put(true, sp(true, dpo, IN(0, 4200)), dxx, S.gy, S.mir, 0);
  int hx = d.x + (S.mir ? 4 : d.w - 4), hy = d.y + 2;
  int ry = DBOT() - 6;
  if (S.t < 800) ry = lerp(hy - 30, ry, P(0, 800));
  for (int k = 0; k < 4; k++) {
    bool painted = S.mir ? rx < DX(k) : rx > DX(k);
    fx(k, 0, 0, painted && S.t > 900 ? col : 0);
  }
  fx(4, 0, 0, S.t > 2500 ? WH : 0);
  if (DRAW) {
    g_line(hx, hy, rx, ry + 6, K); g_line(hx + 1, hy, rx + 1, ry + 6, C_BRN);
    g_rect(rx - 9, ry - 1, 18, 7, K); g_rect(rx - 8, ry, 16, 5, col);
  }
  int cxx = dxx - (S.mir ? -44 : 44);
  put(false, sp(false, IN(800, 4200) ? P_WALK : P_WAVE, IN(0, 4200)), cxx, S.gy, S.mir, 0);
  if (DRAW) {  // kitty carries the bucket
    int bx = cxx + (S.mir ? -14 : 14), by = S.gy - 22;
    g_rect(bx - 7, by, 14, 14, K); g_rect(bx - 6, by + 1, 12, 12, C_GRY); g_rect(bx - 6, by + 1, 12, 3, col);
  }
  say(false, 4400, TL, "NEW LOOK!");
}

// --- 10. COLON EYES: the colon follows them like eyes, then winks
static void st_colon(void) {
  static const Key D[] = {{0, 22, P_WALK, 0, 0}, {2000, 94, P_WALK, 0, 0}, {2400, 94, P_STAND | KF_L, 0, 0}, {3200, 94, P_UP | KF_L, 0, 0}, {3700, 94, P_JUMP, 0, 20}, {4000, 94, P_STAND | KF_L, 0, 0}};
  static const Key C[] = {{0, -12, P_WALK, 0, 0}, {2000, 60, P_WALK, 0, 0}, {2400, 60, P_STAND | KF_R, 0, 0}, {3200, 60, P_UP, 0, 0}, {3700, 60, P_JUMP, 0, 20}, {4000, 60, P_WAVE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  int look = a_clamp((d.x + d.w / 2 - DXc(4)) / 12, -4, 4);
  bool wink = IN(3000, 3500) || (IN(1000, 1150));
  fx(4, look, 0, wink ? HX(0x000055) : (S.t > 3500 ? C_PINK : 0));
  wordf(2500, 3200, S.W / 2, S.gy - 110, "?!", 3, C_YEL);
  say(true, 4100, TL, "DID THE CLOCK JUST WINK?");
}

// --- 11. KITE tangles on the clock, doggy tugs, a digit jerks
static void st_kite(void) {
  static const Key D[] = {{0, -100, P_RUN, 0, 0}, {1600, 60, P_RUN, 0, 0}, {1800, 60, P_UP | KF_L, 0, 0}, {4000, 60, P_UP | KF_L, 0, 0}, {4200, 40, P_LIE, 0, 0}, {5000, 40, P_SIT, 0, 0}};
  static const Key C[] = {{0, 90, P_STAND, 0, 0}, {2000, 90, P_WAVE, 0, 0}, {4200, 90, P_UP, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  int i = 3;
  int kx, ky;
  int hx = d.x + d.w / 2, hy = d.y + 4;
  int tug = IN(2000, 4000) ? ((S.t / 350) & 1) * 4 : 0;
  int ax = S.g.x + S.g.w - 10, ay = S.g.y + S.g.h - 6;  // caught on the panel's corner
  if (S.mir) ax = S.g.x + 10;
  if (S.t < 1700) { int32_t u = P(0, 1700); kx = hx - (S.mir ? -30 : 30) + sn(600, 4); ky = lerp(S.gy - 70, ay + 6, u); kx = lerp(kx, ax, u); }
  else if (S.t < 4000) { kx = ax + tug * (S.mir ? 1 : -1); ky = ay + sn(500, 2); }
  else { int32_t u = P(4000, 5500); kx = ax + a_m16(30, u) * (S.mir ? -1 : 1) + sn(500, 6); ky = ay - a_m16(ay + 40, u); }
  fx(i, IN(2000, 4000) ? (tug ? -3 : 1) : 0, IN(2000, 4000) ? tug / 2 : 0, 0);
  if (DRAW) {
    if (S.t < 4000) p_rope(hx, hy, kx, ky + 10, 8, K);
    else { p_rope(kx, ky + 10, kx + sn(600, 8), ky + 50, 6, K); p_rope(hx, hy, hx + (S.mir ? -24 : 24), S.gy - 2, 4, K); }
    p_kite_kite(kx, ky);
  }
  wordf(2000, 2600, S.W / 2, S.top + 6, "STUCK!", 2, C_YEL);
  say(true, 2600, 3900, "LET GO, CLOCK!");
  says(false, 4600, TL);
}

// --- 12. HIDE AND SEEK: doggy counts, kitty hides, pops out: BOO!
static void st_hide(void) {
  int hx = S.si->hide_x;
  bool edge = hx <= 0;
  int hidep = edge ? 112 : (hx - S.L) * 100 / a_max(1, S.R - S.L);
  if (S.mir && !edge) hidep = 100 - hidep;
  Key C[] = {{0, 60, P_STAND, 0, 0}, {600, 60, P_RUN, 0, 0}, {1600, (int8_t)hidep, P_STAND | KF_HID, 0, 0}, {3900, (int8_t)hidep, P_UP | KF_L, 0, 14}, {4300, (int8_t)(edge ? 98 : hidep), P_WAVE, 0, 0}};
  static const Key D[] = {{0, 30, P_SIT | KF_L, 0, 0}, {1800, 30, P_SIT | KF_L, 0, 0}, {2000, 30, P_WALK, 0, 0}, {2600, 10, P_WALK, 0, 0}, {3000, 10, P_STAND | KF_R, 0, 0}, {3400, 55, P_WALK, 0, 0}, {3900, 55, P_STAND | KF_R, 0, 0}, {4000, 50, P_JUMP | KF_R, 0, 0}, {4400, 45, P_STAND | KF_R, 0, 24}, {4600, 45, P_LIE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  wordf(0, 1600, d.x + d.w / 2, d.y - 20, S.t < 550 ? "1" : S.t < 1100 ? "2" : "3...", 2, WH);
  wordf(2000, 3300, S.W / 2, S.gy - 120, "KITTY?", 2, WH);
  say(false, 3900, 4800, "BOO!");
  if (FRONT && S.t >= 4600) dizzy(d.x + d.w / 2, d.y - 4);
  says(false, 4900, TL);
}

static void st_fetch(void) {
  int door = S.si->door_x > 0 ? (S.si->door_x - S.L) * 100 / a_max(1, S.R - S.L) : 120;
  if (S.mir && S.si->door_x > 0) door = 100 - door;
  Key D[] = {{0, 30, P_STAND, 0, 0}, {300, 30, P_RUN, 0, 0}, {1300, (int8_t)a_clamp(door, -100, 120), P_RUN | KF_HID, 0, 0}, {2600, (int8_t)a_clamp(door, -100, 120), P_RUN, 0, 0}, {3700, 48, P_UP | KF_L, 0, 0}, {5000, 48, P_WAVE | KF_L, 0, 0}};
  static const Key C[] = {{0, 70, P_SIT, 0, 0}, {1500, 70, P_SIT, 0, 0}, {2700, 70, P_STAND | KF_L, 0, 0}, {3700, 70, P_UP | KF_L, 0, 12}, {4100, 70, P_UP | KF_L, 0, 0}};
  Box d = TRACK(true, D);
  Box c = TRACK(false, C);
  if (DRAW && S.t >= 2600 && S.d.on) {
    int ix = S.t < 3900 ? d.x + d.w / 2 + (S.d.flip ? -14 : 14) : lerp(d.x + d.w / 2, c.x + c.w / 2, P(3900, 4300));
    int iy = S.t < 3900 ? d.y + 8 : lerp(d.y + 8, c.y + 14, P(3900, 4300));
    p_fetch(ix, iy);
    if (S.t > 5000) p_heart(c.x + c.w / 2, c.y - 10 - (int)((S.t - 5000) / 40), C_RED);
  }
  say(true, 0, 1000, "WAIT HERE!");
  say(false, 1500, 2600, "...");
  say(false, 4100, 5000, "FOR ME?");
}

// --- 14. DANCE: the clock dances too (digits bounce in a wave)
static void st_dance(void) {
  int sw = sn(1600, 22);
  Box d = dog(P_DANCE, X(32) + sw, S.mir, a_abs(sn(500, 12)));
  Box c = cat(P_DANCE, X(68) - sw, !S.mir, a_abs(sn(500, 12)));
  for (int k = 0; k < 4; k++) fx(k, 0, IN(600, 5400) ? sn_at(S.tr + k * 140, 560, 5) : 0, 0);
  if (S.t < 5400) fx(4, 0, 0, blink(280) ? C_BLUE : C_RED);
  if (DRAW) for (int k = 0; k < 4; k++) {
    int32_t ph = (S.tr + k * 600) % 2400;
    int nx = (k & 1 ? c.x + c.w : d.x) + sn_at(ph, 800, 6), ny = d.y - (int)ph / 25;
    if (ny > S.top + 10) p_note(nx, ny, k & 1 ? C_PURP : C_NAVY);
  }
  says(S.v & 1, 3600, TL);
}

// --- 15. JUGGLE: kitty juggles three balls, one escapes to the clock and lands on doggy
static void st_juggle(void) {
  static const Key C[] = {{0, 40, P_UP, 0, 0}, {4400, 40, P_STAND, 0, 0}};
  static const Key D[] = {{0, 80, P_WAVE | KF_L, 0, 0}, {3600, 80, P_STAND | KF_L, 0, 0}, {4100, 80, P_SIT | KF_L, 0, 0}};
  Box c = TRACK(false, C);
  Box d = TRACK(true, D);
  int cx = c.x + c.w / 2, cy = c.y - 10;
  if (DRAW) for (int k = 0; k < 3; k++) {
    if (k == 0 && S.t >= 2800) continue;
    int32_t a = (int32_t)((S.tr * 65536 / 1100 + k * 21845) & 0xFFFF);
    int bx = cx + a_m16(16, icos(a)), by = cy - 14 + a_m16(14, isin(a));
    if (S.t >= 4400) { int32_t u = P(4400, 4700); bx = lerp(bx, cx + (k == 1 ? -18 : 18), u); by = lerp(by, S.gy - 8, a_m16(u, u)); }
    p_ball(bx, by);
  }
  int i = 1 + (S.v & 1);
  if (DRAW && S.t >= 2800) {
    int x, y;
    if (S.t < 3400) { int32_t u = P(2800, 3400); x = lerp(cx, DX(i), u); y = bez(cy, DBOT() + 30, DBOT() + 2, u); }
    else { int32_t u = P(3400, 4100); x = lerp(DX(i), d.x + d.w / 2, u); y = bez(DBOT() + 2, DBOT(), d.y - 6, u); }
    if (S.t < 4100) p_ball(x, y);
    else p_ball(d.x + d.w / 2 + 10, S.gy - 8);
  }
  fx(i, 0, wob(3400, -8), 0);
  if (FRONT && S.t >= 4100) dizzy(d.x + d.w / 2, d.y - 2);
  wordf(4050, 4600, d.x + d.w / 2, d.y - 30, "BONK!", 2, C_YEL);
  say(false, 4600, TL, "OOPS. SORRY!");
}

// --- 16. BUTTERFLY: they chase it, it settles on the colon
static void st_butterfly(void) {
  int bx, by;
  if (S.t < 3600) { bx = lerp(S.mir ? S.W + 10 : -10, X(70), P(0, 3600)) + sn(1400, 40); by = S.gy - 70 + sn(800, 18); }
  else { int32_t u = E(3600, 4800); bx = lerp(X(70) + sn_at(3600, 1400, 40), DXc(4), u); by = lerp(S.gy - 70 + sn_at(3600, 800, 18), S.g.dig_y + S.g.dig_h / 2, u); }
  static const Key D[] = {{0, -60, P_RUN, 0, 0}, {900, 15, P_RUN, 0, 0}, {1500, 35, P_UP, 0, 22}, {2100, 50, P_RUN, 0, 0}, {2700, 62, P_UP, 0, 22}, {3500, 52, P_SIT, 0, 0}};
  static const Key C[] = {{0, 100, P_STAND | KF_L, 0, 0}, {1500, 100, P_STAND | KF_L, 0, 0}, {2300, 84, P_RUN, 0, 0}, {2900, 80, P_UP, 0, 20}, {3600, 88, P_SIT | KF_L, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  if (DRAW) p_butterfly(bx, by, S.t < 4800 ? blink(110) : blink(600));
  fx(4, 0, 0, S.t >= 4800 ? C_PURP : 0);
  says(false, 4800, TL);
}

// --- 17. MOUSE: kitty pounces, misses, doggy chases kitty
static void st_mouse(void) {
  int mx; bool ml;
  if (S.t < 1800) { mx = lerp(X(150), X(-100), P(500, 1800)); ml = true; }
  else if (S.t < 3600) { mx = X(-100); ml = true; }
  else { mx = lerp(X(-100), X(15), P(3600, 4400)); ml = false; }
  if (S.mir) ml = !ml;
  static const Key C[] = {{0, 70, P_SIT, 0, 0}, {800, 70, P_SIT, 0, 0}, {1300, 40, P_JUMP, 0, 24}, {1500, 40, P_LIE, 0, 0}, {1900, 40, P_RUN, 0, 0}, {2900, -100, P_RUN, 0, 0}, {3300, -100, P_RUN, 0, 0}, {4400, 82, P_RUN, 0, 0}, {4600, 82, P_STAND | KF_L, 0, 0}};
  static const Key D[] = {{0, 20, P_STAND, 0, 0}, {1900, 20, P_UP, 0, 0}, {2200, 20, P_RUN, 0, 0}, {3100, -100, P_RUN, 0, 0}, {3400, -100, P_RUN, 0, 0}, {4500, 50, P_RUN, 0, 0}, {4700, 50, P_STAND | KF_L, 0, 0}};
  TRACK(false, C); TRACK(true, D);
  if (DRAW && S.t >= 500) p_mouse(mx, S.gy, ml);
  if (DRAW && S.t >= 4400) {  // with a piece of cheese
    Z(mx + (ml ? -14 : 14), S.gy); g_rect(-4, -6, 9, 6, K); g_rect(-3, -5, 7, 4, C_YEL); g_px(-1, -4, HX(0xAA5500)); g_px(2, -3, HX(0xAA5500)); ZE();
  }
  wordf(1400, 1900, X(40), S.gy - 70, "MISSED!", 2, WH);
  say(false, 4600, TL, "THAT MOUSE AGAIN!");
}

// --- 18. TOWER: kitty climbs onto doggy's head and waves at YOU, then they topple
static void st_tower(void) {
  int x = X(50);
  int sw = IN(2200, 3800) ? sn(700, 4) : 0;
  int dpo = S.t < 1000 ? P_WALK : P_STAND;
  int dxx = S.t < 1000 ? lerp(X(15), x, P(0, 1000)) : x + sw / 2;
  // once they topple (3800+) the standing doggy is only measured, off screen, so he is not drawn twice
  int oy = S.t >= 3800 ? 1000 : 0;
  Box d = put(true, sp(true, dpo, S.t < 1000), dxx, S.gy + oy, false, 0);
  int on = S.gy + oy - d.y - 6;
  int cl = 0, cpo = P_STAND, cx = x + 30;
  if (S.t < 1300) { cx = lerp(X(90), x + 30, P(0, 1000)); cpo = S.t < 1000 ? P_WALK : P_STAND; }
  else if (S.t < 1800) { cx = lerp(x + 30, x, P(1300, 1800)); cl = lerp(0, on, P(1300, 1800)) + a_hop(P(1300, 1800), 30); cpo = P_JUMP; }
  else if (S.t < 3800) { cx = x + sw; cl = on; cpo = S.t < 2200 ? P_STAND : P_DANCE; }
  else if (S.t < 4400) { int32_t u = P(3800, 4400); cx = x + a_m16(50, u); cl = lerp(on, 0, u) + a_hop(u, 20); cpo = P_JUMP; }
  else { cx = x + 50; cpo = P_LIE; }
  if (S.t >= 3800) d = put(true, S.t < 4400 ? SP_DOG_JUMP : SP_DOG_LIE, x - (S.t >= 4400 ? 10 : 0), S.gy, true, 0);
  put(false, sp(false, cpo, cpo == P_WALK), cx, S.gy, false, cl);
  wordf(2300, 3800, x, S.top + 4, "TA-DA!", 3, C_YEL);
  if (FRONT && S.t >= 4400) dizzy(cx, S.gy - 30);
  says(true, 4600, TL);
}

// --- 19. RACE: 3-2-1, go! doggy trips, kitty wins
static void st_race(void) {
  static const Key C[] = {{0, 0, P_STAND | KF_R, 0, 0}, {1500, 0, P_RUN, 0, 0}, {2900, 120, P_RUN, 0, 0}, {3500, 120, P_RUN, 0, 0}, {4500, 96, P_RUN, 0, 0}, {4700, 96, P_DANCE, 0, 0}};
  static const Key D[] = {{0, 16, P_STAND | KF_R, 0, 0}, {1500, 16, P_RUN, 0, 0}, {2300, 54, P_RUN, 0, 0}, {2500, 64, P_LIE, 0, 8}, {4000, 64, P_LIE, 0, 0}, {4200, 64, P_SIT, 0, 0}};
  TRACK(false, C);
  Box d = TRACK(true, D);
  int cx = S.W / 2, cy = S.gy - 120;
  wordf(0, 500, cx, cy, "3", 3, WH); wordf(500, 1000, cx, cy, "2", 3, WH); wordf(1000, 1500, cx, cy, "1", 3, WH);
  wordf(1500, 2100, cx, cy, "GO!", 3, C_YEL);
  if (FRONT && S.t >= 2500 && S.t < 4200) dizzy(d.x + d.w * 2 / 3, d.y + 8);
  say(false, 4600, TL, "I WIN! AGAIN!");
}

// --- 20. HOP: up the platforms (the scene's furniture, or two crates they bring)
static void st_hop(void) {
  int n = S.si->n_plat;
  int px[2], py[2];
  bool crates = n < 1;
  if (crates) {
    px[0] = X(38); py[0] = S.gy - 26; px[1] = X(68); py[1] = S.gy - 52;
    if (DRAW) { p_crate(px[0], S.gy, 40, 26); p_crate(px[1], S.gy, 40, 52); }
  } else {
    int a = S.v % n, b = (a + 1) % n;
    px[0] = (S.si->plat[a].x0 + S.si->plat[a].x1) / 2; py[0] = S.si->plat[a].y;
    px[1] = (S.si->plat[b].x0 + S.si->plat[b].x1) / 2; py[1] = S.si->plat[b].y;
    if (py[1] > py[0]) { int t = px[0]; px[0] = px[1]; px[1] = t; t = py[0]; py[0] = py[1]; py[1] = t; }
  }
  int l0 = S.gy - py[0], l1 = S.gy - py[1];
  // doggy: walk to the first, hop, hop to the second, wave
  int dx, dl, dpo; bool moving = false;
  int sx = X(5);
  if (S.t < 800) { dx = lerp(sx, px[0] - 40, P(0, 800)); dl = 0; dpo = P_WALK; moving = true; }
  else if (S.t < 1300) { int32_t u = P(800, 1300); dx = lerp(px[0] - 40, px[0], u); dl = lerp(0, l0, u) + a_hop(u, 24); dpo = P_JUMP; }
  else if (S.t < 1900) { dx = px[0]; dl = l0; dpo = P_STAND; }
  else if (S.t < 2500) { int32_t u = P(1900, 2500); dx = lerp(px[0], px[1], u); dl = lerp(l0, l1, u) + a_hop(u, 26); dpo = P_JUMP; }
  else { dx = px[1]; dl = l1; dpo = P_WAVE; }
  put(true, sp(true, dpo, moving), dx, S.gy, px[1] < sx, dl);
  // kitty follows half a beat later and ends on the lower one
  int cx, cl, cpo;
  if (S.t < 1600) { cx = lerp(X(-100), px[0] - 40, P(300, 1600)); cl = 0; cpo = P_RUN; moving = S.t > 300; }
  else if (S.t < 2100) { int32_t u = P(1600, 2100); cx = lerp(px[0] - 40, px[0], u); cl = lerp(0, l0, u) + a_hop(u, 26); cpo = P_JUMP; moving = false; }
  else { cx = px[0]; cl = l0; cpo = S.t > 3000 ? P_UP : P_STAND; moving = false; }
  if (S.t >= 2100 && S.t < 2600) cl = l0 + a_hop(P(2100, 2600), 6);
  put(false, sp(false, cpo, moving), cx, S.gy, false, cl);
  says(true, 3200, TL);
}

// --- 21. TUG OF WAR: the rope snaps back, kitty tumbles
static void st_tug(void) {
  int sw = IN(500, 3600) ? sn(900, 10) : 0;
  int dx = X(25) + sw, cx = X(75) + sw;
  bool fall = S.t >= 3600;
  if (fall) cx = lerp(X(75), X(90), P(3600, 4000));
  Box d = put(true, fall ? SP_DOG_LIE : SP_DOG_STAND, fall ? lerp(X(25), X(12), P(3600, 3900)) : dx, S.gy, true ^ S.mir, 0);
  Box c = put(false, fall ? SP_CAT_LIE : (blink(300) ? SP_CAT_ARMUP : SP_CAT_STAND), cx, S.gy, false, 0);
  int ry = S.gy - 26;
  if (DRAW) {
    if (!fall) {
      p_rope(d.x + (S.mir ? 4 : d.w - 6), ry, c.x + 6, ry, 4, C_BRN);
      g_rect((d.x + d.w + c.x) / 2 - 2, ry, 5, 8, C_RED);
    } else {
      p_rope(d.x + d.w / 2, S.gy - 8, d.x + d.w / 2 + 40, S.gy - 2, 2, C_BRN);
    }
  }
  wordf(800, 3600, S.W / 2, S.gy - 110, blink(400) ? "HEAVE!" : "HO!", 2, WH);
  if (FRONT && fall) { dizzy(d.x + d.w / 2, d.y + 6); dizzy(c.x + c.w / 2, c.y + 6); }
  says(false, 4300, TL);
}

// --- 22. THE CAKE WITH EVERYTHING (Čapek's famous recipe)
static void st_cake(void) {
  int x = X(50);
  int layers = S.t < 1200 ? 0 : 1 + a_min(3, (int)(S.t - 1200) / 600);
  static const Key D[] = {{0, -100, P_WALK, 0, 0}, {1200, 16, P_UP | KF_R, 0, 0}, {3600, 16, P_UP | KF_R, 0, 0}, {3800, 16, P_DANCE, 0, 0}};
  static const Key C[] = {{0, 120, P_WALK, 0, 0}, {1200, 84, P_UP | KF_L, 0, 0}, {3600, 84, P_UP | KF_L, 0, 0}, {3800, 84, P_DANCE, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  if (DRAW && layers) {
    static const uint8_t LC[4] = {HX(0xAA5500), HX(0xFF55AA), HX(0xFFAA00), HX(0x55AAFF)};
    int y = S.gy;
    for (int k = 0; k < layers; k++) {
      int w = 48 - k * 8, h = 12;
      g_rect(x - w / 2 - 2, y - h - 2, w + 4, h + 2, K); g_rect(x - w / 2, y - h, w, h - 1, LC[k]);
      g_rect(x - w / 2, y - h, w, 3, WH);
      y -= h + 1;
    }
    // what Doggy and Kitty put in: a bone, a sausage, a mouse tail, a pepper
    Z(x, y);
    if (layers >= 2) { g_rect(-12, -1, 11, 5, K); g_rect(-11, 1, 9, 1, WH); g_rect(-11, 0, 2, 3, WH); g_rect(-4, 0, 2, 3, WH); }  // a bone, outlined
    if (layers >= 3) { g_rect(2, -1, 10, 5, K); g_rect(3, 0, 8, 3, C_DRED); g_rect(4, 0, 4, 1, C_PINK); }                      // a sausage
    if (layers >= 4) { g_rect(-1, -6, 2, 7, C_RED); g_rect(-1, -9 - blink(150), 2, 3, C_YEL); g_line(5, 0, 9, -4, C_DGRY); }
    ZE();
  }
  say(true, 3800, TL, "A CAKE WITH EVERYTHING!");
  say(false, 1400, 3000, S.p->act == ACT_THANKS ? "THANK YOU!" : "MORE PEPPER!");
}

// --- 23. BELLY SLIDE on the wet floor / the ice
static void st_slide(void) {
  static const Key D[] = {{0, -100, P_RUN, 0, 0}, {900, 15, P_RUN, 0, 0}, {1000, 15, P_LIE, 0, 0}, {2200, 120, P_LIE, 0, 0}, {2800, 120, P_LIE, 0, 0}, {3200, 120, P_RUN, 0, 0}, {4300, 62, P_RUN, 0, 0}, {4500, 62, P_UP | KF_L, 0, 0}};
  static const Key C[] = {{0, -100, P_RUN, 0, 0}, {1900, -100, P_RUN, 0, 0}, {2600, 20, P_RUN, 0, 0}, {2700, 20, P_LIE, 0, 0}, {4100, 82, P_LIE, 0, 0}, {4600, 82, P_SIT | KF_L, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  if (DRAW) {
    if (IN(1000, 2200)) speed_lines(d.x + d.w / 2, S.gy + 16, S.mir);
    if (IN(2700, 4100)) speed_lines(c.x + c.w / 2, S.gy + 16, S.mir);
    if (S.p->scene == SC_HOME) for (int k = 0; k < 4; k++) { int bx = X(15 + k * 22), by = S.gy - 6 - (int)((S.tr / 20 + k * 30) % 60); if (S.t > 1000) g_disc(bx, by, 3, WH); }
  }
  say(true, 1300, 2300, "WHEEEE!");
  says(false, 4600, TL);
}

// --- 24. PAPER PLANE loops up and hits a digit
static void st_plane(void) {
  static const Key C[] = {{0, 25, P_STAND | KF_R, 0, 0}, {700, 25, P_UP | KF_R, 0, 0}, {1100, 25, P_STAND | KF_R, 0, 0}, {3600, 25, P_WAVE, 0, 0}};
  static const Key D[] = {{0, 80, P_STAND | KF_L, 0, 0}, {3000, 80, P_STAND | KF_L, 0, 0}, {3300, 65, P_RUN, 0, 0}, {3800, 60, P_UP | KF_L, 0, 0}};
  Box c = TRACK(false, C);
  Box d = TRACK(true, D);
  int i = pick_digit();
  int x, y = 0; bool left = S.mir;
  if (S.t < 800) { x = c.x + c.w - 4; y = c.y; }
  else if (S.t < 2200) {  // a loop: out, up, back towards the digit
    int32_t u = P(800, 2200);
    int32_t a = (int32_t)(a_m16(65536, u) & 0xFFFF);
    int cx = lerp(c.x + c.w, DX(i), u), cy = lerp(c.y - 20, DBOT() + 26, u);
    x = cx + a_m16(26, isin(a)); y = cy - a_m16(22, 65536 - icos(a));
    left = icos(a) < 0;
  } else if (S.t < 3000) { x = DX(i) + sn(200, 1); y = DBOT() + 4; }
  else { int32_t u = P(3000, 3800); x = lerp(DX(i), d.x + d.w / 2, u); y = lerp(DBOT() + 4, d.y + 2, u) + sn(500, 6); left = !S.mir; }
  fx(i, wob(2200, 4), wob(2200, -5), 0);
  if (DRAW && S.t < 3800) {
    Z(x, y);
    int s = left ? -1 : 1;
    for (int j = -4; j <= 4; j++) { int w = 10 - a_abs(j) * 2; g_rect(s > 0 ? -6 : 7 - w, j, w, 1, j == 0 ? C_GRY : WH); }
    g_line(-7 * s, -4, 7 * s, 0, K); g_line(-7 * s, 4, 7 * s, 0, K); g_line(-7 * s, -4, -7 * s, 4, K); g_line(-6 * s, 0, 6 * s, 0, K);
    ZE();
  }
  wordf(2200, 2800, DX(i), DBOT() + 16, "THWAP!", 2, C_YEL);
  say(true, 3900, TL, "AIR MAIL!");
}

// --- 25. SOAP BUBBLES (toy): one big bubble pops on a digit
static void st_bubbles(void) {
  static const Key C[] = {{0, 35, P_UP | KF_R, 0, 0}};
  static const Key D[] = {{0, 80, P_STAND | KF_L, 0, 0}, {1600, 80, P_UP, 0, 0}, {2000, 70, P_STAND, 0, 24}, {2600, 72, P_UP, 0, 0}, {3000, 75, P_STAND, 0, 24}, {3600, 75, P_WAVE, 0, 0}};
  Box c = TRACK(false, C);
  TRACK(true, D);
  int wx = c.x + (S.mir ? 2 : c.w - 2), wy = c.y - 4;
  int i = pick_digit();
  if (DRAW) {
    g_line(wx, wy + 8, wx, wy - 4, K); g_disc(wx, wy - 8, 4, K); g_disc(wx, wy - 8, 3, 0);
    for (int k = 0; k < 5; k++) {
      int32_t ph = (S.tr + k * 500) % 2500;
      int r = 3 + k % 3 * 2;
      int bx = wx + (int)ph / 30 * (S.mir ? -1 : 1) + sn_at(ph + k * 100, 900, 6), by = wy - 10 - (int)ph / 25;
      if (by > S.top + 8 && !(k == 2 && S.t > 1500)) { g_disc(bx, by, r, C_SKY); g_disc(bx, by, r - 1, 0); g_disc(bx, by, r, 0); }
      if (by > S.top + 8) { for (int a = 0; a < 8; a++) { int32_t an = a * 8192; g_px(bx + a_m16(r, icos(an)), by + a_m16(r, isin(an)), a < 3 ? WH : C_SKY); } }
    }
  }
  // the big one
  if (S.t < 3400) {
    int32_t u = P(600, 3400);
    int r = 6 + a_m16(6, u);
    int bx = lerp(wx, DX(i), u) + sn(1000, 6), by = lerp(wy - 10, DBOT() + r, a_ease(u));
    if (DRAW) for (int a = 0; a < 16; a++) { int32_t an = a * 4096; g_rect(bx + a_m16(r * 2, icos(an)), by + a_m16(r * 2, isin(an)), 2, 2, a > 9 && a < 13 ? WH : C_BLUE); }
  }
  fx(i, 0, wob(3400, -6), S.t > 3400 && S.t < 4200 ? C_SKY : 0);
  wordf(3400, 4100, DX(i), DBOT() + 8, "POP!", 3, WH);
  says(false, 4300, TL);
}

// --- 26. TRAMPOLINE (toy): higher and higher, the last bounce bumps the clock
static void st_tramp(void) {
  int x = X(45);
  int top_l = S.gy - S.hang - 50 - 10;
  int dl = 0; int32_t t = S.t - 600;
  static const int16_t H3[4] = {30, 60, 0, 30};
  if (t > 0 && t < 4000) {
    int k = (int)(t / 1000);
    int32_t u = (t % 1000) * 65536 / 1000;
    int h = k == 2 ? top_l : H3[k];
    dl = a_hop(u, h);
  }
  if (DRAW) {
    int sag = dl < 4 && t > 0 && t < 4000 ? 4 : 0;
    g_rect(x - 30, S.gy - 12 + sag, 60, 3, K); g_rect(x - 30, S.gy - 12, 4, 12, K); g_rect(x + 26, S.gy - 12, 4, 12, K);
    g_rect(x - 26, S.gy - 11 + sag, 52, 2, C_BLUE);
  }
  put(true, dl > 6 ? (blink(300) ? SP_DOG_JUMP : SP_DOG_ARMUP) : SP_DOG_STAND, x, S.gy - 10, false, dl);
  bool hit = t > 2400 && t < 2600;
  for (int k = 0; k < 4; k++) fx(k, 0, wob(3000, -(8 - a_abs(k - 1) * 2)), 0);
  (void)hit;
  static const Key C[] = {{0, 92, P_STAND | KF_L, 0, 0}, {800, 92, P_WAVE, 0, 0}};
  TRACK(false, C);
  wordf(1600, 2400, X(80), S.gy - 100, "HIGHER!", 2, WH);
  wordf(3000, 3700, x, S.hang + 6, "BOING!", 3, C_YEL);
  says(true, 4700, TL);
}

static void st_scooter(void) {
  int x; bool left;
  if (S.t < 2400) { x = lerp(S.exl, S.exr, P(0, 2400)); left = false; }
  else { x = lerp(S.exr, X(55), E(2700, 4500)); left = true; }
  if (S.mir) { x = S.W - x; left = !left; }
  if (DRAW) p_scooter(x, S.gy, left);
  if (S.t < 2400) {
    put(true, SP_DOG_STAND, x, S.gy - 8, left, 0);
    static const Key C[] = {{0, 50, P_STAND, 0, 0}, {800, 50, P_UP, 0, 16}, {1500, 50, P_WAVE, 0, 0}};
    TRACK(false, C);
  } else {
    put(false, SP_CAT_ARMUP, x, S.gy - 8, left, 0);
    put(true, sp(true, P_RUN, S.t < 4500), x + (left ? 50 : -50), S.gy, left, 0);
  }
  if (DRAW && (S.t < 2400 || S.t < 4500)) speed_lines(x, S.gy, left);
  say(true, 600, 2000, "VROOM!");
  say(false, 4500, TL, "MY TURN WAS BETTER!");
}

static void st_robot(void) {
  int rx = S.t < 1800 ? lerp(S.exr, X(50), P(0, 1800)) : X(50);
  if (DRAW) p_robot(rx, S.gy, (int)(S.tr / 300));
  static const Key D[] = {{0, 15, P_STAND | KF_R, 0, 0}, {1800, 15, P_STAND | KF_R, 0, 0}, {2000, 15, P_DANCE, 0, 0}};
  static const Key C[] = {{0, 85, P_STAND | KF_L, 0, 0}, {1800, 85, P_UP | KF_L, 0, 0}, {2200, 85, P_DANCE, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  for (int k = 0; k < 4; k++) fx(k, S.t > 2000 ? (((S.tr / 300) + k) & 1) * 2 - 1 : 0, 0, 0);
  wordf(1800, 2900, rx, S.gy - 80, "BEEP BOOP", 2, C_CYAN);
  say(false, 3200, TL, "ROBOTS CAN DANCE!");
}

// --- 29. PUDDLES: rain boots time, splash!
static void st_puddle(void) {
  static const Key D[] = {{0, 0, P_WALK, 0, 0}, {800, 20, P_WALK, 0, 0}, {1300, 40, P_JUMP, 0, 22}, {1600, 40, P_STAND, 0, 0}, {2600, 40, P_STAND, 0, 0}, {3100, 70, P_JUMP, 0, 24}, {3400, 70, P_UP, 0, 0}};
  static const Key C[] = {{0, 100, P_STAND | KF_L, 0, 0}, {1900, 100, P_WALK, 0, 0}, {2300, 78, P_JUMP, 0, 20}, {2600, 70, P_STAND, 0, 0}, {3100, 70, P_STAND, 0, 0}, {3400, 85, P_RUN, 0, 0}, {4000, 92, P_STAND | KF_L, 0, 0}};
  if (DRAW) for (int k = 0; k < 2; k++) { int px = X(k ? 70 : 40); g_rect(px - 22, S.gy - 3, 44, 5, C_NAVY); g_rect(px - 18, S.gy - 4, 36, 2, C_BLUE); }
  TRACK(true, D); TRACK(false, C);
  if (DRAW) { drops(X(40), S.gy - 4, 1300, 10, C_BLUE); drops(X(70), S.gy - 4, 2300, 8, C_BLUE); drops(X(70), S.gy - 4, 3100, 12, C_BLUE); }
  wordf(1300, 1800, X(40), S.gy - 80, "SPLASH!", 2, WH);
  wordf(3100, 3700, X(70), S.gy - 80, "SPLOOSH!", 2, WH);
  say(false, 3800, TL, "YOU GOT ME WET!");
}

// --- 30. UMBRELLA FLIGHT: a gust lifts doggy up to the clock, kitty pulls him back
static void st_umbfly(void) {
  int x = X(40);
  int top_l = S.gy - S.hang - 50 - 30;
  int dl = 0;
  if (S.t >= 800 && S.t < 2800) dl = a_m16(top_l, a_ease(P(800, 2800)));
  else if (S.t >= 2800 && S.t < 3600) dl = top_l + sn(700, 4);
  else if (S.t >= 3600) dl = a_m16(top_l, 65536 - a_ease(P(3600, 4600)));
  int dxx = x + (dl > 0 ? sn(1300, 16) : 0);
  bool umb = S.umb; S.umb = false;
  Box d = put(true, dl > 0 ? SP_DOG_ARMUP : SP_DOG_STAND, dxx, S.gy, false, dl);
  if (DRAW) umbrella(d.x + d.w - 6, d.y - 24, C_RED);
  int cx = S.t < 3000 ? X(90) : lerp(X(90), dxx + 28, P(3000, 3600));
  S.umb = umb && (S.t < 3000 || S.t >= 4600);  // in the rain kitty keeps her own umbrella, except while she pulls
  Box c = put(false, S.t >= 3000 && S.t < 4600 ? SP_CAT_ARMUP : sp(false, P_STAND, false), cx, S.gy, true, S.t >= 3600 && S.t < 4600 ? a_m16(dl, 40000) : 0);
  if (DRAW && IN(3600, 4600)) g_line(c.x + 4, c.y, d.x + 4, d.y + d.w, K);
  S.umb = umb;
  for (int k = 0; k < 4; k++) fx(k, IN(2400, 3600) ? sn_at(S.tr + k * 90, 260, 2) : 0, 0, 0);
  wordf(800, 2000, X(50), S.gy - 40, "WHOOSH!", 2, WH);
  say(true, 2600, 3600, "HELLO, CLOCK!");
  say(false, 4600, TL, "NOT TODAY, MARY!");
}

// --- 31. SNOWBALL FIGHT: one flies astray and caps a digit with snow
static void st_snowball(void) {
  static const Key D[] = {{0, 15, P_STAND | KF_R, 0, 0}, {500, 15, P_UP | KF_R, 0, 0}, {900, 15, P_STAND | KF_R, 0, 0}, {2200, 15, P_UP | KF_R, 0, 0}, {2600, 15, P_STAND | KF_R, 0, 0}};
  static const Key C[] = {{0, 85, P_STAND | KF_L, 0, 0}, {1200, 85, P_JUMP, 0, 18}, {1500, 85, P_UP | KF_L, 0, 0}, {1900, 85, P_STAND | KF_L, 0, 0}, {3600, 85, P_LIE, 0, 0}, {4400, 85, P_SIT, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  int i = pick_digit();
  int ax = d.x + (S.mir ? 4 : d.w - 4), ay = d.y, bx = c.x + c.w / 2, by = c.y + 10;
  if (DRAW) {
    if (IN(500, 1300)) { int32_t u = P(500, 1300); p_snowball(lerp(ax, bx + (S.mir ? 30 : -30), u), bez(ay, ay - 60, S.gy - 30, u), 5); }
    if (IN(1500, 2300)) { int32_t u = P(1500, 2300); p_snowball(lerp(bx, DX(i), u), bez(by, DBOT() + 10, DBOT() - 4, u), 5); }
    if (IN(2200, 3600)) { int32_t u = P(2200, 3600); p_snowball(lerp(ax, bx, u), bez(ay, S.top + 10, by, u), 6); }
    if (S.t >= 2300) { int x = DX(i), y = S.g.dig_y - 1; g_disc(x, y, 9, K); g_disc(x, y, 8, WH); g_rect(x - 12, y, 25, 5, K); g_rect(x - 11, y, 23, 4, WH); }
  }
  fx(i, 0, wob(2300, 4), S.t >= 2300 ? C_SKY : 0);
  wordf(2300, 2900, DX(i), DBOT() + 8, "SPLAT!", 2, WH);
  wordf(3600, 4200, bx, S.gy - 70, "POOF!", 2, WH);
  say(true, 4300, TL, "BULLSEYE!");
}

// --- 32. SNOWMAN: roll, stack, kitty supplies the nose
static void st_snowman(void) {
  int x = X(50);
  int r1 = S.t < 1500 ? 4 + a_m16(14, P(0, 1500)) : 18;
  int b1x = S.t < 1500 ? lerp(X(5), x, P(0, 1500)) : x;
  int r2 = S.t < 2600 ? (S.t < 1500 ? 0 : 4 + a_m16(9, P(1500, 2600))) : 13;
  int r3 = S.t < 3400 ? (S.t < 2600 ? 0 : 3 + a_m16(6, P(2600, 3400))) : 9;
  if (DRAW) {
    p_snowball(b1x, S.gy - r1, r1);
    if (S.t >= 2600) p_snowball(x, S.gy - 2 * r1 - r2 + 3, r2);
    if (S.t >= 3400) { int hy = S.gy - 2 * r1 - 2 * r2 - r3 + 6; p_snowball(x, hy, r3); g_rect(x - 4, hy - 2, 2, 2, K); g_rect(x + 3, hy - 2, 2, 2, K);
      if (S.t >= 3900) { g_rect(x - 1, hy + 1, 9, 3, C_ORA); g_rect(x - 9, hy - r3 - 4, 19, 3, K); g_rect(x - 6, hy - r3 - 14, 13, 11, K); } }
  }
  int dpo = S.t < 1500 ? P_WALK : S.t < 3400 ? P_UP : P_WAVE;
  put(true, sp(true, dpo, S.t < 1500), S.t < 1500 ? b1x + (S.mir ? r1 + 16 : -r1 - 16) : X(18), S.gy, S.mir, 0);  // pushes from behind, facing the way it rolls
  static const Key C[] = {{0, 90, P_STAND | KF_L, 0, 0}, {3000, 90, P_WALK, 0, 0}, {3700, 70, P_UP | KF_L, 0, 0}, {4100, 80, P_DANCE, 0, 0}};
  TRACK(false, C);
  says(false, 4300, TL);
}

// --- 33. SEA SPLASH: run into the waves, run back, shake off
static void st_sea(void) {
  int sy = S.si->surf_y ? S.si->surf_y + 8 : S.gy - 40;
  int depth = (S.gy - sy) / 2;
  Key D[] = {{0, 30, P_RUN, 0, 0}, {1000, 40, P_RUN, 0, 0}, {1600, 40, P_JUMP, (uint8_t)depth, 0}, {2600, 40, P_UP, (uint8_t)depth, 0}, {3200, 30, P_RUN, 0, 0}, {3400, 30, P_STAND, 0, 0}};
  Key C[] = {{0, 70, P_RUN, 0, 0}, {1200, 60, P_RUN, 0, 0}, {1900, 60, P_JUMP, (uint8_t)depth, 0}, {2700, 60, P_UP, (uint8_t)depth, 0}, {3300, 75, P_RUN, 0, 0}, {3500, 75, P_STAND, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  if (DRAW) {
    drops(d.x + d.w / 2, sy, 1700, 10, WH); drops(c.x + c.w / 2, sy, 2000, 10, WH);
    if (S.t > 3400) { int32_t ph = (S.t - 3400) % 600; drops(d.x + d.w / 2, d.y + 20, 3400 + (S.t - 3400) - ph, 8, C_SKY); drops(c.x + c.w / 2, c.y + 20, 3500 + (S.t - 3400) - ph, 8, C_SKY); }
  }
  wordf(1800, 2500, S.W / 2, sy - 60, "SPLASH!", 2, WH);
  wordf(3500, 4300, d.x + d.w / 2, d.y - 20, "SHAKE!", 2, WH);
  says(false, 4400, TL);
}

// --- 34. SANDCASTLE: built, flagged, washed away by a wave
static void st_castle(void) {
  // built right over the beach scene's own little castle (platform 1), so there is only ever one castle;
  // the wave melts it into a lump of wet sand that still covers the old one
  int x = S.si->n_plat > 1 ? (S.si->plat[1].x0 + S.si->plat[1].x1) / 2 : X(50);
  int h = S.t < 3000 ? a_m16(30, P(300, 3000)) : 30;
  int wave = IN(3600, 5400) ? a_m16(S.W + 40, P(3600, 4600)) : -1;
  int sand = HX(0xFFAA55);
  if (DRAW && S.t >= 4300) {  // the melted lump: three rounded tiers
    for (int k = 0; k < 6; k++) { int w = 14 + (k % 3) * 4 - k / 3, y = S.gy - 37 + (k % 3) * 3 + k / 3; g_rect(x - w, y, 2 * w, S.gy - y, k < 3 ? K : sand); }
  } else if (DRAW && h > 0) {
    g_rect(x - 22, S.gy - h, 44, h, K); g_rect(x - 21, S.gy - h + 1, 42, h - 1, sand);
    if (h >= 20) { g_rect(x - 22, S.gy - h - 8, 14, 8, K); g_rect(x + 8, S.gy - h - 8, 14, 8, K); g_rect(x - 21, S.gy - h - 7, 12, 7, sand); g_rect(x + 9, S.gy - h - 7, 12, 7, sand); }
    g_rect(x - 3, S.gy - 10, 6, 10, K);
    if (S.t >= 3000) { g_rect(x, S.gy - h - 24, 2, 24, K); g_rect(x + 2, S.gy - h - 24, 12, 7, C_RED); }
  }
  if (DRAW && wave >= 0) {  // the wave runs in, then soaks away
    int wh = 14 - a_m16(14, P(4800, 5400)), wx = S.mir ? S.W - wave : 0, ww = wave;
    g_rect(wx, S.gy + 2 - wh, ww, wh, C_BLUE); g_rect(wx, S.gy - wh, ww, 3, WH);
  }
  // the builders stand either side of the castle, then hop back from the wave
  int s = S.mir ? -1 : 1, po = S.t < 3000 ? P_UP : S.t < 3600 ? P_DANCE : P_STAND;
  int dl = a_hop(P(3600, 4200), 44), cl = a_hop(P(3600, 4100), 44);
  put(true, sp(true, dl ? P_JUMP : po, false), a_clamp(x - 42 * s, S.L, S.R), S.gy, S.mir, dl);
  put(false, sp(false, cl ? P_JUMP : S.t >= 4400 ? P_SIT : po, false), a_clamp(x + 42 * s, S.L, S.R), S.gy, !S.mir, cl);
  wordf(3600, 4300, S.W / 2, S.gy - 110, "WAVE!", 2, WH);
  say(true, 4600, TL, "WE'LL BUILD A BIGGER ONE.");
}

// --- 35. CRAB pinches doggy's tail
static void st_crab(void) {
  int base = X(40) + (S.mir ? -20 : 20), ex = S.mir ? S.exl : S.exr;  // at doggy's tail; X() mirrors already
  int cxp = S.t < 1500 ? lerp(ex, base, P(0, 1500)) : S.t < 2300 ? base : lerp(base, ex, P(3200, 4600));
  static const Key D[] = {{0, 40, P_STAND | KF_L, 0, 0}, {1500, 40, P_STAND | KF_L, 0, 0}, {1600, 40, P_JUMP, 0, 0}, {2200, 40, P_JUMP, 0, 22}, {2400, 40, P_RUN, 0, 0}, {2900, 5, P_RUN, 0, 0}, {3500, 60, P_RUN, 0, 0}, {3800, 60, P_STAND | KF_L, 0, 0}};
  static const Key C[] = {{0, 85, P_SIT | KF_L, 0, 0}, {2000, 85, P_WAVE | KF_L, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  if (DRAW && S.t < 4600) {
    Z(cxp, S.gy);
    int legs = blink(120);
    g_rect(-5, -5, 11, 5, K); g_rect(-4, -4, 9, 3, C_RED);
    g_rect(-3, -8, 2, 3, K); g_rect(2, -8, 2, 3, K); g_px(-3, -8, WH); g_px(3, -8, WH);
    g_rect(-8, -8 + legs, 3, 3, K); g_rect(6, -8 + (1 - legs), 3, 3, K); g_px(-7, -7 + legs, C_RED); g_px(7, -7 + 1 - legs, C_RED);
    g_rect(-6, -1, 1, 2, K); g_rect(6, -1, 1, 2, K); g_rect(-4 - legs, 0, 1, 1, K); g_rect(4 + legs, 0, 1, 1, K);
    ZE();
  }
  wordf(1500, 2300, X(40), S.gy - 120, "OUCH!", 3, C_YEL);
  says(false, 4000, TL);
}

// --- 36. GIANT MUSHROOM pops up; they climb it
static void st_mushroom(void) {
  int x = X(55);
  int h = S.t < 600 ? 0 : a_m16(40, a_ease(P(600, 1600)));
  int r = 10 + h * 16 / 40, by = S.gy - h;
  if (DRAW && h > 0) {
    g_rect(x - 7, by, 14, h, K); g_rect(x - 5, by, 10, h, WH); g_rect(x + 2, by, 2, h, C_GRY);
    p_mushroom_cap(x, by, r);
  }
  int capy = (h + r * 3 / 4 + 1) / 2;  // lift units to stand on the cap
  Key C[] = {{0, 20, P_STAND, 0, 0}, {1700, 20, P_RUN, 0, 0}, {2200, 55, P_JUMP, (uint8_t)capy, 30}, {2500, 55, P_DANCE, (uint8_t)capy, 0}, {3500, 55, P_DANCE, (uint8_t)capy, 0}, {4000, 22, P_WAVE, 0, 14}};
  static const Key D[] = {{0, 85, P_STAND | KF_L, 0, 0}, {800, 85, P_UP | KF_L, 0, 14}, {1400, 85, P_STAND | KF_L, 0, 0}, {2600, 80, P_WAVE | KF_L, 0, 0}};
  TRACK(false, C); TRACK(true, D);
  wordf(600, 1500, x, S.gy - 110, "BLOOP!", 2, WH);
  says(true, 4100, TL);
}

// --- 37. SQUIRREL on the clock drops an acorn on doggy
static void st_squirrel(void) {
  // the squirrel hangs under the clock panel (gabbro: under the date tab), clear of the digits and the date
  int sx = S.rnd ? DX(1 + (S.v & 1)) : S.g.x + 24, sy = S.hang - 1, f = S.rnd ? (S.mir ? -1 : 1) : -1;
  static const Key D[] = {{0, -100, P_WALK, 0, 0}, {1400, 45, P_WALK, 0, 0}, {1600, 45, P_STAND | KF_R, 0, 0}, {2400, 45, P_SIT, 0, 0}, {3300, 45, P_UP, 0, 0}};
  static const Key C[] = {{0, 85, P_STAND | KF_L, 0, 0}, {3000, 85, P_WAVE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  if (DRAW) p_squirrel_body(sx, sy, f);
  int dropx = d.x + d.w / 2, ty = d.y - (S.umb ? 24 : 0);
  if (DRAW && S.t < 1700) p_squirrel_acorn(sx, sy + 34);  // held in its feet
  if (DRAW && IN(1700, 2300)) {
    int32_t u = P(1700, 2300);
    p_squirrel_acorn(lerp(sx, dropx, u), lerp(sy + 34, ty, a_m16(u, u)));
  }
  if (FRONT && IN(2300, 3300)) dizzy(d.x + d.w / 2, d.y);
  wordf(2300, 2900, dropx, ty - 30, "TOK!", 2, C_YEL);
  say(true, 3400, TL, "WHO THREW THAT?");
}

// --- 38. FISHING for a digit: hooked, stretched, it snaps back and doggy falls
static void st_fish(void) {
  static const Key D[] = {{0, 35, P_STAND, 0, 0}, {500, 35, P_UP, 0, 0}, {3400, 35, P_UP, 0, 0}, {3500, 30, P_LIE, 0, 0}};
  static const Key C[] = {{0, 80, P_SIT | KF_L, 0, 0}, {2000, 80, P_UP | KF_L, 0, 0}, {3600, 80, P_DANCE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  int i = pick_digit();
  int pull = IN(1600, 3400) ? a_m16(26, P(1600, 3400)) + sn(200, 2) : 0;
  fx(i, 0, pull + wob(3400, -10), 0);
  int hx = d.x + (S.mir ? 2 : d.w - 2), hy = d.y;
  int tipx = hx + (S.mir ? -24 : 24), tipy = hy - 34;
  if (S.t >= 3400) { tipx = hx + (S.mir ? -30 : 30); tipy = S.gy - 10; }
  int lx = DX(i), ly = DBOT() + pull;
  if (S.t < 1500) { int32_t u = P(500, 1500); lx = lerp(tipx, DX(i), u); ly = lerp(tipy, DBOT(), u); }
  if (DRAW) {
    g_line(hx, hy, tipx, tipy, K); g_line(hx + 1, hy, tipx + 1, tipy, C_BRN);
    if (S.t < 3400) { g_line(tipx, tipy, lx, ly, WH); g_rect(lx - 1, ly - 1, 3, 3, K); }
  }
  wordf(1500, 2100, lx, S.hang + 10, "BITE!", 2, C_YEL);
  wordf(3400, 4000, DX(i), S.hang + 10, "TWANG!", 2, C_YEL);
  if (FRONT && S.t >= 3500) dizzy(d.x + d.w / 2, d.y);
  say(false, 4100, TL, "BIG CATCH, TINY DOG.");
}

// --- 39. MAGNET: digits lean towards doggy's magnet
static void st_magnet(void) {
  int mx = lerp(S.exl, S.exr, P(300, 5200));
  if (S.mir) mx = S.W - mx;
  Box d = put(true, sp(true, P_WALK, true), mx, S.gy, S.mir, 0);
  int hx = d.x + d.w / 2, hy = d.y - 10;
  if (S.umb) { hx = d.x + (S.mir ? -6 : d.w + 6); hy = d.y + 4; }  // the umbrella is overhead: hold it out in front
  if (DRAW) {
    Z(hx, hy);
    g_rect(-6, -6, 4, 9, K); g_rect(3, -6, 4, 9, K); g_rect(-6, 2, 13, 4, K);
    g_rect(-5, -3, 2, 6, C_RED); g_rect(4, -3, 2, 6, C_RED); g_rect(-5, 3, 11, 2, C_RED);
    g_rect(-5, -5, 2, 2, WH); g_rect(4, -5, 2, 2, WH);
    ZE();
  }
  for (int k = 0; k < 4; k++) {
    int dist = DX(k) - hx;
    int pull = a_abs(dist) < 50 ? (50 - a_abs(dist)) : 0;
    fx(k, -dist * pull / 300, pull / 4, 0);
  }
  Key C[] = {{0, 50, P_SIT, 0, 0}, {2000, 50, P_UP, 0, 0}, {2450, 50, P_UP, 0, 0}, {3050, 50, P_UP, 0, (uint8_t)(S.umb ? 0 : 22)}};  // hops over doggy as he passes (not under an umbrella)
  TRACK(false, C);
  wordf(1500, 3000, S.W / 2, S.gy - 120, "CLING!", 2, C_YEL);
  says(false, 4200, TL);
}

// --- 40. PHOTO: "say cheese!" and a big flash
static void st_photo(void) {
  int tx = X(80);
  static const Key C[] = {{0, 60, P_STAND | KF_L, 0, 0}, {1200, 60, P_WALK, 0, 0}, {1800, 46, P_UP, 0, 0}, {3600, 46, P_DANCE, 0, 0}};  // beside the camera, not on it
  static const Key D[] = {{0, 5, P_STAND, 0, 0}, {1500, 5, P_WALK, 0, 0}, {1800, 14, P_UP, 0, 0}, {3600, 14, P_WAVE, 0, 0}};
  if (DRAW) {  // the camera on a tripod
    g_line(tx, S.gy - 30, tx - 12, S.gy, K); g_line(tx, S.gy - 30, tx + 12, S.gy, K); g_line(tx, S.gy - 30, tx, S.gy, K);
    g_rect(tx - 12, S.gy - 46, 24, 16, K); g_rect(tx - 11, S.gy - 45, 22, 14, C_DGRY); g_disc(tx, S.gy - 38, 5, K); g_disc(tx, S.gy - 38, 3, C_SKY);
    if (S.t < 2800) g_rect(tx + 6, S.gy - 50, 6, 4, (S.tr / 250) & 1 ? C_RED : K);
  }
  TRACK(false, C); TRACK(true, D);
  wordf(1800, 2300, S.W / 2, S.gy - 110, "3...", 2, WH);
  wordf(2300, 2800, S.W / 2, S.gy - 110, "2... 1...", 2, WH);
  if (DRAW && IN(2800, 3000)) g_rect(0, S.top, S.W, S.gy - S.top + 20, WH);
  if (DRAW && S.t >= 3000) {  // the photo slides out
    int py = S.gy - 46 + a_m16(26, P(3000, 3800));
    g_rect(tx - 10, py, 20, 22, K); g_rect(tx - 9, py + 1, 18, 20, WH); g_rect(tx - 7, py + 3, 14, 12, C_SKY); g_rect(tx - 5, py + 9, 4, 6, C_ORA); g_rect(tx + 1, py + 10, 4, 5, WH);
  }
  say(false, 1800, 2800, "SAY CHEESE!");
  say(true, 4000, TL, "FRAME IT!");
}

// --- 41. SNEEZE: AH... AH... ACHOO! the digits jump
static void st_sneeze(void) {
  static const Key D[] = {{0, 30, P_STAND | KF_R, 0, 0}, {800, 30, P_UP | KF_R, 0, 0}, {2200, 30, P_JUMP | KF_R, 0, 0}, {2600, 30, P_STAND | KF_R, 0, 0}};
  int cxp = S.t < 2200 ? X(60) : lerp(X(60), X(92), E(2200, 2600));
  Box d = TRACK(true, D);
  Box c = put(false, S.t < 2200 ? SP_CAT_STAND : S.t < 3600 ? SP_CAT_LIE : SP_CAT_SIT, cxp, S.gy, true, 0);
  (void)c;
  for (int k = 0; k < 4; k++) fx(k, IN(2200, 3000) ? sn_at(S.tr + k * 70, 120, 2) : 0, wob(2200 + k * 60, -10), 0);
  if (DRAW && S.p->scene != SC_HOME) {  // the flower he sniffs (it stays put after the sneeze)
    int fx_ = d.x + (S.mir ? -2 : d.w + 2);
    g_rect(fx_, S.gy - 30, 2, 30, C_DGRN); g_disc(fx_, S.gy - 34, 5, C_PURP); g_disc(fx_, S.gy - 34, 2, C_YEL);
  }
  if (DRAW && IN(2200, 2700)) for (int k = 0; k < 8; k++) g_rect(d.x + d.w / 2 + (S.mir ? -1 : 1) * (10 + (int)(S.t - 2200) / 6 + k * 3), d.y + 10 + rndn(k, 20) - 10, 3, 3, WH);
  wordf(800, 1500, d.x + d.w / 2, d.y - 24, "AH...", 2, WH);
  wordf(1500, 2200, d.x + d.w / 2, d.y - 24, "AH... AH...", 2, WH);
  wordf(2200, 3200, S.W / 2, S.gy - 120, "ACHOO!", 3, C_YEL);
  say(false, 3800, TL, "BLESS YOU!");
}

// --- 42. SEESAW: doggy jumps on, kitty flies to the clock
static void st_seesaw(void) {
  int x = X(50);
  int tilt = S.t < 1500 ? 10 : S.t < 1700 ? lerp(10, -10, P(1500, 1700)) : S.t < 3800 ? -10 : lerp(-10, 10, P(3800, 4000));
  if (DRAW) {
    g_rect(x - 8, S.gy - 12, 16, 12, K); g_rect(x - 6, S.gy - 10, 12, 10, C_GRY);
    g_line(x - 46, S.gy - 14 + tilt, x + 46, S.gy - 14 - tilt, K); g_line(x - 46, S.gy - 15 + tilt, x + 46, S.gy - 15 - tilt, C_BRN); g_line(x - 46, S.gy - 16 + tilt, x + 46, S.gy - 16 - tilt, K);
  }
  int reach = S.gy - S.hang - 42 - 4;
  int cl;
  if (S.t < 1700) cl = 7 - tilt / 2 + 6;
  else if (S.t < 3800) { int32_t u = P(1700, 3800); cl = 13 + a_hop(u, reach); }
  else cl = 7 - tilt / 2 + 6 + 2;
  if (cl < 7 - tilt / 2 + 6) cl = 7 - tilt / 2 + 6;
  int dl = S.t < 1500 ? a_hop(P(900, 1500), 30) + a_m16(14 - 7 + 7, P(900, 1500)) : 14 + tilt / 2;
  int dxx = S.t < 900 ? lerp(S.exl, x - 60, P(0, 900)) : lerp(x - 60, x - 36, P(900, 1500));
  put(true, S.t < 900 ? sp(true, P_RUN, true) : S.t < 1500 ? SP_DOG_JUMP : SP_DOG_STAND, dxx, S.gy, false, S.t < 900 ? 0 : dl);
  put(false, S.t >= 1700 && S.t < 3800 ? SP_CAT_JUMP : SP_CAT_STAND, x + 36, S.gy, false, cl);
  int top_t = 1700 + 1050;
  for (int k = 0; k < 4; k++) fx(k, 0, wob(top_t, k == 2 || k == 1 ? -6 : -2), 0);
  wordf(top_t, top_t + 700, x + 36, S.hang + 6, "BONK!", 2, C_YEL);
  say(false, 1800, 2700, "WAAAH!");
  says(true, 4300, TL);
}

// --- 43. PANCAKE flips so high it sticks to a digit
static void st_pancake(void) {
  static const Key D[] = {{0, 35, P_STAND | KF_R, 0, 0}, {600, 35, P_UP | KF_R, 0, 0}, {3600, 35, P_UP | KF_R, 0, 0}, {4200, 35, P_STAND | KF_R, 0, 0}};
  static const Key C[] = {{0, 80, P_STAND | KF_L, 0, 0}, {2600, 80, P_WAVE | KF_L, 0, 0}, {3800, 80, P_SIT | KF_L, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  int i = pick_digit();
  int px = d.x + (S.mir ? -4 : d.w + 4), py = d.y + 4;
  if (DRAW) {  // the frying pan, 2x: light steel with a shine, the handle towards doggy's paw
    Z(px, py + 2); g_rect(-7, -1, 14, 4, K); g_rect(S.mir ? 6 : -13, 0, 7, 2, K); g_rect(-6, 0, 12, 2, C_GRY); g_rect(-5, 0, 6, 1, WH); ZE();
  }
  int x = px, y = py - 3;
  if (IN(700, 1700)) { int32_t u = P(700, 1700); x = lerp(px, DX(i), u); y = lerp(py - 3, DBOT() - 10, a_ease(u)); }
  else if (IN(1700, 3200)) { x = DX(i); y = DBOT() - 10 + a_m16(4, P(1700, 3200)); }
  else if (IN(3200, 3800)) { int32_t u = P(3200, 3800); x = DX(i); y = lerp(DBOT() - 6, py - 3, a_m16(u, u)); x = lerp(DX(i), px, u); }
  if (DRAW) {  // the pancake, 2x: golden with a lighter middle and a pat of butter; edge-on while it spins
    Z(x, y);
    if (!IN(700, 1700) || ((S.tr / 120) & 1)) { g_rect(-6, -2, 12, 4, K); g_rect(-5, -1, 10, 2, HX(0xFFAA00)); g_rect(-3, -1, 5, 1, HX(0xFFFF55)); g_rect(-1, -3, 3, 2, K); g_px(0, -2, C_YEL); }
    else { g_rect(-2, -5, 4, 10, K); g_rect(-1, -4, 2, 8, HX(0xFFAA00)); }
    ZE();
  }
  fx(i, 0, IN(1700, 3200) ? 2 : wob(3200, -4), 0);
  wordf(1700, 2600, DX(i), DBOT() + 12, "STUCK!", 2, C_YEL);
  say(false, 2600, 3600, "BREAKFAST IS UP THERE?");
  say(true, 4000, TL, "PERFECT FLIP!");
}

// --- 44. PILLOW FIGHT: feathers everywhere
static void st_pillow(void) {
  static const Key D[] = {{0, 30, P_UP | KF_R, 0, 0}, {800, 38, P_STAND | KF_R, 0, 0}, {1600, 30, P_UP | KF_R, 0, 0}, {2400, 42, P_STAND | KF_R, 0, 0}, {3200, 30, P_JUMP, 0, 18}, {3600, 30, P_DANCE, 0, 0}};
  static const Key C[] = {{0, 70, P_STAND | KF_L, 0, 0}, {800, 62, P_UP | KF_L, 0, 0}, {1600, 70, P_STAND | KF_L, 0, 0}, {2400, 58, P_UP | KF_L, 0, 0}, {3200, 70, P_JUMP, 0, 18}, {3600, 70, P_DANCE, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  if (DRAW) {
    int sw = ((S.t / 400) & 1);
    int dpx = d.x + (S.mir ? -6 : d.w + 2) + (sw ? 6 : 0), cpx = c.x - 8 - (sw ? 0 : 6);
    if (S.mir) cpx = c.x + c.w + 8;
    g_rect(dpx - 8, d.y - 4, 16, 12, K); g_rect(dpx - 7, d.y - 3, 14, 10, WH); g_rect(dpx - 7, d.y + 2, 14, 2, C_BLUE);
    g_rect(cpx - 8, c.y - 4, 16, 12, K); g_rect(cpx - 7, c.y - 3, 14, 10, WH); g_rect(cpx - 7, c.y + 2, 14, 2, C_RED);
    for (int k = 0; k < 10; k++) {
      int32_t ph = (S.tr + k * 330) % 3300;
      int fx_ = S.W / 2 + rndn(k * 9, 120) - 60 + sn_at(ph + k * 50, 1000, 8), fy = S.gy - 110 + (int)ph / 30;
      if (fy < S.gy) g_rect(fx_, fy, 3, 2, WH);
    }
  }
  wordf(800, 1400, S.W / 2, S.gy - 115, "FWUMP!", 2, WH);
  wordf(2400, 3000, S.W / 2, S.gy - 115, "POOF!", 2, WH);
  says(true, 3800, TL);
}

// --- 45. MORNING COFFEE: steam rises and makes a heart
static void st_coffee(void) {
  static const Key D[] = {{0, 30, P_UP | KF_R, 0, 0}};
  static const Key C[] = {{0, 75, P_LIE, 0, 0}, {1500, 75, P_SIT | KF_L, 0, 0}, {2600, 75, P_UP | KF_L, 0, 0}, {3200, 75, P_WAVE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  int mx = d.x + (S.mir ? -6 : d.w + 6), my = d.y + 6;
  if (DRAW) {
    Z(mx, my);
    // a white mug with a red band and black coffee, the handle towards doggy's paw
    g_rect(-4, -5, 9, 11, K); g_rect(-3, -4, 7, 9, WH); g_rect(-3, -4, 7, 2, C_DBRN); g_rect(-3, 1, 7, 2, C_RED);
    g_rect(S.mir ? 5 : -7, -2, 3, 5, K); g_px(S.mir ? 6 : -6, 0, WH);
    ZE();
    for (int k = 0; k < 3; k++) { int32_t ph = (S.tr + k * 400) % 1200; g_rect(mx - 4 + k * 4 + sn_at(ph, 600, 2), my - 16 - (int)ph / 40, 2, 4, WH); }
    if (S.t >= 1800) p_heart(mx, my - 40 - a_m16(30, P(1800, 4000)), C_RED);
  }
  wordf(400, 1500, S.W * 3 / 4, S.gy - 90, "YAWN...", 2, WH);
  say(true, 2600, 4000, "COFFEE FIRST.");
  says(false, 4200, TL);
}

// --- 46. BATTERY low: they plug a long cable into the clock
static void st_battery(void) {
  int px = S.g.x + S.g.w - 10;
  static const Key D[] = {{0, -100, P_WALK, 0, 0}, {2000, 60, P_WALK, 0, 0}, {2200, 60, P_UP, 0, 0}};
  static const Key C[] = {{0, -100, P_WALK, 0, 0}, {700, -100, P_WALK, 0, 0}, {2400, 30, P_WALK, 0, 0}, {2600, 30, P_WAVE, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  int hx = d.x + (S.mir ? 4 : d.w - 4), hy = d.y;
  int plug_y = S.t < 2200 ? hy - 6 : lerp(hy - 6, S.hang + 2, P(2200, 3000));
  int plug_x = S.t < 2200 ? hx : lerp(hx, px, P(2200, 3000));
  if (DRAW) {
    p_rope(S.mir ? S.exr : S.exl, S.gy - 4, c.x + c.w / 2, c.y + 20, 6, K);  // the cable trails back the way they came
    p_rope(c.x + c.w / 2, c.y + 20, plug_x, plug_y + 6, 10, K);
    g_rect(plug_x - 5, plug_y - 4, 10, 10, K); g_rect(plug_x - 4, plug_y - 3, 8, 8, C_GRY); g_rect(plug_x - 3, plug_y - 9, 2, 5, K); g_rect(plug_x + 2, plug_y - 9, 2, 5, K);
  }
  int lvl = S.t < 3000 ? 0 : (int)(S.t - 3000) / 400;
  for (int k = 0; k < 4; k++) fx(k, 0, 0, k < lvl ? C_GRN : 0);
  wordf(3000, TL, S.W / 2, S.gy - 120, "CHARGING...", 2, C_GRN);
  say(false, 1000, 2400, "FEED THE WATCH!");
  say(true, 4700, TL, "MMM, ELECTRONS.");
}

// --- 47. TIN-CAN TELEPHONE (the phone is gone)
static void st_tincan(void) {
  static const Key D[] = {{0, 10, P_UP | KF_R, 0, 0}, {3000, 10, P_STAND | KF_R, 0, 0}, {3600, 10, P_UP | KF_R, 0, 0}};
  static const Key C[] = {{0, 90, P_STAND | KF_L, 0, 0}, {800, 90, P_UP | KF_L, 0, 0}, {3000, 90, P_UP | KF_L, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  int ax = d.x + (S.mir ? 0 : d.w), ay = d.y + 6, bx = c.x + (S.mir ? c.w : 0), by = c.y + 6;
  if (DRAW) {
    int vib = IN(800, 3000) ? (int)((S.tr / 80) & 1) * 2 : 0;
    p_rope(ax, ay, bx, by, 10 + vib, C_BRN);
    for (int k = 0; k < 2; k++) {  // the tin cans, 2x: steel with a shine and a rim
      Z(k ? bx : ax, k ? by : ay); g_rect(-3, -4, 7, 9, K); g_rect(-2, -3, 5, 7, C_GRY); g_rect(-1, -3, 1, 7, WH); g_rect(-2, -1, 5, 1, C_DGRY); ZE();
    }
  }
  say(false, 800, 2600, "HELLO? PHONE?");
  say(true, 2800, 4400, "NO SIGNAL HERE.");
  say(false, 4500, TL, "MEOW? MEOW!");
}

// --- 48. VICTORY LAP (a big step day) / 49. JOGGING (a lazy day)
static void st_victory(void) {
  static const Key D[] = {{0, -100, P_RUN, 0, 0}, {1600, 120, P_RUN, 0, 0}, {1900, 120, P_RUN, 0, 0}, {3400, 45, P_RUN, 0, 0}, {3600, 45, P_UP, 0, 20}, {4000, 45, P_WAVE, 0, 0}};
  static const Key C[] = {{0, 70, P_WAVE, 0, 0}, {3500, 70, P_DANCE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  if (DRAW && S.d.on) {  // the medal
    int mx = d.x + d.w / 2, my = d.y + 30;
    g_line(mx - 6, d.y + 18, mx, my, C_BLUE); g_line(mx + 6, d.y + 18, mx, my, C_RED);
    g_disc(mx, my + 4, 5, K); g_disc(mx, my + 4, 4, C_YEL);
  }
  if (DRAW && S.t > 3500) for (int k = 0; k < 12; k++) { int32_t ph = (S.tr + k * 250) % 3000; g_rect(rndn(k * 13, S.W), S.top + (int)ph / 20, 3, 3, k % 3 == 0 ? C_RED : k % 3 == 1 ? C_BLUE : C_YEL); }
  static char buf[24];
  snprintf(buf, sizeof buf, "%d%% OF USUAL!", a_clamp(S.w->steps_pct, 0, 999));
  say(false, 3700, TL, buf);
}

static void st_jog(void) {
  int jog = a_abs(sn(400, 6));
  int x = lerp(X(10), X(90), P(0, 2600));
  if (S.t >= 2600) x = lerp(X(90), X(24), P(2600, 4200));  // stops beside kitty, not on top of her
  put(true, sp(true, P_RUN, true), x, S.gy, S.t >= 2600 ? !S.mir : S.mir, jog);
  static const Key C[] = {{0, 50, P_STAND, 0, 0}, {1000, 50, P_UP, 0, 0}};
  Box c = TRACK(false, C);
  if (DRAW) {  // a stopwatch
    int sx = c.x + c.w / 2, sy = c.y - 12;
    g_disc(sx, sy, 7, K); g_disc(sx, sy, 6, WH); g_rect(sx - 1, sy - 10, 3, 3, K);
    int32_t a = (int32_t)((S.tr * 65536 / 1000) & 0xFFFF);
    g_line(sx, sy, sx + a_m16(5, isin(a)), sy - a_m16(5, icos(a)), C_RED);
  }
  say(false, 2600, 4200, "ONE MORE LAP!");
  say(true, 4300, TL, "UFF... OK!");
}

static void st_sleepwalk(void) {
  int b1 = bedx(0), b2 = bedx(1);
  if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
  sleeper(false, b2, S.gy - 8, C_PURP);
  // he sleepwalks out of the room (away from kitty's bed, so he never walks over her) and back in
  int x = S.t < 400 ? b1 : S.t < 2400 ? lerp(b1, S.exl, P(400, 2400)) : S.t < 3200 ? S.exl : lerp(S.exl, b1, P(3200, 5400));
  if (S.t < 400 || S.t >= 5400) sleeper(true, b1, S.gy - 8, C_BLUE);
  else { if (DRAW) p_sleep_emptybed(true, b1, S.gy - 8, C_BLUE); put(true, blink(400) ? SP_DOG_ARMUP : SP_DOG_STAND, x, S.gy, S.t < 2800, 0); }
  if (FRONT && S.d.on && x > S.exl + 24) zzz(S.d.b.x + S.d.b.w / 2, S.d.b.y);
  say(false, 2600, 4800, "WRONG WAY, DOGGY.");
}

// --- 51. MIDNIGHT SNACK
static void st_snack(void) {
  int b1 = bedx(0), b2 = bedx(1);
  if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
  sleeper(true, b1, S.gy - 8, C_BLUE);
  int ex = S.exr;
  int x = S.t < 300 ? b2 : S.t < 1900 ? lerp(b2, ex, P(300, 1900)) : S.t < 2800 ? ex : lerp(ex, b2, P(2800, 4400));
  if (S.t < 300 || S.t >= 4400) { sleeper(false, b2, S.gy - 8, C_PURP); }
  else { if (DRAW) p_sleep_emptybed(false, b2, S.gy - 8, C_PURP); put(false, blink(320) ? SP_CAT_WALK : SP_CAT_STAND, x, S.gy, S.t >= 2800, 0); }
  if (DRAW && S.t >= 2800 && S.t < 4400) p_snack_fish(S.c.b.x + (S.c.flip ? 4 : S.c.b.w - 4), S.c.b.y + 16, S.c.flip);
  if (FRONT && !(S.t >= 300 && S.t < 4400)) zzz(b2, S.gy - 40);
  if (FRONT && S.t < 3400) zzz(b1, S.gy - 40);
  say(true, 3400, 4600, "SNACK...? ZZZ");
  say(false, 4600, TL, "SHH. IT'S A SECRET.");
}

// --- 52. SNORE BUBBLE floats up and pops on the clock
static void st_snore(void) {
  int b1 = bedx(0), b2 = bedx(1);
  if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
  sleeper(true, b1, S.gy - 8, C_BLUE); sleeper(false, b2, S.gy - 8, C_PURP);
  int i = pick_digit();
  Box d = S.d.b;
  int nx = d.x + 6, ny = d.y + 20;  // his nose: he sleeps with his head on the left
  if (S.t < 3800) {
    int32_t u = P(0, 1600);
    int r = 3 + a_m16(9, u) + (S.t < 1600 ? sn(800, 1) : 0);
    int32_t v = P(1600, 3800);
    int bx = lerp(nx, DX(i), v) + sn(1200, 6), by = lerp(ny - r, DBOT() + r + 2, a_ease(v));
    if (DRAW) for (int a = 0; a < 56; a++) { int32_t an = a * 1170; g_rect(bx + a_m16(r * 2 - 2, icos(an)), by + a_m16(r * 2 - 2, isin(an)), 2, 2, a > 30 && a < 41 ? WH : C_SKY); }
  }
  fx(i, 0, wob(3800, -5), 0);
  wordf(3800, 4500, DX(i), S.hang + 4, "POP!", 2, WH);
  if (FRONT) zzz(b2, S.gy - 40);
  say(false, 4600, TL, "HE SNORES IN 4/4.");
}

// --- 53. PEEK from under the blanket
static void st_peek(void) {
  int b1 = bedx(0), b2 = bedx(1);
  if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
  sleeper(true, b1, S.gy - 8, C_BLUE);
  bool up = IN(1200, 4800);
  if (up) sitter(false, IN(2000, 3600) ? SP_CAT_ARMUP : SP_CAT_SIT, b2, S.gy, C_PURP);
  else sleeper(false, b2, S.gy - 8, C_PURP);
  if (FRONT) zzz(b1 + 10, S.gy - 44);
  say(false, 1800, 4600, S.line);
}

// --- 54. SHOOTING STAR: make a wish
static void st_star(void) {
  // indoors the star crosses the window pane (scenes.c home_window: X(44), G - 108, 36 px), not the wallpaper
  bool in = S.p->scene == SC_HOME;
  int wx = (S.rnd ? 30 : 0) + 46, sp_ = in ? 3 : 6;
  int sx = in ? lerp(S.mir ? wx + 4 : wx + 20, S.mir ? wx + 20 : wx + 4, P(600, 2000)) : lerp(S.mir ? -10 : S.W + 10, S.mir ? S.W + 10 : -10, P(600, 2000));
  int sy = in ? S.gy - 102 + a_m16(16, P(600, 2000)) : S.top + 10 + a_m16(40, P(600, 2000));
  if (DRAW && IN(600, 2000)) { for (int k = 1; k < (in ? 4 : 6); k++) g_rect(sx + (S.mir ? -k * sp_ : k * sp_), sy - k * 2, 4 - in * 2, 2, k < 3 ? C_YEL : WH); p_star(sx, sy, WH, in ? 2 : 4); }
  bool night_home = S.p->act == ACT_SLEEP;
  if (night_home) {
    int b1 = bedx(0), b2 = bedx(1);
    if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
    if (S.t < 1400) { sleeper(true, b1, S.gy - 8, C_BLUE); sleeper(false, b2, S.gy - 8, C_PURP); }
    else { sitter(true, IN(1400, 3500) ? SP_DOG_ARMUP : SP_DOG_SIT, b1, S.gy, C_BLUE); sitter(false, IN(1400, 3500) ? SP_CAT_ARMUP : SP_CAT_SIT, b2, S.gy, C_PURP); }
  } else {
    static const Key D[] = {{0, 35, P_SIT, 0, 0}, {1400, 35, P_UP, 0, 0}, {3500, 35, P_SIT, 0, 0}};
    static const Key C[] = {{0, 65, P_SIT, 0, 0}, {1400, 65, P_UP, 0, 0}, {3500, 65, P_SIT, 0, 0}};
    TRACK(true, D); TRACK(false, C);
  }
  say(false, 1600, 3400, "MAKE A WISH!");
  say(true, 3600, TL, "I WISHED FOR SAUSAGES.");
}

// --- 55. SLEEPY CLOCK: the colon nods off
static void st_sleepyclock(void) {
  int b1 = bedx(0), b2 = bedx(1);
  bool home = S.p->act == ACT_SLEEP;
  if (home) {
    if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
    sleeper(true, b1, S.gy - 8, C_BLUE); sleeper(false, b2, S.gy - 8, C_PURP);
  } else { dog(P_SIT, X(35), false, 0); cat(P_SIT, X(65), true, 0); }
  int nod = S.t < 3000 ? a_m16(6, P(0, 3000)) : (S.t < 3300 ? -4 : 0);
  for (int k = 0; k < 4; k++) fx(k, 0, k < 2 ? nod / 2 : nod, 0);
  fx(4, 0, nod, IN(1500, 3000) ? HX(0x000055) : 0);
  if (FRONT) zzz(S.g.x + S.g.w - 10, S.hang + 62);  // the Z's drift up to the clock, not over the date
  wordf(3000, 3600, S.W / 2, S.top + 8, "!", 3, C_YEL);
  say(false, 3800, TL, "EVEN THE CLOCK NAPS.");
}

// --- 56. FIREFLIES draw a heart
static void st_firefly(void) {
  static const Key D[] = {{0, 30, P_SIT, 0, 0}, {2200, 30, P_UP, 0, 0}};
  static const Key C[] = {{0, 70, P_SIT, 0, 0}, {2400, 70, P_UP, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  static const int8_t HP[10][2] = {{0, -6}, {-6, -12}, {-12, -8}, {-12, 0}, {-6, 8}, {0, 14}, {6, 8}, {12, 0}, {12, -8}, {6, -12}};
  int hx = S.W / 2, hy = S.gy - 96;  // a compact heart (2 px per unit) so the glows join into one outline
  if (DRAW) for (int k = 0; k < 10; k++) {
    int rx = rndn(k * 17, S.W - 40) + 20, ry = S.gy - 40 - rndn(k * 5, 80);
    int32_t u = E(1000 + k * 60, 3000 + k * 60);
    int x = lerp(rx + sn_at(S.tr + k * 300, 1700, 10), hx + HP[k][0] * 2, u), y = lerp(ry + sn_at(S.tr + k * 200, 1300, 8), hy + HP[k][1] * 2, u);
    bool on = ((S.tr / 200 + k) % 5) != 0 || u >= 65536;
    if (on) { g_rect(x - 3, y - 3, 8, 8, HX(0x555500)); g_rect(x - 1, y - 1, 4, 4, C_YEL); g_px(x, y, WH); }
  }
  say(false, 4400, TL, S.line);  // after the heart has been seen
}

// --- 56b. DREAM: doggy dreams (a thought bubble), his paws twitch
static void st_dream(void) {
  int b1 = bedx(0), b2 = bedx(1);
  if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
  sleeper(true, b1 + (IN(1500, 4000) && blink(140) ? 1 : 0), S.gy - 8, C_BLUE);
  sleeper(false, b2, S.gy - 8, C_PURP);
  Box d = S.d.b;
  int hx = d.x + 10, hy = d.y + 18;
  int cx = a_clamp(hx + 30, S.L, S.R), cy = S.top + 34;
  if (DRAW && IN(600, 3700)) {  // the dream fades as he starts to mumble, so the bubble never covers it
    int grow = S.t < 3400 ? a_m16(18, E(600, 1400)) : a_m16(18, 65536 - P(3400, 3700));
    g_disc(hx + 6, hy - 8, 3, WH); g_disc(hx + 14, hy - 20, 5, WH);
    if (grow > 4) { g_disc(cx, cy, grow + 2, K); g_disc(cx - 14, cy + 4, grow * 2 / 3 + 2, K); g_disc(cx + 14, cy + 4, grow * 2 / 3 + 2, K);
      g_disc(cx, cy, grow, WH); g_disc(cx - 14, cy + 4, grow * 2 / 3, WH); g_disc(cx + 14, cy + 4, grow * 2 / 3, WH); }
    if (IN(1400, 3450)) {
      Z(cx, cy + 2);
      p_dream(S.v & 3);
      ZE();
    }
  }
  if (FRONT) zzz(b2, S.gy - 40);
  static const char *const DR[4] = {"MMM... SAUSAGE...", "BONE... BIG BONE...", "BALL! BALL! ZZZ", "CAKE... MORE CAKE..."};
  say(true, 3800, TL, DR[S.v & 3]);
}

// --- 56c. BLANKET THIEF: kitty steals the duvet, doggy shivers, she gives it back
static void st_blanket(void) {
  int b1 = bedx(0), b2 = bedx(1);
  if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
  // the doggy's blue duvet: on him until 600, flying 600-1200, on kitty 1200-4200, flying back 4200-4800
  bool stolen = IN(1200, 4200), away = IN(600, 4800);
  if (away) put(true, SP_DOG_LIE, b1 + (stolen && blink(90) ? 1 : 0), S.gy - 14, true, 0);  // bare, shivering
  else sleeper(true, b1, S.gy - 8, C_BLUE);
  if (stolen) {
    sitter(false, SP_CAT_SIT, b2, S.gy, C_PURP);
    if (DRAW) blanket(S.c.b.x - 12, S.c.b.x + S.c.b.w + 12, S.c.b.y + S.c.b.h - 26, S.c.b.y + S.c.b.h - 12, C_BLUE);
  } else if (S.t < 1200) sitter(false, IN(600, 1200) ? SP_CAT_ARMUP : SP_CAT_SIT, b2, S.gy, C_PURP);
  else sleeper(false, b2, S.gy - 8, C_PURP);
  if (DRAW && IN(600, 1200)) { int32_t u = P(600, 1200); int x = lerp(b1, b2, u), y = S.gy - 30 - a_hop(u, 30); blanket(x - 20, x + 20, y, y + 12, C_BLUE); }
  if (DRAW && IN(4200, 4800)) { int32_t u = P(4200, 4800); int x = lerp(b2, b1, u), y = S.gy - 30 - a_hop(u, 30); blanket(x - 20, x + 20, y, y + 12, C_BLUE); }
  wordf(1500, 3800, b1, S.gy - 70, blink(300) ? "BRRR!" : "BRR...", 2, C_SKY);
  say(false, 2200, 3800, "MINE NOW.");
  say(false, 4600, TL, "FINE. SHARING.");
}

// --- 56d. HOWL at the moon: AWOOO! kitty throws a pillow
static void st_howl(void) {
  int b1 = bedx(0), b2 = bedx(1);
  if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
  if (S.t < 600 || S.t >= 3300) sleeper(true, b1, S.gy - 8, C_BLUE);
  else sitter(true, SP_DOG_ARMUP, b1, S.gy, C_BLUE);
  if (S.t >= 1800 && S.t < 3600) sitter(false, IN(2400, 2800) ? SP_CAT_ARMUP : SP_CAT_SIT, b2, S.gy, C_PURP);
  else sleeper(false, b2, S.gy - 8, C_PURP);
  if (DRAW && IN(2600, 3200)) {  // the pillow
    int32_t u = P(2600, 3200);
    int x = lerp(b2, b1, u), y = S.gy - 50 - a_hop(u, 30);  // a plump pillow: outline, corner tufts, a crease
    g_rect(x - 12, y - 7, 24, 14, K); g_rect(x - 11, y - 6, 22, 12, WH); g_rect(x - 11, y + 3, 22, 3, C_GRY);
    for (int k = 0; k < 4; k++) { int tx = k & 1 ? x + 10 : x - 14, ty = k & 2 ? y + 5 : y - 9; g_rect(tx, ty, 4, 4, K); g_rect(tx + 1, ty + 1, 2, 2, WH); }
    g_rect(x - 5, y - 1, 10, 1, C_GRY);
  }
  if (FRONT && IN(700, 2800)) for (int k = 0; k < 3; k++) { int32_t ph = (S.tr + k * 500) % 1500; p_note(b1 + 20 + (int)ph / 30, S.gy - 70 - (int)ph / 25, WH); }
  wordf(700, 2600, b1 + 20, S.gy - 120, "AWOOOO!", 2, WH);
  wordf(3200, 3700, b1, S.gy - 70, "FLUMP!", 2, WH);
  say(false, 3800, TL, "SHH! THE NEIGHBOURS!");
}

// --- holidays
// 57. CHRISTMAS: a star on top of the clock, the digits light up like a tree
static void st_xmas(void) {
  static const Key D[] = {{0, 20, P_STAND | KF_R, 0, 0}, {800, 20, P_UP | KF_R, 0, 0}, {1600, 20, P_WAVE, 0, 0}};
  static const Key C[] = {{0, 80, P_STAND | KF_L, 0, 0}, {2200, 80, P_DANCE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  int tx = S.g.x + S.g.w / 2, ty = S.g.y + 2;
  int x = tx, y = ty;
  if (S.t < 1600) { int32_t u = P(800, 1600); x = lerp(d.x + d.w, tx, u); y = bez(d.y, S.top - 20, ty, u); if (S.t < 800) { x = d.x + d.w; y = d.y; } }
  if (DRAW) {
    Z(x, y);
    g_rect(-1, -6, 3, 13, K); g_rect(-6, -1, 13, 3, K); g_rect(-3, -3, 7, 7, K);
    g_rect(0, -5, 1, 11, C_YEL); g_rect(-5, 0, 11, 1, C_YEL); g_rect(-2, -2, 5, 5, C_YEL);
    ZE();
    if (S.t >= 1600) sparkle(tx, ty, 4, 14, WH);
  }
  static const uint8_t LC[4] = {HX(0xFF0000), HX(0x00AA00), HX(0x0055FF), HX(0xFFAA00)};
  for (int k = 0; k < 4; k++) fx(k, 0, 0, S.t >= 1600 ? LC[(k + S.tr / 400) & 3] : 0);
  say(false, 2400, TL, S.line);
}

// 58. HALLOWEEN: a ghost (doggy under a sheet) says BOO
static void st_ghost(void) {
  int s = S.mir ? -1 : 1;  // mirrored: the ghost comes from the other side and backs off away from kitty
  int gx = S.t < 2200 ? lerp(S.mir ? S.exr : S.exl, X(45), P(0, 2200)) : X(45) - s * (S.t > 3000 ? a_m16(30, P(3000, 3600)) : 0);
  int gl = 6 + sn(900, 4);
  if (S.t < 4000) {
    Box d = put(true, SP_DOG_STAND, gx, S.gy, S.mir, gl);
    if (DRAW) {
      g_disc(d.x + d.w / 2, d.y + 16, 22, K); g_disc(d.x + d.w / 2, d.y + 16, 21, WH);
      g_rect(d.x - 3, d.y + 16, d.w + 6, 34, K); g_rect(d.x - 2, d.y + 16, d.w + 4, 32, WH);
      for (int k = 0; k < 5; k++) g_rect(d.x - 2 + k * (d.w + 4) / 5, d.y + 46 + ((k + S.tr / 200) & 1) * 2, 4, 4, 0 ? K : WH);
      g_rect(d.x + 10, d.y + 10, 5, 7, K); g_rect(d.x + 22, d.y + 10, 5, 7, K); g_rect(d.x + 14, d.y + 24, 8, 6, K);
    }
  } else {  // the sheet comes off and stays on the ground where the ghost stood
    if (DRAW) { g_rect(gx - 15, S.gy - 9, 30, 9, K); g_rect(gx - 14, S.gy - 8, 28, 8, WH); g_rect(gx - 6, S.gy - 6, 3, 2, K); g_rect(gx + 3, S.gy - 6, 3, 2, K); }
    put(true, sp(true, P_WAVE, false), gx - 26 * s, S.gy, S.mir, 0);
  }
  int cl = IN(2200, 2800) ? a_hop(P(2200, 2800), 50) : 0;
  Box c = put(false, IN(2200, 2800) ? SP_CAT_JUMP : (S.t > 4000 ? sp(false, P_DANCE, false) : SP_CAT_STAND), X(75), S.gy, true, cl);
  if (DRAW && S.p->act != ACT_HALLOWEEN) {  // a pumpkin (the Halloween act already has its own two)
    int px = X(95), py = S.gy - 10;
    g_disc(px, py, 10, K); g_disc(px, py, 9, C_ORA); g_rect(px - 1, py - 13, 3, 4, C_DGRN);
    g_rect(px - 5, py - 3, 3, 3, K); g_rect(px + 3, py - 3, 3, 3, K); g_rect(px - 4, py + 3, 9, 2, K);
  }
  (void)c;
  wordf(2000, 2800, gx, S.gy - 110, "BOO!", 3, WH);
  say(false, 4100, TL, S.line);
}

// 59. VALENTINE: hearts rise; one settles on the colon, which turns into a beating heart
static void st_valentine(void) {
  static const Key D[] = {{0, 35, P_STAND | KF_R, 0, 0}, {1000, 42, P_UP | KF_R, 0, 0}};
  static const Key C[] = {{0, 65, P_STAND | KF_L, 0, 0}, {1000, 58, P_UP | KF_L, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  int cx = X(50), cy = S.gy - 60;
  if (DRAW) for (int k = 0; k < 4; k++) { int32_t ph = (S.tr + k * 600) % 2400; int y = cy - (int)ph / 20; if (y > S.top + 6) p_heart(cx + sn_at(ph + k * 300, 1200, 14), y, k & 1 ? C_RED : C_PINK); }
  if (DRAW && IN(1200, 3600)) { int32_t u = E(1200, 3600); p_heart(lerp(cx, DXc(4), u), lerp(cy, S.g.dig_y + S.g.dig_h / 2, u), C_RED); }
  bool beat = S.t >= 3600 && ((S.tr / 300) & 1);
  fx(4, 0, beat ? -1 : 0, S.t >= 3600 ? (beat ? C_PINK : C_RED) : 0);
  say(true, 3800, TL, S.line);
}

// 60. FIREWORKS: a rocket from the stage bursts right above the clock; the digits flash
static void st_rocket(void) {
  int lx = X(50);
  static const Key D[] = {{0, 25, P_STAND | KF_R, 0, 0}, {600, 35, P_UP | KF_R, 0, 0}, {1100, 25, P_RUN, 0, 0}, {1400, 20, P_SIT | KF_R, 0, 0}, {2800, 20, P_DANCE, 0, 0}};
  static const Key C[] = {{0, 80, P_SIT | KF_L, 0, 0}, {2600, 80, P_DANCE, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  int ty = S.g.y + S.g.h + 6;
  int ry = S.t < 1500 ? S.gy - 12 : lerp(S.gy - 12, ty, a_ease(P(1500, 2500)));
  if (DRAW && S.t < 2500) {
    g_rect(lx - 3, ry - 12, 6, 14, K); g_rect(lx - 2, ry - 11, 4, 12, C_RED); g_rect(lx - 1, ry - 15, 2, 3, K); g_rect(lx, ry + 2, 1, 10, C_BRN);
    if (S.t >= 1500) drops(lx, ry + 6, S.t - (S.t % 300), 5, C_YEL);
    else if (S.t > 1100) g_rect(lx - 1 + blink(80), ry + 10, 2, 2, C_YEL);
  }
  if (DRAW && S.t >= 2500 && S.t < 4600) {
    int32_t u = P(2500, 3500);
    static const uint8_t FC[3] = {HX(0xFF0000), HX(0x0055FF), HX(0xFFFF00)};
    for (int k = 0; k < 16; k++) {
      int32_t a = k * 4096;
      int r = 10 + a_m16(46, u);
      int x = lerp(lx, lx + a_m16(r, icos(a)), 65536), y = ty + a_m16(r, isin(a)) + (int)(S.t > 3500 ? (S.t - 3500) / 40 : 0);
      g_rect(x - 1, y - 1, 4, 4, FC[k % 3]);
    }
  }
  static const uint8_t DC[3] = {HX(0xFF0000), HX(0x0055FF), HX(0x00AA00)};
  for (int k = 0; k < 4; k++) fx(k, 0, 0, S.t >= 2500 && S.t < 4600 ? DC[(k + S.tr / 200) % 3] : 0);
  wordf(2500, 3300, S.W / 2, S.gy - 80, "BOOM!", 3, C_YEL);
  say(false, 4000, TL, S.line);
}

static void st_flag(void) {
  static const Key D[] = {{0, -100, P_WALK, 0, 0}, {3600, 60, P_WALK, 0, 0}, {3900, 60, P_UP, 0, 0}};
  static const Key C[] = {{0, -100, P_WALK, 0, 0}, {600, -100, P_WALK, 0, 0}, {3800, 30, P_WALK, 0, 0}, {4000, 30, P_DANCE, 0, 0}};
  Box d = TRACK(true, D);
  TRACK(false, C);
  if (DRAW && S.d.on) p_flag(d.x + d.w - 2, d.y - 30);
  if (DRAW && S.t > 3900) sparkle(S.W / 2, S.gy - 120, 6, 50, C_YEL);
  say(false, 4100, TL, S.line);
}

// 62. EASTER: eggs pop out of the grass, kitty collects them in a basket
static void st_easter(void) {
  static const uint8_t EC[5] = {HX(0xFF0000), HX(0x0055FF), HX(0xFFAA00), HX(0x5500FF), HX(0x00AA00)};
  static const Key C[] = {{0, 0, P_WALK, 0, 0}, {4000, 100, P_WALK, 0, 0}, {4300, 100, P_UP | KF_L, 0, 0}};
  // the Easter act already has a big basket of eggs mid-stage: then kitty collects into that one (no second
  // basket) and doggy sits aside, off it
  bool act = S.p->act == ACT_EASTER;
  Key D[] = {{0, (int8_t)(act ? 24 : 50), P_SIT, 0, 0}, {800, (int8_t)(act ? 24 : 50), P_WAVE, 0, 0}};
  Box c = TRACK(false, C);
  TRACK(true, D);
  int got = 0;
  for (int k = 0; k < 5; k++) {
    int ex = X(10 + k * 20);
    bool taken = S.mir ? c.x + c.w / 2 < ex : c.x + c.w / 2 > ex;
    if (taken) { got++; continue; }
    int pop = a_m16(10, P(200 + k * 200, 600 + k * 200));
    if (DRAW && pop > 0) { g_disc(ex, S.gy - pop, 6, K); g_disc(ex, S.gy - pop, 5, EC[k]); g_rect(ex - 5, S.gy - pop, 11, 2, WH); }
  }
  if (DRAW && !act) {
    int bx = c.x + c.w / 2 + (S.mir ? -14 : 14), by = c.y + 26;
    g_rect(bx - 9, by, 18, 10, K); g_rect(bx - 8, by + 1, 16, 8, C_BRN);
    g_line(bx - 8, by, bx, by - 10, K); g_line(bx + 8, by, bx, by - 10, K);
    for (int k = 0; k < got; k++) g_disc(bx - 6 + k * 3, by - 1, 2, EC[k]);
  }
  static char buf[20];
  snprintf(buf, sizeof buf, "%d EGGS!", got);
  say(false, 4300, TL, buf);
}

// --- 63. CLOCK SWAP: two digits swap places, the pair puts them back
static void st_swap(void) {
  int m = S.w->minute_of_day, dg[4] = {m / 600, m / 60 % 10, m % 60 / 10, m % 10};
  int a = 2, b = 3;  // two neighbours that differ, so the swap shows
  if (dg[2] == dg[3]) { a = 1; b = dg[1] != dg[2] ? 2 : (dg[1] != dg[3] ? 3 : 2); if (dg[1] == dg[3] && dg[0] != dg[1]) { a = 0; b = 1; } }
  int dx = DX(b) - DX(a);
  int32_t u = S.t < 2600 ? E(800, 2600) : 65536 - E(3600, 4800);
  int lift = a_hop(u, 14);
  fx(a, a_m16(dx, u), -lift, 0);
  fx(b, -a_m16(dx, u), lift / 2, 0);
  static const Key D[] = {{0, 30, P_STAND, 0, 0}, {2600, 30, P_UP, 0, 0}, {3600, 30, P_JUMP, 0, 20}, {4000, 30, P_UP, 0, 0}, {4800, 30, P_WAVE, 0, 0}};
  static const Key C[] = {{0, 70, P_STAND, 0, 0}, {2600, 70, P_UP, 0, 0}, {3700, 70, P_JUMP, 0, 20}, {4100, 70, P_UP, 0, 0}, {4800, 70, P_DANCE, 0, 0}};
  TRACK(true, D); TRACK(false, C);
  wordf(2600, 3500, S.W / 2, S.gy - 110, "HEY! WRONG TIME!", 2, C_YEL);
  say(true, 4900, TL, "FIXED IT!");
}

// --- 64. COUNTING: kitty points at the digits, each one hops when counted
static void st_count(void) {
  int k = a_clamp((int)(S.t - 600) / 700, -1, 3);
  int x = k >= 0 ? DX(k) : X(-100);
  // at night in bed doggy sleeps on and kitty gets up from her own bed to count
  bool home = S.p->act == ACT_SLEEP;
  int b1 = bedx(0), b2 = bedx(1);
  int cxp = S.t < 600 ? lerp(home ? b2 : S.exl, DX(0), P(0, 600)) : DX(a_max(k, 0));
  cxp = a_clamp(cxp, S.L, S.R);
  put(false, sp(false, S.t < 3500 ? P_UP : P_WAVE, false), cxp, S.gy, false, 0);
  for (int j = 0; j < 4; j++) fx(j, 0, wob(600 + j * 700, -6), 0);
  static const Key D[] = {{0, 85, P_SIT | KF_L, 0, 0}, {3400, 85, P_UP | KF_L, 0, 0}};
  if (home) { if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); p_sleep_emptybed(false, b2, S.gy - 8, C_PURP); } sleeper(true, b1, S.gy - 8, C_BLUE); }
  else TRACK(true, D);
  static const char *const N[4] = {"ONE!", "TWO!", "THREE!", "FOUR!"};
  if (k >= 0 && S.t < 3400) wordf(600, 3400, x, S.top + 4, N[k], 2, C_YEL);
  static char buf[40];
  snprintf(buf, sizeof buf, "IT'S %d:%02d. I CHECKED.", S.w->minute_of_day / 60, S.w->minute_of_day % 60);
  say(false, 3600, TL, buf);
}

// --- night: a MOTH circles kitty's bed; she sits up and swats, it flutters off to the moonlit window
static void st_moth(void) {
  int b1 = bedx(0), b2 = bedx(1);
  if (DRAW) { bed(b1, S.gy); bed(b2, S.gy); }
  sleeper(true, b1, S.gy - 8, C_BLUE);
  bool up = IN(1000, 4600);
  if (up) sitter(false, IN(2200, 2600) || IN(3200, 3600) ? SP_CAT_ARMUP : SP_CAT_SIT, b2, S.gy, C_PURP);
  else sleeper(false, b2, S.gy - 8, C_PURP);
  int mx = b2 + sn(1300, 30), my = S.gy - 72 + sn(900, 14);
  if (S.t >= 4000) { int32_t u = P(4000, 5400); mx = lerp(mx, X(25), u); my = lerp(my, S.gy - 100, u); }
  if (DRAW && S.t < 5400) p_moth_bug(mx, my, blink(90));
  wordf(2200, 2600, b2, S.gy - 110, "SWAT!", 2, WH);
  wordf(3200, 3600, b2, S.gy - 110, "MISSED!", 2, WH);
  if (FRONT) zzz(b1 + 10, S.gy - 44);
  say(false, 4700, TL, "IT WENT TO THE MOON.");
}
