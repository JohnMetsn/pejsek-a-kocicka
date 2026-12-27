# Pejsek a Kočička

*Doggy & Kitty, after Josef Čapek (1929).* A watchface for Pebble Time 2 and Pebble Round 2 where two
little friends live their day next to your clock, and almost every glance shows them doing something
new.

![Pejsek a Kočička on Pebble Time 2 and Pebble Round 2](store/reddit/pejsek.gif)

**Get it:** [Pebble app store](https://apps.rePebble.com/d4255cc5bf9d4b8a9840d935)

This is my most ambitious Pebble project so far, and a test of how much a single watchface can do.
It's a hobby project, so it's open source: take it apart, change it, make your own pair.

## What's new in 1.1 ("Tack!")

- **42 new stories** (110 in all). For two weeks after the update, every other glance is a new one.
- **A Swedish pack:** fika, a moose, a rocking Dala horse, northern lights, and a Dala horse on the dresser.
- **Nine new holidays**, each with its own scene, story and a ribbon naming the day:
  Midsommar, Lucia, Kanelbullens dag, Kräftskiva, Valborg, Swedish National Day, Semmeldagen,
  St Patrick's Day and Lunar New Year.
- **A letter from Sweden:** the first glance after the update plays a thank-you story for Victoria,
  whose kind words started this update.
- **More variety:** stories now come like a shuffled deck, so you see 28-30 different ones in 30 glances.
- **Steadier raise-to-look:** only a real glance (forearm tilted towards you) starts a story. A watch on
  the desk or a typing hand doesn't, and there are no stories during sleep.

## What it does

- **The time comes first:** a big clock panel with the date and the weather. The characters
  sometimes play with the digits: they bounce a ball off them, polish them, paint them, or knock
  one off and put it back.
- **A little story on every glance:** raise your wrist (or flick it) and they act out one of
  **110 short stories**: chases, hide and seek, pancakes stuck to the clock, snowball fights,
  sandcastles, dreams. The stories never repeat within 10 glances.
- **They talk:** **397 lines**, picked by context (time of day, weekday, weather, your steps,
  sleep, battery, holidays) and never repeated within 20 glances. Some use live data, like
  "18:25. SNACK O'CLOCK!".
- **Their world follows your day:**
  - home in the morning, out in the garden by day, cooking in the evening, asleep after 22:00;
  - the weather moves them: rain means umbrellas, snow means sledging and snowmen, 28 °C or more
    means the beach, a storm sends them indoors, wind brings out the kite, and real fog only
    shows when the air is near saturated;
  - the sky follows the real sunrise, sunset and moon phase, and a full moon has its own scene;
  - your steps send them for a walk in the forest, or into the hammock on a lazy day;
  - a bad night's sleep means a sleepy coffee morning;
  - low battery makes the doggy dream of a big bone;
  - a lost phone connection makes them write a letter;
  - music playing makes them dance (Android only, see below);
  - Quiet Time draws the curtains.
- **Holidays:**
  - Czech: Easter with a pomlázka, 28 October, St Nicholas, and R.U.R. day on 25 January, when
    a robot visits;
  - American: Valentine's Day, 4th of July, Halloween, Thanksgiving;
  - Canadian: Canada Day and Canadian Thanksgiving;
  - Swedish (since 1.1): Valborg, National Day, Midsommar, Kräftskiva, Kanelbullens dag, Lucia,
    Semmeldagen;
  - plus St Patrick's Day, Lunar New Year, Christmas and New Year's Eve;
  - a ribbon under the clock names the day.
- **Toys you unlock by wearing it:** 18 toys, quick at first (1, 2, 3, 5, 8, 12 hours…) and then
  slower, up to a whole year. Each new toy is unwrapped in front of you on your next glance, and
  then shows up on the toy shelf at home and around the garden.

## Requirements

- Pebble Time 2 (`emery`) or Pebble Round 2 (`gabbro`).
- Weather comes from the Pebble app's **weather plugin**. Turn it on in the Pebble app under
  Settings → Plugins → Plugins / permissions preview. Without it they live in a mild sunny
  default.
- "Music is playing" comes from the music plugin, which the Pebble app offers on Android only;
  iOS doesn't let apps see what another app is playing.
- Permissions: Location (optional, for the weather) and Read music (optional). No internet access.

## Battery

The face redraws once a minute. A story plays for about 6 seconds at 10 fps only when you look, and stops when you lower your arm.
Raise-to-look reads the accelerometer at 10 Hz in batches of 5, and one sample at a time only while the arm is rising. It pauses completely during Quiet Time (you can turn that off in settings).

On my Time 2, a full day of glancing at it quite often used about 5 % of the battery. That was before version 1.3, which
turns the light on when you look (you can switch it off) and reads the sensor more often.

## Settings

All in English, in the Pebble app:
- what wakes them: raising your wrist, a flick, or the backlight;
- whether the light comes on when you look;
- how long they play;
- speech bubbles;
- which holidays they celebrate (Czech, US, Canadian, Swedish);
- °C/°F and 12/24 h (or follow the phone and watch);
- the weather place;
- rest during Quiet Time;
- a list of the toys found so far and the next one coming;
- a "wave at me now" button;
- "start over".

## How it's built

Plain C on the Pebble SDK 4.44, drawing every pixel straight into the frame buffer. No bitmaps
except the 18×25 sprites, which are drawn at 2×.

| Path | What |
|---|---|
| `src/c/main.c` | inputs, triggers, persistence, the draw loop |
| `src/c/plan.c` | turns the inputs into a scene, an activity and modifiers; holidays, toy unlocks |
| `src/c/scenes.c` | the five worlds: home, garden, beach, winter, forest |
| `src/c/acts.c` | the still activities (3+ variants each, rotating every few minutes) |
| `src/c/story.c` | the story player, props and the "new toy" unwrap |
| `src/c/hud.c` | the clock panel, date and weather tag |
| `tools/story/stories.c`, `tools/story/pack_*.c` | the 110 stories (the base set plus story packs), in C, compiled to bytecode by `tools/story/stc.py` into a resource (`tools/story/gen.sh`) |
| `tools/phrases/phrase_lines.h` | the 397 lines, packed into a resource by `tools/phrases/gen.sh` |
| `tools/convert.js` | sprites and the 5×7 font from `tools/sprites/` into `src/c/assets_data.h` |
| `host/` | a Mac/Linux renderer of the same C code: `host/run.sh all` renders every test scene to PNG; `PANEL=1` approximates the Time 2 display colours |

Stories and lines live in flash resources, not in app RAM, so there's room for many more. To add
a story: write it in `tools/story/stories.c`, run `tools/story/gen.sh`, then preview it with
`tools/story/build.sh && tools/story/film.sh garden_ball yourstory out.png`.

Build: `pebble build` (SDK 4.44). Store images: `tools/store/make_assets.py` (needs Pillow).

## Credits

- Characters after **Josef Čapek**, *Povídání o pejskovi a kočičce* (1929). The original book is
  in the public domain. This project is not affiliated with Česká televize or any film or TV
  adaptation, and it uses none of their material.
- Josef Čapek also gave the world the word **robot**: he suggested it to his brother Karel, who
  used it in his play *R.U.R.* (1920). That's why a robot visits on 25 January, the anniversary
  of the play's premiere.
- Code: MIT licence, © 2026 John Metsn.

If you enjoy it and would like to buy me a coffee: [ko-fi.com/U1O02AUNZB](https://ko-fi.com/U1O02AUNZB).
Thank you!
