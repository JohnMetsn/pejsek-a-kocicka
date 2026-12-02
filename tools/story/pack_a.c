// Story pack A (1.1 "Tack!"): the Swedish and holiday pack, a thank-you to Victoria from Sweden.
// Same C subset as stories.c (compiled by stc.py). Props: src/c/props_a.inc.
// a_victoria must stay the FIRST story here: the core plays the pack's first NEW story on the first glance
// after the update.
// pa_obj kinds (shared shapes in props_a.inc): 0 kanelbulle, 1 semla, 2 cup, 3 crayfish, 6 semla lid; pa_shp draws a
// shape string held in the script (format in props_a.inc). Flags: scale 1-3, + 16 mirrored.
// pa_hat kinds: 0 flower crown, 1 Lucia candles, 2 star-boy cone, 3 paper party hat, 4 leprechaun hat, 5 semla lid.
//@prop pa_obj 4
//@prop pa_shp 4
//@prop pa_hat 2
//@prop pa_moose 4
//@prop pa_flag 4
//@prop pa_card 3
//@prop pa_dragon 4
//@prop pa_pole 3
//@prop pa_actx 1
#define C_PA_MINT HX(0x55FFAA)
#define C_PA_GOLD HX(0xFFAA00)

STORY(a_victoria, 0, 0, 0, NOUMB | NEW)
STORY(a_fika, X_DAY, X_HOME | X_GARDEN, X_BEDS, NEW)
STORY(a_moose, X_DAY | X_OUT, 0, X_BEACH, NEW)
STORY(a_dala, X_DAY, 0, X_BEDS, NEW)
STORY(a_aurora, X_NIGHT | X_OUT, 0, X_RAIN | X_BEDS, NOUMB | NEW)
STORY(a_midsommar, X_DAY | X_OUT, 0, X_NIGHT, CTX | NEW | HOL_MIDSOMMAR)
STORY(a_lucia, X_DAY, 0, 0, CTX | NEW | HOL_LUCIA)
STORY(a_kanelbulle, X_DAY, 0, 0, CTX | NEW | HOL_KANELBULLE)
STORY(a_kraftskiva, X_DAY, 0, 0, CTX | NEW | HOL_KRAFTSKIVA)
STORY(a_valborg, X_DAY | X_OUT, 0, 0, CTX | NEW | HOL_VALBORG)
STORY(a_seday, X_DAY, 0, 0, CTX | NEW | HOL_SE_DAY)
STORY(a_semla, X_DAY, 0, 0, CTX | NEW | HOL_SEMLA)
STORY(a_patrick, X_DAY, 0, 0, CTX | NEW | HOL_PATRICK)
STORY(a_lunar, X_DAY, 0, 0, CTX | NOUMB | NEW | HOL_LUNAR)

// --- A1. TACK, VICTORIA! A blackbird brings a letter with a Swedish stamp; kitty opens it and a big postcard
// unfolds: a red cottage, the flag, "HEJ FROM SWEDEN! - VICTORIA". Then both wave: "TACK, VICTORIA!"
static void st_a_victoria(void) {
  static const Key D[] = {{0, 20, P_STAND | KF_R, 0, 0}, {800, 20, P_UP | KF_R, 0, 0}, {2400, 20, P_STAND | KF_R, 0, 0}, {4800, 20, P_STAND | KF_R, 0, 0}, {5100, 20, P_WAVE, 0, 10}};
  static const Key C[] = {{0, 68, P_STAND | KF_L, 0, 0}, {1100, 68, P_UP | KF_L, 0, 0}, {4800, 68, P_UP | KF_L, 0, 0}, {5150, 68, P_WAVE, 0, 12}};
  TRACK(true, D);
  Box c = TRACK(false, C);
  int hx = c.x + c.w / 2, hy = c.y + 2, bx, by;
  if (S.t < 1400) { int32_t u = E(0, 1400); bx = lerp(S.mir ? -24 : S.W + 24, hx, u); by = lerp(S.top + 8, hy - 20, u) - a_hop(u, 14); }
  else { int32_t u = P(1400, 2600); bx = lerp(hx, S.mir ? S.W + 30 : -30, u); by = lerp(hy - 20, S.top - 24, u); }
  if (DRAW && S.t < 2600) p_bird(bx, by, S.t < 1400 ? !S.mir : S.mir, blink(110));
  if (DRAW && S.t < 1400) pa_shp("IK^ZBIKRQmKLRQmMMRQmQMRQmSLRQmUKRQmONRRcRKUTkSKQTeRLUQe", bx, by + 12, 2);
  if (DRAW && IN(3100, 4600)) sparkle(S.W / 2, S.top + 70, 6, 70, (S.tr / 300) & 1 ? C_YEL : WH);
  if (DRAW && S.t >= 4900) for (int k = 0; k < 4; k++) { int32_t ph = (S.tr + k * 500) % 2000; p_heart(X(44) + sn_at(ph + k * 250, 1000, 10) + k * 6 - 9, S.gy - 56 - (int)ph / 40, k & 1 ? C_RED : C_PINK); }
  if (FRONT && S.t >= 1400) {
    int32_t u = S.t < 4600 ? E(2500, 3100) : 65536 - E(4600, 4900);
    if (S.t < 2000) pa_shp("IK^ZBIKRQmKLRQmMMRQmQMRQmSLRQmUKRQmONRRcRKUTkSKQTeRLUQe", hx, hy - 8, 2);
    else if (u > 0 || S.t < 2500) pa_card(lerp(hx, S.W / 2, u), lerp(hy - 8, S.top + 44, u), u);
  }
  say(true, 800, 2300, "A LETTER!");
  say(true, 4950, TL, "TACK, VICTORIA!");
}

