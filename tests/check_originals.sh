#!/bin/sh
# Renders the 40 original presets with the test harness (jtest) and fails if any differs from tests/originals_lu.txt
# by more than 0.5 LU. Usage: tests/check_originals.sh path/to/jtest
J="$1"; REF="$(dirname "$0")/originals_lu.txt"
NAMES=$(grep -v '^#' "$REF" | awk '{print $1}' | tr '\n' ' ')
"$J" check "$NAMES" | awk -v ref="$REF" 'BEGIN { while ((getline l < ref) > 0) if (l !~ /^#/) { split (l, a, " "); r[a[1]] = a[2] } }
  $1 == "LU" { d = $2 - r[$5]; if (d < 0) d = -d; if (d > 0.5) { print "changed:", $5, r[$5], "->", $2; bad = 1 } n++ }
  END { print n, "originals checked"; exit bad }'
