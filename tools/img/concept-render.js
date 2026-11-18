// Renders the browser concept's garden frame (PLAY.frame, schedule item "garden", t = 0) headless,
// with a tiny canvas shim, to PNGs for pixel comparison with emulator screenshots.
// Usage: node tools/concept-render.js [outdir]   -> concept_emery.png, concept_gabbro.png
// Diff:  node tools/concept-render.js --diff a.png b.png out.png   (prints mismatching pixel count)
'use strict';
const fs = require('fs');
const path = require('path');
const vm = require('vm');
const zlib = require('zlib');

const CRC = new Int32Array(256).map((_, n) => { let c = n; for (let k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320 ^ (c >>> 1) : c >>> 1; return c; });
function crc32(buf) { let c = -1; for (const b of buf) c = CRC[(c ^ b) & 255] ^ (c >>> 8); return (c ^ -1) >>> 0; }
function chunk(type, data) {
  const len = Buffer.alloc(4); len.writeUInt32BE(data.length);
  const td = Buffer.concat([Buffer.from(type), data]);
  const crc = Buffer.alloc(4); crc.writeUInt32BE(crc32(td));
  return Buffer.concat([len, td, crc]);
}
function writePng(file, W, H, rgb) {
  const raw = Buffer.alloc((W * 3 + 1) * H);
  for (let y = 0; y < H; y++) { raw[y * (W * 3 + 1)] = 0; rgb.copy(raw, y * (W * 3 + 1) + 1, y * W * 3, (y + 1) * W * 3); }
  const ihdr = Buffer.alloc(13); ihdr.writeUInt32BE(W, 0); ihdr.writeUInt32BE(H, 4); ihdr[8] = 8; ihdr[9] = 2;
  fs.writeFileSync(file, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), chunk('IHDR', ihdr), chunk('IDAT', zlib.deflateSync(raw)), chunk('IEND', Buffer.alloc(0))]));
}
function readPng(file) {  // 8-bit RGB/RGBA/palette, non-interlaced: enough for pebble screenshots and ours
  const b = fs.readFileSync(file);
  let p = 8, W, H, ct, idat = [], plte = null;
  while (p < b.length) {
    const len = b.readUInt32BE(p), type = b.toString('ascii', p + 4, p + 8), d = b.subarray(p + 8, p + 8 + len);
    if (type === 'IHDR') { W = d.readUInt32BE(0); H = d.readUInt32BE(4); ct = d[9]; if (d[8] !== 8) throw new Error('bit depth ' + d[8]); }
    if (type === 'PLTE') plte = d;
    if (type === 'IDAT') idat.push(d);
    p += 12 + len;
  }
  const bpp = ct === 2 ? 3 : ct === 6 ? 4 : ct === 3 ? 1 : ct === 0 ? 1 : 2;
  const raw = zlib.inflateSync(Buffer.concat(idat)), stride = W * bpp, out = Buffer.alloc(W * H * 3);
  let prev = Buffer.alloc(stride);
  for (let y = 0; y < H; y++) {
    const f = raw[y * (stride + 1)], line = Buffer.from(raw.subarray(y * (stride + 1) + 1, (y + 1) * (stride + 1)));
    for (let i = 0; i < stride; i++) {
      const a = i >= bpp ? line[i - bpp] : 0, up = prev[i], c = i >= bpp ? prev[i - bpp] : 0;
      let v = line[i];
      if (f === 1) v += a; else if (f === 2) v += up; else if (f === 3) v += (a + up) >> 1;
      else if (f === 4) { const pp = a + up - c, pa = Math.abs(pp - a), pb = Math.abs(pp - up), pc = Math.abs(pp - c); v += pa <= pb && pa <= pc ? a : pb <= pc ? up : c; }
      line[i] = v & 255;
    }
    for (let x = 0; x < W; x++) {
      for (let k = 0; k < 3; k++) {
        let v;
        if (ct === 3) v = plte[line[x] * 3 + k]; else if (ct === 0) v = line[x]; else v = line[x * bpp + k];
        out[(y * W + x) * 3 + k] = v;
      }
    }
    prev = line;
  }
  return { W, H, rgb: out };
}

