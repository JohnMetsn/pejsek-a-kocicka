# Store and Reddit assets for Pejsek a Kočička, rendered by the watchface's own drawing code
# (the host build of src/c, tools/story/build.sh -> host/render_story). Raw Pebble colours, no watch frame
# on the store screenshots.
#
#   tools/story/build.sh && cc ... host/sprites_dump (see tools/img/sprites_dump.c) && host/sprites_dump host/out
#   uv run --with pillow python tools/store/make_assets.py
#
# Writes store/store-time2/*.png|gif (200x228), store/store-round2/*.png|gif (260x260),
# store/icon_small_80.png, store/icon_large_144.png, store/banner_time2.png, store/banner_round2.png (720x320),
# store/reddit/pejsek.gif (+ still).
import os, subprocess
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, 'store')
RS = os.path.join(ROOT, 'host', 'render_story')
AVENIR = '/System/Library/Fonts/Avenir Next.ttc'  # build-time only, not shipped
INK = (8, 12, 30)
WHITE = (255, 255, 255)

def font(size, heavy=True): return ImageFont.truetype(AVENIR, size, index=8 if heavy else 5)

_cache = {}
def render(state, t=None, glance=None, story=None, celebrate=None, nochars=False):
    key = (state, t, glance, story, celebrate, nochars)
    if key in _cache: return _cache[key]
    env = {k: v for k, v in os.environ.items() if k not in ('GLANCE', 'STORY_NAME', 'CELEBRATE', 'NOCHARS', 'PANEL', 'STORY')}
    if glance is not None: env['GLANCE'] = str(glance)
    if story: env['STORY_NAME'] = story
    if celebrate is not None: env['CELEBRATE'] = str(celebrate)
    if nochars: env['NOCHARS'] = '1'
    subprocess.run([RS, state] + ([str(t)] if t is not None else []), cwd=ROOT, env=env, check=True,
                   stdout=subprocess.DEVNULL)
    e = Image.open(f'{ROOT}/host/out/{state}_emery.ppm').convert('RGB')
    g = Image.open(f'{ROOT}/host/out/{state}_gabbro.ppm').convert('RGB')
    _cache[key] = (e, g)
    return e, g

def sprite(name):
    im = Image.open(f'{ROOT}/host/out/spr_{name}.ppm').convert('RGBA')
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            if px[x, y][:3] == (255, 0, 255): px[x, y] = (0, 0, 0, 0)
    return im

# ---------------------------------------------------------------- store screenshots
def glance_frames(state, story=None, glance=5, celebrate=None, times=range(200, 6000, 300)):
    return [render(state, t, glance, story, celebrate) for t in times]

def store():
    shots = [
        ('1_garden', render('garden_ball')),
        ('2_home_evening', render('cook')),
        ('3_new_toy', render('garden_ball', 3300, 9, None, 2)),
        ('4_snow_day', render('winter_snow')),
    ]
    for plat, folder in ((0, 'store-time2'), (1, 'store-round2')):
        d = f'{OUT}/{folder}'
        os.makedirs(d, exist_ok=True)
        for name, pair in shots: pair[plat].save(f'{d}/{name}.png')
        fr = [f[plat] for f in glance_frames('cook', 'pancake')]
        fr[0].save(f'{d}/5_pancake_on_the_clock.gif', save_all=True, append_images=fr[1:], duration=300, loop=0)