// --- A2. FIKA: kitty brings kanelbullar on a plate; doggy eats one, kitty halves the last. "LAGOM."
static void st_a_fika(void) {
  static const Key D[] = {{0, 26, P_SIT | KF_R, 0, 0}, {2900, 26, P_SIT | KF_R, 0, 0}, {3000, 26, P_UP | KF_R, 0, 0}, {3400, 26, P_SIT | KF_R, 0, 0}};
  static const Key C[] = {{0, 120, P_WALK, 0, 0}, {1400, 72, P_WALK, 0, 0}, {1600, 72, P_STAND | KF_L, 0, 0}, {2200, 72, P_SIT | KF_L, 0, 0}, {3900, 72, P_SIT | KF_L, 0, 0}, {4000, 72, P_UP | KF_L, 0, 0}, {4600, 72, P_SIT | KF_L, 0, 0}};
  int px = X(50), gy = S.gy;
  if (DRAW) for (int x = X(14) - 2; x < X(86) + 2; x += 6) { g_rect(x, gy - 3, 6, 5, K); g_rect(x + 1, gy - 2, 4, 3, (x / 6) & 1 ? C_BLUE : WH); }
  Box d = TRACK(true, D), c = TRACK(false, C);
  int dx = d.x + d.w / 2, cx = c.x + c.w / 2;
  if (DRAW) {
    pa_obj(2, X(37), gy - 3, 2); pa_obj(2, X(63), gy - 3, 18);
    int32_t ph = S.tr % 1200;
    g_rect(X(37) + sn_at(ph, 600, 2), gy - 20 - (int)ph / 50, 2, 3, WH);
    int ox = S.t < 1600 ? cx + (S.mir ? 22 : -22) : px, oy = S.t < 1600 ? c.y + 30 : gy - 3;
    g_rect(ox - 19, oy - 1, 38, 4, K); g_rect(ox - 18, oy, 36, 2, WH);
    if (S.t < 3300) pa_obj(0, S.t < 2900 ? ox - 9 : lerp(px - 9, dx, E(2900, 3200)), S.t < 2900 ? oy : lerp(oy, d.y + 20, E(2900, 3200)), 2);
    if (S.t < 4000) pa_obj(0, ox + 9, oy, 2);
    else if (S.t < 4600) { int32_t u = E(4000, 4500); pa_obj(0, lerp(cx, dx, u), lerp(c.y, d.y + 22, u) - a_hop(u, 20), 1); pa_obj(0, cx, c.y + 4, 1); }
    if (S.t >= 4500) p_heart(px, gy - 60 - a_m16(24, P(4500, 6000)), C_RED);
  }
  wordf(3150, 3700, dx, d.y - 20, "NOM!", 2, C_YEL);
  say(false, 1500, 2800, "FIKA TIME!");
  say(true, 4800, TL, "PERFECTLY LAGOM.");
}