if (process.argv[2] === '--diff') {
  const a = readPng(process.argv[3]), b = readPng(process.argv[4]);
  if (a.W !== b.W || a.H !== b.H) throw new Error('size mismatch');
  // Emulator screenshots apply an LCD colour profile, so palette colours come out shifted (e.g. #55AAFF
  // -> (105,181,221)). Learn the mapping screenshot colour -> concept colour by majority vote first.
  const key = (r, i) => (r[i * 3] << 16) | (r[i * 3 + 1] << 8) | r[i * 3 + 2];
  // round display (square image): only compare inside the visible circle
  const R2 = (a.W / 2 - 1) ** 2;
  const inside = (i) => a.W !== a.H || ((i % a.W) - a.W / 2 + .5) ** 2 + (Math.floor(i / a.W) - a.H / 2 + .5) ** 2 <= R2;
  const votes = new Map();
  for (let i = 0; i < a.W * a.H; i++) {
    if (!inside(i)) continue;
    const kb = key(b.rgb, i), ka = key(a.rgb, i);
    let m = votes.get(kb); if (!m) votes.set(kb, m = new Map());
    m.set(ka, (m.get(ka) || 0) + 1);
  }
  const map = new Map();
  for (const [kb, m] of votes) map.set(kb, [...m.entries()].sort((x, y) => y[1] - x[1])[0][0]);
  const out = Buffer.alloc(a.W * a.H * 3);
  let n = 0;
  for (let i = 0; i < a.W * a.H; i++) {
    const same = !inside(i) || map.get(key(b.rgb, i)) === key(a.rgb, i);
    // matching pixels: dimmed copy of a; mismatches: magenta
    for (let k = 0; k < 3; k++) out[i * 3 + k] = same ? (a.rgb[i * 3 + k] >> 2) + 40 : [255, 0, 255][k];
    if (!same) n++;
  }
  writePng(process.argv[5], a.W, a.H, out);
  console.log(`${n} of ${a.W * a.H} pixels differ (${(100 * n / (a.W * a.H)).toFixed(2)} %)`);
  process.exit(0);
}

const CONCEPT = path.join(__dirname, '../../concept');
function canvas(W, H) {
  const rgb = Buffer.alloc(W * H * 3);
  let col = [0, 0, 0];
  const c = {
    canvas: { width: W, height: H },
    set fillStyle(s) { const v = parseInt(s.slice(1), 16); col = [(v >> 16) & 255, (v >> 8) & 255, v & 255]; },
    fillRect(x, y, w, h) {
      // browser semantics for fractional rects are anti-aliased; the concept rounds everywhere that matters
      const x0 = Math.max(0, Math.round(x)), y0 = Math.max(0, Math.round(y)), x1 = Math.min(W, Math.round(x + w)), y1 = Math.min(H, Math.round(y + h));
      for (let yy = y0; yy < y1; yy++) for (let xx = x0; xx < x1; xx++) rgb.set(col, (yy * W + xx) * 3);
    },
  };
  return { c, rgb };
}
const ctx = { Math, console, String, Object };
vm.createContext(ctx);
for (const f of ['sprites-v8.js', 'world-v8.js', 'play-v8.js', 'engine-v8.js'])
  vm.runInContext(fs.readFileSync(path.join(CONCEPT, f), 'utf8').replace(/^const (\w+)=/gm, 'var $1='), ctx);
const outdir = process.argv[2] || '.';
for (const [name, W, H, round] of [['emery', 200, 228, false], ['gabbro', 260, 260, true]]) {
  const { c, rgb } = canvas(W, H);
  ctx.PLAY.frame(c, W, H, 0, ctx.PLAY.SCHEDULE[1], round);
  writePng(path.join(outdir, `concept_${name}.png`), W, H, rgb);
}
console.log('written concept_emery.png, concept_gabbro.png to', outdir);
