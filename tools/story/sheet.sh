#!/bin/bash
# Contact sheet: tools/story/sheet.sh OUT.png T_MS screen(emery|gabbro) STATE... (5 glances each, natural story choice)
cd "$(dirname "$0")/../.." || exit 1
OUT=$1; TM=$2; SCR=$3; shift 3
T=host/out/sheet; rm -rf $T; mkdir -p $T; ROWS=()
for st in "$@"; do L=(); for g in 1 2 3 4 5; do PANEL=1 GLANCE=$g ./host/render_story $st $TM >/dev/null; sips -s format png host/out/${st}_$SCR.ppm --out $T/${st}_$g.png >/dev/null 2>&1; L+=($T/${st}_$g.png); done
  node tools/img/sbs.js $T/row_$st.png 1 "${L[@]}"; ROWS+=($T/row_$st.png); done
node tools/img/vstack.js "$OUT" "${ROWS[@]}"
