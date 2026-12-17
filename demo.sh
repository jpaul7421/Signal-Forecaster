#!/usr/bin/env bash
# Guided demo of signal-forecaster. Press Enter to advance each step.
# Usage: ./demo.sh          (pauses between steps)
#        ./demo.sh --fast   (no pauses, for a quick check)
set -e
cd "$(dirname "$0")"
PAUSE=1; [ "$1" = "--fast" ] && PAUSE=0
BIN=./signal-forecaster
[ -x "$BIN" ] || make

step() {  # step "title" "what to say"
  echo; echo "------------------------------------------------------------"
  echo "STEP $1"; echo "$2"; echo "------------------------------------------------------------"
  [ $PAUSE = 1 ] && read -r -p "[Enter to run] " _ || true
}

step "1/5: Forecast one ticker" "Doubly linked list + hash table + AVL tree + heap. NVDA, 5-day horizon, top 5 signals."
$BIN --ticker NVDA --horizon 5 --top-k 5

step "2/5: Scan every ticker" "Same engine over the whole universe; the max-heap ranks the strongest signals across all five."
$BIN --scan --horizon 5 --top-k 8

step "3/5: Interactive session" "Stack-based undo, AVL regime query, graph search (BFS tiers and Dijkstra chains)."
printf 'regime\npeers AMD\nset horizon 3\nset top-k 3\nundo\nundo\nquit\n' | $BIN -i

step "4/5: Honest walk-forward check" "One-day calls on AAPL; compare 'patterns + peers' against the always-long baseline."
$BIN --ticker AAPL --horizon 1 --top-k 3

step "5/5: Tests" "54 tests, 744 checks, under AddressSanitizer, LeakSanitizer and UBSan."
make test 2>&1 | tail -5
echo; echo "Demo complete."
