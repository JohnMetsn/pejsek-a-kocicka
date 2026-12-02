#include "panel.h"
// Host renderer: draws named World states for both screens to PPM (host/out/NAME_emery.ppm, _gabbro.ppm).
// Usage: [PANEL=1] [GLANCE=n] [CELEBRATE=toy] host/render STATE [t_ms]  (GLANCE: render frame t_ms of glance n; PANEL: Time 2 display colours)
// Old usage: host/render STATE [t_ms]   (STATE names in host/states.c)   or   host/render all
#include <pebble.h>
#include "world.h"
extern int HW, HH; extern uint8_t HFB[]; extern int g_host_round; bool g_clock_24h = true; bool g_temp_f = false;
int host_state(const char *name, World *w);   // states.c
const char *host_state_name(int i);
static void write_ppm(const char *path){ FILE *f=fopen(path,"wb"); fprintf(f,"P6 %d %d 255\n",HW,HH); for(int i=0;i<HW*HH;i++){ uint8_t c=HFB[i]; unsigned char rgb[3]={(unsigned char)(((c>>4)&3)*85),(unsigned char)(((c>>2)&3)*85),(unsigned char)((c&3)*85)}; if(getenv("PANEL")){ rgb[0]=PANEL[c&63][0]; rgb[1]=PANEL[c&63][1]; rgb[2]=PANEL[c&63][2]; } if(g_host_round){int x=i%HW,y=i/HW,dx=2*x+1-HW,dy=2*y+1-HH; if(dx*dx+dy*dy>HW*HW){rgb[0]=rgb[1]=rgb[2]=0;}} fwrite(rgb,1,3,f);} fclose(f); }
static void one(const char *name, int32_t t){
  for(int r=0;r<2;r++){ World w; memset(&w,0,sizeof w); if(!host_state(name,&w)){ fprintf(stderr,"unknown state %s\n",name); exit(1);} if(t>=0) w.t_ms=t;
    if(getenv("GLANCE")){ w.look=true; w.look_ms=0; w.glance=(uint16_t)atoi(getenv("GLANCE")); }   /* GLANCE=n: frame t of glance n */
    if(getenv("CELEBRATE")) w.celebrate=(int16_t)atoi(getenv("CELEBRATE"));
    if(getenv("PACKDAYS")) w.pack_days=(int16_t)atoi(getenv("PACKDAYS"));
    if(getenv("PACKGLANCE")) w.pack_glance=(uint16_t)atoi(getenv("PACKGLANCE"));   /* PACKDAYS=0: new-pack priority on */
    if(getenv("HOLIDAY")) { w.holiday=(Holiday)atoi(getenv("HOLIDAY")); }    /* HOLIDAY=n: force a holiday (world.h order) */
    g_host_round=r; HW=r?260:200; HH=r?260:228; memset(HFB,0xC0,sizeof(uint8_t)*260*260);
    Plan p; plan_make(&w,&p); SceneInfo si; memset(&si,0,sizeof si);
    scene_draw(HW,HH,r,&w,&p,&si); memset(&g_hudfx,0,sizeof g_hudfx); act_prepare(HW,HH,r,&w,&p,&si); hud_draw(HW,HH,r,&w,&p);
    act_draw(HW,HH,r,&w,&p,&si); scene_front(HW,HH,r,&w,&p,&si); act_front(HW,HH,r,&w,&p,&si); gfx_set_scale(1,0,0); hud_ribbon(HW,HH,r,&w);
    char path[256]; snprintf(path,sizeof path,"host/out/%s_%s.ppm",name,r?"gabbro":"emery"); write_ppm(path); }
}
int main(int argc,char**argv){ int32_t t=argc>2?atoi(argv[2]):-1; if(argc>1&&strcmp(argv[1],"all")){ one(argv[1],t); return 0;} for(int i=0;host_state_name(i);i++) one(host_state_name(i),t); return 0; }
