// Side by side, nearest-neighbour scaled: node tools/sbs.js out.png scale a.png b.png ...
'use strict';
const fs=require('fs'),path=require('path');
const src=fs.readFileSync(path.join(__dirname,'concept-render.js'),'utf8');
const m={};new Function('require','module','process','m',src.split("if (process.argv[2] === '--diff')")[0]+';m.readPng=readPng;m.writePng=writePng;')(require,module,{argv:[]},m);
const [out,sc0,...files]=process.argv.slice(2);const sc=+sc0;const ims=files.map(f=>m.readPng(f));
const gap=4,W=ims.reduce((a,i)=>a+i.W*sc+gap,0),H=Math.max(...ims.map(i=>i.H))*sc;const rgb=Buffer.alloc(W*H*3,60);
let ox=0;for(const im of ims){for(let y=0;y<im.H*sc;y++)for(let x=0;x<im.W*sc;x++){const s=((y/sc|0)*im.W+(x/sc|0))*3,d=(y*W+ox+x)*3;rgb[d]=im.rgb[s];rgb[d+1]=im.rgb[s+1];rgb[d+2]=im.rgb[s+2];}ox+=im.W*sc+gap;}
m.writePng(out,W,H,rgb);