// --- A3. ÄLG! A moose wanders through the garden; they freeze. It sneezes on kitty and strolls off.
static void st_a_moose(void) {
  static const Key D[] = {{0, 10, P_WALK, 0, 0}, {900, 18, P_WALK, 0, 0}, {1100, 18, P_STAND | KF_R, 0, 0}, {4000, 18, P_STAND | KF_R, 0, 0}, {4350, 18, P_STAND | KF_R, 0, 16}, {4900, 18, P_WAVE, 0, 0}};
  static const Key C[] = {{0, 96, P_WALK, 0, 0}, {900, 86, P_WALK, 0, 0}, {1100, 86, P_STAND | KF_L, 0, 0}, {3950, 86, P_STAND | KF_L, 0, 0}, {4300, 86, P_STAND | KF_L, 0, 22}, {4900, 86, P_WAVE, 0, 0}};
  int mx = X(46), mv = 1;
  if (S.t < 2400) mx = lerp(S.mir ? S.W + 70 : -70, X(46), P(0, 2400));
  else if (S.t < 4400) mv = 0;
  else mx = lerp(X(46), S.mir ? -90 : S.W + 90, P(4400, 6000));
  if (DRAW) pa_moose("B7j[HC7fRgH4\\SaI5ZRg?7STa[3U[H^1\\VHg2TVGj4QRaa2RRbb3QQaa8SVab8QTh].QRGW)XSOV%STaY%STa\\&SSaW&QSoZ&QSo]'QRo^,SRab(WSOa$STad$STag%SSab%QSoe%QSoh&QRo`,SRa", mx, S.gy, S.mir + (mv ? 2 * blink(220) : 0));
  Box d = TRACK(true, D), c = TRACK(false, C);
  if (DRAW) drops(mx + (S.mir ? -56 : 56), S.gy - 56, 3900, 8, WH);
  wordf(1100, 2000, d.x + d.w / 2, d.y - 22, "!", 3, C_YEL);
  wordf(1100, 2000, c.x + c.w / 2, c.y - 22, "!", 3, C_YEL);
  wordf(1400, 2600, S.W / 2, S.top + 4, "\004LG!", 3, C_YEL);
  wordf(3800, 4500, mx + (S.mir ? -40 : 40), S.top + 8, "ATCHOO!", 2, WH);
  say(true, 2500, 3700, "FREEZE!");
  say(false, 4900, TL, "HEJ D\003, \004LG!");
}

// --- A4. DALA HORSE: kitty rides a big rocking Dala horse, doggy rocks it harder... WHEE!
static void st_a_dala(void) {
  static const Key D[] = {{0, 12, P_STAND | KF_R, 0, 0}, {600, 12, P_UP | KF_R, 0, 0}, {3900, 12, P_UP | KF_R, 0, 0}, {4200, 12, P_STAND | KF_R, 0, 12}, {4400, 12, P_WAVE, 0, 0}};
  int amp = lerp(2, 7, P(300, 3000)), rock = sn(560, amp), hx = X(56) + rock;
  if (S.t >= 3900) rock = sn(560, a_max(0, 7 - (int)(S.t - 3900) / 200));
  int lift = a_abs(rock) / 2;
  if (DRAW) pa_shp("CNkQJECW[aFDUZcUCW[aVDUZcD;hXCA<RVDU1Y\\aV2W[cX-ZVCa0STCX*SSaZ.RRb[/QQa^-QVbV2QYeL;XUKL?XQeN<TRbF=SRbG>QQiX8UQeX:UQiFAbQe", hx, S.gy - lift, S.mir ? 18 : 2);
  int cl = 38 + lift + (IN(3100, 3900) ? a_hop(P(3100, 3900), 46) : 0);
  cat(IN(3100, 3900) ? P_JUMP : (S.t > 4300 ? P_WAVE : P_SIT), hx + (S.mir ? 4 : -4), S.mir, cl);
  TRACK(true, D);
  wordf(3200, 4000, hx + (S.mir ? 64 : -64), S.top + 30, "WHEE!", 3, C_YEL);
  say(false, 600, 2400, "GIDDY UP!");
  say(true, 4400, TL, "MY TURN!");
}

// --- A5. NORRSKEN: northern lights over the night garden; the clock glows green, doggy howls, they dance
static void st_a_aurora(void) {
  static const Key D[] = {{0, 28, P_SIT | KF_R, 0, 0}, {3000, 28, P_UP | KF_R, 0, 0}, {4500, 28, P_DANCE, 0, 0}};
  static const Key C[] = {{0, 68, P_SIT | KF_L, 0, 0}, {1600, 68, P_UP | KF_L, 0, 0}, {4500, 68, P_DANCE, 0, 0}};
  int k = P(0, 1800), y1 = S.gy - 58, pink = S.t >= 3600;
  if (DRAW) for (int x = a_vis_l(S.top + 4) + 2; x < a_vis_r(S.top + 4) - 2; x += 2) {  // curtains of light
    int yb = y1 - a_abs(sn_at(S.tr * 2 + x * 37, 9000, 14)) - a_abs(sn_at(x * 90, 7000, 8)), len = a_m16(16 + sn_at(S.tr + x * 60, 5000, 12) + (y1 - S.top) / 3, k);
    if (len <= 2) continue;
    g_rect(x, yb - len / 2, 1, len / 2, pink ? HX(0xFF55FF) : C_PA_MINT);
    if ((x & 3) == 0) g_rect(x, yb - len, 1, len / 2, pink ? HX(0xAA00FF) : HX(0x00AA55));
  }
  TRACK(true, D); TRACK(false, C);
  for (int i = 0; i < 4; i++) fx(i, 0, 0, S.t > 1800 ? ((i + S.tr / 500) & 1 ? C_PA_MINT : C_CYAN) : 0);
  wordf(1000, 2600, S.W / 2, S.top + 6, "NORRSKEN!", 2, C_PA_MINT);
  say(false, 1700, 3400, "NORTHERN LIGHTS!");
  say(true, 3500, 4600, "AWOOOO!");
  says(false, 4700, TL);
}

