# signal-forecaster: voiceover script (5-minute video)

**Jasmine Paul and Nikki Mandendiyan · CS 210 · target about 4:30, limit 5:00**

**Pronunciations:** DOJI = DOH-jee · AVL = ay-vee-ell · Dijkstra = DIKE-struh · deque = deck

## What the video must show (from the assignment)

Introduction · walkthrough of the five slides · data structures and design decisions · a live demo of the application **compiling and running** · a brief discussion of results. The order below covers all five: slides 1 to 4, then the demo, then slide 5.

## How to record (two passes)

1. **Screen pass.** In the project folder, run `./demo_record.sh` with a large terminal font and record the screen. It types each command itself, starting with `make clean && make -j2` so the compile is visible, and takes about 85 seconds. Use `--manual` to advance with Enter. Do it once, clean, without talking.
2. **Voice pass.** Record Jasmine's and Nikki's lines separately, one slide at a time, then lay them over the slides (exported from the deck) and the screen recording in your editor. Stretch or trim the terminal clip to match the demo lines.

Italic lines are what should be on screen. Bold names mark the spoken lines. Jasmine 274 words, Nikki 288, 562 total, about 3:45 of speech at a normal pace. Slides 1 to 4 and 5 take roughly 3 minutes with speech, and the demo clip runs about 85 seconds, so the video should land near 4:30, about 30 seconds under the limit. Time your real recording; if it runs long, shorten slide 4 first.

## Slide 1: Title, introduction, problem statement (0:00-0:35)

*On screen: Slide 1: title and problem statement.*

**Jasmine:** Good afternoon. We're Jasmine Paul and Nikki Mandendiyan, and this is signal-forecaster.

**Nikki:** Traders often read candlestick patterns by eye and trust them without measuring how often they actually worked. Our problem: can a program measure that from history, using only information available at the time, and can related stocks improve the estimate?

**Jasmine:** Our answer is a C++17 tool built on five data structures that we wrote from scratch. All of its data is simulated, with known patterns planted in it, so we can verify what it finds.

## Slide 2: Solution and architecture (0:35-1:10)

*On screen: Slide 2: the four-stage architecture.*

**Nikki:** Here is the architecture. The tool loads and validates daily candles from CSV files into one linked list per ticker, and encodes each pattern as a short label, for example UP followed by DOJI (DOH-jee).

**Nikki:** Training makes a single walk-forward pass through time, so a pattern is recorded only after its outcome would have been known.

**Jasmine:** Then the forecaster looks up the current pattern's history, adds a peer adjustment from the lead-lag graph, and a heap ranks the strongest signals for the report or the interactive mode.

## Slide 3: Data structures and algorithms (1:10-1:48)

*On screen: Slide 3: the structures table. Highlight each row as it is mentioned.*

**Jasmine:** Each structure has a specific job. A doubly linked list stores each stock's candles, read backward for patterns and forward for outcomes. Deques and stacks compute rolling statistics and swing points, and a second stack provides undo.

**Nikki:** A hash table maps each pattern label to its history. An AVL tree indexes past days by volatility for range queries, and a heap selects the top signals. A weighted directed graph models which tickers lead which.

**Jasmine:** The algorithms are breadth-first search, Dijkstra's (DIKE-struh's) algorithm for multi-step chains, a merge sort we wrote, binary search, and heap selection.

## Slide 4: Implementation, complexity analysis, testing (1:48-2:24)

*On screen: Slide 4: complexity table and testing.*

**Nikki:** The project is about six and a half thousand lines of C++17 including tests, compiled with warnings as errors. Hash lookups are constant time on average, the AVL tree is log n with range queries in log n plus k, the heap is log n, and Dijkstra is V plus E times log V.

**Jasmine:** For testing, fifty-four tests with seven hundred forty-four checks compare each structure against a brute-force or standard-library reference, verify there is no look-ahead, and run under address, leak and undefined-behavior sanitizers. Bad input raises clear errors.

## Live demo (between slides 4 and 5): Live demo: compile and run (2:24-3:45)

*On screen: Cut to the terminal recording from ./demo_record.sh. It types each command itself.*

*On screen: On screen: make clean, then make. The compiler output scrolls.*

**Jasmine:** Now the live demo. First, we compile from scratch, with warnings as errors and sanitizers on.

*On screen: On screen: the NVDA five-day forecast. Highlight the signal table, then the Peer-graph boost line.*

**Nikki:** Here is a five-day forecast for NVDA, which is Nvidia. Each row is an active pattern with its match count and win rate, ranked by the heap. The boost line shows the graph adding about nine tenths of a percent.

*On screen: On screen: interactive mode: regime, peers AMD (highlight the MSFT to AAPL to AMD line), set horizon 3, undo, quit.*

**Jasmine:** In interactive mode, regime queries the AVL tree, peers uses Dijkstra to find the chain from MSFT to AAPL to AMD, and undo pops a stack.

*On screen: On screen: the AAPL one-day forecast. Highlight the three Walk-forward lines at the bottom.*

**Nikki:** The out-of-sample check on AAPL: patterns plus peers is right about sixty-five percent of the time, against sixty-two for always betting up.

*On screen: On screen: the tests run. Highlight the last line.*

**Jasmine:** And all fifty-four tests pass.

## Slide 5: Results, conclusions, future improvements (3:45-4:25)

*On screen: Back to slides. Slide 5: results table.*

**Nikki:** The results: at a one-day horizon, our calls beat always-long on four of five tickers. At five days there is no edge, which we attribute to limited history. The graph recovered all four planted relationships at the right lags.

**Jasmine:** In conclusion, each structure earned its place, and measuring honestly mattered more than a good headline number. The limits are simulated data, few matches for rare patterns, and overlapping outcomes. Future work is real market data, pooling patterns across tickers, and modeling trading costs.

**Jasmine:** The code and tests are in our GitHub repository. Thank you.

## Numbers to have ready if asked

- One-day hit rate, patterns+peers vs always-long: AAPL 65.3 vs 62.3, AMD 60.8 vs 53.8, MSFT 56.8 vs 55.3, NVDA 54.8 vs 50.8, SPY 54.8 vs 57.3. Beats on 4 of 5, not SPY.
- Five-day NVDA: 44.1 vs 44.6, no edge.
- Out of sample: last 40% of history, from 2026-01-30, about 199 matured bars per ticker. 500 daily bars total.
- Peer graph: 7 edges (4 planted, 3 weaker). NVDA peer boost +0.92% (SPY to NVDA, lag 2 days). AMD chain MSFT to AAPL to AMD, lag 2 days.
- Tests: 54 tests, 744 checks, under AddressSanitizer, LeakSanitizer and UBSan. About 6,500 lines including tests.
- Whole run (load, train, fit, forecast, check): about 10 ms optimized, 40 ms with sanitizers.
- Data is simulated (tools/generate_data.cpp) with 4 planted lead-lag edges.
