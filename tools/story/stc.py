#!/usr/bin/env python3
"""Story compiler: the glance stories are written in the same C subset as before (tools/story/stories.c)
and compiled here to a compact bytecode that src/c/story.c runs (a small stack VM calling the very same
C helpers). The output is one raw resource (resources/data/stories.bin) plus headers:
  src/c/story_ids.h          : STORY_COUNT, STORIES_SIZE (watch)
  tools/story/stories_blob.h : the blob as a C array + the story names (host build only)

Usage: python3 tools/story/stc.py   (run from the project root; tools/story/gen.sh does it)

Bytecode (little endian). Each script: code, END, then its strings (NUL terminated).
stories.bin = 'S',1,u16 count, count x {u32 need, u32 any, u32 deny, u16 off, u16 len|flags<<12}, scripts...
off == 0xFFFF: a story that stays in C; len = its index in story.c's CODED[] table.
"""
import re, struct, sys, os

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
SRC = os.path.join(ROOT, 'tools/story/stories.c')
MAXLEN = 512

# ------------------------------------------------------------------ opcodes (keep in sync with story.c)
OPS = ['END', 'PUSH8', 'PUSH16', 'PUSH32', 'LD', 'ST', 'LDV', 'STV', 'ADD', 'SUB', 'MUL', 'DIV', 'MOD', 'NEG', 'NOT', 'BNOT',
       'AND', 'OR', 'XOR', 'SHL', 'SHR', 'LT', 'LE', 'GT', 'GE', 'EQ', 'NE', 'JMP', 'JZ', 'JNZ', 'DUP', 'POP', 'POPN',
       'CALL', 'STR', 'TAB', 'KEYS', 'CAST8', 'CASTU8', 'BOOL', 'SFMT', 'PUSHC', 'JZS', 'JNZS', 'JMPS']
# JZS/JNZS/JMPS: forward jumps with a 1-byte offset (from the byte after the offset)
# len(OPS) + k: CALL of the k-th function in FAST (one byte; must stay below 0x40)
FAST = ['P', 'lerp', 'IN', 'a_m16', 'g_rect', 'say', 'wordf', 'TRACK', 'put', 'sp', 'sn', 'wob', 'fx', 'a_hop', 'E', 'X',
        'DX', 'g_disc', 'a_clamp']
assert len(OPS) + len(FAST) <= 0x40
# compact forms: 0x40+n+8 = push n (-8..23), 0x60|r = ST r (r < 32), 0x80|r = LD r (r < 64), 0xC0|v = LDV v (v < 64); PUSHC b = push b*100
OP = {n: i for i, n in enumerate(OPS)}

# builtin variables (LDV ids)
VARS = ['S.t', 'S.tr', 'S.gy', 'S.W', 'S.H', 'S.top', 'S.L', 'S.R', 'S.exl', 'S.exr', 'S.hang', 'S.mir', 'S.v', 'S.rnd',
        'S.umb', 'S.left', 'S.right', 'S.g.dig_y', 'S.g.dig_h', 'S.g.dig_w', 'S.g.x', 'S.g.y', 'S.g.w', 'S.g.h',
        'S.g.colon_x', 'S.g.colon_w', 'S.g.bottom', 'S.si.hide_x', 'S.si.door_x', 'S.si.surf_y', 'S.si.n_plat',
        'S.si.bed1x', 'S.si.bed2x', 'S.p.scene', 'S.p.act', 'S.w.minute_of_day', 'S.w.steps_pct', 'S.d.on', 'S.c.on',
        'S.d.b.x', 'S.d.b.y', 'S.d.b.w', 'S.d.b.h', 'S.c.b.x', 'S.c.b.y', 'S.c.b.w', 'S.c.b.h', 'S.d.flip', 'S.c.flip',
        'DRAW', 'FRONT', 'PREP', 'S.g.tab_y', 'S.g.tab_h']
VAR = {n: i for i, n in enumerate(VARS)}
WRITABLE = {'S.umb'}

# builtin functions: name -> (argc, results)
FUNCS = [('X', 1, 1), ('DX', 1, 1), ('DXc', 1, 1), ('DBOT', 0, 1), ('lerp', 3, 1), ('P', 2, 1), ('E', 2, 1), ('IN', 2, 1),
         ('a_hop', 2, 1), ('a_m16', 2, 1), ('a_ease', 1, 1), ('a_prog', 3, 1), ('sn', 2, 1), ('sn_at', 3, 1), ('blink', 1, 1),
         ('bez', 4, 1), ('a_min', 2, 1), ('a_max', 2, 1), ('a_clamp', 3, 1), ('a_abs', 1, 1), ('wob', 2, 1), ('rndn', 2, 1),
         ('isin', 1, 1), ('icos', 1, 1), ('pick_digit', 0, 1), ('bedx', 1, 1), ('a_vis_l', 1, 1), ('a_vis_r', 1, 1), ('plat', 2, 1), ('digx', 1, 1),
         ('TRACK', 1, 4), ('put', 6, 4), ('sp', 3, 1), ('dog', 4, 4), ('cat', 4, 4), ('say', 4, 0), ('says', 3, 0),
         ('wordf', 7, 0), ('word', 5, 0), ('fx', 4, 0), ('g_rect', 5, 0), ('g_disc', 4, 0), ('g_line', 5, 0), ('g_px', 3, 0),
         ('Z', 2, 0), ('ZE', 0, 0), ('speed_lines', 3, 0), ('dizzy', 2, 0), ('drops', 5, 0), ('sparkle', 5, 0),
         ('p_star', 4, 0), ('p_note', 3, 0), ('p_heart', 3, 0), ('p_ball', 2, 0), ('p_balloon', 4, 0), ('p_bird', 4, 0),
         ('p_butterfly', 3, 0), ('p_mouse', 3, 0), ('p_crate', 4, 0), ('p_ladder', 3, 0), ('p_snowball', 3, 0),
         ('p_rope', 6, 0), ('p_robot', 3, 0), ('p_flag', 2, 0), ('umbrella', 3, 0), ('zzz', 2, 0), ('bed', 2, 0),
         ('blanket', 5, 0), ('sleeper', 4, 0), ('sitter', 5, 0), ('p_scooter', 3, 0), ('p_fetch', 2, 0), ('p_dream', 1, 0),
         ('p_kite_kite', 2, 0), ('p_mushroom_cap', 3, 0), ('p_squirrel_body', 3, 0), ('p_squirrel_acorn', 2, 0),
         ('p_sleep_emptybed', 4, 0), ('p_moth_bug', 3, 0), ('p_snack_fish', 3, 0)]
