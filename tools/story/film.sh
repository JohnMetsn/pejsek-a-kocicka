#!/bin/sh
# Filmstrip of one glance: tools/story/film.sh STATE STORY OUT.png [times...]  (STORY=-1: natural choice; env GLANCE, CELEBRATE pass through)
cd "$(dirname "$0")/../.." || exit 1
ST=$1; SID=$2; OUT=$3; shift 3
TIMES=${*:-"300 1000 1700 2400 3100 3800 4500 5400"}
T=host/out/film; rm -rf $T; mkdir -p $T
E=""; G=""
for t in $TIMES; do
  if [ "$SID" = "-1" ]; then PANEL=1 GLANCE=${GLANCE:-7} ./host/render_story $ST $t >/dev/null || exit 1
  elif echo "$SID" | grep -q "^[a-z]"; then STORY_NAME=$SID PANEL=1 GLANCE=${GLANCE:-7} ./host/render_story $ST $t >/dev/null || exit 1
  elif [ "$SID" -ge 0 ]; then STORY=$SID PANEL=1 GLANCE=${GLANCE:-7} ./host/render_story $ST $t >/dev/null || exit 1
  else PANEL=1 GLANCE=${GLANCE:-7} ./host/render_story $ST $t >/dev/null || exit 1; fi
  for s in emery gabbro; do sips -s format png host/out/${ST}_$s.ppm --out $T/${s}_$t.png >/dev/null 2>&1; done
  E="$E $T/emery_$t.png"; G="$G $T/gabbro_$t.png"
done
A=tools/img
node $A/sbs.js $T/e.png 1 $E && node $A/sbs.js $T/g.png 1 $G && node $A/vstack.js "$OUT" $T/e.png $T/g.png