// --- A6. GLAD MIDSOMMAR! Flower crowns, a ring dance round the maypole, the frog dance, flowers falling
static void st_a_midsommar(void) {
  pa_actx(0);
  int px = S.hang ? S.hang : X(50), r = 38;
  bool ring = S.t < 2800, frog = S.t >= 2800 && S.t < 4600;
  int32_t a = (int32_t)(S.tr * 65536 / 2600);
  int ca = a_m16(r, icos(a));
  bool dback = ring && isin(a) < 0;
  int hop = frog ? a_abs(sn(500, 10)) : 0, hop2 = frog ? a_abs(sn_at(S.tr + 250, 500, 10)) : 0;
  int d0 = ring ? px + ca : a_max(px - 44, S.left + 18), c0 = ring ? px - ca : a_min(px + 44, S.right - 16);
  int dpo = ring ? sp(true, P_WALK, true) : frog ? (hop > 4 ? SP_DOG_JUMP : SP_DOG_SIT) : sp(true, P_WAVE, false);
  int cpo = ring ? sp(false, P_WALK, true) : frog ? (hop2 > 4 ? SP_CAT_JUMP : SP_CAT_SIT) : sp(false, P_WAVE, false);
  bool dl = ring && isin(a) > 0, cl = ring ? isin(a) < 0 : true;
  if (ring && dback) { put(true, dpo, d0, S.gy, dl, 0); pa_hat(0, 1); if (DRAW && S.hang) pa_pole(px, S.d.b.y - 12, S.gy); }
  if (ring && !dback) { put(false, cpo, c0, S.gy, cl, 0); pa_hat(0, 0); if (DRAW && S.hang) pa_pole(px, S.c.b.y - 12, S.gy); }
  if (!dback) { put(true, dpo, d0, S.gy, dl, hop); pa_hat(0, 1); }
  if (dback || !ring) { put(false, cpo, c0, S.gy, cl, hop2); pa_hat(0, 0); }
  if (DRAW) for (int k = 0; k < 10; k++) { int32_t ph = (S.tr + k * 410) % 4100; int y = S.top + (int)ph / 30; if (y < S.gy - 4) g_rect(rndn(k * 17 + 3, S.W - 30) + 15 + sn_at(ph, 1300, 6), y, 3, 3, k % 3 == 0 ? C_PINK : k % 3 == 1 ? WH : C_YEL); }
  wordf(2900, 4600, S.W / 2, S.top + 6, "SM\003 GRODORNA!", 2, C_PA_MINT);
  wordf(4700, TL, S.W / 2, S.top + 4, "GLAD", 2, C_YEL);
  wordf(4700, TL, S.W / 2, S.top + 22, "MIDSOMMAR!", 2, C_YEL);
}

// --- A7. LUCIA: kitty in a crown of candles leads the procession, doggy follows as a star boy; then
// saffron buns
static void st_a_lucia(void) {
  static const Key C[] = {{0, -60, P_WALK, 0, 0}, {2600, 64, P_WALK, 0, 0}, {2800, 64, P_STAND | KF_L, 0, 0}, {4300, 64, P_UP | KF_L, 0, 0}};
  static const Key D[] = {{0, -100, P_WALK, 0, 0}, {800, -100, P_WALK, 0, 0}, {3000, 30, P_WALK, 0, 0}, {3200, 30, P_STAND | KF_R, 0, 0}, {4000, 30, P_UP | KF_R, 0, 0}};
  Box c = TRACK(false, C);
  if (DRAW && S.c.on) { int bx = c.x + (S.c.flip ? c.w - 13 : 13); g_rect(bx - 8, c.y + 23, 17, 5, K); g_rect(bx - 7, c.y + 24, 15, 3, C_RED); }
  pa_hat(1, 0);
  Box d = TRACK(true, D);
  pa_hat(2, 1);
  int px = d.x + (S.d.flip ? 2 : d.w - 2);
  if (DRAW && S.d.on && S.t < 4000) { g_rect(px - 1, d.y - 14, 3, 40, K); g_rect(px, d.y - 13, 1, 38, C_PA_GOLD); Z(px, d.y - 18); g_rect(-1, -5, 3, 11, K); g_rect(-5, -1, 11, 3, K); g_rect(-3, -3, 7, 7, K); g_rect(0, -4, 1, 9, C_YEL); g_rect(-4, 0, 9, 1, C_YEL); g_rect(-2, -2, 5, 5, C_YEL); ZE(); }
  if (DRAW && S.t >= 4000) { pa_shp("MMPSaSMPSaMMPReSMPReMLWReLNRQfSKRQfMMQQaSMQQa", px, d.y + 10, 2); pa_shp("MMPSaSMPSaMMPReSMPReMLWReLNRQfSKRQfMMQQaSMQQa", c.x + (S.c.flip ? 0 : c.w), c.y + 8, 2); }
  if (DRAW && IN(800, 4300)) for (int k = 0; k < 3; k++) { int32_t ph = (S.tr + k * 700) % 2100; p_note(c.x + c.w / 2 + sn_at(ph, 1000, 8) + k * 8 - 8, c.y - 18 - (int)ph / 40, k & 1 ? C_YEL : WH); }
  if (DRAW && S.t >= 4300) sparkle(c.x + c.w / 2, c.y - 10, 4, 22, C_YEL);
  wordf(1200, 4200, S.W / 2, S.top + 4, "SANKTA LUCIA \002", 2, WH);
  wordf(4200, TL, S.W / 2, S.top + 4, "GLAD LUCIA!", 2, C_YEL);
  say(true, 4500, TL, "SAFFRON BUNS!");
}