FUNC = {n: (i, a, r) for i, (n, a, r) in enumerate(FUNCS)}
BOXF = {'x': 0, 'y': 1, 'w': 2, 'h': 3}
BOXVARS = {'S.d.b': 'S.d.b', 'S.c.b': 'S.c.b'}

# ------------------------------------------------------------------ constants
def HX(rgb):
    return 0xC0 | (((rgb >> 16) & 255) // 85) << 4 | (((rgb >> 8) & 255) // 85) << 2 | ((rgb & 255) // 85)

CONST = {'true': 1, 'false': 0, 'TL': 6000, 'K': 0xC0, 'WH': 0xFF, 'C_BLACK': 0xC0, 'C_WHITE': 0xFF,
         'KF_L': 0x10, 'KF_R': 0x20, 'KF_HID': 0x40}
for i, n in enumerate(['P_STAND', 'P_WALK', 'P_RUN', 'P_JUMP', 'P_SIT', 'P_LIE', 'P_UP', 'P_WAVE', 'P_DANCE']): CONST[n] = i
for i, n in enumerate(['SP_DOG_STAND', 'SP_DOG_WALK', 'SP_DOG_ARMUP', 'SP_DOG_SIT', 'SP_DOG_LIE', 'SP_CAT_STAND', 'SP_CAT_WALK',
                       'SP_CAT_ARMUP', 'SP_CAT_SIT', 'SP_CAT_LIE', 'SP_DOG_RUN', 'SP_DOG_JUMP', 'SP_CAT_RUN', 'SP_CAT_JUMP']): CONST[n] = i
for i, n in enumerate(['SC_GARDEN', 'SC_BEACH', 'SC_WINTER', 'SC_FOREST', 'SC_HOME']): CONST[n] = i
ACTS = ['ACT_BALL', 'ACT_UMBRELLA', 'ACT_BEACH', 'ACT_SNOW', 'ACT_BREAKFAST', 'ACT_TIRED', 'ACT_COOK', 'ACT_SLEEP',
        'ACT_FLOORWASH', 'ACT_LETTER', 'ACT_STORM', 'ACT_FOREST', 'ACT_DANCE', 'ACT_LAZY', 'ACT_WASHTUB', 'ACT_HANGING',
        'ACT_EASTER', 'ACT_FLAGS_CZ', 'ACT_XMAS', 'ACT_MIKULAS', 'ACT_VALENTINE', 'ACT_JULY4', 'ACT_CANADA',
        'ACT_HALLOWEEN', 'ACT_THANKS', 'ACT_FIREWORKS', 'ACT_MOONROOF', 'ACT_PARTY', 'ACT_ANNIV', 'ACT_TOY',
        'ACT_VALBORG', 'ACT_SE_DAY', 'ACT_MIDSOMMAR', 'ACT_KRAFTSKIVA', 'ACT_KANELBULLE', 'ACT_LUCIA', 'ACT_SEMLA', 'ACT_PATRICK', 'ACT_LUNAR']
for i, n in enumerate(ACTS): CONST[n] = i
XBITS = ['X_DAY', 'X_NIGHT', 'X_OUT', 'X_HOME', 'X_GARDEN', 'X_BEACH', 'X_WINTER', 'X_FOREST', 'X_RAIN', 'X_DRY', 'X_SNOWY',
         'X_WARM', 'X_KITE', 'X_BUBBLES', 'X_TRAMP', 'X_SCOOTER', 'X_ROBOT', 'X_MUSIC', 'X_NOPHONE', 'X_LOWBAT', 'X_MORNING',
         'X_BEDS', 'X_XMAS', 'X_HALLOW', 'X_VALEN', 'X_EASTER', 'X_FIRE', 'X_FLAG', 'X_STEPHI', 'X_STEPLO', 'X_WINDY', 'X_BUGS']
for i, n in enumerate(XBITS): CONST[n] = 1 << i
CONST['CTX'] = 1; CONST['NOUMB'] = 2
# 1.1: holiday ids (world.h order) and two catalogue-only markers in a story's flags field:
#   HOL_xxx -> the story plays only on that holiday (and gets priority then); NEW -> part of the newest pack
HOLS = ['HOL_NONE', 'HOL_EASTER', 'HOL_OCT28', 'HOL_MIKULAS', 'HOL_XMAS', 'HOL_NYE', 'HOL_VALENTINE', 'HOL_JULY4',
        'HOL_CANADA', 'HOL_HALLOWEEN', 'HOL_THANKS', 'HOL_RUR', 'HOL_VALBORG', 'HOL_SE_DAY', 'HOL_MIDSOMMAR',
        'HOL_KRAFTSKIVA', 'HOL_KANELBULLE', 'HOL_LUCIA', 'HOL_SEMLA', 'HOL_PATRICK', 'HOL_LUNAR']
for i, n in enumerate(HOLS): CONST[n] = i
COLORS = {}  # filled from #defines in stories.c

# ------------------------------------------------------------------ tokenizer
TOK = re.compile(r'\s+|//[^\n]*|/\*.*?\*/|(0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*)|("(?:\\.|[^"\\])*")|(\'(?:\\.|[^\'\\])\')|'
                 r'([A-Za-z_]\w*)|(->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|[-+*/%&|^!~<>=?:;,.(){}\[\]])', re.S)

def lex(s):
    out, pos = [], 0
    while pos < len(s):
        m = TOK.match(s, pos)
        if not m: raise SyntaxError('lex error near: ' + s[pos:pos + 40])
        pos = m.end()
        num, st, ch, ident, punct = m.groups()
        if num: out.append(('num', int(num.rstrip('uUlL'), 0)))
        elif st: out.append(('str', bytes(st[1:-1], 'utf-8').decode('unicode_escape')))
        elif ch: out.append(('num', ord(bytes(ch[1:-1], 'utf-8').decode('unicode_escape'))))
        elif ident: out.append(('id', ident))
        elif punct: out.append(('p', punct))
    out.append(('eof', None))
    return out

# ------------------------------------------------------------------ parser (C subset) -> tuples
TYPES = {'void', 'int', 'int32_t', 'int16_t', 'int8_t', 'uint8_t', 'uint16_t', 'uint32_t', 'bool', 'Box', 'Key', 'char', 'SprId'}

class Parser:
    def __init__(self, toks): self.t, self.i = toks, 0
    def peek(self, k=0): return self.t[self.i + k]
    def nxt(self): tok = self.t[self.i]; self.i += 1; return tok
    def isp(self, v, k=0): tok = self.peek(k); return tok[0] == 'p' and tok[1] == v
    def isid(self, v, k=0): tok = self.peek(k); return tok[0] == 'id' and tok[1] == v
    def expect(self, v):
        tok = self.nxt()
        if tok[1] != v: raise SyntaxError('expected %s got %s at %d' % (v, tok, self.i))
        return tok

    def block(self):
        self.expect('{'); body = []
        while not self.isp('}'): body.append(self.stmt())
        self.expect('}'); return ('block', body)

    def is_decl(self):
        k = 0
        while self.peek(k)[0] == 'id' and self.peek(k)[1] in ('static', 'const'): k += 1
        return self.peek(k)[0] == 'id' and self.peek(k)[1] in TYPES

    def stmt(self):
        if self.isp('{'): return self.block()
        if self.isp(';'): self.nxt(); return ('block', [])
        if self.isid('if'):
            self.nxt(); self.expect('('); c = self.expr(); self.expect(')')
            a = self.stmt(); b = None
            if self.isid('else'): self.nxt(); b = self.stmt()
            return ('if', c, a, b)
        if self.isid('for'):
            self.nxt(); self.expect('(')
            init = self.decl() if self.is_decl() else ('expr', self.expr())
            if init[0] == 'expr': self.expect(';')
            cond = self.expr(); self.expect(';'); step = self.expr(); self.expect(')')
            return ('for', init, cond, step, self.stmt())
        if self.isid('switch'):  # cases must end with break (no fall-through)
            self.nxt(); self.expect('('); c = self.expr(); self.expect(')'); self.expect('{')
            cases = []
            while not self.isp('}'):
                if self.isid('case'):
                    self.nxt(); v = self.cond(); self.expect(':'); cases.append([v, []])
                elif self.isid('default'):
                    self.nxt(); self.expect(':'); cases.append([None, []])
                elif self.isid('break'):
                    self.nxt(); self.expect(';')
                else: cases[-1][1].append(self.stmt())
            self.expect('}')
            return ('switch', c, cases)
        if self.isid('continue'): self.nxt(); self.expect(';'); return ('continue',)
        if self.isid('return'): self.nxt(); self.expect(';'); return ('return',)
        if self.is_decl(): return self.decl()
        e = self.expr(); self.expect(';'); return ('expr', e)

    def decl(self):
        while self.isid('static') or self.isid('const'): self.nxt()
        typ = self.nxt()[1]
        items = []
        while True:
            while self.isp('*'): self.nxt()
            if self.isid('const'): self.nxt()
            name = self.nxt()[1]; dims = []
            while self.isp('['):
                self.nxt()
                if self.isp(']'): dims.append(None)
                else: dims.append(self.expr())
                self.expect(']')
            init = None
            if self.isp('='):
                self.nxt(); init = self.init()
            items.append((name, dims, init))
            if self.isp(','): self.nxt(); continue
            break
        self.expect(';')
        return ('decl', typ, items)

    def init(self):
        if self.isp('{'):
            self.nxt(); out = []
            while not self.isp('}'):
                out.append(self.init())
                if self.isp(','): self.nxt()
            self.expect('}'); return ('list', out)
        return self.assign()

    def expr(self):
        e = self.assign()
        while self.isp(','): self.nxt(); e = ('comma', e, self.assign())
        return e

    def assign(self):
        left = self.cond()
        for op in ('=', '+=', '-=', '*=', '/=', '%=', '&=', '|='):
            if self.isp(op):
                self.nxt(); return ('assign', op, left, self.assign())
        return left

    def cond(self):
        c = self.binary(0)
        if self.isp('?'):
            self.nxt(); a = self.expr(); self.expect(':'); b = self.cond()
            return ('?', c, a, b)
        return c

    PREC = [['||'], ['&&'], ['|'], ['^'], ['&'], ['==', '!='], ['<', '<=', '>', '>='], ['<<', '>>'], ['+', '-'], ['*', '/', '%']]

    def binary(self, lvl):
        if lvl == len(self.PREC): return self.unary()
        e = self.binary(lvl + 1)
        while self.peek()[0] == 'p' and self.peek()[1] in self.PREC[lvl]:
            op = self.nxt()[1]; e = ('bin', op, e, self.binary(lvl + 1))
        return e

    def unary(self):
        if self.isp('-'): self.nxt(); return ('neg', self.unary())
        if self.isp('+'): self.nxt(); return self.unary()
        if self.isp('!'): self.nxt(); return ('not', self.unary())
        if self.isp('~'): self.nxt(); return ('bnot', self.unary())
        if self.isp('(') and self.peek(1)[0] == 'id' and self.peek(1)[1] in TYPES and self.isp(')', 2):
            self.nxt(); typ = self.nxt()[1]; self.nxt()
            return ('cast', typ, self.unary())
        if self.isid('sizeof'):
            self.nxt(); return ('sizeof', self.unary())
        return self.postfix()

    def postfix(self):
        e = self.primary()
        while True:
            if self.isp('('):
                self.nxt(); args = []
                while not self.isp(')'):
                    args.append(self.assign())
                    if self.isp(','): self.nxt()
                self.expect(')'); e = ('call', e, args)
            elif self.isp('.') or self.isp('->'):
                self.nxt(); e = ('mem', e, self.nxt()[1])
            elif self.isp('['):
                self.nxt(); i = self.expr(); self.expect(']'); e = ('idx', e, i)
            elif self.isp('++') or self.isp('--'):
                op = self.nxt()[1]; e = ('assign', '+=' if op == '++' else '-=', e, ('num', 1))
            else: return e

    def primary(self):
        tok = self.nxt()
        if tok[0] == 'num': return ('num', tok[1])
        if tok[0] == 'str':
            s = tok[1]
            while self.peek()[0] == 'str': s += self.nxt()[1]
            return ('str', s)
        if tok[0] == 'id': return ('id', tok[1])
        if tok == ('p', '('):
            e = self.expr(); self.expect(')'); return e
        raise SyntaxError('unexpected %s at %d' % (tok, self.i))

# ------------------------------------------------------------------ code generator
class LongJump(Exception): pass

class Gen:
    short = True
    def __init__(self, name, defines):
        self.name, self.code, self.strings, self.regs, self.nreg = name, bytearray(), {}, {}, 0
        self.consts = {}   # const arrays: name -> (dims, flat values)  values: int or ('str', s)
        self.boxes = {}    # box locals -> base reg
        self.arrays = {}   # local int arrays -> (base, size)
        self.defines = defines
        self.loops = []    # continue patch lists
        self.sbufs = set()

    def emit(self, *b): self.code.extend(b)
    def op(self, n, *args):
        if n == 'LD' and args[0][0] < 64: self.code.append(0x80 | args[0][0]); return
        if n == 'ST' and args[0][0] < 32: self.code.append(0x60 | args[0][0]); return
        if n == 'LDV' and args[0][0] < 64: self.code.append(0xC0 | args[0][0]); return
        self.code.append(OP[n])
        for a in args: self.code.extend(a)
    def push(self, v):
        v = int(v)
        if -8 <= v < 24: self.code.append(0x40 + v + 8); return
        if 0 < v <= 25500 and v % 100 == 0: self.op('PUSHC', bytes([v // 100])); return
        if -128 <= v < 128: self.op('PUSH8', struct.pack('<b', v))
        elif -32768 <= v < 32768: self.op('PUSH16', struct.pack('<h', v))
        else:
            if v >= 1 << 31: v -= 1 << 32
            self.op('PUSH32', struct.pack('<i', v))
    def here(self): return len(self.code)
    def jump(self, n, target=0):
        if self.short and n in ('JZ', 'JNZ', 'JMP') and target == 0:  # forward: patched later
            self.op(n + 'S', b'\0'); return -(len(self.code) - 1) - 1
        self.op(n, struct.pack('<H', target)); return len(self.code) - 2
    def patch(self, at, target=None):
        if at < 0:  # short forward jump
            at = -at - 1; d = self.here() - (at + 1)
            if d > 255 or target is not None: raise LongJump()
            self.code[at] = d; return
        struct.pack_into('<H', self.code, at, self.here() if target is None else target)
    def reg(self, name):
        if name not in self.regs:
            self.regs[name] = self.nreg; self.nreg += 1
        return self.regs[name]
    def alloc(self, n):
        b = self.nreg; self.nreg += n; return b

    # --- constant folding
    def const(self, e):
        k = e[0]
        if k == 'num': return e[1]
        if k == 'id':
            n = e[1]
            if n in CONST: return CONST[n]
            if n in COLORS: return COLORS[n]
            if n in self.defines: return self.const(self.defines[n])
            return None
        if k == 'neg':
            v = self.const(e[1]); return None if v is None else -v
        if k == 'cast':
            v = self.const(e[2])
            if v is None: return None
            if e[1] == 'int8_t': return ((v + 128) & 255) - 128
            if e[1] == 'uint8_t': return v & 255
            return v
        if k == 'call' and e[1] == ('id', 'HX'):
            v = self.const(e[2][0]); return None if v is None else HX(v)
        if k == 'bin':
            a, b = self.const(e[2]), self.const(e[3])
            if a is None or b is None: return None
            op = e[1]
            if op == '/': return int(a / b)
            if op == '%': return a - int(a / b) * b
            return {'+': a + b, '-': a - b, '*': a * b, '|': a | b, '&': a & b, '<<': a << b, '>>': a >> b}.get(op)
        return None

    def path(self, e):  # dotted member path or None
        if e[0] == 'id': return e[1]
        if e[0] == 'mem':
            p = self.path(e[1]); return None if p is None else p + '.' + e[2]
        return None

    def string(self, s):
        if s not in self.strings: self.strings[s] = None
        self.op('STR', b'\0\0'); self.strfix = getattr(self, 'strfix', []); self.strfix.append((len(self.code) - 2, s))

    # --- expressions (push exactly one value)
    def ex(self, e):
        c = self.const(e)
        if c is not None and e[0] != 'str': self.push(c); return
        k = e[0]
        if k == 'reg': self.op('LD', bytes([e[1]])); return
        if k == 'str': self.string(e[1]); return
        if k == 'id':
            n = e[1]
            if n in self.regs: self.op('LD', bytes([self.regs[n]])); return
            if n in VAR: self.op('LDV', bytes([VAR[n]])); return
            if n in self.sbufs: self.push(-2); return
            raise SyntaxError('%s: unknown name %s' % (self.name, n))
        if k == 'mem':
            p = self.path(e)
            if p == 'S.line': self.push(-1); return
            if p is not None:
                p = p.replace('->', '.')
                if p in VAR: self.op('LDV', bytes([VAR[p]])); return
                base, f = p.rsplit('.', 1)
                if base in self.boxes: self.op('LD', bytes([self.boxes[base] + BOXF[f]])); return
            # S.si->plat[i].f
            if e[1][0] == 'idx' and self.path(e[1][1]) == 'S.si.plat':
                self.ex(e[1][2]); self.push({'x0': 0, 'x1': 1, 'y': 2}[e[2]])
                self.call_id('plat', 2); return
            raise SyntaxError('%s: member %s' % (self.name, e))
        if k == 'idx':
            arr = self.path(e[0] if False else e[1])
            # flatten multi-dim const index
            idxs, base = [], e
            while base[0] == 'idx': idxs.insert(0, base[2]); base = base[1]
            an = self.path(base)
            if an == 'S.g.dig_x':
                self.ex(idxs[0]); self.call_id('digx', 1); return
            if an in self.consts:
                dims, vals = self.consts[an]
                # flat index
                first = True
                for d_i, ix in enumerate(idxs):
                    self.ex(ix)
                    if not first: self.op('ADD')
                    if d_i < len(idxs) - 1:
                        self.push(dims[d_i + 1]); self.op('MUL')
                    first = False
                self.table(vals); return
            if an in self.arrays:
                ci = self.const(idxs[0])
                if ci is None: raise SyntaxError('%s: dynamic index into local array %s' % (self.name, an))
                self.op('LD', bytes([self.arrays[an][0] + ci])); return
            raise SyntaxError('%s: index %s' % (self.name, e))
        if k == 'neg': self.ex(e[1]); self.op('NEG'); return
        if k == 'not': self.ex(e[1]); self.op('NOT'); return
        if k == 'bnot': self.ex(e[1]); self.op('BNOT'); return
        if k == 'cast':
            self.ex(e[2])
            if e[1] == 'int8_t': self.op('CAST8')
            elif e[1] == 'uint8_t': self.op('CASTU8')
            elif e[1] == 'bool': self.op('BOOL')
            return
        if k == 'bin':
            op = e[1]
            if op in ('&&', '||'):
                self.ex(e[2]); self.op('BOOL'); self.op('DUP')
                j = self.jump('JZ' if op == '&&' else 'JNZ')
                self.op('POP'); self.ex(e[3]); self.op('BOOL'); self.patch(j); return
            self.ex(e[2]); self.ex(e[3])
            self.op({'+': 'ADD', '-': 'SUB', '*': 'MUL', '/': 'DIV', '%': 'MOD', '&': 'AND', '|': 'OR', '^': 'XOR',
                     '<<': 'SHL', '>>': 'SHR', '<': 'LT', '<=': 'LE', '>': 'GT', '>=': 'GE', '==': 'EQ', '!=': 'NE'}[op])
            return
        if k == '?':
            js = self.jfalse(e[1]); self.ex(e[2]); j2 = self.jump('JMP')
            for j in js: self.patch(j)
            self.ex(e[3]); self.patch(j2); return
        if k == 'call':
            n = self.path(e[1])
            if n in FUNC and FUNC[n][2] != 1: raise SyntaxError('%s: %s used as a value' % (self.name, n))
            self.callexpr(e, want=1); return
        if k == 'assign': self.assign(e); self.ex(e[2]); return
        raise SyntaxError('%s: expr %s' % (self.name, e))

    def jfalse(self, e):
        """emit a test of e that jumps when e is false; returns the patch list"""
        if e[0] == 'bin' and e[1] == '&&':
            return self.jfalse(e[2]) + self.jfalse(e[3])
        if e[0] == 'not':
            self.ex(e[1]); return [self.jump('JNZ')]
        self.ex(e); return [self.jump('JZ')]

    def table(self, vals):
        self.op('TAB', bytes([len(vals)]))
        fix = []
        for v in vals:
            if isinstance(v, tuple):
                self.code.extend(b'\0\0'); self.strings.setdefault(v[1], None)
                self.strfix = getattr(self, 'strfix', []); self.strfix.append((len(self.code) - 2, v[1]))
            else:
                self.code.extend(struct.pack('<h', v))

    def call_id(self, n, argc):
        fid, a, r = FUNC[n]
        if a != argc: raise SyntaxError('%s: %s takes %d args, got %d' % (self.name, n, a, argc))
        if n in FAST: self.code.append(len(OPS) + FAST.index(n))
        else: self.op('CALL', bytes([fid]))
        return r

    def keys(self, arr):
        """arr: ('list', [('list',[t,x,po,lift,hop]),...]) -> pushes dynamic fields, emits KEYS"""
        rows = arr[1]
        raw, patches = bytearray(), []
        for ri, row in enumerate(rows):
            f = row[1] + [('num', 0)] * (5 - len(row[1]))
            vals = []
            for fi, fe in enumerate(f):
                c = self.const(fe)
                if c is None:
                    self.ex(fe); patches.append(ri * 8 + fi); c = 0
                vals.append(c)
            raw += struct.pack('<hbBBB', vals[0], ((vals[1] + 128) & 255) - 128, vals[2] & 255, vals[3] & 255, vals[4] & 255)
        if len(rows) > 16: raise SyntaxError('%s: too many keys' % self.name)
        self.op('KEYS', bytes([len(rows), len(patches)]) + bytes(patches) + bytes(raw))

    def callexpr(self, e, want):
        n = self.path(e[1]); args = e[2]
        if n == 'TRACK':
            arr = args[1]
            if arr[0] == 'id': arr = self.keyarrays[arr[1]]
            self.keys(arr); self.ex(args[0]); r = self.call_id('TRACK', 1)
        elif n == 'snprintf':  # snprintf(buf, sizeof buf, "fmt", a, b)
            self.sbufs.add(args[0][1])
            for a in args[3:]: self.ex(a)
            self.ex(args[2]); self.op('SFMT', bytes([len(args) - 3])); r = 1
        elif n in ('Z',) or n in FUNC:
            for a in args: self.ex(a)
            r = self.call_id(n, len(args))
        elif n == 'actor_2x_end':
            r = self.call_id('ZE', 0)
        else:
            raise SyntaxError('%s: unknown function %s' % (self.name, n))
        if want is None:
            if r: self.op('POPN', bytes([r]))
        elif want == 1 and r != 1:
            raise SyntaxError('%s: %s returns %d values' % (self.name, n, r))
        return r

    def boxexpr(self, e):  # push 4 values
        if e[0] == 'call':
            r = self.callexpr(e, want=4)
            if r != 4: raise SyntaxError('%s: not a box' % self.name)
            return
        p = self.path(e)
        if p:
            p = p.replace('->', '.')
            if p in BOXVARS:
                for f in 'xywh': self.op('LDV', bytes([VAR[p + '.' + f]]))
                return
            if p in self.boxes:
                for i in range(4): self.op('LD', bytes([self.boxes[p] + i]))
                return
        raise SyntaxError('%s: box expr %s' % (self.name, e))

    def storebox(self, name):
        if name not in self.boxes: self.boxes[name] = self.alloc(4)
        b = self.boxes[name]
        for i in (3, 2, 1, 0): self.op('ST', bytes([b + i]))

    def assign(self, e):
        _, op, left, right = e
        p = self.path(left)
        if p and p.replace('->', '.') in WRITABLE:
            p = p.replace('->', '.')
            if op != '=': raise SyntaxError('compound on var')
            self.ex(right); self.op('STV', bytes([VAR[p]])); return
        # C[1].x = value: a Key array field -> evaluated now into a temp, substituted into the keys
        if left[0] == 'mem' and left[1][0] == 'idx' and self.path(left[1][1]) in self.keyarrays and op == '=':
            arr = self.keyarrays[self.path(left[1][1])]; ri = self.const(left[1][2])
            fi = {'t': 0, 'x': 1, 'po': 2, 'lift': 3, 'hop': 4}[left[2]]
            r = self.alloc(1)
            if right[0] == 'assign': self.assign(right); right = right[3]
            self.ex(right); self.op('ST', bytes([r]))
            row = arr[1][ri][1]
            while len(row) < 5: row.append(('num', 0))
            row[fi] = ('reg', r); return
        if p in self.boxes and op == '=':
            self.boxexpr(right); self.storebox(p); return
        if left[0] == 'idx':
            an = self.path(left[1]); ci = self.const(left[2])
            if an in self.arrays and ci is not None: r = self.arrays[an][0] + ci
            else: raise SyntaxError('%s: assign to %s' % (self.name, left))
        elif p in self.regs: r = self.regs[p]
        else: raise SyntaxError('%s: assign to unknown %s' % (self.name, p))
        if op == '=': self.ex(right)
        else:
            self.op('LD', bytes([r])); self.ex(right)
            self.op({'+=': 'ADD', '-=': 'SUB', '*=': 'MUL', '/=': 'DIV', '%=': 'MOD', '&=': 'AND', '|=': 'OR'}[op])
        self.op('ST', bytes([r]))

    # --- statements
    def stmt(self, s):
        k = s[0]
        if k == 'block':
            for x in s[1]: self.stmt(x)
        elif k == 'expr':
            e = s[1]
            if e[0] == 'comma': self.stmt(('expr', e[1])); self.stmt(('expr', e[2])); return
            if e[0] == 'assign': self.assign(e)
            elif e[0] == 'call': self.callexpr(e, want=None)
            elif e[0] == 'cast' and e[1] == 'void': pass
            else: raise SyntaxError('%s: statement %s' % (self.name, e))
        elif k == 'decl':
            typ = s[1]
            for name, dims, init in s[2]:
                if typ == 'char' and dims and init is None:  # static char buf[N] (snprintf target)
                    self.sbufs.add(name); continue
                if typ == 'Key':
                    if init is None: raise SyntaxError('Key without init')
                    self.keyarrays[name] = init; continue
                if dims and init is not None and self.allconst(init):
                    dd = [self.const(d) if d is not None else None for d in dims]
                    vals = self.flatten(init)
                    if dd[0] is None: dd[0] = len(vals) // max(1, (dd[1] if len(dd) > 1 else 1))
                    self.consts[name] = (dd, vals); continue
                if dims:  # local int array
                    size = self.const(dims[0])
                    if size is None and init is not None: size = len(init[1])
                    base = self.alloc(size); self.arrays[name] = (base, size)
                    if init is not None:
                        for i, v in enumerate(init[1]): self.ex(v); self.op('ST', bytes([base + i]))
                    continue
                if typ == 'Box':
                    if init is not None: self.boxexpr(init); self.storebox(name)
                    else: self.boxes[name] = self.alloc(4)
                    continue
                r = self.reg(name)
                if init is not None:
                    self.ex(init)
                    if typ == 'int8_t': self.op('CAST8')
                    if typ == 'uint8_t': self.op('CASTU8')
                    if typ == 'bool': self.op('BOOL')
                    self.op('ST', bytes([r]))
        elif k == 'if':
            c = self.const(s[1])
            js = self.jfalse(s[1]); self.stmt(s[2])
            if s[3] is not None:
                j2 = self.jump('JMP')
                for j in js: self.patch(j)
                self.stmt(s[3]); self.patch(j2)
            else:
                for j in js: self.patch(j)
        elif k == 'for':
            init, cond, step, body = s[1:]
            self.stmt(init)
            top = self.here(); self.ex(cond); jend = self.jump('JZ')
            self.loops.append([]); self.stmt(body)
            for at in self.loops.pop(): self.patch(at)
            self.stmt(('expr', step)); self.jump('JMP', top); self.patch(jend)
        elif k == 'continue':
            self.loops[-1].append(self.jump('JMP'))
        elif k == 'switch':
            r = self.alloc(1); self.ex(s[1]); self.op('ST', bytes([r]))
            ends = []
            for v, body in s[2]:
                if v is None: self.stmt(('block', body)); continue
                self.op('LD', bytes([r])); self.ex(v); self.op('EQ'); j = self.jump('JZ')
                self.stmt(('block', body)); ends.append(self.jump('JMP')); self.patch(j)
            for at in ends: self.patch(at)
        elif k == 'return':
            self.op('END')
        else: raise SyntaxError(k)

    def allconst(self, init):
        if init[0] == 'list': return all(self.allconst(x) for x in init[1])
        return init[0] == 'str' or self.const(init) is not None
    def flatten(self, init):
        if init[0] == 'list':
            out = []
            for x in init[1]: out += self.flatten(x)
            return out
        return [('str', init[1])] if init[0] == 'str' else [self.const(init)]

    def finish(self):
        self.op('END')
        sbase = len(self.code)
        offs = {}
        blob = bytearray()
        for s in self.strings:
            offs[s] = sbase + len(blob); blob += s.encode('latin-1') + b'\0'
        for at, s in getattr(self, 'strfix', []): struct.pack_into('<H', self.code, at, offs[s])
        out = bytes(self.code) + bytes(blob)
        if self.nreg > 64: raise SyntaxError('%s: %d registers' % (self.name, self.nreg))
        return out

def compile_fn(name, body, defines):
    for short in (True, False):
        g = Gen(name, defines); g.keyarrays = {}; g.short = short
        try:
            g.stmt(body)
            return g.finish()
        except LongJump:
            continue

def main():
    global FUNC
    src = open(SRC, encoding='utf-8').read()
    # 1.1: story packs. Every tools/story/pack_*.c is appended to stories.c (same syntax). A pack declares its
    # own C props with lines '//@prop name argc' (void props, drawn in src/c/props_<pack>.inc).
    import glob
    pack_props = []
    for pf in sorted(glob.glob(os.path.join(ROOT, 'tools/story/pack_*.c'))):
        ps = open(pf, encoding='utf-8').read()
        src += '\n' + ps
        for m in re.finditer(r'^//@prop (\w+) (\d+)', ps, re.M): pack_props.append((m.group(1), int(m.group(2)), 0))
    FUNCS.extend(pack_props)
    FUNC = {n: (i, a, r) for i, (n, a, r) in enumerate(FUNCS)}
    for m in re.finditer(r'#define (C_\w+) HX\(0x([0-9A-Fa-f]+)\)', src): COLORS[m.group(1)] = HX(int(m.group(2), 16))
    # the catalogue: STORY(name, need, any, deny, flags) lines; CODED(name, ...) = keep in C
    cat = re.findall(r'^(STORY|CODED)\((\w+),\s*([^,]*),\s*([^,]*),\s*([^,]*),\s*([^)]*)\)', src, re.M)
    fns = {}
    for m in re.finditer(r'^static void st_(\w+)\(void\) \{', src, re.M):
        start = m.end() - 1; depth = 0
        for i in range(start, len(src)):
            if src[i] == '{': depth += 1
            elif src[i] == '}':
                depth -= 1
                if depth == 0: fns[m.group(1)] = src[start:i + 1]; break
    g0 = Gen('-', {})
    def ev(x):
        x = x.strip()
        if x == '0': return 0
        v = 0
        for part in x.split('|'):
            part = part.strip()
            if part in ('NEW', '0', '') or part.startswith('HOL_'): continue  # catalogue markers / zero, not flag bits
            v |= CONST[part]
        return v
    def marks(flags):
        parts = [x.strip() for x in flags.split('|')]
        hol = [CONST[x] for x in parts if x.startswith('HOL_')]
        return (hol[0] if hol else 0), ('NEW' in parts)
    entries, scripts, names, coded = [], bytearray(), [], 0
    hdr_size = 4 + 16 * len(cat)
    report = []
    for kind, name, need, any_, deny, flags in cat:
        names.append(name)
        if kind == 'CODED':
            entries.append((ev(need), ev(any_), ev(deny), 0xFFFF, coded | ev(flags) << 12)); coded += 1
            report.append('%-12s CODE' % name); continue
        try:
            p = Parser(lex(fns[name]))
            body = p.block()
            code = compile_fn(name, body, {})
        except SyntaxError as err:
            raise SystemExit('%s: %s' % (name, err))
        if len(code) > MAXLEN: raise SystemExit('%s: %d bytes > %d' % (name, len(code), MAXLEN))
        entries.append((ev(need), ev(any_), ev(deny), hdr_size + len(scripts), len(code) | ev(flags) << 12))
        scripts += code
        report.append('%-12s %4d B' % (name, len(code)))
    blob = bytearray(b'S\x01' + struct.pack('<H', len(cat)))
    for e in entries: blob += struct.pack('<IIIHH', *e)
    blob += scripts
    os.makedirs(os.path.join(ROOT, 'resources/data'), exist_ok=True)
    open(os.path.join(ROOT, 'resources/data/stories.bin'), 'wb').write(blob)
    with open(os.path.join(ROOT, 'src/c/story_ids.h'), 'w') as f:
        f.write('// GENERATED by tools/story/stc.py from tools/story/stories.c. Do not edit.\n#pragma once\n')
        f.write('#define STORY_COUNT %d\n#define STORIES_SIZE %d\n' % (len(cat), len(blob)))
        for i, c in enumerate(cat): f.write('#define SID_%s %d\n' % (c[1].upper(), i))
        hl = [marks(c[5])[0] for c in cat]; nw = [1 if marks(c[5])[1] else 0 for c in cat]
        f.write('// per story: the holiday it belongs to (0 = any day), and whether it is in the newest pack\n')
        f.write('static const uint8_t STORY_HOL[STORY_COUNT] __attribute__((unused)) = {%s};\n' % ','.join(map(str, hl)))
        f.write('static const uint8_t STORY_NEW[STORY_COUNT] __attribute__((unused)) = {%s};\n' % ','.join(map(str, nw)))
    with open(os.path.join(ROOT, 'src/c/story_vm.h'), 'w') as f:
        f.write('// GENERATED by tools/story/stc.py: the bytecode contract between the compiler and story.c. Do not edit.\n#pragma once\n')
        f.write('enum { %s };\n' % ', '.join('OP_%s' % n for n in OPS))
        f.write('#define OP_FAST %d  // OP_FAST + k = CALL FAST[k]\n' % len(OPS))
        f.write('enum { %s, V_COUNT };\n' % ', '.join('V_%s' % n.replace('.', '_') for n in VARS))
        f.write('enum { %s, F_COUNT };\n' % ', '.join('F_%s' % n for n, a, r in FUNCS))
        f.write('static const uint8_t F_ARGC[F_COUNT] = {%s};\n' % ','.join(str(a) for n, a, r in FUNCS))
        f.write('static const uint8_t F_FAST[%d] = {%s};\n' % (len(FAST), ','.join('F_' + n for n in FAST)))
        f.write('#define PACK_DISPATCH %s\n' % ' '.join('case F_%s: %s(%s); return 0;' % (n, n, ', '.join('a[%d]' % k for k in range(a))) for n, a, r in pack_props))
    with open(os.path.join(ROOT, 'src/c/story_packs.h'), 'w') as f:
        f.write('// GENERATED by tools/story/stc.py: the story packs\' C props. Do not edit.\n#pragma once\n')
        for inc in sorted(glob.glob(os.path.join(ROOT, 'src/c/props_*.inc'))): f.write('#include "%s"\n' % os.path.basename(inc))
    with open(os.path.join(ROOT, 'tools/story/stories_blob.h'), 'w') as f:
        f.write('// GENERATED by tools/story/stc.py (host build only). Do not edit.\n')
        f.write('static const uint8_t STORIES_BIN[%d] = {' % len(blob))
        f.write(','.join(str(b) for b in blob) + '};\n')
        f.write('static const char *const STORY_NAMES[%d] = {%s};\n' % (len(names), ','.join('"%s"' % n for n in names)))
    print('\n'.join(report))
    print('stories: %d (%d coded), blob %d bytes, largest script %d' % (len(cat), coded, len(blob),
          max([int(r.split()[1]) for r in report if r.endswith(' B')] or [0])))

if __name__ == '__main__':
    main()
