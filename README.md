# Advent of Code

My solutions to [Advent of Code](https://adventofcode.com/), one folder per puzzle. I had outside help on some of the harder puzzles.

| Year | Days in repo | Languages |
|------|--------------|-----------|
| 2026 | 1-8 | C++ |
| 2025 | 1-8 | C++ (days 2-8), Java (day 1) |
| 2024 | 1-11 | Rust (days 3, 4, 7, 8, 10, 11), Python (days 5, 6, 9), C++ (days 1, 2) |

## Worth a look

- `2026/day08-word-pass/main.cpp`: part 2 reads characters near position 10^14 of a string that grows by appending a reversed slice of itself each step. Instead of building it, it inverts the length formula with the quadratic formula to find which step wrote an index, maps the index back to its source, and repeats until it lands in the seed.
- `2026/day07-lava-flows/main.cpp`: each line places a named point absolutely, as an offset from another point, or as the midpoint of two others. Part 1 resolves them recursively; part 2 turns each line into a linear expression and substitutes known variables until the target is a constant.
- `2026/day06-obscured-airfield/main.cpp`: recovers grid coordinates from an adjacency list alone. BFS distances from two adjacent corners give each node's row and column, and two reference nodes fix the reflection and rotation.
- `2025/day08-playground/main.cpp`: sorts every pairwise distance between 3D points and merges them in that order with a union-find (union by size, path compression), as in Kruskal's algorithm.
- `2025/day05-cafeteria/main.cpp`: sorts and merges overlapping ranges, then binary-searches the merged ranges for each ID.

## Running

C++ solutions read `input.txt` from their own folder and are built with the `aoc` script (Python 3, compiles with `c++ -std=c++20`):

```sh
./aoc run  2026 8   # compile and run on input.txt
./aoc run  2026 8 -O3 -march=native   # extra flags go to the compiler
./aoc test 2026 8   # run on example.txt, check against example.out if present
./aoc               # list the other commands (scaffold, submit, stars)
```

`include/bits/stdc++.h` makes `#include <bits/stdc++.h>` work with clang on macOS. Downloading inputs and submitting need the adventofcode.com session cookie in `$AOC_SESSION` or `~/.config/aoc/session`. The Rust, Python and Java solutions are standalone and not handled by the script.

Puzzle inputs, examples and puzzle text are not committed, because Advent of Code asks people not to share them. To run a solution, put your own input in its folder as `input.txt`.
