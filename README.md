# Advent of Code

My solutions to [Advent of Code](https://adventofcode.com/). I did get help from the internet, but most of it is mine.

## Layout

```
<year>/dayNN-<title>/   one folder per puzzle (main.cpp, solution.py, Cargo project, ...)
include/bits/stdc++.h   so `#include <bits/stdc++.h>` works with clang on macOS
aoc                     C++ runner (below)
```

Puzzle inputs and examples (`*.txt`) are git-ignored, since AoC asks people not to publish them.

## Running C++ solutions

```sh
./aoc pull 2026            # make a folder for every released day: main.cpp template + example.txt
./aoc new  2026 13 "Title" # make one day's folder by hand
./aoc test 2026 3          # compile, run on example.txt, check against example.out
./aoc run  2026 3          # compile, run on input.txt
```

- Solutions read `input.txt` from their own folder. `test` swaps the example in, so code never has to change between the two.
- Put expected example answers in `example.out`, one line per line of output, to get ✓/✗ per line.
- `export AOC_SESSION=<session cookie from adventofcode.com>` and `pull`/`new` also download `input.txt`.
- In Zed: open a day's `main.cpp` → `task: spawn` → **aoc: test** / **aoc: run**. clangd picks up `compile_flags.txt`.

## Boost

Installed with `brew install boost` (headers in `/opt/homebrew/include`). `./aoc`, `compile_flags.txt` (clangd) and
the Neovim config all pass `-I/opt/homebrew/include`, so `#include <boost/...>` just works. Most of Boost is
header-only; the few compiled parts (regex, program_options, ...) also need `-L/opt/homebrew/lib -lboost_<name>`.
Useful for AoC: `boost/functional/hash.hpp` (`hash_combine` for pair/tuple keys), `boost/algorithm/string.hpp`
(`split`, `trim`), `boost/multi_array.hpp`, `boost/graph/*` (Dijkstra, components), `boost/multiprecision/cpp_int.hpp`
(big integers).

## Stars, submitting, offline calendar

```sh
./aoc submit 2026 4          # run on input.txt, submit output line 1 (line 2 once part 1 is ★), asks Y/n
./aoc submit 2026 4 2 12345  # submit a specific answer for part 2
./aoc flush 2026             # send answers queued while offline
./aoc offline                # offline mode: submit only queues, nothing touches the network
./aoc online                 # back to normal, shows what is queued
./aoc stars 2026             # sync ★ from the site, save part 2 text into puzzle.html
open 2026/index.html         # offline calendar: ★ per part, ✓ when a day is done
```

- Each day keeps `puzzle.html` (both parts once unlocked, plus your answers) for reading offline.
- Stars live in `<year>/stars.json`. A right answer updates it, fetches part 2 and rebuilds `index.html`.
- Session cookie: `$AOC_SESSION` or `~/.config/aoc/session`. In the browser, open DevTools → Application → Cookies → adventofcode.com, copy the `session` value, then
  `mkdir -p ~/.config/aoc && pbpaste > ~/.config/aoc/session && chmod 600 ~/.config/aoc/session`.
