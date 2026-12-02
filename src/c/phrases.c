// The phrase library: what Doggy and Kitty say on a glance. English for everyone, with a pinch of
// Čapek and Czech. Every line fits the 2x speech bubble: at most 2 lines of 14 characters (the bubble
// splits at the space nearest the middle). Live data: @T time, @C temperature, @S steps %, @D weekday.
// Font: A-Z 0-9 : - ! ? . , ' + % / * = space, \177 degree, \001 heart, \002 note.
//
// Selection (no line comes back within ~20 glances):
//   odd glances  -> the big general pool (jokes, wordplay, talking to you, Čapek, toys), stepped through
//                   with a stride coprime to its size, so it cycles through every line before repeating;
//   even glances -> one of the context groups that apply now (time of day, weekday, weather, season,
//                   steps, sleep, battery, phone, music, holiday, scene...), taken in turn; inside a group
//                   the lines are stepped the same way.
#include "story.h"

extern bool g_clock_24h;
extern bool g_temp_f;

#define HEART "\001"
#define NOTE "\002"

// The lines live in a raw resource (flash), not in app RAM: tools/phrases/phrase_lines.h is the source,
// tools/phrases/gen.sh packs it into resources/data/phrases.bin and the offsets in phrases_off.h.
// A group = an offset into that blob + its line count; lines are NUL-separated.
#include "phrases_off.h"
typedef struct { uint16_t off; uint8_t n; } Group;
#define GROUP(name, count) static const Group name = {name##_OFF, count}
#ifdef HOST_STUB
#include "../../tools/phrases/phrase_lines.h"
static char s_blob[PHRASES_SIZE];
static void blob_read(int off, char *buf, int len) {
  static bool init;
  if (!init) {
    init = true;
#define X(n) memcpy(s_blob + n##_OFF, n##_L, sizeof n##_L);
    PHRASE_GROUPS(X)
#undef X
  }
  if (off + len > PHRASES_SIZE) len = PHRASES_SIZE - off;
  memcpy(buf, s_blob + off, len > 0 ? len : 0);
}
#else
static void blob_read(int off, char *buf, int len) {
  ResHandle h = resource_get_handle(RESOURCE_ID_PHRASES);
  int size = (int)resource_size(h);
  if (off + len > size) len = size - off;
  if (len > 0) resource_load_byte_range(h, (uint32_t)off, (uint8_t *)buf, (size_t)len);
}
#endif
// line k of a group, copied into one of two small buffers
static const char *nth(const Group *g, int k) {
  static char buf[2][64];
  static int which;
  char *out = buf[which ^= 1];
  char chunk[32];
  int off = g->off, o = 0;
  while (k > 0) {  // skip k lines
    blob_read(off, chunk, sizeof chunk);
    for (int i = 0; i < (int)sizeof chunk && k > 0; i++, off++) if (!chunk[i]) k--;
  }
  blob_read(off, out, 63);
  out[63] = 0;
  (void)o;
  return out;
}

// ---------------------------------------------------------------- the general pool
GROUP(GEN, 33);

GROUP(YOU, 17);

GROUP(CAPEK, 17);

GROUP(TOYS, 8);

// ---------------------------------------------------------------- context groups
GROUP(MORN, 11);
GROUP(AFTN, 9);
GROUP(EVE, 9);
GROUP(NIGHT, 21);

GROUP(MON, 6);
GROUP(FRI, 6);
GROUP(WKND, 7);
GROUP(MIDW, 5);

GROUP(RAIN, 9);
GROUP(STORM, 5);
GROUP(SNOW, 8);
GROUP(HOT, 7);
GROUP(COLD, 7);
GROUP(MILD, 4);
GROUP(SUN, 5);
GROUP(FOG, 4);
GROUP(WIND, 5);

GROUP(SPRING, 5);
GROUP(SUMMER, 5);
GROUP(AUTUMN, 5);
GROUP(WINTER, 5);

GROUP(STEPHI, 7);
GROUP(STEPLO, 7);
GROUP(SLEEPBAD, 6);
GROUP(SLEEPOK, 4);
GROUP(BATT, 6);
GROUP(PHONE, 6);
GROUP(MUSIC, 7);

GROUP(BEACH, 6);
GROUP(FOREST, 5);
GROUP(HOME, 5);
GROUP(ROBOT, 7);

GROUP(XMAS, 6);
GROUP(MIKULAS, 4);
GROUP(NYE, 5);
GROUP(EASTER, 5);
GROUP(OCT28, 4);
GROUP(HALLOW, 5);
GROUP(VALEN, 5);
GROUP(JULY4, 4);
GROUP(CANADA, 4);
GROUP(THANKS, 4);
GROUP(RUR, 5);
GROUP(SWEDE, 8);
GROUP(VALB, 5);
GROUP(SEDAY, 4);
GROUP(MIDS, 6);
GROUP(KRAFT, 5);
GROUP(KANEL, 4);
GROUP(LUCIA, 5);
GROUP(SEMLA, 4);
GROUP(PATR, 4);
GROUP(LUNAR, 4);
GROUP(PARTY, 4);
GROUP(ANNIV, 4);

