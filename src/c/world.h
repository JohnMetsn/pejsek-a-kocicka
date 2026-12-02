// Doggy & Kitty (after Josef Čapek, 1929): shared contract between the core, the scenes and the acts.
// All drawing is in 1:1 screen pixels through gfx.h. Colours are Pebble ARGB8 bytes.
#pragma once
#include <pebble.h>
#include "gfx.h"

// #RRGGBB (channels 00/55/AA/FF) -> ARGB8.  HX(0x55AAFF)
#define HX(rgb) ((uint8_t)(0xC0 | (((((rgb) >> 16) & 255) / 85) << 4) | (((((rgb) >> 8) & 255) / 85) << 2) | (((rgb) & 255) / 85)))
#define C_BLACK 0xC0
#define C_WHITE 0xFF

// ---------------------------------------------------------------- sprites + noise (assets.c)
typedef enum {
  SP_DOG_STAND, SP_DOG_WALK, SP_DOG_ARMUP, SP_DOG_SIT, SP_DOG_LIE,
  SP_CAT_STAND, SP_CAT_WALK, SP_CAT_ARMUP, SP_CAT_SIT, SP_CAT_LIE,
  SP_DOG_RUN, SP_DOG_JUMP, SP_CAT_RUN, SP_CAT_JUMP,  // beta 2 (stories): run stride and leap
  SP_COUNT
} SprId;
const Sprite *spr(SprId id);
// draw a sprite; scale >= 1 (nearest neighbour), flip = mirror horizontally
void g_spr(SprId id, int x, int y, bool flip, int scale);
// the concept's rnd(i) (frac(sin(i*127.1+311.7)*43758.5453)) as 0..65535, i taken mod 1024
int rnd16(int i);
static inline int rndn(int i, int n) { return (int)(((int32_t)rnd16(i) * n) >> 16); }  // floor(rnd(i)*n)
// 5x7 pixel font (A-Z, 0-9, ':', '-', ' ', '!', '?', '.', '\177' = degree, and since beta 2
// ' , + % / * = and '\001' = heart, '\002' = note); sc = scale
int g_text_w(const char *s, int sc);
void g_text(const char *s, int x, int y, int sc, uint8_t col, uint8_t outline);

// ---------------------------------------------------------------- enums
typedef enum { WX_SUN, WX_CLOUD, WX_RAIN, WX_STORM, WX_SNOW } Weather;
typedef enum { PH_NIGHT, PH_DAWN, PH_DAY, PH_DUSK } Phase;
typedef enum { SEASON_WINTER, SEASON_SPRING, SEASON_SUMMER, SEASON_AUTUMN } Season;
typedef enum { SC_GARDEN, SC_BEACH, SC_WINTER, SC_FOREST, SC_HOME } SceneId;
typedef enum {
  HOL_NONE, HOL_EASTER, HOL_OCT28, HOL_MIKULAS, HOL_XMAS, HOL_NYE, HOL_VALENTINE, HOL_JULY4,
  HOL_CANADA, HOL_HALLOWEEN, HOL_THANKS, HOL_RUR,
  // 1.1 (always on): Swedish days, St Patrick's Day, Lunar New Year
  HOL_VALBORG, HOL_SE_DAY, HOL_MIDSOMMAR, HOL_KRAFTSKIVA, HOL_KANELBULLE, HOL_LUCIA, HOL_SEMLA,
  HOL_PATRICK, HOL_LUNAR, HOL_COUNT
} Holiday;
typedef enum {
  TOY_BALL, TOY_BUBBLES, TOY_KITE, TOY_SANDBOX, TOY_SWING, TOY_TRAMPOLINE, TOY_SCOOTER, TOY_POOL,
  TOY_HAMMOCK, TOY_BAND, TOY_TREEHOUSE, TOY_TANDEM, TOY_BOAT, TOY_TELESCOPE, TOY_BALLOON, TOY_ROBOT,
  TOY_PARTY, TOY_ANNIV, TOY_COUNT
} ToyId;
typedef enum {
  ACT_BALL, ACT_UMBRELLA, ACT_BEACH, ACT_SNOW, ACT_BREAKFAST, ACT_TIRED, ACT_COOK, ACT_SLEEP,
  ACT_FLOORWASH, ACT_LETTER, ACT_STORM, ACT_FOREST, ACT_DANCE, ACT_LAZY, ACT_WASHTUB, ACT_HANGING,
  ACT_EASTER, ACT_FLAGS_CZ, ACT_XMAS, ACT_MIKULAS, ACT_VALENTINE, ACT_JULY4, ACT_CANADA,
  ACT_HALLOWEEN, ACT_THANKS, ACT_FIREWORKS, ACT_MOONROOF, ACT_PARTY, ACT_ANNIV,
  ACT_TOY,  // Plan.toy says which toy
  // 1.1 holidays (appended after ACT_TOY so story bytecode keeps its numbers)
  ACT_VALBORG, ACT_SE_DAY, ACT_MIDSOMMAR, ACT_KRAFTSKIVA, ACT_KANELBULLE, ACT_LUCIA, ACT_SEMLA, ACT_PATRICK, ACT_LUNAR,
  ACT_COUNT
} ActId;

