// Named test states for the host renderer. Every screen the face can show should have one here.
#include <pebble.h>
#include "world.h"
#ifdef HOST_STUB  // host renderer and tools only; not part of the watch app
static void base(World *w){ memset(w,0,sizeof *w); w->t_ms=2300; w->minute_of_day=11*60; w->mday=17; w->mon=5; w->year=2027; w->dow=1;
  w->celebrate=-1; w->anim_ms=6000; w->pack_days=99; w->pack_glance=999; w->sunrise_min=5*60; w->sunset_min=20*60+40; w->wx=WX_SUN; w->temp_c=21; w->wind_ms=2; w->humidity=40; w->moon_pm=300;
  w->steps_pct=70; w->sleep_score=75; w->battery_pct=80; w->phone=true; w->worn_hours=120; w->bubbles_on=true; w->force_toy=-1; w->holiday=HOL_NONE; }
#define H(m) ((m)*60)
#define S(name, body) if(!strcmp(n,name)){ body; w->unlocked=toys_unlocked(w->worn_hours); return 1; }
static const char *NAMES[]={"garden_ball","garden_rain","beach","winter_snow","forest","storm","breakfast","tired","cook","night","floorwash","letter","dance","lazy","washtub","hanging",
 "easter","oct28","xmas","mikulas","valentine","july4_eve","canada_eve","halloween","thanks","nye","fullmoon","lowbatt",
 "toy_bubbles","toy_kite","toy_sandbox","toy_swing","toy_trampoline","toy_jump","toy_scooter","toy_pool","toy_hammock","toy_band","toy_treehouse","toy_tandem","toy_boat","toy_telescope","toy_balloon",
 "robot_visit","robot_friend","party","anniv","look_ahoy","dawn","dusk","autumn_wind","fog","quiet","new_wearer",NULL};
