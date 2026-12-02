// HUD: the big clock panel (watchface first), the date tab and the weather tag.
// The panel's geometry is public (hud_layout) so the characters can play with the digits; acts can
// bounce, nudge or recolour single digits through g_hudfx.
#include "world.h"

extern bool g_clock_24h;  // set by the core (main.c / host)
extern bool g_temp_f;
HudFx g_hudfx;

// 6x10 bold digits, one byte per row, bit 5 = left column
static const uint8_t DIG[10][10] = {
  {0x1E, 0x3F, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x3F, 0x1E},  // 0
  {0x0C, 0x1C, 0x3C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x3F, 0x3F},  // 1
  {0x1E, 0x3F, 0x33, 0x03, 0x07, 0x0E, 0x1C, 0x38, 0x3F, 0x3F},  // 2
  {0x1E, 0x3F, 0x33, 0x03, 0x0E, 0x0F, 0x03, 0x33, 0x3F, 0x1E},  // 3
  {0x33, 0x33, 0x33, 0x33, 0x3F, 0x3F, 0x03, 0x03, 0x03, 0x03},  // 4
  {0x3F, 0x3F, 0x30, 0x3E, 0x3F, 0x03, 0x03, 0x33, 0x3F, 0x1E},  // 5
  {0x1E, 0x3E, 0x30, 0x3E, 0x3F, 0x33, 0x33, 0x33, 0x3F, 0x1E},  // 6
  {0x3F, 0x3F, 0x03, 0x07, 0x0E, 0x0C, 0x1C, 0x18, 0x18, 0x18},  // 7
  {0x1E, 0x3F, 0x33, 0x33, 0x1E, 0x3F, 0x33, 0x33, 0x3F, 0x1E},  // 8
  {0x1E, 0x3F, 0x33, 0x33, 0x3F, 0x1F, 0x03, 0x03, 0x1F, 0x1E},  // 9
};
static const uint8_t COLON[10] = {0, 0, 0x30, 0x30, 0, 0, 0x30, 0x30, 0, 0};
static const char *DOW[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

#define PANEL_BG HX(0x000055)
#define PANEL_IN HX(0x0055AA)
#define TAB_BG HX(0xAA0000)

void hud_layout(int W, int H, bool round, ClockGeo *g) {
  (void)H;
  const int s = 4;  // digit pixel size
  g->px = s; g->dig_w = 6 * s; g->dig_h = 10 * s; g->gap = s; g->colon_w = 2 * s;
  int tw = 4 * g->dig_w + 4 * g->gap + g->colon_w;
  g->w = tw + 14; g->h = g->dig_h + 14;
  if (round) {
    g->x = (W - g->w) / 2; g->y = 26;
    g->tab_w = 136; g->tab_h = 22; g->tab_x = (W - g->tab_w) / 2; g->tab_y = g->y + g->h + 1;
  } else {
    g->tab_w = 44; g->tab_h = g->h;
    g->x = (W - g->w - g->tab_w - 2) / 2; g->y = 3;
    g->tab_x = g->x + g->w + 2; g->tab_y = g->y;
  }
  int x = g->x + 7;
  g->dig_y = g->y + 7;
  for (int i = 0; i < 4; i++) {
    g->dig_x[i] = x;
    x += g->dig_w + g->gap;
    if (i == 1) { g->colon_x = x; x += g->colon_w + g->gap; }
  }
  g->bottom = round ? g->tab_y + g->tab_h : g->y + g->h + 22;  // lowest HUD pixel (emery: weather tag)
}

// one glyph from a bitmap (bit 5 = left column): drop shadow, black outline, fill with a highlight
static void glyph(const uint8_t *rows, int n, int x, int y, int s, uint8_t fill, uint8_t hi) {
  for (int r = 0; r < n; r++)
    for (int c = 0; c < 6; c++)
      if (rows[r] & (0x20 >> c)) g_rect(x + c * s + 1, y + r * s + 2, s + 1, s + 1, C_BLACK);
  for (int r = 0; r < n; r++)
    for (int c = 0; c < 6; c++)
      if (rows[r] & (0x20 >> c)) g_rect(x + c * s - 1, y + r * s - 1, s + 2, s + 2, C_BLACK);
  for (int r = 0; r < n; r++)
    for (int c = 0; c < 6; c++)
      if (rows[r] & (0x20 >> c)) {
        g_rect(x + c * s, y + r * s, s, s, fill);
        if (r == 0 || !(rows[r - 1] & (0x20 >> c))) g_rect(x + c * s, y + r * s, s, 1, hi);
      }
}

static void frame(int x, int y, int w, int h, uint8_t bg, uint8_t inner) {
  g_rect(x + 1, y, w - 2, h, C_BLACK); g_rect(x, y + 1, w, h - 2, C_BLACK);
  g_rect(x + 1, y + 1, w - 2, h - 2, C_WHITE);
  g_rect(x + 2, y + 2, w - 4, h - 4, bg);
  for (int i = x + 4; i < x + w - 4; i += 3) { g_px(i, y + 3, inner); g_px(i, y + h - 4, inner); }
  for (int j = y + 5; j < y + h - 4; j += 3) { g_px(x + 3, j, inner); g_px(x + w - 4, j, inner); }
}

static void wx_icon(int x, int y, const World *w, const Plan *p, uint8_t bg) {  // 12 x 12
  const uint8_t Y = HX(0xFFFF00), G = HX(0xAAAAAA), Wt = C_WHITE, B = HX(0x55AAFF);
  switch (w->wx) {
    case WX_SUN:
      if (p->phase == PH_NIGHT) { g_disc(x + 6, y + 6, 5, Y); g_disc(x + 9, y + 4, 4, bg); return; }
      g_disc(x + 6, y + 6, 3, Y);
      for (int k = 0; k < 8; k++) { int32_t a = k * 8192; g_px(x + 6 + (icos(a) * 5 >> 16), y + 6 + (isin(a) * 5 >> 16), Y); }
      return;
    case WX_CLOUD: g_disc(x + 4, y + 7, 3, Wt); g_disc(x + 8, y + 6, 4, Wt); g_rect(x + 1, y + 8, 11, 3, Wt); return;
    case WX_RAIN:
      g_disc(x + 4, y + 4, 3, G); g_disc(x + 8, y + 3, 3, G); g_rect(x + 1, y + 5, 10, 2, G);
      for (int k = 0; k < 3; k++) g_line(x + 2 + k * 4, y + 8, x + 1 + k * 4, y + 11, B);
      return;
    case WX_STORM:
      g_disc(x + 4, y + 4, 3, G); g_disc(x + 8, y + 3, 3, G); g_rect(x + 1, y + 5, 10, 2, G);
      g_line(x + 7, y + 6, x + 5, y + 9, Y); g_line(x + 5, y + 9, x + 7, y + 9, Y); g_line(x + 7, y + 9, x + 5, y + 12, Y);
      return;
    case WX_SNOW:
      g_line(x + 6, y, x + 6, y + 12, Wt); g_line(x, y + 6, x + 12, y + 6, Wt);
      g_line(x + 2, y + 2, x + 10, y + 10, Wt); g_line(x + 10, y + 2, x + 2, y + 10, Wt);
      return;
  }
}

// 1.1: a festive ribbon with the holiday's name under the clock (still frames, half of the time), so you
// know why the garden is full of maypoles today. The characters draw after the HUD, so they stay in front.
static void ribbon(int W, int y, const char *name) {
  int tw = g_text_w(name, 2), w = tw + 20, x = (W - w) / 2, h = 18;
  const uint8_t R = HX(0xAA0000), R2 = HX(0xFF0000), GOLD = HX(0xFFFF00);
  for (int k = 0; k < 6; k++) {  // swallowtail ends folded behind
    g_rect(x - 10 + k, y + 4 + (k > 2 ? 5 - k : k), 1, h - 2 * (k > 2 ? 5 - k : k) - 0, C_BLACK);
    g_rect(x + w + 4 - k, y + 4 + (k > 2 ? 5 - k : k), 1, h - 2 * (k > 2 ? 5 - k : k) - 0, C_BLACK);
  }
  g_rect(x - 8, y + 5, 10, h - 2, R); g_rect(x + w - 2, y + 5, 10, h - 2, R);
  g_px(x - 8, y + 5 + (h - 2) / 2, C_BLACK); g_px(x + w + 7, y + 5 + (h - 2) / 2, C_BLACK);
  g_rect(x - 1, y - 1, w + 2, h + 2, C_BLACK);
  g_rect(x, y, w, h, R2);
  g_rect(x, y + 1, w, 1, GOLD); g_rect(x, y + h - 2, w, 1, GOLD);
  for (int i = x + 3; i < x + w - 3; i += 4) { g_px(i, y + 3, HX(0xFFAA00)); g_px(i + 2, y + h - 4, HX(0xFFAA00)); }
  g_text(name, x + 10, y + 2, 2, C_WHITE, C_BLACK);
}

void hud_draw(int W, int H, bool round, const World *w, const Plan *p) {
  ClockGeo g;
  hud_layout(W, H, round, &g);
  int hh = w->minute_of_day / 60, mm = w->minute_of_day % 60;
  if (!g_clock_24h) { hh %= 12; if (hh == 0) hh = 12; }
  int d[4] = {hh / 10, hh % 10, mm / 10, mm % 10};

  frame(g.x, g.y, g.w, g.h, PANEL_BG, PANEL_IN);
  for (int i = 0; i < 4; i++) {
    if (i == 0 && d[0] == 0 && !g_clock_24h) continue;
    uint8_t fill = g_hudfx.col[i] ? g_hudfx.col[i] : C_WHITE;
    uint8_t hi = fill == C_WHITE ? HX(0xAAFFFF) : C_WHITE;
    glyph(DIG[d[i]], 10, g.dig_x[i] + g_hudfx.dx[i], g.dig_y + g_hudfx.dy[i], g.px, fill, hi);
  }
  {
    uint8_t c = g_hudfx.col[4] ? g_hudfx.col[4] : HX(0xFF0000);
    glyph(COLON, 10, g.colon_x + g_hudfx.dx[4], g.dig_y + g_hudfx.dy[4], g.px, c, HX(0xFFAAAA));
  }

  char dow[4], day[4], tag[24];
  snprintf(dow, sizeof dow, "%s", DOW[w->dow % 7]);
  snprintf(day, sizeof day, "%d", w->mday);
  frame(g.tab_x, g.tab_y, g.tab_w, g.tab_h, TAB_BG, HX(0xFF5555));
  bool known = w->temp_c > -99;
  int tc = !known ? 0 : g_temp_f ? (w->temp_c * 9 + 160 + (w->temp_c >= 0 ? 2 : -2)) / 5 : w->temp_c;
  if (round) {
    if (known) snprintf(tag, sizeof tag, "%s %s %d\177", dow, day, tc); else snprintf(tag, sizeof tag, "%s %s", dow, day);
    int tw = g_text_w(tag, 2) + 16, tx = g.tab_x + (g.tab_w - tw) / 2;
    g_text(tag, tx, g.tab_y + 4, 2, C_WHITE, C_BLACK);
    wx_icon(tx + tw - 12, g.tab_y + 5, w, p, TAB_BG);
  } else {
    g_text(dow, g.tab_x + (g.tab_w - g_text_w(dow, 2)) / 2 + 1, g.tab_y + 7, 2, C_WHITE, C_BLACK);
    g_text(day, g.tab_x + (g.tab_w - g_text_w(day, 2)) / 2 + 1, g.tab_y + 29, 2, HX(0xFFFF55), C_BLACK);
    // weather tag hanging under the clock panel's right end
    if (known) snprintf(tag, sizeof tag, "%d\177", tc); else tag[0] = 0;
    int ww = 18 + (tag[0] ? g_text_w(tag, 2) + 3 : 0), wy = g.y + g.h;
    int wx = g.x + g.w - ww - 6;
    g_rect(wx + 5, wy - 1, 2, 4, C_BLACK); g_rect(wx + ww - 7, wy - 1, 2, 4, C_BLACK);
    frame(wx, wy + 2, ww, 20, PANEL_BG, PANEL_IN);
    wx_icon(wx + 4, wy + 6, w, p, PANEL_BG);
    if (tag[0]) g_text(tag, wx + 18, wy + 6, 2, C_WHITE, C_BLACK);
  }
}

// drawn last (over the holiday garlands and bunting); still frames only, half of the time
void hud_ribbon(int W, int H, bool round, const World *w) {
  if (w->look || w->holiday == HOL_NONE || (w->minute_of_day % 10) >= 5) return;
  const char *nm = holiday_short(w->holiday);
  if (!nm[0]) return;
  ClockGeo g;
  hud_layout(W, H, round, &g);
  ribbon(W, g.bottom + 4, nm);
}