// ---------------------------------------------------------------- inputs (core fills it)
typedef struct {
  int32_t t_ms;            // animation clock in ms (the concept's t * 1000)
  int minute_of_day;       // 0..1439
  int mday, mon, year, dow;// mon 1..12, dow 0 = Sunday
  int sunrise_min, sunset_min;
  Weather wx; int temp_c; int wind_ms; int humidity;
  int moon_pm;             // moon phase 0..999, 0 = new, 500 = full
  int steps_pct;           // steps today vs your usual by now, in %
  int sleep_score;         // 0..100 for last night
  int battery_pct; bool charging;
  bool phone, quiet, music;
  int worn_hours;
  uint32_t unlocked;       // bit per ToyId
  Holiday holiday;
  bool look; int32_t look_ms;  // a glance is playing (since look_ms on the t_ms clock); false = still frame
  uint16_t glance;             // how many glances so far (persisted); picks the story, the phrase, the rest pose
  int16_t celebrate;           // >= 0: this glance unwraps that newly unlocked ToyId; -1 = none
  int anim_ms;                 // length of a glance animation (setting), so stories can pace themselves
  bool tap; int32_t tap_ms;    // unused since beta 2 (a wrist tap simply starts a glance)
  bool bubbles_on;         // setting: speech bubbles
  int nudge;               // reshuffles the activity
  int8_t force_toy;        // -1 = none; demo / tests pick a toy
  int16_t pack_days;       // days since this story pack first ran (new stories get priority for 14 days)
  uint16_t pack_glance;    // glances since this story pack first ran (1 = the first one: the pack's first story)
} World;

static inline bool has_toy(const World *w, ToyId t) { return (w->unlocked >> t) & 1; }

// ---------------------------------------------------------------- the plan (plan.c)
typedef struct {
  SceneId scene; ActId act; ToyId toy; Phase phase; Season season;
  uint8_t sky[3];          // sky bands, top to bottom (ARGB8)
  bool overcast, rain, snowing, storm, fog, windy;
  bool night_home;         // home scene, lights out (beds)
  bool evening;            // home scene, evening window
  bool big_moon;           // full-moon night outdoors
  bool robot, robot_lives, hungry;
  int snow_parts;          // snowman 1..4
} Plan;

// ---------------------------------------------------------------- what a scene tells the acts
typedef struct {
  int gy;                  // ground line where the characters stand
  int dx, cx;              // default x of doggy and kitty (centre)
  int bed1x, bed2x, bedy;  // home at night
  int surf_y, sea_top, sea_bot;  // beach
  int house_x, house_w, house_base;  // garden / winter house (roof apex = house_x+house_w/2, house_base-house_w*.55-house_w*.5)
  int16_t head_dog_x, head_dog_y, head_cat_x, head_cat_y;  // acts set these for speech bubbles (0 = unknown)
  // beta 2: the stage for the 2x characters (screen px). Scenes fill these; acts use them for stories.
  int16_t top;             // highest free y under the HUD (ClockGeo.bottom + a margin)
  int16_t left, right;     // walkable x range on the ground line (inside the circle on round)
  uint8_t n_plat;          // places a character can hop onto: table, bench, roof ridge, shelf, rock...
  struct { int16_t x0, x1, y; } plat[6];
  int16_t hide_x;          // something to hide behind (sofa, bush, rock), 0 = none
  int16_t door_x;          // where characters can leave / enter (0 = screen edge)
  int16_t shelf_x, shelf_y, shelf_w;  // the toy shelf showing unlocked toys (home only, 0 = none)
} SceneInfo;

// ---------------------------------------------------------------- modules
void plan_make(const World *w, Plan *p);                                   // plan.c
int toy_unlock_hours(ToyId t);                                             // plan.c: wear hours needed
uint32_t toys_unlocked(int worn_hours);                                    // plan.c
Holiday holiday_for(int year, int mon, int mday);                          // plan.c (core may override by settings)
const char *holiday_name(Holiday h);  // plan.c: "MIDSOMMAR", "4TH OF JULY"... ("" for none)
const char *holiday_short(Holiday h); // plan.c: at most 10 characters, for the still-frame ribbon
void scene_draw(int W, int H, bool round, const World *w, const Plan *p, SceneInfo *si);   // scenes.c
void scene_front(int W, int H, bool round, const World *w, const Plan *p, const SceneInfo *si);
// beta 2 pipeline: scene_draw -> act_prepare (sets g_hudfx) -> hud_draw -> act_draw -> scene_front -> act_front
void act_prepare(int W, int H, bool round, const World *w, const Plan *p, SceneInfo *si);  // acts.c
void act_draw(int W, int H, bool round, const World *w, const Plan *p, SceneInfo *si);     // acts.c
void act_front(int W, int H, bool round, const World *w, const Plan *p, const SceneInfo *si);
void hud_draw(int W, int H, bool round, const World *w, const Plan *p);    // hud.c
// The clock panel's geometry, so characters can play with the digits.
typedef struct {
  int16_t x, y, w, h;          // the time panel
  int16_t px;                  // size of one digit pixel
  int16_t dig_x[4], dig_y, dig_w, dig_h, gap, colon_x, colon_w;
  int16_t tab_x, tab_y, tab_w, tab_h;  // the date tab (emery: right of the panel; gabbro: under it)
  int16_t bottom;              // lowest HUD pixel; the world below is free
} ClockGeo;
void hud_layout(int W, int H, bool round, ClockGeo *g);
void hud_ribbon(int W, int H, bool round, const World *w);  // 1.1: holiday name ribbon, drawn last
// Per-frame digit effects set by the acts before hud_draw: index 0-3 digits, 4 colon. 0 = default.
typedef struct { int8_t dx[5], dy[5]; uint8_t col[5]; } HudFx;
extern HudFx g_hudfx;
const char *act_phrase(const World *w, const Plan *p);                     // acts.c: speech for a look
