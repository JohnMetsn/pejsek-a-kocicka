// Host implementation of gfx.h: draws into an in-memory ARGB8 frame with round clipping.
#include <pebble.h>
#include "gfx.h"
int g_host_round;
int HW, HH; uint8_t HFB[260*260];
extern const uint8_t SPR_PAL_EXT[16];
static inline bool vis(int x,int y){ if(x<0||y<0||x>=HW||y>=HH) return false; if(g_host_round){ int dx=2*x+1-HW, dy=2*y+1-HH; if(dx*dx+dy*dy>HW*HW) return false;} return true; }
bool gfx_begin(GContext *ctx, GfxMode mode){(void)ctx;(void)mode;return true;}
void gfx_end(void){}
void gfx_save(uint8_t *b,int w){(void)b;(void)w;} void gfx_restore(const uint8_t *b,int w){(void)b;(void)w;}
static int s_k=1,s_ox,s_oy,s_by;
void gfx_set_base_y(int dy){ s_by=dy; }
void gfx_set_scale(int k,int ox,int oy){ s_k=k<1?1:k; s_ox=ox; s_oy=oy; }
int gfx_scale(void){ return s_k; }
void g_px(int x,int y,uint8_t c){ if(!c) return; if(s_k==1){ y+=s_by; if(vis(x,y)) HFB[y*HW+x]=c; return; }
  for(int j=0;j<s_k;j++) for(int i=0;i<s_k;i++){ int X=s_ox+x*s_k+i, Y=s_oy+y*s_k+j+s_by; if(vis(X,Y)) HFB[Y*HW+X]=c; } }
void g_rect(int x,int y,int w,int h,uint8_t c){ if(!c||w<=0||h<=0) return; for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) g_px(i,j,c); }
void g_line(int x0,int y0,int x1,int y1,uint8_t c){ if(!c) return; int dx=abs(x1-x0),sx=x0<x1?1:-1,dy=-abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy; for(int n=0;n<999;n++){ g_px(x0,y0,c); if(x0==x1&&y0==y1) break; int e2=2*err; if(e2>=dy){err+=dy;x0+=sx;} if(e2<=dx){err+=dx;y0+=sy;} } }
static int isq(int v){ if(v<=0) return 0; int r=0; while((r+1)*(r+1)<=v) r++; return r; }
void g_disc(int cx,int cy,int r,uint8_t c){ if(!c) return; for(int y=-r;y<=r;y++){ int v=r*r-y*y, hw=isq(v); if(100*v>=(10*hw+7)*(10*hw+7)) hw++; for(int x=cx-hw;x<=cx+hw;x++) g_px(x,cy+y,c);} }
void g_box(int x,int y,int w,int h,uint8_t fill){ if(fill) g_rect(x,y,w,h,fill); g_rect(x,y,w,1,0xC0); g_rect(x,y+h-1,w,1,0xC0); g_rect(x,y,1,h,0xC0); g_rect(x+w-1,y,1,h,0xC0); }
void g_sprite(const Sprite *s,int x,int y,bool flip){ int bpr=(s->w+1)>>1; for(int j=0;j<s->h;j++){ const uint8_t *row=s->px+j*bpr; for(int i=0;i<s->w;i++){ int idx=(row[i>>1]>>((i&1)?0:4))&15; if(!idx) continue; g_px(x+(flip?s->w-1-i:i),y+j,SPR_PAL_EXT[idx]); } } }