// ---------------------------------------------------------------- selection
static uint32_t phash(uint32_t x) { x ^= x >> 16; x *= 0x45d9f3bU; x ^= x >> 16; x *= 0x45d9f3bU; x ^= x >> 16; return x; }
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
// k-th line of an n-line cycle, starting at a salted offset: all n lines before any repeats
static int step_line(uint32_t k, int n, uint32_t salt) {
  static const uint8_t ST[6] = {7, 11, 13, 17, 19, 23};
  int s = 1;
  for (int i = 0; i < 6; i++) if (gcd(ST[i], n) == 1) { s = ST[i]; break; }
  return (int)(((uint64_t)k * (uint32_t)s + salt) % (uint32_t)n);
}

static const char *const DAYS[7] = {"SUNDAY", "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY"};
static char s_buf[48];
// expand @T @C @S @D @Y
static const char *expand(const char *src, const World *w) {
  if (!strchr(src, '@')) return src;
  char *o = s_buf, *end = s_buf + sizeof s_buf - 1;
  for (const char *p = src; *p && o < end; p++) {
    char tmp[16]; tmp[0] = 0;
    if (*p == '@' && p[1]) {
      switch (*++p) {
        case 'T': {
          int h = w->minute_of_day / 60, m = w->minute_of_day % 60;
          if (!g_clock_24h) { h %= 12; if (!h) h = 12; }
          snprintf(tmp, sizeof tmp, "%d:%02d", h, m); break;
        }
        case 'C': {
          int c = w->temp_c;
          if (g_temp_f) c = (c * 9 + 160 + (c >= 0 ? 2 : -2)) / 5;
          snprintf(tmp, sizeof tmp, "%d\177", a_clamp(c, -99, 199)); break;
        }
        case 'S': snprintf(tmp, sizeof tmp, "%d%%", a_clamp(w->steps_pct, 0, 999)); break;
        case 'D': snprintf(tmp, sizeof tmp, "%s", DAYS[((w->dow % 7) + 7) % 7]); break;
        case 'Y': snprintf(tmp, sizeof tmp, "%d", a_clamp(w->year + (w->mon == 12 ? 1 : 0), 0, 9999)); break;
        default: tmp[0] = *p; tmp[1] = 0; break;
      }
      for (char *q = tmp; *q && o < end; q++) *o++ = *q;
    } else *o++ = *p;
  }
  *o = 0;
  return s_buf;
}

static int ctx_groups(const World *w, const Plan *p, const Group **g) {
  int n = 0;
  int m = w->minute_of_day, h = m / 60;
  // holidays first (twice: they come up often on their day)
  const Group *hol = NULL;
  switch (w->holiday) {
    case HOL_XMAS: hol = &XMAS; break;
    case HOL_MIKULAS: hol = &MIKULAS; break;
    case HOL_NYE: hol = &NYE; break;
    case HOL_EASTER: hol = &EASTER; break;
    case HOL_OCT28: hol = &OCT28; break;
    case HOL_HALLOWEEN: hol = &HALLOW; break;
    case HOL_VALENTINE: hol = &VALEN; break;
    case HOL_JULY4: hol = &JULY4; break;
    case HOL_CANADA: hol = &CANADA; break;
    case HOL_THANKS: hol = &THANKS; break;
    case HOL_RUR: hol = &RUR; break;
    case HOL_VALBORG: hol = &VALB; break;
    case HOL_SE_DAY: hol = &SEDAY; break;
    case HOL_MIDSOMMAR: hol = &MIDS; break;
    case HOL_KRAFTSKIVA: hol = &KRAFT; break;
    case HOL_KANELBULLE: hol = &KANEL; break;
    case HOL_LUCIA: hol = &LUCIA; break;
    case HOL_SEMLA: hol = &SEMLA; break;
    case HOL_PATRICK: hol = &PATR; break;
    case HOL_LUNAR: hol = &LUNAR; break;
    default: break;
  }
  if (p->act == ACT_PARTY) hol = &PARTY;
  if (p->act == ACT_ANNIV) hol = &ANNIV;
  if (hol) { g[n++] = hol; g[n++] = hol; }
  // time of day
  bool sleeping = p->act == ACT_SLEEP;
  if (sleeping || h >= 22 || h < 5) g[n++] = &NIGHT;
  else if (h < 11) g[n++] = &MORN;
  else if (h < 17) g[n++] = &AFTN;
  else g[n++] = &EVE;
  if (sleeping) return n;  // night in bed: gentle lines only
  // weekday
  int d = ((w->dow % 7) + 7) % 7;
  g[n++] = d == 1 ? &MON : d == 5 ? &FRI : (d == 0 || d == 6) ? &WKND : &MIDW;
  // weather and temperature
  if (w->wx == WX_STORM) g[n++] = &STORM;
  else if (w->wx == WX_RAIN) g[n++] = &RAIN;
  else if (w->wx == WX_SNOW) g[n++] = &SNOW;
  else if (p->fog) g[n++] = &FOG;
  else if (w->wx == WX_SUN && p->phase == PH_DAY) g[n++] = &SUN;
  if (w->temp_c > -99) g[n++] = w->temp_c >= 26 ? &HOT : w->temp_c <= 3 ? &COLD : &MILD;
  if (w->wind_ms >= 7) g[n++] = &WIND;
  static const Group *const SEAS[4] = {&WINTER, &SPRING, &SUMMER, &AUTUMN};
  g[n++] = SEAS[p->season & 3];
  // body and devices
  if (w->steps_pct >= 110 && h >= 11) g[n++] = &STEPHI;
  else if (w->steps_pct < 50 && h >= 13) g[n++] = &STEPLO;
  if (h < 11 && w->sleep_score > 0) g[n++] = w->sleep_score < 50 ? &SLEEPBAD : w->sleep_score >= 80 ? &SLEEPOK : &MORN;
  if (w->battery_pct < 20 && !w->charging) { g[n++] = &BATT; g[n++] = &BATT; }
  if (!w->phone) { g[n++] = &PHONE; g[n++] = &PHONE; }
  if (w->music) { g[n++] = &MUSIC; g[n++] = &MUSIC; }
  // where we are
  if (p->scene == SC_BEACH) g[n++] = &BEACH;
  else if (p->scene == SC_FOREST) g[n++] = &FOREST;
  else if (p->scene == SC_HOME) g[n++] = &HOME;
  if (p->robot || has_toy(w, TOY_ROBOT)) g[n++] = &ROBOT;
  return n;
}