// --- A8. KANELBULLENS DAG: kitty brings a tray of fresh cinnamon buns; doggy floats after the smell
static void st_a_kanelbulle(void) {
  static const Key C[] = {{0, 120, P_WALK, 0, 0}, {1500, 66, P_WALK, 0, 0}, {1700, 66, P_STAND | KF_L, 0, 0}, {3000, 66, P_UP | KF_L, 0, 0}, {4500, 66, P_DANCE, 0, 0}};
  static const Key D[] = {{0, 16, P_STAND | KF_R, 0, 0}, {1000, 16, P_STAND | KF_R, 0, 0}, {2500, 36, P_WALK, 8, 0}, {2900, 36, P_STAND | KF_R, 0, 0}, {3300, 36, P_UP | KF_R, 0, 0}, {4500, 36, P_DANCE, 0, 0}};
  Box c = TRACK(false, C), d = TRACK(true, D);
  int tx = c.x + (S.c.flip ? -8 : c.w + 8), ty = c.y + (S.t >= 3000 ? 8 : 26);
  int n = S.t < 3200 ? 3 : 2;
  if (DRAW) {
    g_rect(tx - 22, ty, 44, 4, K); g_rect(tx - 21, ty + 1, 42, 2, C_GRY);
    for (int k = 0; k < n; k++) pa_obj(0, tx - 13 + k * 13, ty, 2);
    for (int k = 0; k < 3; k++) { int32_t ph = (S.tr + k * 400) % 1200; g_rect(tx - 12 + k * 12 + sn_at(ph, 600, 2), ty - 24 - (int)ph / 40, 2, 4, WH); }
    if (IN(900, 2700)) for (int k = 0; k < 6; k++) { int32_t u = k * 10923 + (int32_t)(S.tr * 30 % 10923); g_rect(lerp(tx, d.x + d.w / 2, u), lerp(ty - 12, d.y + 10, u) + sn_at(S.tr + k * 200, 800, 3), 2, 2, C_PA_GOLD); }
    if (S.t >= 3200) { int32_t u = E(3200, 3700); pa_obj(0, lerp(tx + 13, d.x + d.w / 2, u), lerp(ty, d.y + 18, u) - a_hop(u, 24), 2); }
    if (S.t >= 4500) p_heart(X(50), S.gy - 64 - a_m16(20, P(4500, 6000)), C_RED);
  }
  wordf(1000, 2400, d.x + d.w / 2, d.y - 24, "SNIFF SNIFF", 2, WH);
  say(true, 3700, 4500, "MMM, BULLAR!");
  wordf(4500, TL, S.W / 2, S.top + 4, "KANELBULLENS", 2, C_YEL);
  wordf(4500, TL, S.W / 2, S.top + 22, "DAG!", 2, C_YEL);
}

