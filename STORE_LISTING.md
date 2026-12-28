# Pejsek a Kočička: store listing (1.1.0)

Published 2026-11-18 as 1.0.0: https://apps.rePebble.com/d4255cc5bf9d4b8a9840d935

## Basics

- **Name:** Pejsek a Kočička
- **Type:** Watchface (listed under Faces automatically)
- **Platforms:** Pebble Time 2 (emery), Pebble Round 2 (gabbro)
- **Version:** 1.0.0
- **UUID:** `0ed47ed5-1076-4cc3-a121-a2cc16133bdc` (keep it for every update)
- **Permissions:** Location (optional: weather for your places) and Read music (optional, Android).
  Health data stays on the watch. No internet access.
- **Source:** https://github.com/JohnMetsn/pejsek-a-kocicka (MIT)

## Short description

Doggy & Kitty after Josef Čapek: a big clock, and a little story on almost every glance.

## Description

Pejsek a Kočička ("Doggy and Kitty") are two friends from Josef Čapek's 1929 Czech children's book.
On your wrist they live their day next to a big, bold clock. Raise your wrist and they act out
one of 110 little stories: they chase each other, hide, flip a pancake that sticks to the clock,
build snowmen, or knock a digit off the time and put it back.

Their world follows yours:
- **The day:** breakfast at home, the garden by day, cooking in the evening, beds after 22:00,
  and the sky follows the real sunrise, sunset and moon.
- **The weather:** umbrellas in the rain, snowmen in the snow, the beach on hot days, a kite
  when it's windy, staying indoors in a storm.
- **You:**
  - plenty of steps sends them to the forest, a lazy day to the hammock;
  - a bad night's sleep means a sleepy coffee morning;
  - low battery makes the doggy dream of a bone;
  - a lost phone connection makes them write a letter;
  - Quiet Time draws the curtains.
- **Holidays:**
  - Czech: Easter, 28 October, St Nicholas, R.U.R. day (a robot visits);
  - American: Valentine's, 4th of July, Halloween, Thanksgiving;
  - Canadian: Canada Day, Thanksgiving;
  - plus Christmas and New Year's Eve.

They talk too: 397 lines that fit the moment and don't repeat for a while.

**Wear it and they find toys:** 18 of them, quick at first and then rarer, up to a whole year.
Every new toy is unwrapped in front of you and joins the shelf at home.

Battery friendly: the face redraws once a minute, stories play only when you look, and everything
rests during Quiet Time.

**Settings:**
- what wakes them: wrist raise, flick or backlight;
- animation length and speech bubbles;
- holidays: Czech, US, Canadian;
- °C/°F and 12/24 h;
- weather place;
- rest during Quiet Time;
- your toy collection.

Weather needs the Pebble app's weather plugin (Settings → Plugins → Plugins / permissions preview).
Music-driven dancing works on Android only.

A hobby project and open source (MIT): github.com/JohnMetsn/pejsek-a-kocicka. If you'd like to
buy me a coffee: ko-fi.com/U1O02AUNZB

Characters after Josef Čapek, *Povídání o pejskovi a kočičce* (1929, public domain). Not affiliated
with Česká televize or any film adaptation.

## Release notes (1.2.0)

Swedish holidays now have their own switch in the settings (still on by default). Easier on the battery: a story stops when you lower your arm, and a wrist flick does nothing while you sleep. Settings: links to buy me a coffee and to the source code.

## Release notes (1.1.0)

Tack! 42 new stories (110 in all), with priority for two weeks. A Swedish pack: fika, a moose, a Dala horse, northern lights. Nine new holidays with their own scenes and a name ribbon: Midsommar, Lucia, Kanelbullens dag, Kräftskiva, Valborg, Swedish National Day, Semmeldagen, St Patrick's Day, Lunar New Year. More variety: a shuffled story order. Steadier raise-to-look, no stories during sleep. And a letter from Sweden for Victoria.

## Release notes (1.0.0)

First release.

## Images

| Asset | File |
|---|---|
| Time 2 screenshots (200×228) | `store/store-time2/1_garden.png`, `2_home_evening.png`, `3_new_toy.png`, `4_snow_day.png`, `5_pancake_on_the_clock.gif` |
| Round 2 screenshots (260×260) | `store/store-round2/` (the same five) |
| Banners (720×320) | `store/banner_time2.png`, `store/banner_round2.png` |
| Icons | `store/icon_small_80.png`, `store/icon_large_144.png` |

The screenshots are rendered by the watchface's own drawing code (the host build of `src/c`, see
`tools/store/make_assets.py`), in the raw Pebble palette and with no watch frame.

## Light and look detector (2026-12-27)

- 1.3.0: a look is now recognised by `src/c/look.h` (forearm tilt, measured with [Look Lab](https://github.com/JohnMetsn/look-to-light)), which also works at a desk and lying down.
- New setting "Light up when you look", on by default, only while the face reacts to a raised wrist, so nobody who chose Shake or Off pays for it. Off in Quiet Time and during sleep.
- Both emulators: the recorded desk look lights up, recorded typing does not. Battery on the wrist not measured.

## 1.3.1 (prepared 2026-12-28, not published yet)

### Release notes

```text
When a timeline notice covers the bottom of the screen, the scene moves up so you can still see Doggy and Kitty.
```
