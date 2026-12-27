// Doggy & Kitty — a watchface after Josef Čapek's Pejsek a kočička (1929).
// Core: gathers every input, persists wear time and settings, triggers short animations when the
// wearer looks (wrist up), taps or lights the screen, and draws the scene straight into the frame buffer.
#include <pebble.h>
#include "world.h"

bool g_clock_24h = true;
bool g_temp_f = false;

// ------------------------------------------------------------------ settings (persisted)
typedef struct {
  uint8_t trigger;   // bit0 look (wrist up), bit1 tap, bit2 backlight
  uint8_t anim_s;    // animation length in seconds
  uint8_t bubbles;   // speech bubbles on a look
  uint8_t hol;       // holiday sets: bit0 Czech, bit1 US, bit2 Canada, bit3 Sweden
  uint8_t units;     // 0 = like the phone, 1 = Celsius, 2 = Fahrenheit
  uint8_t quiet_anim; // 1 = keep animating during Quiet Time; 0 (default) = pause (this byte was the showcase tour, always 0)
  uint8_t clock;     // 0 = like the watch, 1 = 24 h, 2 = 12 h
  uint8_t ver;       // SET_VER; it was fps (10) before 1.2, when the Swedish days had no switch
} Settings;
#define SET_VER 12

enum { PK_FORMAT = 1, PK_SETTINGS = 2, PK_WORN = 3, PK_WEATHER = 4, PK_GLANCE = 5, PK_SEEN = 6, PK_PACK = 7 };
#define PACK_ID 11  // bump with every story pack: 11 = 1.1 (the first run of a new pack restarts its 14 priority days)
#define FORMAT_VERSION 1

typedef struct {
  int16_t temp_c10; uint8_t cond; uint8_t unit_f;
  uint16_t wind10; uint8_t humidity; uint8_t known;
  int32_t sunrise, sunset;  // epoch seconds, 0 = unknown
} WeatherCache;

static Settings s_set;
static WeatherCache s_wx;
static uint32_t s_worn_s;      // seconds this face has been on the watch
static bool s_music;
static uint16_t s_glance;      // glances so far
static uint32_t s_seen;        // toys already unwrapped in front of the wearer
static int16_t s_celebrate = -1;
static int32_t s_pack_day;     // day number (time/86400) this pack first ran
static int32_t s_pack_glance;  // glances since this pack first ran

static void settings_default(void) { s_set = (Settings){3, 6, 1, 15, 0, 0, 0, SET_VER}; }
static void save_all(void) {
  persist_write_int(PK_FORMAT, FORMAT_VERSION);
  persist_write_data(PK_SETTINGS, &s_set, sizeof s_set);
  persist_write_int(PK_WORN, (int32_t)s_worn_s);
  persist_write_data(PK_WEATHER, &s_wx, sizeof s_wx);
  persist_write_int(PK_GLANCE, s_glance);
  persist_write_int(PK_SEEN, (int32_t)s_seen);
  { int32_t pk[3] = {PACK_ID, s_pack_day, s_pack_glance}; persist_write_data(PK_PACK, pk, sizeof pk); }
}
static void load_all(void) {
  settings_default();
  memset(&s_wx, 0, sizeof s_wx);
  if (persist_read_int(PK_FORMAT) != FORMAT_VERSION) return;
  if (persist_exists(PK_SETTINGS)) persist_read_data(PK_SETTINGS, &s_set, sizeof s_set);
  if (s_set.ver != SET_VER) { s_set.hol |= 8; s_set.ver = SET_VER; }
  if (persist_exists(PK_WORN)) s_worn_s = (uint32_t)persist_read_int(PK_WORN);
  if (persist_exists(PK_WEATHER)) persist_read_data(PK_WEATHER, &s_wx, sizeof s_wx);
  if (persist_exists(PK_GLANCE)) s_glance = (uint16_t)persist_read_int(PK_GLANCE);
  if (persist_exists(PK_SEEN)) s_seen = (uint32_t)persist_read_int(PK_SEEN);
  else s_seen = toys_unlocked((int)(s_worn_s / 3600)) & ~((1u << TOY_KITE) | (1u << TOY_BUBBLES));  // upgrade: show recent ones
  {  // the story pack's priority window: remember the first day this pack ran
    int32_t pk[3] = {0, 0, 0};
    if (persist_exists(PK_PACK)) persist_read_data(PK_PACK, pk, sizeof pk);
    if (pk[0] != PACK_ID) { pk[0] = PACK_ID; pk[1] = (int32_t)(time(NULL) / 86400); pk[2] = 0; persist_write_data(PK_PACK, pk, sizeof pk); }
    s_pack_day = pk[1];
    s_pack_glance = pk[2];
  }
  if (s_set.anim_s < 3 || s_set.anim_s > 12) s_set.anim_s = 6;
}