// --- A9. KRÄFTSKIVA: paper hats; a crayfish pinches doggy's nose, then everybody sings: SKÅL!
static void st_a_kraftskiva(void) {
  static const Key D[] = {{0, 30, P_STAND | KF_R, 0, 0}, {2000, 30, P_SIT | KF_R, 0, 0}, {2500, 30, P_SIT | KF_R, 0, 0}, {2800, 30, P_JUMP | KF_R, 0, 18}, {3000, 22, P_RUN, 0, 0}, {3500, 34, P_RUN, 0, 0}, {3700, 30, P_STAND | KF_R, 0, 0}, {4200, 30, P_UP | KF_R, 0, 0}};
  static const Key C[] = {{0, 72, P_STAND | KF_L, 0, 0}, {4200, 72, P_UP | KF_L, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  pa_hat(3, 1); pa_hat(3, 0);
  int nx = d.x + (S.d.flip ? 2 : d.w - 2), ny = d.y + 12;
  int kx = S.t < 2400 ? lerp(S.mir ? -20 : S.W + 20, X(52), P(0, 2400)) : nx, ky = S.t < 2400 ? S.gy - 8 : ny + 8;
  if (S.t >= 3700) { kx = lerp(nx, S.mir ? S.W + 30 : -30, P(3700, 5200)); ky = lerp(ny + 8, S.gy - 8, P(3700, 4000)); }
  if (DRAW && S.t < 5200) pa_obj(3, kx, ky, (S.t < 2400) != S.mir ? 18 : 2);
  if (DRAW && S.t >= 4200) for (int k = 0; k < 2; k++) { int gx = k ? c.x + (S.c.flip ? 0 : c.w) : d.x + (S.d.flip ? 0 : d.w), gy0 = k ? c.y : d.y; g_rect(gx - 3, gy0 - 6, 7, 10, K); g_rect(gx - 2, gy0 - 5, 5, 6, C_YEL); g_rect(gx - 2, gy0 - 5, 5, 1, WH); }
  if (DRAW && IN(2800, 3700)) dizzy(nx, d.y - 4);
  if (DRAW && S.t >= 4300) for (int k = 0; k < 3; k++) { int32_t ph = (S.tr + k * 500) % 1500; p_note(X(50) + k * 12 - 12, S.gy - 60 - (int)ph / 30, k & 1 ? C_YEL : WH); }
  wordf(2600, 3400, nx, d.y - 30, "AJ!", 3, C_RED);
  wordf(4200, TL, S.W / 2, S.top + 3, "KR\004FTSKIVA!", 2, C_PA_GOLD);
  say(false, 1200, 2300, "A KR\004FTA!");
  say(false, 4400, TL, "SK\003L!");
}

// --- A10. VALBORG: doggy throws a branch on the spring bonfire, sparks fly, they sing to spring
static void st_a_valborg(void) {
  pa_actx(1);
  int fx_ = S.hang ? S.hang : X(52), dx = a_max(fx_ - 54, S.left + 18), cx = a_min(fx_ + 52, S.right - 16);
  int big = S.t < 2150 ? 0 : 3;  // the branch makes it flare up
  if (DRAW && !S.hang) {  // the act's bonfire comes at 17:00; before that, their own
    g_rect(fx_ - 20, S.gy - 6, 40, 6, C_DBRN);
    for (int p = 0; p < 3; p++) for (int i = 0; i < 5; i++) g_disc(fx_ - 16 + i * 8 + sn_at(S.tr + i * 170, 500, 2), S.gy - 12 - (i & 1) * 8 - (i == 2) * 6 + p * 3, (i == 2 ? 11 : 8) + big - p * 3 + !p, p == 0 ? K : p == 1 ? C_RED : C_YEL);
  }
  bool in = S.t < 1600;
  Box d = put(true, sp(true, in ? P_WALK : S.t < 4400 ? P_UP : P_DANCE, in), in ? lerp(S.exl, dx, P(0, 1600)) : dx, S.gy, false, 0);
  put(false, sp(false, S.t < 2800 ? P_STAND : S.t < 4400 ? P_UP : P_DANCE, false), cx, S.gy, true, IN(2200, 2500) ? a_hop(P(2200, 2500), 14) : 0);
  int bx = d.x + d.w, by = d.y + 18;
  if (S.t >= 1800) { int32_t u = P(1800, 2150); bx = lerp(bx, fx_, u); by = lerp(by, S.gy - 14, u) - a_hop(u, 30); }
  if (DRAW && S.t < 2150) { g_line(bx - 12, by + 4, bx + 12, by - 4, K); g_line(bx - 12, by + 5, bx + 12, by - 3, C_BRN); g_rect(bx + 2, by - 7, 5, 3, C_GRN); }
  if (DRAW && IN(2800, 4500)) for (int k = 0; k < 2; k++) p_note(fx_ + k * 24 - 12 + sn(900, 6), S.gy - 76 - (int)((S.tr + k * 900) % 1800) / 36, k ? C_YEL : WH);
  wordf(2150, 2800, fx_, S.gy - 104, "WHOOSH!", 2, C_ORA);
  say(false, 2900, 4300, "HEJ, V\003REN!");
  wordf(4400, TL, S.W / 2, S.top + 6, "GLAD VALBORG!", 2, C_YEL);
}

// --- A11. NATIONAL DAY: they march in with Swedish hand flags; HURRA x3, the digits turn blue and yellow
static void st_a_seday(void) {
  static const Key D[] = {{0, -100, P_WALK, 0, 0}, {2300, 34, P_WALK, 0, 0}, {2500, 34, P_STAND | KF_R, 0, 0}, {2800, 34, P_UP | KF_R, 0, 16}, {3100, 34, P_STAND | KF_R, 0, 0}, {3400, 34, P_UP | KF_R, 0, 16}, {3700, 34, P_STAND | KF_R, 0, 0}, {4000, 34, P_UP | KF_R, 0, 16}, {4300, 34, P_WAVE, 0, 0}};
  static const Key C[] = {{0, -100, P_WALK, 0, 0}, {500, -100, P_WALK, 0, 0}, {2500, 70, P_WALK, 0, 0}, {2650, 70, P_STAND | KF_L, 0, 0}, {2950, 70, P_UP | KF_L, 0, 16}, {3250, 70, P_STAND | KF_L, 0, 0}, {3550, 70, P_UP | KF_L, 0, 16}, {3850, 70, P_STAND | KF_L, 0, 0}, {4150, 70, P_UP | KF_L, 0, 16}, {4450, 70, P_WAVE, 0, 0}};
  Box d = TRACK(true, D), c = TRACK(false, C);
  if (DRAW) for (int k = 0; k < 2; k++) { int fx_ = k ? c.x + (S.c.flip ? 2 : c.w - 2) : d.x + (S.d.flip ? 2 : d.w - 2), fy = (k ? c.y : d.y) - 12; if (k ? S.c.on : S.d.on) { g_rect(fx_ - 1, fy, 3, 40, K); g_rect(fx_, fy + 1, 1, 38, C_BRN); pa_flag(fx_ + 2, fy, 26, 2); } }
  for (int i = 0; i < 4; i++) fx(i, 0, wob(2700 + (i & 1) * 150, 4), S.t >= 2600 ? ((i + S.tr / 400) & 1 ? C_YEL : C_BLUE) : 0);
  if (DRAW && S.t > 2700) for (int k = 0; k < 14; k++) { int32_t ph = (S.tr + k * 230) % 3200; int y = S.top + 4 + (int)ph / 18; if (y < S.gy) g_rect(rndn(k * 19 + 4, S.W - 20) + 10 + sn_at(ph, 1000, 6), y, 3, 3, k & 1 ? C_YEL : C_BLUE); }
  int h = S.t < 2600 ? 0 : 1 + (int)(S.t - 2600) / 600;
  if (h >= 1 && h <= 3) wordf(0, TL, S.W / 2, S.top + 6, "HURRA!", 3, C_YEL);
  say(true, 4400, TL, "HAPPY NATIONAL DAY!");
}

// --- A12. SEMMELDAGEN: a giant semla; doggy dives in nose first and comes out with cream on his nose
static void st_a_semla(void) {
  static const Key D[] = {{0, 14, P_STAND | KF_R, 0, 0}, {2000, 14, P_STAND | KF_R, 0, 0}, {2500, 36, P_JUMP | KF_R, 0, 14}, {3000, 36, P_STAND | KF_R, 0, 0}, {3300, 22, P_WALK, 0, 0}, {3500, 22, P_STAND | KF_R, 0, 0}, {4700, 22, P_UP | KF_R, 0, 0}};
  static const Key C[] = {{0, 80, P_STAND | KF_L, 0, 0}, {3400, 80, P_STAND | KF_L, 0, 0}, {3600, 80, P_UP | KF_L, 0, 0}, {4600, 80, P_WAVE, 0, 0}};
  int sx = X(56);
  if (DRAW) {
    g_rect(sx - 26, S.gy - 4, 52, 4, K); g_rect(sx - 25, S.gy - 3, 50, 2, WH);
    if (S.t < 2600) pa_obj(6, sx, S.gy - 3, 3);
    pa_obj(1, sx, S.gy - 3, 3);
  }
  Box d = TRACK(true, D);
  if (DRAW && IN(2600, 3000)) { int32_t u = P(2600, 3000); pa_obj(6, lerp(sx, d.x + (S.d.flip ? d.w - 14 : 14), u), lerp(S.gy - 3, d.y + 22, u) - a_hop(u, 40), 2); }
  if (S.t >= 3000) pa_hat(5, 1);
  TRACK(false, C);
  if (DRAW && IN(1000, 2000)) { p_heart(d.x + d.w / 2 - 6, d.y - 8 - (int)(S.t - 1000) / 60, C_RED); p_heart(d.x + d.w / 2 + 8, d.y - 14 - (int)(S.t - 1000) / 60, C_PINK); }
  int cr = S.t < 2700 ? 0 : S.t < 4900 ? 5 : lerp(5, 0, P(4900, 5300));
  if (DRAW && cr > 0) { int nx = d.x + (S.d.flip ? 3 : d.w - 3), ny = d.y + 10; g_disc(nx, ny, cr + 1, K); g_disc(nx, ny, cr, WH); if (IN(4700, 5300)) g_rect(nx - 1 + (S.d.flip ? 2 : -2), ny + cr, 3, 4, C_PINK); }
  wordf(2600, 3300, sx, S.gy - 76, "MMPH!", 2, WH);
  say(false, 3600, 4800, "CREAM ON YOUR NOSE!");
  wordf(4800, TL, S.W / 2, S.top + 6, "SEMMELDAGEN!", 2, C_YEL);
  say(true, 5100, TL, "MMM!");
}

// --- A13. ST PATRICK'S DAY: green hats, a jig; doggy trips, the clock turns green, shamrocks fall
static void st_a_patrick(void) {
  static const Key D[] = {{0, 20, P_STAND | KF_R, 0, 0}, {1800, 20, P_UP | KF_R, 0, 0}, {2000, 22, P_DANCE, 0, 0}, {3200, 18, P_DANCE, 0, 0}, {3400, 12, P_LIE, 0, 0}, {4200, 12, P_LIE, 0, 0}, {4400, 20, P_DANCE, 0, 0}};
  static const Key C[] = {{0, 70, P_DANCE, 0, 0}, {1800, 70, P_STAND | KF_L, 0, 0}, {3600, 70, P_UP | KF_L, 0, 0}, {4400, 70, P_DANCE, 0, 0}};
  int jh = a_abs(sn(400, 8));
  Box c = put(false, sp(false, IN(0, 1800) || S.t >= 4400 ? P_DANCE : (S.t >= 3600 ? P_UP : P_STAND), false), X(80), S.gy, !S.mir, IN(0, 1800) || S.t >= 4400 ? jh : 0);
  pa_hat(4, 0);
  Box d = TRACK(true, D);
  if (S.t < 3400 || S.t >= 4200) pa_hat(4, 1);
  else if (DRAW) pa_shp("PKQUjMIPSaSIPSaPEPSaMIPRiSIPRiPEPRi", d.x + d.w / 2, d.y - 2 - a_m16(10, 65536 - P(3400, 3800)), 2);
  if (DRAW && IN(3400, 4200)) dizzy(d.x + d.w / 2, d.y - 6);
  for (int i = 0; i < 4; i++) fx(i, 0, IN(0, 1800) || S.t >= 4400 ? -jh / 3 : 0, S.t >= 900 ? ((i + S.tr / 300) & 1 ? C_GRN : HX(0x55FF55)) : 0);
  if (DRAW && S.p->act != ACT_PATRICK) for (int k = 0; k < 8; k++) { int32_t ph = (S.tr + k * 470) % 3800; int y = S.top + 8 + (int)ph / 22; if (y < S.gy - 6) pa_shp("PKQUjMIPSaSIPSaPEPSaMIPRiSIPRiPEPRi", rndn(k * 23 + 7, S.W - 40) + 20 + sn_at(ph, 1400, 8), y, 1); }
  (void)c;
  say(false, 600, 1700, "WATCH MY JIG!");
  say(true, 4400, TL, "HAPPY ST PATRICK'S DAY!");
}

// --- A14. LUNAR NEW YEAR: a red dragon dances across with both of them inside; firecrackers, they pop out
static void st_a_lunar(void) {
  int s = S.mir ? -1 : 1, in = S.t < 3800;
  int mx = S.t < 3200 ? lerp(S.mir ? S.W + 70 : -70, X(50), P(0, 3200)) : X(50);
  int hop = in ? 0 : a_hop(P(3800, 4300), 30);
  Box d = put(true, in ? sp(true, P_WALK, S.t < 3200) : (S.t < 4300 ? SP_DOG_JUMP : sp(true, P_WAVE, false)), mx + s * 20, S.gy, S.mir, hop);
  Box c = put(false, in ? sp(false, P_WALK, S.t < 3200) : (S.t < 4300 ? SP_CAT_JUMP : sp(false, P_WAVE, false)), mx - s * 24, S.gy, S.mir, hop);
  int ox = in ? mx : mx + s * a_m16(S.W, P(3800, 5000)), dy = S.gy - 50 - a_abs(sn(700, 3));
  if (DRAW && S.t < 5000) pa_dragon("OK]\\C\\NUWC\\SVRa]RQQb_RQQb`NQQaTLSSBUMRRaSIUQEREQSEWEQSEPW\\SaQWZReaPTQeaMSQeVRSRf", ox - 50, ox + 44, dy);
  if (DRAW && S.t >= 3700) { drops(X(18), S.gy - 30, 3700, 10, C_YEL); drops(X(82), S.gy - 30, 3900, 10, C_RED); drops(X(50), S.gy - 50, 4200, 10, C_PA_GOLD); }
  if (DRAW && S.t >= 4300) sparkle(S.W / 2, S.gy - 80, 6, 40, (S.tr / 200) & 1 ? C_YEL : C_RED);
  (void)d; (void)c;
  wordf(3700, 4400, S.W / 2, S.top + 6, "BANG! BANG!", 2, C_YEL);
  say(true, 4500, TL, "HAPPY LUNAR NEW YEAR!");
}