const char *host_state_name(int i){ return NAMES[i]; }
int host_state(const char *n, World *w){ base(w);
  S("garden_ball", w->worn_hours=0; w->force_toy=TOY_BALL)
  S("garden_rain", w->wx=WX_RAIN; w->temp_c=12)
  S("beach", w->mon=7; w->temp_c=31; w->minute_of_day=H(13)+30)
  S("winter_snow", w->mon=1; w->mday=12; w->wx=WX_SNOW; w->temp_c=-3; w->sunrise_min=H(8); w->sunset_min=H(16)+20; w->minute_of_day=H(13))
  S("forest", w->steps_pct=130; w->minute_of_day=H(15))
  S("storm", w->wx=WX_STORM; w->minute_of_day=H(15))
  S("breakfast", w->minute_of_day=H(7)+10)
  S("tired", w->minute_of_day=H(7); w->sleep_score=25)
  S("cook", w->minute_of_day=H(19)+30)
  S("night", w->minute_of_day=H(23)+40; w->moon_pm=250)
  S("floorwash", w->minute_of_day=H(19); w->dow=6)
  S("letter", w->phone=false)
  S("dance", w->music=true; w->minute_of_day=H(16))
  S("lazy", w->steps_pct=20; w->minute_of_day=H(15)+30; w->worn_hours=24)
  S("washtub", w->dow=6; w->minute_of_day=H(9)+30)
  S("hanging", w->dow=6; w->minute_of_day=H(11))
  S("easter", w->mon=4; w->mday=5; w->dow=0; w->holiday=HOL_EASTER; w->temp_c=15)
  S("oct28", w->mon=10; w->mday=28; w->holiday=HOL_OCT28; w->temp_c=13; w->sunrise_min=H(6)+40; w->sunset_min=H(16)+50)
  S("xmas", w->mon=12; w->mday=24; w->holiday=HOL_XMAS; w->wx=WX_SNOW; w->temp_c=-2; w->minute_of_day=H(19); w->sunrise_min=H(8); w->sunset_min=H(16))
  S("mikulas", w->mon=12; w->mday=5; w->holiday=HOL_MIKULAS; w->minute_of_day=H(17)+30; w->sunrise_min=H(7)+40; w->sunset_min=H(16))
  S("valentine", w->mon=2; w->mday=14; w->holiday=HOL_VALENTINE; w->temp_c=4)
  S("july4_eve", w->mon=7; w->mday=4; w->holiday=HOL_JULY4; w->minute_of_day=H(20)+40; w->temp_c=27; w->sunset_min=H(21))
  S("canada_eve", w->mon=7; w->mday=1; w->holiday=HOL_CANADA; w->minute_of_day=H(21); w->temp_c=24; w->sunset_min=H(21))
  S("halloween", w->mon=10; w->mday=31; w->holiday=HOL_HALLOWEEN; w->minute_of_day=H(17)+30; w->wx=WX_CLOUD; w->temp_c=9; w->sunset_min=H(16)+40)
  S("thanks", w->mon=11; w->mday=26; w->holiday=HOL_THANKS; w->minute_of_day=H(17); w->wx=WX_CLOUD; w->temp_c=6; w->sunset_min=H(16)+10)
  S("nye", w->mon=12; w->mday=31; w->holiday=HOL_NYE; w->minute_of_day=H(23)+45; w->temp_c=-4; w->sunset_min=H(16))
  S("fullmoon", w->minute_of_day=H(23)+30; w->moon_pm=500)
  S("lowbatt", w->battery_pct=12)
  S("toy_bubbles", w->force_toy=TOY_BUBBLES)
  S("toy_kite", w->force_toy=TOY_KITE; w->wind_ms=9; w->mon=10; w->wx=WX_CLOUD; w->temp_c=12)
  S("toy_sandbox", w->force_toy=TOY_SANDBOX; w->t_ms=13000)
  S("toy_swing", w->force_toy=TOY_SWING)
  S("toy_trampoline", w->force_toy=TOY_TRAMPOLINE)
  S("toy_jump", w->force_toy=TOY_TRAMPOLINE; w->t_ms=7000)
  S("toy_scooter", w->force_toy=TOY_SCOOTER; w->worn_hours=200; w->t_ms=4000)
  S("toy_pool", w->force_toy=TOY_POOL; w->worn_hours=200; w->temp_c=26; w->mon=7)
  S("toy_hammock", w->force_toy=TOY_HAMMOCK; w->worn_hours=200)
  S("toy_band", w->force_toy=TOY_BAND; w->worn_hours=200)
  S("toy_treehouse", w->force_toy=TOY_TREEHOUSE; w->worn_hours=200)
  S("toy_tandem", w->force_toy=TOY_TANDEM; w->worn_hours=300; w->t_ms=4000)
  S("toy_boat", w->force_toy=TOY_BOAT; w->worn_hours=400)
  S("toy_telescope", w->force_toy=TOY_TELESCOPE; w->worn_hours=500; w->minute_of_day=H(21)+30; w->sunset_min=H(20)+30)
  S("toy_balloon", w->force_toy=TOY_BALLOON; w->worn_hours=600)
  S("robot_visit", w->holiday=HOL_RUR; w->mon=1; w->mday=25; w->wx=WX_CLOUD; w->temp_c=2; w->look=true; w->look_ms=1000)
  S("robot_friend", w->worn_hours=800)
  S("party", w->worn_hours=2410; w->minute_of_day=H(16)+30)
  S("anniv", w->worn_hours=8770; w->minute_of_day=H(12)+30)
  S("look_ahoy", w->look=true; w->look_ms=1500)
  S("dawn", w->minute_of_day=H(8)+40; w->sunrise_min=H(8); w->mon=11)
  S("dusk", w->minute_of_day=H(16)+20; w->sunset_min=H(16)+40; w->mon=11; w->wx=WX_SUN)
  S("autumn_wind", w->mon=10; w->wind_ms=10; w->wx=WX_CLOUD; w->temp_c=11)
  S("fog", w->humidity=97; w->wind_ms=1; w->wx=WX_CLOUD)
  S("quiet", w->quiet=true; w->minute_of_day=H(20))
  S("new_wearer", w->worn_hours=0)
  return 0; }

#endif
