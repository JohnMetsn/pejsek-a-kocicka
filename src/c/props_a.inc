// Pack A (1.1 "Tack!"): the Swedish and holiday pack's props. Included by story.c (see story_packs.h), so
// these see story.c's frame state S, the helpers (lerp, sn_at, blink, sparkle...) and the colour macros.
// Most shapes are small rectangle lists drawn by one blitter (pa_blit), which keeps the code small. The shapes
// were generated from readable {x, y, w, h, colour} tables (see the pack notes); 3.2 KB of RAM for the whole pack.

// the palette, index = the shape strings' colour letter: a black, b white, c red, d dark red, e yellow, f orange,
// g brown, h dark brown, i green, j dark green, k blue, l navy, m grey, n pink, o tan, p sky, q violet, r cream
static const uint8_t PA_PAL[] = {C_BLACK, C_WHITE, HX(0xFF0000), HX(0xAA0000), HX(0xFFFF00), HX(0xFF5500), HX(0xAA5500),
  HX(0x550000), HX(0x00AA00), HX(0x005500), HX(0x0055FF), HX(0x0000AA), HX(0xAAAAAA), HX(0xFF55AA), HX(0xFFAA55),
  HX(0x55AAFF), HX(0x5500FF), HX(0xFFFFAA)};

// Shapes are strings, 5 characters per rectangle: x, y, w, h as chr(80 + value) in 2x units around the origin,
// then the colour as 'a' + PA_PAL index ('A' + index = with a 1-unit black outline). w = 0 ('P') draws a disc
// of radius h at (x, y). Shapes used by one story only live in that story's script (resource, no RAM) and are
// passed to pa_shp; the shared ones are here. A backslash is written "\\" and a quote "\"".
static const char *const PA_SHAPES[] = {
  "PKPTONITQgRJQSgNMTQgMJQRgPKQQhOHQQbSIQQbMMQQbRNQQb",  // 0 kanelbulle: a golden cinnamon knot with pearl sugar (origin: bottom centre)
  "JI]WaIJ_UaKJ[UgJK]SgLLSQoIG_SBKJ[Qo",  // 1 semla: bun, almond paste, whipped cream (draw the lid, 6, first)
  "NKUTBNKUQhNMUQkTKRQaUKQSaTMRQaKO[Qa",  // 2 a cup of coffee on a saucer
  "JOYSCJOYQfLOQSdOOQSdGNRWCTORRCUMQQaTLTRaXJRRCTRTRaXTRRCWPUQaLSQRaOSQRaRSQRa",  // 3 crayfish facing right, origin centre
  "JL]TaKN[QiKMQQcMMQQbOMQQeQMQQnSMQQbUMQQcLMQQjPMQQjTMQQj",  // 4 hat: flower crown (origin: top centre of the head)
  "JN]QJKNQQcONQQcSNQQcIHSVaMGSWaQGSWaUHSVaJIQUbNHQVbRHQVbVIQUb",  // 5 hat: Lucia's lingonberry wreath with four candles (flames in code)
  "PEPTGOCRQoNBQQbQAQQbSCQQbLDQQb",  // 6 the semla's domed lid with powdered sugar (also a hat, kind 5)
  "IN_QILEYXILKYRaNJUTeOKSRa",  // 7 hat: leprechaun top hat
  "PPo`pP`oXiPeoSjUTPSeT]]WDRYaTaT]QWb`]QWbW_SSbX`QQa\\_SUb]`QTg]WRSagSQcbgRQQe",  // 8 the postcard's picture: a red cottage under a blue sky, origin top-left
  "KL[TaLHYUaMDWUaN@UUaO>SSaLMYRbMIWTbNEUTbOASTbP?QRbJO]QaNJQQeQGQQeOCQQeP<PQE",  // 9 hat: the star boy's tall white cone with gold stars
  "KM[SaLJYTaMGWTaNEUSaLNYQkMKWReNHURkOFSReJO]QaPDPQC",  // 10 hat: a striped paper party hat (kräftskiva)
};

