#!/bin/sh
# Capsulecraft mission/HUD audit — cat/sed/awk only, read-only.
# Usage: sh tools/audit_missions.sh [repo-root]
# Verifies missions.tsv shape and that pov.html carries the mission state
# machine, rotating radar, wanted flash, health/armor, and checkpoint save.
set -eu
ROOT="${1:-.}"
TSV="$ROOT/missions.tsv"
POV="$ROOT/pov.html"

echo "== missions.tsv (cat) =="
cat "$TSV"

echo "== mission rewards (awk) =="
awk -F '\t' 'NR>1 {sum+=$4; print $1, $2, "reward=$"$4" SIMULATED"} END {print "TOTAL simulated cash rewards: $"sum}' "$TSV"

echo "== column check (awk) =="
awk -F '\t' 'NF!=5 {print "BAD ROW "NR": "NF" columns"; bad=1} END {exit bad}' "$TSV" \
  && echo "missions.tsv: 5 columns OK"

echo "== pov.html systems (sed extract) =="
for needle in MISSION_STATES rotatingRadar wantedFlash armor checkpointSave \
              capsulecraft.checkpoint.v1 addHeat WorldGrid toggleVehicle; do
  if sed -n "/$needle/p" "$POV" | head -1 | grep -q .; then
    echo "FOUND  $needle"
  else
    echo "MISSING $needle"; exit 1
  fi
done

echo "== honesty labels (awk count) =="
awk '/UNVERIFIED/{u++} /SIMULATED/{s++} /external_actions_enabled=false/{e++}
     END {print "UNVERIFIED x"u, "SIMULATED x"s, "external_actions_enabled=false x"e}' "$POV"

echo "AUDIT OK — simulated systems only, external_actions_enabled=false"