// ------------------------------------------------------------------ cached inputs
static Window *s_window;
static Layer *s_canvas;
static int s_steps_pct = 70, s_sleep_score = 75;
static BatteryChargeState s_batt;
static bool s_phone = true;
static int s_nudge;

static int clampi(int v, int a, int b) { return v < a ? a : v > b ? b : v; }

static void read_health(void) {
#if defined(PBL_HEALTH)
  time_t now = time(NULL), day = time_start_of_today();
  int steps = (int)health_service_sum_today(HealthMetricStepCount);
  int typical = 0;
  if (health_service_metric_averaged_accessible(HealthMetricStepCount, day, now, HealthServiceTimeScopeDaily) &
      HealthServiceAccessibilityMaskAvailable)
    typical = (int)health_service_sum_averaged(HealthMetricStepCount, day, now, HealthServiceTimeScopeDaily);
  if (typical < 300) {  // no history yet: assume about 6000 steps spread over 07:00-21:00
    struct tm *t = localtime(&now);
    int m = t->tm_hour * 60 + t->tm_min - 7 * 60;
    typical = 6000 * clampi(m, 30, 14 * 60) / (14 * 60);
  }
  s_steps_pct = clampi(steps * 100 / (typical > 0 ? typical : 1), 0, 400);
  int sleep_s = (int)health_service_sum_today(HealthMetricSleepSeconds);
  s_sleep_score = sleep_s > 0 ? clampi(sleep_s * 100 / (450 * 60), 0, 100) : 75;
#endif
}

// moon phase 0..999 (0 = new, 500 = full) from a known new moon: 2000-01-06 18:14 UTC
static int moon_pm(time_t now) {
  const int64_t ref = 947182440LL, syn = 2551443LL;  // synodic month in seconds (29.530588 d)
  int64_t d = ((int64_t)now - ref) % syn;
  if (d < 0) d += syn;
  return (int)(d * 1000 / syn);
}

// sunrise/sunset in minutes; weather plugin times when known, else a mid-European estimate by month
static void sun_times(const struct tm *t, int *sr, int *ss) {
  if (s_wx.sunrise > 0 && s_wx.sunset > 0) {
    time_t a = s_wx.sunrise, b = s_wx.sunset;
    struct tm *x = localtime(&a); *sr = x->tm_hour * 60 + x->tm_min;
    x = localtime(&b); *ss = x->tm_hour * 60 + x->tm_min;
    if (*ss > *sr + 120) return;
  }
  // a = (mon - 6.5)/12 turn; sunrise 6.4 - 1.6 cos a h, sunset 18.6 + 2.6 cos a h
  int32_t ang = (int32_t)((t->tm_mon + 1) * 2 - 13) * TRIG_MAX_ANGLE / 24;
  int32_t c = cos_lookup(ang);  // x65535
  *sr = 384 - (int)(96 * c / TRIG_MAX_RATIO);
  *ss = 1116 + (int)(156 * c / TRIG_MAX_RATIO);
}

#define FPS 10

// ------------------------------------------------------------------ animation
static bool s_anim;
static int32_t s_anim_base;      // t_ms at the still frame where the animation started
static uint64_t s_anim_start;    // wall ms
static bool s_anim_look;
static bool s_by_raise;          // began with a wrist raise, so it ends when the arm comes down
static AppTimer *s_timer;
static uint32_t s_frames, s_render_ms;
static time_t s_last_trigger;

