// Actors, pixel font HUD and the day schedule. Depends on sprites.js and world.js.
const PLAY={};
(function(){
const {R,px,line,disc,box,rnd}=WORLD.h, K='#000000';
// ---------------------------------------------------------------- 5×7 pixel font
const G={
'0':[" ### ","#   #","#  ##","# # #","##  #","#   #"," ### "],'1':["  #  "," ##  ","  #  ","  #  ","  #  ","  #  "," ### "],
'2':[" ### ","#   #","    #","   # ","  #  "," #   ","#####"],'3':["#####","   # ","  #  ","   # ","    #","#   #"," ### "],
'4':["   # ","  ## "," # # ","#  # ","#####","   # ","   # "],'5':["#####","#    ","#### ","    #","    #","#   #"," ### "],
'6':["  ## "," #   ","#    ","#### ","#   #","#   #"," ### "],'7':["#####","    #","   # ","  #  "," #   "," #   "," #   "],
'8':[" ### ","#   #","#   #"," ### ","#   #","#   #"," ### "],'9':[" ### ","#   #","#   #"," ####","    #","   # "," ##  "],
':':["     ","  #  ","  #  ","     ","  #  ","  #  ","     "],' ':["     ","     ","     ","     ","     ","     ","     "],
'-':["     ","     ","     "," ### ","     ","     ","     "],'°':[" ##  ","#  # ","#  # "," ##  ","     ","     ","     "],
'A':[" ### ","#   #","#   #","#####","#   #","#   #","#   #"],'B':["#### ","#   #","#   #","#### ","#   #","#   #","#### "],
'C':[" ### ","#   #","#    ","#    ","#    ","#   #"," ### "],'D':["#### ","#   #","#   #","#   #","#   #","#   #","#### "],
'E':["#####","#    ","#    ","#### ","#    ","#    ","#####"],'F':["#####","#    ","#    ","#### ","#    ","#    ","#    "],
'G':[" ### ","#   #","#    ","# ###","#   #","#   #"," ### "],'H':["#   #","#   #","#   #","#####","#   #","#   #","#   #"],
'I':[" ### ","  #  ","  #  ","  #  ","  #  ","  #  "," ### "],'K':["#   #","#  # ","# #  ","##   ","# #  ","#  # ","#   #"],
'L':["#    ","#    ","#    ","#    ","#    ","#    ","#####"],'M':["#   #","## ##","# # #","# # #","#   #","#   #","#   #"],
'N':["#   #","##  #","# # #","#  ##","#   #","#   #","#   #"],'O':[" ### ","#   #","#   #","#   #","#   #","#   #"," ### "],
'P':["#### ","#   #","#   #","#### ","#    ","#    ","#    "],'R':["#### ","#   #","#   #","#### ","# #  ","#  # ","#   #"],
'S':[" ####","#    ","#    "," ### ","    #","    #","#### "],'T':["#####","  #  ","  #  ","  #  ","  #  ","  #  ","  #  "],
'U':["#   #","#   #","#   #","#   #","#   #","#   #"," ### "],'W':["#   #","#   #","#   #","# # #","# # #","## ##","#   #"],
'Y':["#   #","#   #"," # # ","  #  ","  #  ","  #  ","  #  "],'X':["#   #","#   #"," # # ","  #  "," # # ","#   #","#   #"],'V':["#   #","#   #","#   #","#   #","#   #"," # # ","  #  "],'J':["  ###","   # ","   # ","   # ","#  # ","#  # "," ##  "],
'!':["  #  ","  #  ","  #  ","  #  ","  #  ","     ","  #  "],'?':[" ### ","#   #","    #","   # ","  #  ","     ","  #  "],'.':["     ","     ","     ","     ","     ","     ","  #  "],'Z':["#####","    #","   # ","  #  "," #   ","#    ","#####"]};
function textW(s,sc){return s.length*6*sc-sc;}
function text(c,s,x,y,sc,col,outline){
  const draw=(ox,oy,cc)=>{c.fillStyle=cc;let cx=x+ox;for(const ch of s){const g=G[ch]||G[' '];for(let j=0;j<7;j++)for(let i=0;i<5;i++)if(g[j][i]==='#')c.fillRect(cx+i*sc,y+oy+j*sc,sc,sc);cx+=6*sc;}};
  if(outline){for(const [dx,dy] of [[-1,0],[1,0],[0,-1],[0,1],[-1,-1],[1,1],[-1,1],[1,-1]])draw(dx,dy,outline);}
  draw(0,0,col);
}
PLAY.text=text;PLAY.textW=textW;
// ---------------------------------------------------------------- actors
function ball(c,x,y,t){const cols=['#FF5555','#FFFF55','#55AAFF','#55AA00'];for(let j=-3;j<=3;j++)for(let i=-3;i<=3;i++){if(i*i+j*j>10)continue;const a=Math.atan2(j,i)+t*5;c.fillStyle=cols[((Math.floor((a+12.6)/1.571))%4+4)%4];c.fillRect(Math.round(x+i),Math.round(y+j),1,1);}
  for(let a=0;a<6.3;a+=.4)px(c,x+Math.cos(a)*3.6,y+Math.sin(a)*3.6,K);}
function at(name,x,gy,flip){const [w,h]=sprSize(name);return {x:Math.round(x-w/2),y:gy-h,w,h,flip,name};}
function put(c,a){drawSpr(c,a.name,a.x,a.y,a.flip,1);}
function zzz(c,x,y,t){for(let k=0;k<3;k++){const ph=(t*.5+k/3)%1;PLAY.text(c,'Z',Math.round(x+ph*10),Math.round(y-ph*16),1,'#FFFFFF',K);}}
PLAY.actors=function(c,W,H,t,sc,info){
  const gy=info.gy, step=Math.floor(t*2)%2;
  if(info.act==='ball'||info.act==='snow'){
    const P=4, ph=(t%P)/P, dThrow=ph<.15||ph>.9, cThrow=ph>.45&&ph<.6;
    const d=at(dThrow?'dogArmUp':(ph>.6&&ph<.9?'dogArmUp':'dogStand'),info.dx,gy,false);
    const k=at(cThrow||(ph>.15&&ph<.45)?'catArmUp':'catStand',info.cx,gy,true);
    put(c,d);put(c,k);
    const dh=[d.x+d.w-2,d.y+1], ch=[k.x+1,k.y+1];
    let bx,by;if(ph<.15){[bx,by]=dh;}else if(ph<.45){const u=(ph-.15)/.3;bx=dh[0]+(ch[0]-dh[0])*u;by=dh[1]+(ch[1]-dh[1])*u-Math.sin(u*Math.PI)*28;}
    else if(ph<.6){[bx,by]=ch;}else if(ph<.9){const u=(ph-.6)/.3;bx=ch[0]+(dh[0]-ch[0])*u;by=ch[1]+(dh[1]-ch[1])*u-Math.sin(u*Math.PI)*28;}else{[bx,by]=dh;}
    if(info.act==='snow'){disc(c,bx,by-2,2,'#FFFFFF');for(let a=0;a<6.3;a+=.6)px(c,bx+Math.cos(a)*2.5,by-2+Math.sin(a)*2.5,'#AAAAFF');
      // scarves in winter
      R(c,d.x+5,d.y+9,7,2,'#FF0000');R(c,k.x+4,k.y+9,6,2,'#55AAFF');}
    else ball(c,bx,by-3,t);
  }else if(info.act==='umbrella'){
    const sway=Math.round(Math.sin(t*1.5)*1);
    const d=at(step?'dogWalk':'dogStand',info.dx+sway,gy,false), k=at('catStand',info.dx+22+sway,gy,true);put(c,d);put(c,k);
    const ux=info.dx+11+sway,uy=d.y-8;line(c,ux,uy,ux,d.y+12,K);for(let y=0;y<7;y++){const hw=Math.round(18*(y/7)+2);R(c,ux-hw,uy-7+y,hw*2+1,1,'#FF5555');}R(c,ux-20,uy,41,1,K);for(let k2=-2;k2<=2;k2++)line(c,ux,uy-7,ux+k2*9,uy,'#AA0000');
  }else if(info.act==='beach'){
    // kitty sunbathing on the towel with sunglasses
    const k=at('catLie',info.cx+16,gy-3,false);put(c,k);R(c,k.x+k.w-9,k.y+k.h-6,6,2,K);px(c,k.x+k.w-6,k.y+k.h-5,K);
    // doggy surfing the swell
    const sx=Math.round(W*.15+((t*10)%(W*.7))), sy=info.surfY+Math.round(Math.sin(t*2.4)*2);
    R(c,sx-12,sy,26,3,'#FF5555');R(c,sx-12,sy+3,26,1,K);R(c,sx-13,sy+1,1,2,K);R(c,sx+14,sy+1,1,2,K);R(c,sx-12,sy+1,26,1,'#FFFFFF');
    const d=at('dogArmUp',sx,sy,false);put(c,d);
    for(let x=sx-14;x<sx+16;x+=3)px(c,x,sy+4,'#FFFFFF');
  }else if(info.act==='breakfast'||info.act==='cook'){
    const d=at(info.act==='cook'&&step?'dogArmUp':'dogStand',info.dx,gy,false), k=at(info.act==='breakfast'?'catSit':'catStand',info.cx+18,gy,true);put(c,d);put(c,k);
    if(info.act==='breakfast'){box(c,d.x+d.w+2,gy-21,4,4,'#FFFFFF');box(c,k.x-6,gy-21,4,4,'#55AAFF');}
    else{line(c,d.x+d.w-2,d.y+2,d.x+d.w+6,d.y+12,'#AA5500');}
  }else if(info.act==='sleep'){
    const d=at('dogLie',info.bed1[0]+16,info.bed1[1]+3,true), k=at('catLie',info.bed2[0]+14,info.bed2[1]+3,true);
    put(c,d);put(c,k);
    // blankets over them
    R(c,info.bed1[0],info.bed1[1]-2,28,6,'#FF5555');R(c,info.bed1[0],info.bed1[1]-2,28,1,K);
    R(c,info.bed2[0],info.bed2[1]-2,26,6,'#55AAFF');R(c,info.bed2[0],info.bed2[1]-2,26,1,K);
    zzz(c,info.bed1[0]+6,info.bed1[1]-14,t);zzz(c,info.bed2[0]+6,info.bed2[1]-14,t+1.5);
  }
};
// ---------------------------------------------------------------- the day
PLAY.SCHEDULE=[
  {key:'breakfast',label:'07:10 Breakfast',time:'07:10',scene:'home',o:{},box:['MON 17','SUNNY 18°']},
  {key:'garden',label:'10:30 Garden',time:'10:30',scene:'garden',o:{},box:['MON 17','SUNNY 22°']},
  {key:'beach',label:'13:20 Hot day',time:'13:20',scene:'beach',o:{},box:['MON 17','HOT 31°']},
  {key:'rain',label:'16:40 Rain',time:'16:40',scene:'garden',o:{rain:true},box:['MON 17','RAIN 14°']},
  {key:'snow',label:'15:10 Snow day',time:'15:10',scene:'winter',o:{snowParts:4},box:['MON 17','SNOW -3°']},
  {key:'cook',label:'19:30 Cooking',time:'19:30',scene:'home',o:{evening:true},box:['MON 17','CAKE DAY']},
  {key:'sleep',label:'23:40 Asleep',time:'23:40',scene:'home',o:{night:true},box:['TUE 18','NIGHT 6°']},
];
PLAY.frame=function(c,W,H,t,item,round){
  c.fillStyle='#000';c.fillRect(0,0,W,H);
  const info=WORLD[item.scene](c,W,H,t,{...item.o,round});PLAY.actors(c,W,H,t,1,info);
  // time: big pixel digits with outline
  const sc=round?4:3, tw=textW(item.time,sc), ty=round?26:6;text(c,item.time,Math.round((W-tw)/2),ty,sc,K,'#FFFFFF');
  // JRPG text box
  const bw=round?132:W-8, bh=15, bx=Math.round((W-bw)/2), by=round?62:H-bh-3;
  box(c,bx,by,bw,bh,'#FFFFFF');box(c,bx+1,by+1,bw-2,bh-2,null);
  text(c,item.box[0],bx+4,by+4,1,K);const r=item.box[1];text(c,r,bx+bw-4-textW(r,1),by+4,1,K);
};
})();
