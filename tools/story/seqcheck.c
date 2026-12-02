// Which story and line each glance gets, per showcase state; flags repeats within 10 (stories) / 20 (lines).
#include <pebble.h>
#include "world.h"
bool g_clock_24h = true, g_temp_f = false;
int host_state(const char *name, World *w); const char *host_state_name(int i);
int story_id_for(const World *w, const Plan *p, const SceneInfo *si);
const char *phrase_pick(const World *w, const Plan *p);
int main(int argc, char **argv) {
  int bad = 0, verbose = argc > 1;
  for (int s = 0; host_state_name(s); s++) {
    int ids[400]; char lines[400][48]; World w; Plan p; SceneInfo si; memset(&si, 0, sizeof si); si.gy = 214;
    int used[256] = {0}, distinct = 0;
    for (int g = 1; g <= 300; g++) {
      host_state(host_state_name(s), &w); w.look = true; w.look_ms = 0; w.glance = (uint16_t)g; if (getenv("PACKDAYS")) w.pack_days = (int16_t)atoi(getenv("PACKDAYS")); plan_make(&w, &p);
      ids[g] = story_id_for(&w, &p, &si); snprintf(lines[g], 48, "%s", phrase_pick(&w, &p));
      if (!used[ids[g]]++) distinct++;
      for (int k = 1; k <= 10 && g - k >= 1; k++) if (ids[g - k] == ids[g]) { if (verbose) printf("%s: story %d repeats at %d after %d\n", host_state_name(s), ids[g], g, k); bad++; break; }
      for (int k = 1; k <= 20 && g - k >= 1; k++) if (!strcmp(lines[g - k], lines[g])) { if (verbose) printf("%s: line [%s] repeats at %d after %d\n", host_state_name(s), lines[g], g, k); bad++; break; }
    }
    { int u2[256] = {0}, d30 = 0; for (int g = 1; g <= 30; g++) if (!u2[ids[g]]++) d30++; printf("%-15s %2d in 30 | ", host_state_name(s), d30); }
    printf("%-15s %2d distinct stories; first 12: ", host_state_name(s), distinct);
    for (int g = 1; g <= 12; g++) printf("%d ", ids[g]);
    printf("| %s / %s / %s\n", lines[1], lines[2], lines[4]);
  }
  printf("repeats: %d\n", bad);
  return 0;
}