// draw a shape at (x, y): f = scale 1-3, + 16 mirrored around x
static void pa_blit(const char *s, int x, int y, int f) {
  bool fl = (f & 16) != 0;
  gfx_set_scale(a_clamp(f & 15, 1, 3), x, y);
  for (; s[0] && s[1] && s[2] && s[3] && s[4]; s += 5) {
    int rx = s[0] - 80, ry = s[1] - 80, w = s[2] - 80, h = s[3] - 80, ci = (s[4] | 32) - 'a';
    bool ol = s[4] < 'a';
    if (ci < 0 || ci >= (int)sizeof PA_PAL) continue;
    if (w <= 0) { if (fl) rx = -rx - 1; if (ol) g_disc(rx, ry, h + 1, K); g_disc(rx, ry, h, PA_PAL[ci]); }
    else { if (fl) rx = -rx - w; if (ol) g_rect(rx - 1, ry - 1, w + 2, h + 2, K); g_rect(rx, ry, w, h, PA_PAL[ci]); }
  }
  gfx_set_scale(1, 0, 0);
}
// a shared shape (PA_SHAPES index) / a shape string from the script
static void pa_obj(int kind, int x, int y, int f) { if (kind >= 0 && kind < (int)(sizeof PA_SHAPES / sizeof PA_SHAPES[0])) pa_blit(PA_SHAPES[kind], x, y, f); }
#define pa_shp(str, x, y, f) pa_blit(vstr(str), x, y, f)

// the moose (its shape string from the script), feet centre (x, gy); f = 1 facing left, + 2 the legs mid-stride
static void pa_moose(int str, int x, int gy, int f) {
  static const int8_t LX[4] = {-13, -9, 6, 10};
  gfx_set_scale(2, x, gy);
  for (int k = 0; k < 4; k++) {
    int lx = LX[k] + ((f & 2) ? ((k & 1) ? 1 : -1) : 0);
    if (f & 1) lx = -lx - 3;
    g_rect(lx, -14, 3, 14, K); g_rect(lx + 1, -13, 1, 6, HX(0x550000)); g_rect(lx + 1, -7, 1, 6, C_GRY);
  }
  pa_blit(vstr(str), x, gy, (f & 1) ? 18 : 2);
}

// a hat on doggy (who = 1) or kitty (0) as drawn this frame: 0 flower crown, 1 Lucia candles, 2 star-boy cone,
// 3 paper party hat, 4 leprechaun hat, 5 the semla's lid (it flew there)
static void pa_hat(int kind, int who) {
  static const uint8_t SH[6] = {4, 5, 9, 10, 7, 6};
  const Act *a = who ? &S.d : &S.c;
  if (!a->on || a->id == SP_DOG_LIE || a->id == SP_CAT_LIE || kind < 0 || kind > 5) return;
  int fx = who ? 14 : (a->id == SP_CAT_JUMP ? 17 : 13);
  int x = a->b.x + (a->flip ? a->b.w - fx : fx), y = a->b.y + (who ? 4 : 6) + (a->id == SP_DOG_SIT ? 12 : a->id == SP_CAT_SIT ? 4 : 0);
  pa_obj(SH[kind], x, y + (kind == 5 ? 18 : 0), a->flip ? 18 : 2);
  if (kind != 1) return;
  gfx_set_scale(2, x, y);  // the candle flames flicker
  for (int i = 0; i < 4; i++) {
    int fx = -6 + 4 * i, fy = (i == 1 || i == 2) ? -10 : -9, fl = (int)((S.tr / 120 + i) & 1);
    g_rect(fx - 1, fy - 3, 3, 3, C_ORA); g_rect(fx, fy - 4 - fl, 1, 4 + fl, C_YEL); g_px(fx, fy - 1, C_WHITE);
  }
  gfx_set_scale(1, 0, 0);
}

// the Swedish flag, screen px: top-left (x, y), width w; wave = ripple amplitude (0 = flat)
static void pa_flag(int x, int y, int w, int wave) {
  int h = w * 5 / 8, v0 = w * 5 / 16, v1 = w * 7 / 16, h0 = h * 2 / 5, hb = a_max(1, h / 5);
  for (int i = 0; i < w; i++) {
    int dy = wave ? sn_at(S.tr + 4000 - i * 40, 1000, wave) : 0;
    g_rect(x + i, y + dy - 1, 1, h + 2, K);
    if (i == 0 || i == w - 1) continue;
    bool v = i >= v0 && i < v1;
    g_rect(x + i, y + dy, 1, h, v ? C_YEL : C_BLUE);
    if (!v) g_rect(x + i, y + dy + h0, 1, hb, C_YEL);
  }
}