static uint64_t now_ms(void) {
  static uint64_t last, skew;  // the wall clock can step back; an animation must not wait until it catches up
  time_t s; uint16_t ms;
  time_ms(&s, &ms);
  uint64_t v = (uint64_t)s * 1000 + ms + skew;
  if (v < last) { skew += last - v; v = last; }
  last = v;
  return v;
}

static int32_t still_t(void) {  // a different still pose every minute
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  return (int32_t)((t->tm_hour * 60 + t->tm_min) % 97) * 1370 + 600;
}

static void build_world(World *w) {
  memset(w, 0, sizeof *w);
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  w->minute_of_day = t->tm_hour * 60 + t->tm_min;
  w->mday = t->tm_mday; w->mon = t->tm_mon + 1; w->year = t->tm_year + 1900; w->dow = t->tm_wday;
  sun_times(t, &w->sunrise_min, &w->sunset_min);
  if (s_wx.known) {
    static const Weather MAP[9] = {WX_SUN, WX_CLOUD, WX_CLOUD, WX_RAIN, WX_RAIN, WX_SNOW, WX_SNOW, WX_RAIN, WX_CLOUD};
    w->wx = MAP[s_wx.cond < 9 ? s_wx.cond : 8];
    if (s_wx.cond == 4 && s_wx.wind10 >= 100) w->wx = WX_STORM;
    int c10 = s_wx.temp_c10;
    w->temp_c = c10 >= 0 ? (c10 + 5) / 10 : -((-c10 + 5) / 10);
    w->wind_ms = s_wx.wind10 / 10;
    w->humidity = s_wx.humidity;
  } else {
    w->wx = WX_SUN; w->temp_c = -999; w->wind_ms = 2; w->humidity = 40;
  }
  w->moon_pm = moon_pm(now);
  w->steps_pct = s_steps_pct;
  w->sleep_score = s_sleep_score;
  w->battery_pct = s_batt.charge_percent;
  w->charging = s_batt.is_charging;
  w->phone = s_phone;
  w->quiet = quiet_time_is_active();
  w->music = s_music;
  w->worn_hours = (int)(s_worn_s / 3600);
  w->unlocked = toys_unlocked(w->worn_hours);
  Holiday h = holiday_for(w->year, w->mon, w->mday);
  bool cz = s_set.hol & 1, us = s_set.hol & 2, ca = s_set.hol & 4, se = s_set.hol & 8;
  if ((h == HOL_EASTER || h == HOL_OCT28 || h == HOL_MIKULAS || h == HOL_RUR) && !cz) h = HOL_NONE;
  if ((h == HOL_VALENTINE || h == HOL_JULY4 || h == HOL_HALLOWEEN) && !us) h = HOL_NONE;
  if (h >= HOL_VALBORG && h <= HOL_SEMLA && !se) h = HOL_NONE;
  if (h == HOL_CANADA && !ca) h = HOL_NONE;
  if (h == HOL_THANKS && ((w->mon == 11 && !us) || (w->mon == 10 && !ca))) h = HOL_NONE;
  w->holiday = h;
  w->bubbles_on = s_set.bubbles;
  w->nudge = s_nudge;
  w->force_toy = -1;
  w->pack_days = (int16_t)((int32_t)(time(NULL) / 86400) - s_pack_day);
  w->pack_glance = (uint16_t)s_pack_glance;
  // the weather unknown: keep the logic sane, show no number
  int32_t base = s_anim ? s_anim_base : still_t();
  int32_t el = s_anim ? (int32_t)(now_ms() - s_anim_start) : 0;
  w->t_ms = base + el;
  w->look = s_anim;
  w->look_ms = base;
  w->glance = s_glance;
  w->celebrate = s_anim ? s_celebrate : -1;
  w->anim_ms = s_set.anim_s * 1000;
  w->tap = false;
  w->tap_ms = 0;
}

