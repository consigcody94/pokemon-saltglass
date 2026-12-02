#!/bin/bash
# Play a fresh new game from the title screen until the first map loads (needs load.lua running).
cd "$(dirname "$0")/../.."
[ "$1" = "--resume" ] || { python3 tools/qa/step.py "WAIT:300" >/dev/null; python3 tools/qa/step.py "START:120" >/dev/null; }
for i in $(seq 1 120); do
  o=$(python3 tools/qa/step.py "A:45" 2>/dev/null)
  m=$(echo "$o" | python3 -c "import json,sys
try: print(json.load(sys.stdin)['map'])
except Exception: print('[0, 0]')")
  if [ "$m" != "[0, 0]" ]; then echo "map loaded after $i presses: $o"; exit 0; fi
  if [ $((i % 10)) -eq 0 ]; then python3 tools/qa/step.py "START:30" >/dev/null; fi
done
echo "map never loaded"; exit 1
