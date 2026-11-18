# Toy icons for the unwrap story: 12x12, 2 bits per pixel (. none, k black, a colour A, b colour B).
# python3 tools/story/toyicons.py  -> prints the C table pasted into src/c/story.c (TOY_ICON / TOY_COL)
ICONS = [
 ("BALL", "FF0000", "FFFFFF", [
  "....kkkk....","..kkaaaakk..",".kaaaaaaaak.",".kbbaaaaaak.","kabbaaaaaaak","kaaaaaaaaaak",
  "kbbbbbbbbbbk","kaaaaaaaaaak",".kaaaaaaaak.",".kaaaaaaaak.","..kkaaaakk..","....kkkk...."]),
 ("BUBBLES", "55AAFF", "FFFFFF", [
  ".......kkk..","......kb..k.","..kkk.k..ak.",".kb..kkkkk..",".k...ak.....",".k..ak......",
  "..kkk.k.....","......k.....",".....k......","....k.......","...k........","..kk........"]),
 ("KITE", "FF0000", "0055FF", [
  ".....kk.....","....kaak....","...kaaaak...","..kaaaaaak..",".kkkkkkkkkk.","..kbbbbbbk..",
  "...kbbbbk...","....kbbk....",".....kk.....","......k.....",".....k......","......k....."]),
 ("SANDBOX", "FF0000", "FFAA00", [
  "........k...","........k...","........k...","..kkkkk.k...",".kaaaaak.k..",".kkkkkkk.k..",
  "..kaaak.kbk.","..kaaak.kbk.","..kaaak.kbk.","..kkkkk.kkk.","bbbbbbbbbbbb","bbbbbbbbbbbb"]),
 ("SWING", "AA5500", "FF0000", [
  "kkkkkkkkkkkk","kaaaaaaaaaak","kkkkkkkkkkkk","..k......k..","..k......k..","..k......k..",
  "..k......k..","..k......k..","..k......k..",".kkkkkkkkkk.",".kbbbbbbbbk.",".kkkkkkkkkk."]),
 ("TRAMPOLINE", "0055FF", "FF0000", [
  "............","............","............","............","............","kkkkkkkkkkkk",
  "kbbbbbbbbbbk","kaaaaaaaaaak","kkkkkkkkkkkk",".k........k.",".k........k.","kkk......kkk"]),
 ("SCOOTER", "FF0000", "AAAAAA", [
  ".......kkkk.","........k...","........k...","........k...","........k...","........k...",
  "........k...","........k...","kkkkkkkkkk..","kaaaaaaaaak.","kkkkkkkkkkk.",".kbk....kbk."]),
 ("POOL", "0055FF", "FF0000", [
  "....kkkk....","...kbbbbk...","...kb..bk...","...kbbbbk...","....kkkk....","kkkkkkkkkkkk",
  "kaaaaaaaaaak","kaaaaaaaaaak","kaaaaaaaaaak","kaaaaaaaaaak","kaaaaaaaaaak","kkkkkkkkkkkk"]),
 ("HAMMOCK", "AA5500", "FF0000", [
  "kk........kk","ak........ak","ak........ak","akk......kak","ak.k....k.ak","ak.kbbbbk.ak",
  "ak..kbbk..ak","ak...kk...ak","ak........ak","ak........ak","ak........ak","kk........kk"]),
 ("BAND", "FF0000", "FFFFFF", [
  "k..........k",".k........k.","..k......k..","...k....k...",".kkkkkkkkkk.","kbbbbbbbbbbk",
  "kakakakakakk","kaakaakaakak","kakakakakakk","kaaaaaaaaaak","kbbbbbbbbbbk",".kkkkkkkkkk."]),
 ("TREEHOUSE", "AA5500", "FF0000", [
  ".....kk.....","....kbbk....","...kbbbbk...","..kbbbbbbk..",".kkkkkkkkkk.",".kaaakkaaak.",
  ".kaaakkaaak.",".kkkkkkkkkk.",".....kk.....",".....ak.....",".....ak.....","....kaak...."]),
 ("TANDEM", "FF0000", "AAAAAA", [
  "............","..kk....kk..","...k.....k..","..kkkkkkkk..","..ka...a.k..",".kakkkkakkk.",
  "kbbbk..kbbbk","kb.bk..kb.bk","kbbbk..kbbbk",".kkk....kkk.","............","............"]),
 ("BOAT", "FF0000", "FFFFFF", [
  ".....k......",".....kk.....",".....kbk....",".....kbbk...",".....kbbbk..",".....kbbbbk.",
  ".....kkkkkk.",".....k......","kkkkkkkkkkkk",".kaaaaaaaak.","..kaaaaaak..","...kkkkkk..."]),
 ("TELESCOPE", "0055FF", "FFFFFF", [
  "..........kk",".........kbk","........kaak",".......kaak.","......kaak..",".....kaak...",
  "....kaak....","....kkk.....","....kk......","...k.k......","..k..k......",".k...k......"]),
 ("BALLOON", "5500FF", "FFFFFF", [
  "...kkkkk....","..kaaaaak...",".kabbaaaak..",".kabaaaaak..",".kaaaaaaak..",".kaaaaaaak..",
  "..kaaaaak...","...kaaak....","....kkk.....",".....k......","......k.....",".....k......"]),
 ("ROBOT", "AAAAAA", "FF0000", [
  ".....kk.....","....kbbk....","..kkkkkkkk..","..kaaaaaak..","..kakbbkak..","..kaaaaaak..",
  "..kkkkkkkk..","kkkaaaaaakkk","k.kakkkkak.k","..kaaaaaak..","..kkkkkkkk..","..kk....kk.."]),
 ("PARTY", "FF55AA", "FFFF00", [
  ".....b......",".....k......","....kak.....","....kak.....",".kkkkkkkkkk.",".kbbbbbbbbk.",
  ".kaaaaaaaak.","kkkkkkkkkkkk","kbbbbbbbbbbk","kaaaaaaaaaak","kaaaaaaaaaak","kkkkkkkkkkkk"]),
 ("ANNIV", "FF0000", "FFFF00", [
  "...b....b...","...k....k...","...k....k...",".kkkkkkkkkk.",".kaaaaaaaak.",".kbbbbbbbbk.",
  "kkkkkkkkkkkk","kaaaaaaaaaak","kbbbbbbbbbbk","kaaaaaaaaaak","kaaaaaaaaaak","kkkkkkkkkkkk"]),
]
V = {'.': 0, 'k': 1, 'a': 2, 'b': 3}
def hx(c):
    v = int(c, 16); f = lambda x: round(x / 85)
    return 'HX(0x%s)' % c
rows = []
for name, a, b, px in ICONS:
    assert len(px) == 12 and all(len(r) == 12 for r in px), name
    data = []
    for r in px:
        for i in range(0, 12, 4):
            v = 0
            for j in range(4): v |= V[r[i + j]] << (6 - 2 * j)
            data.append(v)
    rows.append('  {%s}, // %s' % (','.join(str(x) for x in data), name))
print('static const uint8_t TOY_ICON[TOY_COUNT][36] = {\n' + '\n'.join(rows) + '\n};')
print('static const uint8_t TOY_COL[TOY_COUNT][2] = {' + ', '.join('{%s, %s}' % (hx(a), hx(b)) for _, a, b, _ in ICONS) + '};')
