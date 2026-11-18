# r/pebble post (draft, 1.0.0)

Attach `store/reddit/pejsek.gif` (both watches; the pair walks in, then real glances play).
The fallback still is `store/reddit/pejsek_still.png`.

The listing went live on 2026-11-18.

**Title:**

Pejsek a Kočička: Doggy & Kitty from a 1929 Czech children's book live next to your clock, with 68 little stories (Time 2 + Round 2, open source)

**Body:**

This is my most ambitious Pebble project so far, and honestly a test of how far one watchface can
go.

**Pejsek a Kočička** ("Doggy and Kitty") come from a 1929 children's book by the Czech painter and
writer **Josef Čapek**. Every Czech kid knows them: two friends who keep house together, bake a
cake with everything they like in it, and get a lot of things charmingly wrong. Josef also gave the
world the word **robot**: he suggested it to his brother Karel, who used it in the play *R.U.R.*
So on R.U.R. day (25 January) a robot drops by.

On the watch the clock comes first: a big, bold panel with the date and the weather. The pair live
their day around it, drawn as little retro pixel sprites in a world full of detail. They sometimes
play with the digits too: they bounce a ball off them, polish one until it shines, flip a pancake
that sticks to the clock, or knock a digit off and put it back.

**Raise your wrist and almost every glance is different.** There are 68 short stories (chases,
hide and seek, snowball fights, sandcastles, dreams), and they don't repeat within 10 glances.
They also talk, with 348 lines that fit the moment ("18:25. SNACK O'CLOCK!") and don't repeat
within 20 glances.

**What shapes their world:**
- **Time of day:** breakfast, the garden, cooking in the evening, bed after 22:00, plus the real
  sunrise, sunset and moon phase (a full moon gets its own scene).
- **Weather** (from the Pebble app's weather plugin): rain means umbrellas, snow means snowmen,
  28 °C or more means the beach, wind brings out the kite, a storm sends them indoors.
- **Steps:** a big day sends them to the forest; a lazy one, to the hammock.
- **Sleep:** a bad night means a sleepy coffee morning.
- **Battery:** under 20 % the doggy dreams of a big bone.
- **Phone connection:** if it's lost, they write a letter.
- **Music playing:** they dance (Android only; iOS doesn't let apps see what's playing).
- **Quiet Time:** the curtains close and everything rests.
- **Holidays:**
  - Czech: Easter with a pomlázka, 28 October, St Nicholas, R.U.R. day;
  - American: Valentine's, 4th of July with a proper 13-stripe flag, Halloween, Thanksgiving;
  - Canadian: Canada Day and Thanksgiving;
  - plus Christmas and New Year's Eve.
- **Wear time:** 18 toys to unlock, quick at first and then rarer, up to a year. Each one is
  unwrapped in front of you and lands on the toy shelf at home.

**Battery:** it redraws once a minute and animates only when you look. On my Time 2 a full day of
glancing at it a lot used about 5 %.

Written in C for Time 2 and Round 2. It paints every pixel itself, and the stories run as tiny
bytecode scripts from flash, so there's room for many more. I've worn it on my Time 2. The Round 2
version is tested in the emulator only, so if you have a Round 2 I'd love to hear how it looks.

It's a hobby project, so it's **open source (MIT)**: take it apart, add stories, make your own pair.
https://github.com/JohnMetsn/pejsek-a-kocicka

If you enjoy it and feel like buying me a coffee: https://ko-fi.com/U1O02AUNZB. Thanks!

Store: https://apps.rePebble.com/d4255cc5bf9d4b8a9840d935
