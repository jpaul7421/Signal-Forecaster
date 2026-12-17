#!/usr/bin/env bash
# Recording-friendly demo for the 5-minute video. Types each command on screen, runs it
# for real (including a from-scratch compile), then waits so a voiceover can talk over it.
# Total runtime is about 85 seconds.
#
#   ./demo_record.sh            timed pauses
#   ./demo_record.sh --manual   wait for Enter after each step instead
#   ./demo_record.sh --fast     no typing effect, no pauses (quick check)
#
# Tip: clear the terminal, use a large font (about 18-20pt), and start recording first.
cd "$(dirname "$0")"
DELAY=0.04; MANUAL=0; P1=12; P3=8; P4=5; R1=9; R2=10
[ "$1" = "--manual" ] && MANUAL=1
[ "$1" = "--fast" ] && { DELAY=0; P1=0; P3=0; P4=0; R1=0; R2=0; }

wait_() { if [ $MANUAL = 1 ]; then read -r -s -p "" _; echo; else sleep "$1"; fi; }
typeit() { printf '$ '; local s="$1" i; for ((i=0;i<${#s};i++)); do printf '%s' "${s:$i:1}"; sleep $DELAY; done; sleep 0.3; echo; }
run() { typeit "$1"; eval "$1"; wait_ "$2"; }

clear
echo "# signal-forecaster: demo"; sleep 1
echo; echo "# 1. Compile from scratch (C++17, warnings as errors, sanitizers on)"
run "make clean && make -j2" 2

echo; echo "# 2. Forecast one ticker"
run "./signal-forecaster --ticker NVDA --horizon 5 --top-k 5" $P1

echo; echo "# 3. Interactive mode: regime (AVL tree), peers (graph + Dijkstra), undo (stack)"
typeit "./signal-forecaster -i"
if [ $MANUAL = 1 ] || [ "$1" = "--fast" ]; then
  printf 'regime\npeers AMD\nset horizon 3\nundo\nquit\n' | ./signal-forecaster -i
else
  { sleep 1; echo regime; sleep $R1; echo "peers AMD"; sleep $R2; echo "set horizon 3"; sleep 2.5; echo undo; sleep 3.5; echo quit; } | ./signal-forecaster -i
fi
sleep 1

echo; echo "# 4. Out-of-sample check (one-day horizon)"
run "./signal-forecaster --ticker AAPL --horizon 1 --top-k 3" $P3

echo; echo "# 5. Tests"
run "make test 2>&1 | tail -4" $P4