// ------------------------------------------------------------------ drawing
static void next_frame(void *data) { (void)data; s_timer = NULL; layer_mark_dirty(s_canvas); }

static void update_proc(Layer *layer, GContext *ctx) {
  GRect ub = layer_get_unobstructed_bounds(layer);
  GRect full = layer_get_bounds(layer);
  // Timeline Quick View covers the bottom: the world is drawn at full size but lifted by the covered
  // height (its sky slides behind the clock), so the characters stay visible; the clock stays put.
  int W = full.size.w, H = full.size.h, lift = full.size.h - ub.size.h;
  if (lift < 0) lift = 0;
  bool round = PBL_IF_ROUND_ELSE(true, false);
  uint64_t t0 = now_ms();
  World w;
  build_world(&w);
  int real_temp = w.temp_c;
  if (real_temp == -999) w.temp_c = 18;  // logic default while the weather is unknown
  Plan p;
  plan_make(&w, &p);
  if (real_temp == -999) w.temp_c = -999;  // HUD shows no number
  SceneInfo si;
  memset(&si, 0, sizeof si);
  if (!gfx_begin(ctx, GFX_FB)) { if (s_anim && now_ms() - s_anim_start > 15000) s_anim = false; return; }
  if (w.temp_c == -999) w.temp_c = 18;
  gfx_set_base_y(-lift);
  scene_draw(W, H, round, &w, &p, &si);
  memset(&g_hudfx, 0, sizeof g_hudfx);
  act_prepare(W, H, round, &w, &p, &si);
  if (real_temp == -999) w.temp_c = -999;  // HUD shows no number
  gfx_set_base_y(0);
  hud_draw(W, H, round, &w, &p);
  if (real_temp == -999) w.temp_c = 18;
  gfx_set_base_y(-lift);
  act_draw(W, H, round, &w, &p, &si);
  scene_front(W, H, round, &w, &p, &si);
  act_front(W, H, round, &w, &p, &si);
  gfx_set_scale(1, 0, 0);
  gfx_set_base_y(0);
  hud_ribbon(W, H, round, &w);
  if (lift > 0) {  // lifted world: redraw the clock on top so nothing (Zzz, sky effects) covers the time
    if (real_temp == -999) w.temp_c = -999;
    hud_draw(W, H, round, &w, &p);
  }
  gfx_end();
  uint32_t dt = (uint32_t)(now_ms() - t0);
  if (!s_anim) return;
  s_frames++;
  s_render_ms += dt;
  uint32_t el = (uint32_t)(now_ms() - s_anim_start);
  if (el >= (uint32_t)s_set.anim_s * 1000) {
    s_anim = false;
    if (s_celebrate >= 0) { s_seen |= 1u << s_celebrate; s_celebrate = -1; save_all(); }
    APP_LOG(APP_LOG_LEVEL_INFO, "anim %s: %lu frames in %lu ms -> %lu.%lu fps, render avg %lu ms, heap free %u",
            s_anim_look ? "look" : "flick/light", (unsigned long)s_frames, (unsigned long)el,
            (unsigned long)(s_frames * 1000 / (el ? el : 1)), (unsigned long)(s_frames * 10000 / (el ? el : 1) % 10),
            (unsigned long)(s_render_ms / (s_frames ? s_frames : 1)), (unsigned)heap_bytes_free());
    layer_mark_dirty(s_canvas);
    return;
  }
  uint32_t period = 1000 / FPS;
  if (s_timer) app_timer_cancel(s_timer);  // one frame chain only, even when other events redraw mid-animation
  s_timer = app_timer_register(period > dt ? period - dt : 1, next_frame, NULL);
}