// Victoria's postcard: centre (cx, cy), u = unfolded 0..65536 (the picture and the words show when open)
static void pa_card(int cx, int cy, int u) {
  int fw = a_min(180, S.W - 16), fh = 82;
  int w = lerp(26, fw, u), h = lerp(18, fh, u), x0 = cx - w / 2, y0 = cy - h / 2;
  g_rect(x0 - 2, y0 - 2, w + 4, h + 4, K);
  g_rect(x0, y0, w, h, C_BLUE);
  for (int i = 4; i < w - 4; i += 10) { g_rect(x0 + i, y0, 5, 3, C_YEL); g_rect(x0 + i + 5, y0 + h - 3, 5, 3, C_YEL); }
  g_rect(x0 + 3, y0 + 3, w - 6, h - 6, C_WHITE);
  if (u < 65536) return;
  g_rect(x0 + 5, y0 + 5, 66, 52, K);
  pa_obj(8, x0 + 7, y0 + 7, 2);
  pa_flag(x0 + 55, y0 + 13, 14, 1);
  g_text("HEJ FROM", x0 + 76, y0 + 9, 2, C_NAVY, 0);
  g_text("SWEDEN!", x0 + 76, y0 + 28, 2, C_BLUE, 0);
  for (int i = 0; i < 94; i += 8) { g_rect(x0 + 76 + i, y0 + 46, 4, 3, C_BLUE); g_rect(x0 + 80 + i, y0 + 46, 4, 3, C_YEL); }
  const char *sig = "- VICTORIA \001";
  g_text(sig, cx - g_text_w(sig, 2) / 2, y0 + 60, 2, C_RED, 0);
}

// the Lunar New Year dragon: a scaly cloth from x0 to x1 (screen px) with its top at y, the head (shape string
// from the script) in front, facing the way the story is mirrored
static void pa_dragon(int str, int x0, int x1, int y) {
  for (int p = 0; p < 2; p++)  // the black edge of the whole cloth first, then the scales on top
    for (int x = x0; x < x1; x += 6) {
      int yy = y + sn_at(S.tr * 2 + x * 30, 1400, 4), odd = (x / 6) & 1;
      if (!p) { g_rect(x - 2, yy - 2, 10, 26, K); if (odd) g_rect(x, yy - 6, 6, 6, K); continue; }
      g_rect(x, yy, 6, 18, C_RED); g_rect(x, yy + 18, 6, 4, C_YEL);
      g_px(x + 2, yy + 5 + odd * 6, C_YEL); g_px(x + 3, yy + 6 + odd * 6, C_YEL);
      if (odd) g_rect(x + 1, yy - 5, 4, 5, C_GRN);
    }
  int hx = S.mir ? x0 : x1;
  pa_blit(vstr(str), hx, y + sn_at(S.tr * 2 + hx * 30, 1400, 4) + sn_at(S.tr, 500, 3), S.mir ? 18 : 2);
}

// the maypole's trunk (10 px wide from x - 4, like the Midsommar act's) drawn again from y0 to y1 over a dancer
// passing behind it
static void pa_pole(int x, int y0, int y1) {
  g_rect(x - 4, y0, 10, y1 - y0, K); g_rect(x - 2, y0 + 2, 6, y1 - y0 - 2, C_GRN);
}
// Where the holiday act put its big prop this glance (0 the maypole, 1 the bonfire), as screen x in S.hang (0 = the
// act is not on stage). S.hang is the one stage value a script can read after a prop runs; setup() resets it every
// pass. This mirrors acts.c stage() and a_midsommar() / a_valborg(): keep them in step.
static void pa_actx(int kind) {
  S.hang = 0;
  if (S.p->act != (kind ? ACT_VALBORG : ACT_MIDSOMMAR)) return;
  const SceneInfo *si = S.si;
  int l = si->left ? si->left : a_vis_l(si->gy) + 4, r = si->right ? si->right : a_vis_r(si->gy) - 4;
  if (S.p->scene == SC_GARDEN && S.w->worn_hours >= 24 && r > (S.rnd ? 30 : 0) + 149) r = (S.rnd ? 30 : 0) + 149;  // the kennel
  int v = (int)((((unsigned)(S.w->minute_of_day / 4 + S.w->glance + S.w->mday * 3) + (unsigned)S.w->nudge) & 0x7FFF) % 3);
  int pm = kind ? (v == 1 ? 560 : 480) : (v == 0 ? 500 : v == 1 ? 260 : 740);
  S.hang = l + (int)((int32_t)(r - l) * pm / 1000);
}