const char *phrase_pick(const World *w, const Plan *p) {
  uint32_t gl = w->glance;
  uint32_t salt = phash((uint32_t)w->mday * 31u + (uint32_t)w->mon);
  // asleep in bed: no jokes about zoomies, only night lines (the even glances' context groups include NIGHT too)
  // (every glance steps through NIGHT on its own; 1.0.0 split odd/even and two walks met head-on)
  if (p->act == ACT_SLEEP) return expand(nth(&NIGHT, step_line(gl, NIGHT.n, salt % (uint32_t)NIGHT.n)), w);
  if (gl & 1) {  // the general pool: GEN + YOU + CAPEK (+ TOYS once a few are unlocked)
    int ntoy = 0;
    for (int t = 0; t < TOY_COUNT; t++) ntoy += has_toy(w, (ToyId)t);
    const Group *G[5] = {&GEN, &YOU, &CAPEK, &SWEDE, &TOYS};  // 1.1: a pinch of Swedish for everyone
    int ng = ntoy >= 3 ? 5 : 4, total = 0;
    for (int i = 0; i < ng; i++) total += G[i]->n;
    int k = step_line(gl / 2, total, salt % (uint32_t)total);
    for (int i = 0; i < ng; i++) { if (k < G[i]->n) return expand(nth(G[i], k), w); k -= G[i]->n; }
    return expand(nth(&GEN, 0), w);
  }
  const Group *g[24];
  int n = ctx_groups(w, p, g);
  uint32_t m = gl / 2;
  int slot = (int)(m % (uint32_t)n);
  const Group *grp = g[slot];
  // how many times this group came round before (a group may hold several slots)
  int cnt = 0, before = 0;
  for (int i = 0; i < n; i++) if (g[i] == grp) { cnt++; if (i < slot) before++; }
  uint32_t j = (m / (uint32_t)n) * (uint32_t)cnt + (uint32_t)before;
  return expand(nth(grp, step_line(j, grp->n, phash((uint32_t)grp->n * 7919u) ^ salt)), w);
}

#ifdef STORY_HOST
// host check: line k of group i, raw (the checker expands the worst cases itself)
const char *phrase_line(int i, int k, int *n) {
  static const Group *const ALL[] = {&GEN, &YOU, &CAPEK, &TOYS, &MORN, &AFTN, &EVE, &NIGHT, &MON, &FRI, &WKND, &MIDW, &RAIN, &STORM,
    &SNOW, &HOT, &COLD, &MILD, &SUN, &FOG, &WIND, &SPRING, &SUMMER, &AUTUMN, &WINTER, &STEPHI, &STEPLO, &SLEEPBAD, &SLEEPOK,
    &BATT, &PHONE, &MUSIC, &BEACH, &FOREST, &HOME, &ROBOT, &XMAS, &MIKULAS, &NYE, &EASTER, &OCT28, &HALLOW, &VALEN, &JULY4,
    &CANADA, &THANKS, &RUR, &PARTY, &ANNIV, &SWEDE, &VALB, &SEDAY, &MIDS, &KRAFT, &KANEL, &LUCIA, &SEMLA, &PATR, &LUNAR};
  if (i < 0 || i >= (int)(sizeof ALL / sizeof ALL[0])) return NULL;
  *n = ALL[i]->n;
  return k < ALL[i]->n ? nth(ALL[i], k) : NULL;
}
#endif
