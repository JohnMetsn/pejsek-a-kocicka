// Inputs -> scene, activity and modifiers. Port of the concept's engine/events/toys resolve().
#include "world.h"

static const uint16_t TOY_H[TOY_COUNT] = {0, 1, 2, 3, 5, 8, 12, 24, 36, 48, 72, 96, 168, 240, 336, 720, 2400, 8760};  // fast at first, then slower
int toy_unlock_hours(ToyId t) { return TOY_H[t]; }
uint32_t toys_unlocked(int h) {
  uint32_t m = 0;
  for (int i = 0; i < TOY_COUNT; i++) if (h >= TOY_H[i]) m |= 1u << i;
  return m;
}

// ---------------------------------------------------------------- calendar
static int dow_of(int y, int m, int d) {  // 0 = Sunday (Sakamoto)
  static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
  if (m < 3) y -= 1;
  return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
}
static void easter(int y, int *mon, int *day) {  // Gregorian Easter Sunday
  int a = y % 19, b = y / 100, c = y % 100, d = b / 4, e = b % 4, f = (b + 8) / 25, g = (b - f + 1) / 3;
  int h = (19 * a + b - d - g + 15) % 30, i = c / 4, k = c % 4, l = (32 + 2 * e + 2 * i - h - k) % 7;
  int m = (a + 11 * h + 22 * l) / 451;
  *mon = (h + l - 7 * m + 114) / 31;
  *day = ((h + l - 7 * m + 114) % 31) + 1;
}
Holiday holiday_for(int y, int m, int d) {
  int em, ed;
  easter(y, &em, &ed);
  if (m == em && (d == ed || d == ed + 1)) return HOL_EASTER;          // Sunday and Monday (pomlázka)
  if (em == 3 && ed == 31 && m == 4 && d == 1) return HOL_EASTER;
  if (m == 10 && d == 28) return HOL_OCT28;
  if (m == 12 && d == 5) return HOL_MIKULAS;
  if (m == 12 && d >= 24 && d <= 26) return HOL_XMAS;
  if (m == 12 && d == 31) return HOL_NYE;
  if (m == 2 && d == 14) return HOL_VALENTINE;
  if (m == 7 && d == 4) return HOL_JULY4;
  if (m == 7 && d == 1) return HOL_CANADA;
  if (m == 10 && d == 31) return HOL_HALLOWEEN;
  if (m == 1 && d == 25) return HOL_RUR;
  if (m == 11 && dow_of(y, m, d) == 4 && d >= 22 && d <= 28) return HOL_THANKS;  // US: 4th Thursday
  if (m == 10 && dow_of(y, m, d) == 1 && d >= 8 && d <= 14) return HOL_THANKS;   // Canada: 2nd Monday
  // 1.1: Swedish days (always on), St Patrick's Day, Lunar New Year
  {  // Semmeldagen: Shrove Tuesday, 47 days before Easter Sunday
    int doy_e = em == 3 ? 59 + ed : 90 + ed, leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    int doy = (m == 1 ? d : m == 2 ? 31 + d : m == 3 ? 59 + leap + d : 0), se = doy_e + leap - 47;
    if (m <= 3 && doy == se) return HOL_SEMLA;
  }
  if (m == 4 && d == 30) return HOL_VALBORG;
  if (m == 6 && d == 6) return HOL_SE_DAY;
  if (m == 6 && dow_of(y, m, d) == 5 && d >= 19 && d <= 25) return HOL_MIDSOMMAR;  // Midsummer Eve
  if (m == 8 && dow_of(y, m, d) == 5 && d >= 8 && d <= 14) return HOL_KRAFTSKIVA;  // a crayfish party: 2nd Friday of August
  if (m == 10 && d == 4) return HOL_KANELBULLE;
  if (m == 12 && d == 13) return HOL_LUCIA;
  if (m == 3 && d == 17) return HOL_PATRICK;
  {  // Lunar New Year (table)
    static const uint8_t LNY[][2] = {{2, 17}, {2, 6}, {1, 26}, {2, 13}, {2, 3}, {1, 23}, {2, 11}, {1, 31}, {2, 19}, {2, 8}};  // 2026..2035
    if (y >= 2026 && y <= 2035 && m == LNY[y - 2026][0] && d == LNY[y - 2026][1]) return HOL_LUNAR;
  }
  return HOL_NONE;
}