static bool s_force_glance;  // "Wave at me now" from the settings page plays even in Quiet Time
static void start_animation(bool look, bool tap) {
  if (s_anim) return;
  // Quiet Time pauses every animation (battery while you sleep), unless the wearer turned that off
  if (quiet_time_is_active() && !s_set.quiet_anim && !s_force_glance) return;
  // no stories while Timeline Quick View covers the screen (the world is lifted; bubbles would hit the clock)
  if (layer_get_unobstructed_bounds(s_canvas).size.h < layer_get_bounds(s_canvas).size.h) return;
  s_glance++;
  {  // a toy unlocked since the last glance gets unwrapped now (oldest first)
    uint32_t fresh = toys_unlocked((int)(s_worn_s / 3600)) & ~s_seen;
    s_celebrate = -1;
    for (int t = 0; t < TOY_COUNT && fresh; t++) if (fresh & (1u << t)) { s_celebrate = t; break; }
  }
  // count the pack's story glances (not toy unwraps), so its first story really is the first one seen
  if (s_celebrate < 0 && s_pack_glance < 30000) s_pack_glance++;
  s_anim = true;
  s_by_raise = false;
  s_anim_look = look;
  (void)tap;
  s_anim_base = still_t();
  s_anim_start = now_ms();
  s_frames = s_render_ms = 0;
  layer_mark_dirty(s_canvas);
}

// ------------------------------------------------------------------ triggers
static bool asleep(void);
static void tap_handler(AccelAxisType axis, int32_t dir) {
  (void)axis; (void)dir;
  if ((s_set.trigger & 2) && !asleep()) start_animation(false, true);
}
static void backlight_handler(bool on) {
  if (on && (s_set.trigger & 4)) start_animation(true, false);
}
static int s_look_run;
static bool s_look_armed = true;
static int s_down_ago = 99;  // accel samples (10 Hz) since the screen last faced away from the eyes
static int s_look_ysum;      // y over the first 3 facing samples
#define RAISE_SAMPLES 20     // a glance: the screen faced away at most 2 s before it turned up
// The forearm comes up when you look, so the watch tilts towards your face (y low). Lying on a desk
// or on the keyboard it leans the other way. Measured on a Time 2 for Kasumi 1.0.4 (2026-12-01): ten
// deliberate glances had y from -742 to +363; every false start while typing had y from +676 to +820.
#define GLANCE_MAX_Y 600  // margin between glances (max +363) and typing (min +676)
static bool asleep(void) {
#if defined(PBL_HEALTH)
  return (health_service_peek_current_activities() & (HealthActivitySleep | HealthActivityRestfulSleep)) != 0;
#else
  return false;
#endif
}
// Looking at the watch: the wrist is raised, so the screen turns from facing away (arm down, at your
// side) to facing up, tilted towards you, and holds still for a moment. A watch lying face up on a
// desk or wobbling while you type never faced away first, so it no longer replays stories (each false
// start would also use up a story and a line from the no-repeat windows). Thresholds in milli-g.
// The arm came down: nobody is looking, so stop drawing. A toy not fully unwrapped waits for the next look.
#define LOW_SAMPLES 8  // 0.8 s with the screen upright or turned away
static void stop_early(void) {
  s_anim = false;
  s_celebrate = -1;
  if (s_timer) { app_timer_cancel(s_timer); s_timer = NULL; }
  APP_LOG(APP_LOG_LEVEL_INFO, "arm lowered");
  layer_mark_dirty(s_canvas);
}
static void accel_handler(AccelData *d, uint32_t n) {
  static int low;
  for (uint32_t i = 0; i < n; i++) {
    if (d[i].did_vibrate) continue;
    int x = d[i].x, z = d[i].z;
    low = z > -250 ? low + 1 : 0;
    if (low == LOW_SAMPLES && s_anim && s_by_raise) stop_early();
    if (z > -400) s_down_ago = 0;
    else if (s_down_ago < 99) s_down_ago++;
    // facing up and held steady: a swinging arm (walking) passes through "facing" only with big jolts
    static int px, pz;
    bool steady = (x - px) * (x - px) + (z - pz) * (z - pz) < 180 * 180;
    px = x; pz = z;
    bool facing = z < -550 && x > -450 && x < 450;
    if (!facing) { s_look_run = 0; s_look_armed = true; continue; }
    if (!steady) { s_look_run = 0; continue; }
    if (s_look_run < 3) s_look_ysum = (s_look_run ? s_look_ysum : 0) + d[i].y;
    if (++s_look_run >= 4 && s_look_armed) {
      s_look_armed = false;
      // 1.0.1 also required the screen to have faced away within 2 s. That missed every glance that
      // started with the watch already face up (arm on a desk, lap or keyboard), so the owner had to
      // shake the wrist. The tilt alone separates glances from typing; a watch lying still on a desk
      // stays "facing" and is not re-armed, so it does not replay either.
      bool raised = s_look_ysum / 3 < GLANCE_MAX_Y;
      (void)RAISE_SAMPLES;
      time_t now = time(NULL);
      if (raised && now - s_last_trigger >= 3 && !asleep()) { s_last_trigger = now; start_animation(true, false); s_by_raise = s_anim; }
    }
  }
}
// Raise-to-look needs the accelerometer stream. Battery: 10 Hz in batches of 10 wakes the watch once a
// second (the SDK's conserving-battery guide). The stream pauses only during Quiet Time (the wearer's
// choice, not the clock); a wrist flick is the system's low-power tap detection.
static bool s_accel_on;
static void update_accel(void) {
  bool want = (s_set.trigger & 1) && !(quiet_time_is_active() && !s_set.quiet_anim);
  if (want == s_accel_on) return;
  s_accel_on = want;
  if (want) {
    accel_data_service_subscribe(10, accel_handler);
    accel_service_set_sampling_rate(ACCEL_SAMPLING_10HZ);
  } else {
    accel_data_service_unsubscribe();
  }
}
static void subscribe_triggers(void) {
  accel_tap_service_unsubscribe();
  backlight_service_unsubscribe();
  if (s_set.trigger & 2) accel_tap_service_subscribe(tap_handler);
  if (s_accel_on) { accel_data_service_unsubscribe(); s_accel_on = false; }
  update_accel();
  if (s_set.trigger & 4) backlight_service_subscribe(backlight_handler);
}

