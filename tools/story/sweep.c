// UBSan / hang sweep of the glance stories: every showcase state x glance 1..60 x t 0..anim (step 150) x both screens,
// anim 4000/6000/9000 rotated, plus CELEBRATE for every toy. In-process (the same pipeline as host/render.c).
#include <pebble.h>
#include <time.h>
#include <stdlib.h>
#include "world.h"
extern int HW, HH; extern uint8_t HFB[]; extern int g_host_round; bool g_clock_24h = true; bool g_temp_f = false;
int host_state(const char *name, World *w); const char *host_state_name(int i);
int story_count(void); const char *story_name(int i);
static long frames;
static void frame(const char *st, int glance, int cel, int32_t t, int anim, int r) {
  World w; host_state(st, &w); w.t_ms = t; w.look = true; w.look_ms = 0; w.glance = (uint16_t)glance; w.celebrate = (int16_t)cel; w.anim_ms = anim;
  g_host_round = r; HW = r ? 260 : 200; HH = r ? 260 : 228;
  Plan p; plan_make(&w, &p); SceneInfo si; memset(&si, 0, sizeof si);
  scene_draw(HW, HH, r, &w, &p, &si); memset(&g_hudfx, 0, sizeof g_hudfx); act_prepare(HW, HH, r, &w, &p, &si); hud_draw(HW, HH, r, &w, &p);
  act_draw(HW, HH, r, &w, &p, &si); scene_front(HW, HH, r, &w, &p, &si); act_front(HW, HH, r, &w, &p, &si); gfx_set_scale(1, 0, 0);
  frames++;
}
int main(void) {
  static const int AN[3] = {4000, 6000, 9000};
  clock_t c0 = clock();
  for (int s = 0; host_state_name(s); s++)
    for (int g = 1; g <= 80; g++) {
      int anim = AN[g % 3];
      for (int32_t t = 0; t <= anim + 300; t += 150) for (int r = 0; r < 2; r++) frame(host_state_name(s), g, -1, t, anim, r);
    }
  for (int toy = 0; toy < TOY_COUNT; toy++) for (int s = 0; s < 6; s++)
    for (int32_t t = 0; t <= 6300; t += 150) for (int r = 0; r < 2; r++) frame(host_state_name(s * 9), 5, toy, t, 6000, r);
  // every story forced, in six different worlds
  static const char *const WS[6] = {"garden_ball", "garden_rain", "beach", "winter_snow", "night", "cook"};
  for (int i = 0; i < story_count(); i++) {
    setenv("STORY_NAME", story_name(i), 1);
    for (int s = 0; s < 6; s++) for (int g = 1; g <= 4; g++)
      for (int32_t t = 0; t <= 9300; t += 150) for (int r = 0; r < 2; r++) frame(WS[s], g, -1, t, 9000, r);
  }
  unsetenv("STORY_NAME");
  // odd clocks: huge t, glance wrap
  for (int r = 0; r < 2; r++) { frame("night", 65535, -1, 2147483000, 6000, r); frame("garden_ball", 0, -1, 0, 0, r); frame("beach", 65535, 3, 86400000, 6000, r); }
  printf("%ld frames, %.2f ms per frame (host, sanitized)\n", frames, (double)(clock() - c0) * 1000.0 / CLOCKS_PER_SEC / frames);
  return 0;
}