// ---------------------------------------------------------------- sky
static void sky3(Plan *p, uint32_t a, uint32_t b, uint32_t c) { p->sky[0] = HX(a); p->sky[1] = HX(b); p->sky[2] = HX(c); }
static void sky_night(Plan *p) { p->phase = PH_NIGHT; sky3(p, 0x000055, 0x000055, 0x0000AA); }

static Phase phase_of(int m, int sr, int ss) {
  if (m < sr - 60 || m >= ss + 72) return PH_NIGHT;
  if (m < sr + 60) return PH_DAWN;
  if (m >= ss - 60) return PH_DUSK;
  return PH_DAY;
}

static void set_act(Plan *p, SceneId s, ActId a) { p->scene = s; p->act = a; }

void plan_make(const World *w, Plan *p) {
  memset(p, 0, sizeof *p);
  const int m = w->minute_of_day;
  p->phase = phase_of(m, w->sunrise_min, w->sunset_min);
  switch (p->phase) {
    case PH_DAY: sky3(p, 0x55AAFF, 0x55AAFF, 0xAAFFFF); break;
    case PH_DAWN: sky3(p, 0xAA55AA, 0xFFAAAA, 0xFFFFAA); break;
    case PH_DUSK: sky3(p, 0x5555AA, 0xFF5555, 0xFFAA55); break;
    default: sky_night(p);
  }
  if (p->phase != PH_NIGHT) {
    if (w->wx == WX_CLOUD) sky3(p, 0xAAAAAA, 0x55AAFF, 0xAAFFFF);
    if (w->wx == WX_RAIN) sky3(p, 0x555555, 0xAAAAAA, 0xAAAAAA);
    if (w->wx == WX_SNOW) sky3(p, 0xAAAAFF, 0xAAAAFF, 0xFFFFFF);
    if (w->wx == WX_STORM) sky3(p, 0x555555, 0xAAAAAA, 0xAAAAAA);
  }
  p->season = w->mon <= 2 || w->mon == 12 ? SEASON_WINTER : w->mon <= 5 ? SEASON_SPRING : w->mon <= 8 ? SEASON_SUMMER : SEASON_AUTUMN;
  p->overcast = w->wx == WX_CLOUD || w->wx == WX_RAIN || w->wx == WX_STORM || w->wx == WX_SNOW;
  p->storm = w->wx == WX_STORM;
  p->fog = w->humidity >= 95 && w->wind_ms < 3 && !p->storm;  // real fog: near-saturated, still air
  p->windy = w->wind_ms >= 4;
  p->toy = TOY_BALL;
  set_act(p, SC_GARDEN, ACT_BALL);

  const Holiday hol = w->holiday;
  const bool night = m >= 22 * 60 || m < 6 * 60 + 30;
  const bool done = false;
  (void)done;

  if (hol == HOL_NYE && (m >= 21 * 60 || m < 60)) { set_act(p, SC_GARDEN, ACT_FIREWORKS); sky_night(p); goto finish; }
  if (night && w->moon_pm >= 450 && w->moon_pm <= 550) { set_act(p, SC_GARDEN, ACT_MOONROOF); sky_night(p); p->big_moon = true; goto finish; }
  if (night) { set_act(p, SC_HOME, ACT_SLEEP); p->night_home = true; goto finish; }

  switch (hol) {
    case HOL_XMAS: set_act(p, SC_HOME, ACT_XMAS); p->evening = m >= 16 * 60; goto finish;
    case HOL_EASTER: if (m >= 8 * 60 + 30 && m < 18 * 60) { set_act(p, SC_GARDEN, ACT_EASTER); goto finish; } break;
    case HOL_OCT28: if (m >= 8 * 60 + 30 && m < 18 * 60) { set_act(p, SC_GARDEN, ACT_FLAGS_CZ); goto finish; } break;
    case HOL_MIKULAS: if (m >= 16 * 60) { set_act(p, SC_HOME, ACT_MIKULAS); p->evening = true; goto finish; } break;
    case HOL_VALENTINE: if (m >= 8 * 60 + 30 && m < 20 * 60) { set_act(p, SC_GARDEN, ACT_VALENTINE); goto finish; } break;
    case HOL_JULY4: if (m >= 8 * 60 + 30) { set_act(p, SC_GARDEN, ACT_JULY4); if (m >= 20 * 60) sky_night(p); else if (p->phase == PH_DUSK) sky3(p, 0x55AAFF, 0x55AAFF, 0xAAFFFF); goto finish; } break;
    case HOL_CANADA: if (m >= 8 * 60 + 30) { set_act(p, SC_GARDEN, ACT_CANADA); if (m >= 20 * 60) sky_night(p); goto finish; } break;
    case HOL_HALLOWEEN: if (m >= 15 * 60) { set_act(p, SC_GARDEN, ACT_HALLOWEEN); p->phase = PH_DUSK; sky3(p, 0x550055, 0xAA5500, 0xFF5500); goto finish; } break;
    case HOL_THANKS: if (m >= 12 * 60) { set_act(p, SC_HOME, ACT_THANKS); p->evening = m >= 16 * 60; goto finish; } break;
    // 1.1
    case HOL_VALBORG: if (m >= 17 * 60) { set_act(p, SC_GARDEN, ACT_VALBORG); if (m >= 20 * 60) sky_night(p); goto finish; } break;  // spring bonfire
    case HOL_SE_DAY: if (m >= 8 * 60 + 30 && m < 20 * 60) { set_act(p, SC_GARDEN, ACT_SE_DAY); goto finish; } break;
    case HOL_MIDSOMMAR: if (m >= 8 * 60 + 30) { set_act(p, SC_GARDEN, ACT_MIDSOMMAR); goto finish; } break;  // the maypole, all day
    case HOL_KRAFTSKIVA: if (m >= 17 * 60) { set_act(p, SC_GARDEN, ACT_KRAFTSKIVA); p->evening = true; if (m >= 20 * 60 + 30) sky_night(p); goto finish; } break;
    case HOL_KANELBULLE: if (m >= 8 * 60 + 30 && m < 20 * 60) { set_act(p, SC_HOME, ACT_KANELBULLE); goto finish; } break;
    case HOL_LUCIA: set_act(p, SC_HOME, ACT_LUCIA); p->evening = m < 9 * 60 || m >= 15 * 60; goto finish;  // candles all day
    case HOL_SEMLA: if (m >= 8 * 60 + 30 && m < 20 * 60) { set_act(p, SC_HOME, ACT_SEMLA); goto finish; } break;
    case HOL_PATRICK: if (m >= 8 * 60 + 30 && m < 21 * 60) { set_act(p, SC_GARDEN, ACT_PATRICK); goto finish; } break;
    case HOL_LUNAR: if (m >= 8 * 60 + 30) { set_act(p, SC_GARDEN, ACT_LUNAR); if (m >= 19 * 60) sky_night(p); goto finish; } break;
    default: break;
  }

  if (m < 8 * 60 + 30) { set_act(p, SC_HOME, w->sleep_score < 50 ? ACT_TIRED : ACT_BREAKFAST); goto finish; }
  if (m >= 18 * 60) {
    if (has_toy(w, TOY_TELESCOPE) && w->wx == WX_SUN && (m >= 21 * 60 || p->phase == PH_NIGHT)) {
      set_act(p, SC_GARDEN, ACT_TOY); p->toy = TOY_TELESCOPE; sky_night(p); goto finish;
    }
    set_act(p, SC_HOME, w->dow == 6 ? ACT_FLOORWASH : ACT_COOK); p->evening = true; goto finish;
  }
  if (!w->phone) { set_act(p, SC_HOME, ACT_LETTER); goto finish; }
  if (w->music) { set_act(p, w->wx == WX_RAIN ? SC_HOME : SC_GARDEN, ACT_DANCE); goto finish; }
  if (w->wx == WX_STORM) { set_act(p, SC_HOME, ACT_STORM); goto finish; }
  if (w->temp_c >= 28 && w->wx != WX_RAIN) { set_act(p, SC_BEACH, ACT_BEACH); goto finish; }
  if (w->wx == WX_SNOW || (w->temp_c <= 0 && p->season == SEASON_WINTER)) {
    set_act(p, SC_WINTER, ACT_SNOW); p->snowing = w->wx == WX_SNOW;
    int parts = 1 + (m - (8 * 60 + 30)) / 120; p->snow_parts = parts > 4 ? 4 : parts < 1 ? 1 : parts; goto finish;
  }
  if (w->wx == WX_RAIN) { set_act(p, SC_GARDEN, ACT_UMBRELLA); p->rain = true; goto finish; }
  if (w->steps_pct >= 100 && m >= 12 * 60) { set_act(p, SC_FOREST, ACT_FOREST); goto finish; }
  if (w->steps_pct < 40 && m >= 14 * 60) {
    if (has_toy(w, TOY_HAMMOCK)) { set_act(p, SC_GARDEN, ACT_TOY); p->toy = TOY_HAMMOCK; }
    else set_act(p, SC_GARDEN, ACT_LAZY);
    goto finish;
  }
  if (w->dow == 6 && m < 12 * 60) { set_act(p, SC_GARDEN, m < 10 * 60 + 30 ? ACT_WASHTUB : ACT_HANGING); goto finish; }

  // a toy activity, reshuffled every 15 minutes
  {
    ToyId opts[TOY_COUNT];
    int n = 0;
    for (int t = 0; t < TOY_COUNT; t++) {
      if (!has_toy(w, (ToyId)t)) continue;
      if (t == TOY_PARTY || t == TOY_ANNIV || t == TOY_ROBOT || t == TOY_TELESCOPE) continue;
      if (t == TOY_KITE && w->wind_ms < 4) continue;
      if (t == TOY_POOL && w->temp_c < 20) continue;
      if (t == TOY_BALLOON && w->wind_ms >= 8) continue;
      opts[n++] = (ToyId)t;
    }
    int slot = m / 15 + w->nudge;
    p->toy = n ? opts[rndn(slot + w->mday * 97, n)] : TOY_BALL;
    p->act = ACT_TOY;
    if (w->worn_hours >= 2400 && w->worn_hours < 2424) p->act = ACT_PARTY;
    if (w->worn_hours >= 8760 && w->worn_hours < 8784) p->act = ACT_ANNIV;
  }

finish:
  if (w->force_toy >= 0 && w->force_toy < TOY_COUNT && p->scene == SC_GARDEN && (p->act == ACT_TOY || p->act == ACT_BALL || p->act == ACT_LAZY)) {
    p->act = ACT_TOY; p->toy = (ToyId)w->force_toy;
    if (p->toy == TOY_TELESCOPE) sky_night(p);
  }
  if (p->act == ACT_TOY && p->toy == TOY_BALL) p->act = ACT_BALL;
  p->robot_lives = has_toy(w, TOY_ROBOT);
  {
    bool outdoors = p->scene == SC_GARDEN || p->scene == SC_FOREST;
    bool visit = rnd16(m / 30 + w->mday * 31) < 7864;
    p->robot = outdoors && p->act != ACT_MOONROOF && (hol == HOL_RUR || p->robot_lives || visit);
  }
  p->hungry = w->battery_pct < 20 && p->act != ACT_SLEEP;
  // the weather applies to every outdoor activity, holidays included (a holiday in the rain still rains)
  if (p->scene == SC_GARDEN || p->scene == SC_FOREST || p->scene == SC_WINTER) {
    if (w->wx == WX_RAIN || w->wx == WX_STORM) p->rain = true;
    if (w->wx == WX_SNOW) p->snowing = true;
  }
}