// ------------------------------------------------------------------ services
static void tick(struct tm *t, TimeUnits changed) {
  (void)changed;
  s_worn_s += 60;
  if (t->tm_min % 15 == 0) { read_health(); save_all(); }
  update_accel();
  layer_mark_dirty(s_canvas);
}
static void battery_handler(BatteryChargeState b) { s_batt = b; layer_mark_dirty(s_canvas); }
static void conn_handler(bool c) { s_phone = c; layer_mark_dirty(s_canvas); }
#if defined(PBL_HEALTH)
static void health_handler(HealthEventType e, void *ctx) {
  (void)ctx;
  if (e == HealthEventSignificantUpdate || e == HealthEventSleepUpdate) { read_health(); layer_mark_dirty(s_canvas); }
}
#endif
static void ub_did_change(void *ctx) { (void)ctx; layer_mark_dirty(s_canvas); }

// ------------------------------------------------------------------ phone
static int32_t tint(DictionaryIterator *it, uint32_t key, int32_t def) {
  Tuple *t = dict_find(it, key);
  return t ? t->value->int32 : def;
}
static void apply_clock(void) {
  g_clock_24h = s_set.clock == 1 ? true : s_set.clock == 2 ? false : clock_is_24h_style();
  g_temp_f = s_set.units == 2 || (s_set.units == 0 && s_wx.unit_f);
}
static void inbox(DictionaryIterator *it, void *ctx) {
  (void)ctx;
  if (dict_find(it, MESSAGE_KEY_TEMP_C10)) {
    s_wx.temp_c10 = (int16_t)tint(it, MESSAGE_KEY_TEMP_C10, 180);
    s_wx.cond = (uint8_t)tint(it, MESSAGE_KEY_COND, 0);
    s_wx.unit_f = (uint8_t)tint(it, MESSAGE_KEY_UNIT_F, 0);
    s_wx.wind10 = (uint16_t)tint(it, MESSAGE_KEY_WIND10, 20);
    s_wx.humidity = (uint8_t)tint(it, MESSAGE_KEY_HUMIDITY, 40);
    s_wx.sunrise = tint(it, MESSAGE_KEY_SUNRISE, 0);
    s_wx.sunset = tint(it, MESSAGE_KEY_SUNSET, 0);
    s_wx.known = 1;
    save_all();
  }
  if (dict_find(it, MESSAGE_KEY_MUSIC)) s_music = tint(it, MESSAGE_KEY_MUSIC, 0) != 0;
  if (dict_find(it, MESSAGE_KEY_S_TRIGGER)) {
    s_set.trigger = (uint8_t)tint(it, MESSAGE_KEY_S_TRIGGER, s_set.trigger);
    s_set.anim_s = (uint8_t)clampi(tint(it, MESSAGE_KEY_S_ANIM, s_set.anim_s), 2, 12);
    s_set.bubbles = (uint8_t)tint(it, MESSAGE_KEY_S_BUBBLES, s_set.bubbles);
    s_set.hol = (uint8_t)tint(it, MESSAGE_KEY_S_HOL, s_set.hol);
    s_set.units = (uint8_t)tint(it, MESSAGE_KEY_S_UNITS, s_set.units);
    s_set.clock = (uint8_t)tint(it, MESSAGE_KEY_S_CLOCK, s_set.clock);
    s_set.quiet_anim = tint(it, MESSAGE_KEY_S_QUIET, 1) ? 0 : 1;  // S_QUIET = 1: pause during Quiet Time
    subscribe_triggers();
    save_all();
  }
  if (dict_find(it, MESSAGE_KEY_S_RESET) && tint(it, MESSAGE_KEY_S_RESET, 0) == 1) { s_worn_s = 0; s_seen = 1u << TOY_BALL; s_glance = 0; save_all(); }
  if (dict_find(it, MESSAGE_KEY_DEMO)) { s_nudge++; s_force_glance = true; start_animation(true, false); s_force_glance = false; }
  apply_clock();
  layer_mark_dirty(s_canvas);
}
static void say_hello(void *data) {
  (void)data;
  DictionaryIterator *out;
  if (app_message_outbox_begin(&out) == APP_MSG_OK) {
    dict_write_int8(out, MESSAGE_KEY_HELLO, 1);
    dict_write_int32(out, MESSAGE_KEY_WORN_H, (int32_t)(s_worn_s / 3600));
    app_message_outbox_send();
  }
}

