// Host tool: writes every character sprite as a PPM (magenta = transparent) for the store/Reddit art.
// cc -std=c11 -Ihost/stub -Isrc/c -o host/sprites_dump tools/img/sprites_dump.c host/gfx_host.c src/c/assets.c -lm
#include "world.h"
#include <stdio.h>
extern int HW, HH; extern uint8_t HFB[];
static const char *N[] = {"dog_stand","dog_walk","dog_armup","dog_sit","dog_lie","cat_stand","cat_walk","cat_armup","cat_sit","cat_lie","dog_run","dog_jump","cat_run","cat_jump"};
static uint8_t c8(int v) { return (uint8_t)(v * 85); }
int main(int argc, char **argv) {
  const char *dir = argc > 1 ? argv[1] : "host/out";
  for (int id = 0; id < SP_COUNT && id < (int)(sizeof N / sizeof N[0]); id++) {
    const Sprite *s = spr((SprId)id);
    HW = s->w; HH = s->h;
    for (int i = 0; i < HW * HH; i++) HFB[i] = 0xF3;  // FF00FF key
    g_spr((SprId)id, 0, 0, false, 1);
    char p[512]; snprintf(p, sizeof p, "%s/spr_%s.ppm", dir, N[id]);
    FILE *f = fopen(p, "wb"); fprintf(f, "P6 %d %d 255\n", HW, HH);
    for (int i = 0; i < HW * HH; i++) { uint8_t c = HFB[i]; uint8_t rgb[3] = {c8((c >> 4) & 3), c8((c >> 2) & 3), c8(c & 3)}; fwrite(rgb, 1, 3, f); }
    fclose(f);
  }
  return 0;
}