const char *holiday_name(Holiday h) {
  static const char *const N[HOL_COUNT] = {"", "EASTER", "CZECH INDEPENDENCE DAY", "ST NICHOLAS", "CHRISTMAS", "NEW YEAR'S EVE",
    "VALENTINE'S DAY", "4TH OF JULY", "CANADA DAY", "HALLOWEEN", "THANKSGIVING", "R.U.R. DAY",
    "VALBORG", "SWEDISH NATIONAL DAY", "MIDSOMMAR", "KR\004FTSKIVA", "KANELBULLENS DAG", "LUCIA", "SEMMELDAGEN",
    "ST PATRICK'S DAY", "LUNAR NEW YEAR"};
  return h < HOL_COUNT ? N[h] : "";
}
const char *holiday_short(Holiday h) {
  static const char *const N[HOL_COUNT] = {"", "EASTER", "28 OCTOBER", "MIKULAS", "CHRISTMAS", "NEW YEAR!",
    "VALENTINE", "JULY 4TH", "CANADA DAY", "HALLOWEEN", "THANKS!", "R.U.R. DAY",
    "VALBORG", "SVERIGE!", "MIDSOMMAR", "KR\004FTSKIVA", "KANELBULLE", "LUCIA", "SEMLA!",
    "ST PATRICK", "LUNAR YEAR"};
  return h < HOL_COUNT ? N[h] : "";
}