// ------------------------------------------------------------------ app
static void window_load(Window *win) {
  Layer *root = window_get_root_layer(win);
  s_canvas = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas, update_proc);
  layer_add_child(root, s_canvas);
}
static void window_unload(Window *win) { (void)win; layer_destroy(s_canvas); }

static void init(void) {
  load_all();
  apply_clock();
  s_batt = battery_state_service_peek();
  s_phone = connection_service_peek_pebble_app_connection();
  read_health();
  s_window = window_create();
  window_set_background_color(s_window, GColorBlack);
  window_set_window_handlers(s_window, (WindowHandlers){.load = window_load, .unload = window_unload});
  window_stack_push(s_window, false);
  tick_timer_service_subscribe(MINUTE_UNIT, tick);
  subscribe_triggers();
  battery_state_service_subscribe(battery_handler);
  connection_service_subscribe((ConnectionHandlers){.pebble_app_connection_handler = conn_handler});
#if defined(PBL_HEALTH)
  health_service_events_subscribe(health_handler, NULL);
#endif
  unobstructed_area_service_subscribe((UnobstructedAreaHandlers){.did_change = ub_did_change}, NULL);
  app_message_register_inbox_received(inbox);
  app_message_open(256, 64);
  app_timer_register(1500, say_hello, NULL);
  APP_LOG(APP_LOG_LEVEL_INFO, "Doggy & Kitty up: worn %lu h, heap free %u", (unsigned long)(s_worn_s / 3600),
          (unsigned)heap_bytes_free());
}

static void deinit(void) {
  save_all();
  if (s_timer) app_timer_cancel(s_timer);
  window_destroy(s_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
