# tiny PNG reader (8-bit RGB/RGBA) for spot checks: python3 tools/pngpx.py file.png x,y ...
import sys, zlib, struct
def read(fn):
    b = open(fn, 'rb').read(); p = 8; idat = b''
    while p < len(b):
        n, t = struct.unpack('>I4s', b[p:p+8]); d = b[p+8:p+8+n]
        if t == b'IHDR': W, H, bd, ct = struct.unpack('>IIBB', d[:10])
        if t == b'IDAT': idat += d
        p += 12 + n
    bpp = {2: 3, 6: 4}[ct]; raw = zlib.decompress(idat); s = W * bpp; rows = []; prev = bytearray(s)
    for y in range(H):
        f = raw[y*(s+1)]; L = bytearray(raw[y*(s+1)+1:(y+1)*(s+1)])
        for i in range(s):
            a = L[i-bpp] if i >= bpp else 0; u = prev[i]; c = prev[i-bpp] if i >= bpp else 0
            if f == 1: L[i] = (L[i] + a) & 255
            elif f == 2: L[i] = (L[i] + u) & 255
            elif f == 3: L[i] = (L[i] + ((a + u) >> 1)) & 255
            elif f == 4:
                pp = a + u - c; pa, pb, pc = abs(pp-a), abs(pp-u), abs(pp-c)
                L[i] = (L[i] + (a if pa <= pb and pa <= pc else u if pb <= pc else c)) & 255
        rows.append(L); prev = L
    return W, H, bpp, rows
W, H, bpp, rows = read(sys.argv[1])
for a in sys.argv[2:]:
    x, y = map(int, a.split(',')); print(a, tuple(rows[y][x*bpp:x*bpp+3]))
