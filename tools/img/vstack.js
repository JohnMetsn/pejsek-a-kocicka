'use strict';
const fs=require('fs'),path=require('path');
const src=fs.readFileSync(path.join(__dirname,'concept-render.js'),'utf8');
const m={};new Function('require','module','process','m',src.split("if (process.argv[2] === '--diff')")[0]+';m.readPng=readPng;m.writePng=writePng;')(require,module,{argv:[]},m);
const [out,...files]=process.argv.slice(2);const ims=files.map(f=>m.readPng(f));
const W=Math.max(...ims.map(i=>i.W)),H=ims.reduce((a,i)=>a+i.H+4,0);const rgb=Buffer.alloc(W*H*3,60);let oy=0;
for(const im of ims){for(let y=0;y<im.H;y++)im.rgb.copy(rgb,((oy+y)*W)*3,y*im.W*3,(y+1)*im.W*3);oy+=im.H+4;}
m.writePng(out,W,H,rgb);