# ---------------------------------------------------------------- icons: the pair on a little patch of garden
def icon(size):
    s = 2 if size < 100 else 3
    im = Image.new('RGB', (size, size), (0, 85, 170))
    d = ImageDraw.Draw(im)
    d.rectangle([0, int(size * 0.80), size, size], fill=(0, 120, 0))
    for x in range(0, size, 4): d.point((x + (x // 4) % 2, int(size * 0.80) + 2), fill=(85, 170, 0))
    dog, cat = sprite('dog_stand'), sprite('cat_stand')
    dog = dog.resize((dog.width * s, dog.height * s), Image.NEAREST)
    cat = cat.resize((cat.width * s, cat.height * s), Image.NEAREST).transpose(Image.FLIP_LEFT_RIGHT)
    gy = int(size * 0.86)
    total = dog.width + cat.width - 2 * s
    x0 = (size - total) // 2
    im.paste(dog, (x0, gy - dog.height), dog)
    im.paste(cat, (x0 + dog.width - 2 * s, gy - cat.height), cat)
    return im

# ---------------------------------------------------------------- device mock-ups (drawn, no photos)
def time2_device(face, scale):
    fw, fh = face.width * scale, face.height * scale
    pad_x, pad_y = int(18 * scale), int(30 * scale)
    W, H = fw + 2 * pad_x, fh + 2 * pad_y
    k = 4
    body = Image.new('RGBA', (W * k, H * k), (0, 0, 0, 0))
    d = ImageDraw.Draw(body)
    d.rounded_rectangle([k * 4, 0, W * k - k * 4, H * k], radius=int(26 * scale * k), fill=(24, 25, 28))
    d.rounded_rectangle([k * 4 + 6 * k, 6 * k, W * k - k * 4 - 6 * k, H * k - 6 * k], radius=int(22 * scale * k), fill=(10, 10, 12))
    bw = int(5 * scale * k)
    d.rounded_rectangle([0, int(H * 0.30 * k), bw, int(H * 0.46 * k)], radius=bw // 2, fill=(40, 41, 45))
    for yy in (0.24, 0.44, 0.64):
        d.rounded_rectangle([W * k - bw, int(H * yy * k), W * k, int(H * (yy + 0.12) * k)], radius=bw // 2, fill=(40, 41, 45))
    body = body.resize((W, H), Image.LANCZOS)
    body.paste(face.resize((fw, fh), Image.NEAREST), (pad_x, pad_y))
    return body, (pad_x, pad_y)

def round2_device(face, scale):
    fw = face.width * scale
    pad = int(20 * scale)
    W = fw + 2 * pad
    k = 4
    body = Image.new('RGBA', (W * k, W * k), (0, 0, 0, 0))
    d = ImageDraw.Draw(body)
    d.ellipse([k * 6, k * 6, W * k - k * 6, W * k - k * 6], fill=(24, 25, 28))
    d.ellipse([k * 12, k * 12, W * k - k * 12, W * k - k * 12], fill=(10, 10, 12))
    bw = int(5 * scale * k)
    d.rounded_rectangle([0, int(W * 0.42 * k), bw + k * 6, int(W * 0.58 * k)], radius=bw // 2, fill=(40, 41, 45))
    for yy in (0.26, 0.44, 0.62):
        d.rounded_rectangle([W * k - bw - k * 6, int(W * yy * k), W * k, int(W * (yy + 0.11) * k)], radius=bw // 2, fill=(40, 41, 45))
    body = body.resize((W, W), Image.LANCZOS)
    f = face.resize((fw, fw), Image.NEAREST)
    m = Image.new('L', (fw * k, fw * k), 0)
    ImageDraw.Draw(m).ellipse([0, 0, fw * k - 1, fw * k - 1], fill=255)
    body.paste(f, (pad, pad), m.resize((fw, fw), Image.LANCZOS))
    return body, (pad, pad)

def backdrop(W, H):
    im = Image.new('RGB', (W, H), INK)
    d = ImageDraw.Draw(im)
    for i, c in enumerate([(0, 40, 100), (0, 30, 80), (0, 22, 60), (4, 16, 42)]):
        d.rectangle([0, int(H * 0.10 * i), W, int(H * 0.10 * (i + 1))], fill=c)
    # a few pixel stars
    for k in range(40):
        x, y = (k * 197) % W, (k * 89) % int(H * 0.45)
        if W <= 720 and x > 300: continue  # banners: keep the text side clean
        d.rectangle([x, y, x + 2, y + 2], fill=(85, 170, 255) if k % 3 else (255, 255, 170))
    return im

def fit(d, text, size, maxw, heavy=True):
    while size > 10 and d.textlength(text, font=font(size, heavy)) > maxw: size -= 1
    return size

def title(d, x, y, big, small=None):
    d.text((x, y), 'PEJSEK', font=font(big), fill=WHITE)
    w = d.textlength('PEJSEK ', font=font(big))
    d.text((x + w, y), 'A', font=font(big), fill=(255, 85, 85))
    w2 = d.textlength('A ', font=font(big))
    d.text((x + w + w2, y), 'KOČIČKA', font=font(big), fill=WHITE)

# ---------------------------------------------------------------- banners 720x320
def banner(dev, platform):
    b = backdrop(720, 320)
    h = 290
    dev = dev.resize((int(dev.width * h / dev.height), h), Image.LANCZOS)
    b.paste(dev, (36, 15), dev)
    d = ImageDraw.Draw(b)
    x = 36 + dev.width + 36
    maxw = 720 - 18 - x
    title(d, x, 64, fit(d, 'PEJSEK A KOČIČKA', 40, maxw))
    sub = font(fit(d, 'Doggy & Kitty, after Josef Čapek (1929)', 21, maxw, False), False)
    d.text((x + 2, 124), 'Doggy & Kitty, after Josef Čapek (1929)', font=sub, fill=(190, 205, 235))
    d.text((x + 2, 154), '68 little stories · 348 lines', font=sub, fill=(190, 205, 235))
    d.text((x + 2, 184), 'a world that changes with your day', font=sub, fill=(190, 205, 235))
    size = 20
    while d.textlength(platform, font=font(size)) > 720 - 16 - x and size > 12: size -= 1
    d.text((x + 2, 240), platform, font=font(size), fill=WHITE)
    return b

# ---------------------------------------------------------------- Reddit: walk-in intro, then real glances
W, H, SC = 1280, 720, 2
LABEL = font(26)
CAP = font(22, False)
CAPTION = 'Doggy & Kitty, after Josef Čapek  ·  Pebble Time 2 & Round 2'

def layout(e, g):
    t2, t2pad = time2_device(e, SC)
    r2, r2pad = round2_device(g, SC)
    gap = 80
    x0 = (W - (t2.width + gap + r2.width)) // 2
    t2pos = (x0, (H - t2.height) // 2 - 10)
    r2pos = (x0 + t2.width + gap, (H - r2.height) // 2 - 10)
    return t2, t2pos, t2pad, r2, r2pos

def scene(e, g, label=None):
    im = backdrop(W, H)
    t2, t2pos, t2pad, r2, r2pos = layout(e, g)
    im.paste(t2, t2pos, t2)
    im.paste(r2, r2pos, r2)
    d = ImageDraw.Draw(im)
    title(d, 40, 26, 34)
    if label:
        lw = d.textlength(label, font=LABEL)
        d.text((W - 40 - lw, 34), label, font=LABEL, fill=(255, 255, 170))
    tw = d.textlength(CAPTION, font=CAP)
    d.text(((W - tw) / 2, H - 42), CAPTION, font=CAP, fill=(170, 185, 215))
    return im, t2pos, t2pad

def ease(u): return u * u * (3 - 2 * u)

def intro():
    # Doggy and Kitty walk hand in hand from the viewer into the Time 2, shrinking to their size on the watch.
    e0, g0 = render('garden_ball', 300, 7, None, None, True)   # the garden, nobody home yet
    frames, durs = [], []
    dog_w, dog_s = sprite('dog_walk'), sprite('dog_stand')
    cat_w, cat_s = sprite('cat_walk'), sprite('cat_stand')
    base, t2pos, t2pad = scene(e0, g0, 'Here they come...')
    # target on the Time 2 face: feet on the ground line (gy 214), doggy at face x 96, kitty beside him
    gy = 214
    tx = t2pos[0] + t2pad[0] + 96 * SC
    ty = t2pos[1] + t2pad[1] + gy * SC
    end_px = 2 * SC                       # 2x actor * 2x device = 4 screen px per sprite px
    start_px, sx, sy = 16, W * 0.50, H + 60
    N = 26
    for i in range(N):
        u = ease(i / (N - 1))
        px = start_px + (end_px - start_px) * u
        fx = sx + (tx - sx) * u
        fy = sy + (ty - sy) * u
        step = (i // 2) % 2
        dog = (dog_w if step else dog_s).transpose(Image.FLIP_LEFT_RIGHT)   # walking left, into the screen
        cat = (cat_s if step else cat_w).transpose(Image.FLIP_LEFT_RIGHT)
        im = base.copy()
        sc = max(1, round(px))
        dg = dog.resize((dog.width * sc, dog.height * sc), Image.NEAREST)
        ct = cat.resize((cat.width * sc, cat.height * sc), Image.NEAREST)
        # kitty leads on the left, paw in paw with the doggy (their sprites overlap by 5 px)
        cx = int(fx - ct.width + 5 * sc)
        im.paste(ct, (cx, int(fy - ct.height)), ct)
        im.paste(dg, (int(fx), int(fy - dg.height)), dg)
        frames.append(im)
        durs.append(90)
    durs[-1] = 500
    return frames, durs

def reel():
    segs = [
        ('garden_ball', 'ball_digit', None, 5, 'Every glance: a new little story'),
        ('cook', 'pancake', None, 5, 'Breakfast sticks to the clock'),
        ('winter_snow', 'snowball', None, 5, 'Snow day'),
        ('beach', 'castle', None, 5, 'Hot day: the beach'),
        ('july4_eve', 'flag', None, 5, '4th of July'),
        ('garden_ball', None, 2, 9, 'Wear it, unlock toys'),
        ('night', 'dream', None, 5, 'Good night'),
    ]
    frames, durs = [], []
    for state, story, cel, gl, label in segs:
        for t in range(300, 5900, 400):
            e, g = render(state, t, gl, story, cel)
            frames.append(scene(e, g, label)[0])
            durs.append(400)
        durs[-1] = 900
    return frames, durs

if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    store()
    icon(80).save(f'{OUT}/icon_small_80.png')
    icon(144).save(f'{OUT}/icon_large_144.png')
    e, g = render('garden_ball')
    banner(time2_device(e, 1)[0], 'WATCHFACE FOR PEBBLE TIME 2').save(f'{OUT}/banner_time2.png')
    banner(round2_device(render('cook')[1], 1)[0], 'WATCHFACE FOR PEBBLE ROUND 2').save(f'{OUT}/banner_round2.png')
    os.makedirs(f'{OUT}/reddit', exist_ok=True)
    fa, da = intro()
    fb, db = reel()
    frames, durs = fa + fb, da + db
    pal = [f.convert('P', palette=Image.ADAPTIVE, colors=96) for f in frames]
    pal[0].save(f'{OUT}/reddit/pejsek.gif', save_all=True, append_images=pal[1:], duration=durs, loop=0,
                optimize=True, disposal=1)
    scene(*render('cook', 1800, 5, 'pancake'), 'Breakfast sticks to the clock')[0].save(f'{OUT}/reddit/pejsek_still.png')
    print('frames', len(frames), 'gif', os.path.getsize(f'{OUT}/reddit/pejsek.gif') // 1024, 'KB')
