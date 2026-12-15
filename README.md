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
