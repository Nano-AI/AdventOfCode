#include <bits/stdc++.h>
using namespace std;
using ll = long long;

enum Status {
  Unknown,
  No,
  Yes,
};

struct Trace {
  Status top = Status::Unknown, right = Status::Unknown,
         bottom = Status::Unknown, left = Status::Unknown;
};

static Trace get_trace(char c) {
  switch (c) {
  case '#':
    return Trace{Status::No, Status::No, Status::No, Status::No};
  case '|':
    return Trace{Status::Yes, Status::No, Status::Yes, Status::No};
  case '-':
    return Trace{Status::No, Status::Yes, Status::No, Status::Yes};
  case 'F':
    return Trace{Status::No, Status::Yes, Status::Yes, Status::No};
  case '7':
    return Trace{Status::No, Status::No, Status::Yes, Status::Yes};
  case 'L':
    return Trace{Status::Yes, Status::Yes, Status::No, Status::No};
  case 'J':
    return Trace{Status::Yes, Status::No, Status::No, Status::Yes};
  case '.':
  default:
    break;
  }
  return Trace{Status::Unknown, Status::Unknown, Status::Unknown,
               Status::Unknown};
}

static char get_char(const Trace &t) {
  for (char c : string("|-F7LJ")) {
    Trace k = get_trace(c);
    if (k.top == t.top && k.right == t.right && k.bottom == t.bottom &&
        k.left == t.left)
      return c;
  }
  return '.';
}

static bool pick_known(Status &a, Status &b) {
  if (a != Status::Unknown) {
    bool changed = (b != a);
    b = a;
    return changed;
  } else if (b != Status::Unknown) {
    bool changed = (b != a);
    a = b;
    return changed;
  }
  return false;
}

static size_t get_status_count(const Trace &t, const Status val) {
  return (t.bottom == val) + (t.left == val) + (t.right == val) +
         (t.top == val);
}

static bool fill_unknown_status(Trace &at, Status status) {
  size_t changed = 0;
  if (at.bottom == Status::Unknown) {
    ++changed;
    at.bottom = status;
  }
  if (at.right == Status::Unknown) {
    ++changed;
    at.right = status;
  }
  if (at.left == Status::Unknown) {
    ++changed;
    at.left = status;
  }
  if (at.top == Status::Unknown) {
    ++changed;
    at.top = status;
  }
  return changed > 0;
}

static ll get_baseline_time(char c) {
  switch (c) {
  case '|':
    return 2;
  case '-':
    return 3;
  case 'F':
    return 5;
  case '7':
    return 7;
  case 'L':
    return 11;
  case 'J':
    return 13;
  default:
    break;
  }
  return 0;
}

ll solve(const vector<string> &lines, bool loop_rule) {
  size_t m = lines.size(), n = lines[0].size();
  vector<vector<Trace>> board(m, vector<Trace>(n));

  size_t total_traces = m * n;
  // setup board
  for (size_t i{0}; i < m; ++i) {
    for (size_t j{0}; j < n; ++j) {
      board[i][j] = get_trace(lines[i][j]);
      if (lines[i][j] == '#') {
        --total_traces;
      }
    }
  }

  // update neighbors given a certain row and col
  auto neighbor_update = [&board](size_t row, size_t col) -> bool {
    Trace &at = board[row][col];
    bool updated = false;
    if (row < board.size() - 1) {
      Trace &under = board[row + 1][col];
      updated |= pick_known(at.bottom, under.top);
    }
    if (row > 0) {
      Trace &above = board[row - 1][col];
      updated |= pick_known(at.top, above.bottom);
    }
    if (col < board[row].size() - 1) {
      Trace &right = board[row][col + 1];
      updated |= pick_known(at.right, right.left);
    }
    if (col > 0) {
      Trace &left = board[row][col - 1];
      updated |= pick_known(at.left, left.right);
    }

    return updated;
  };

  auto current_finalize = [&board](size_t row, size_t col) -> bool {
    Trace &at = board[row][col];
    size_t yes_count = get_status_count(at, Status::Yes);
    size_t no_count = get_status_count(at, Status::No);

    if (yes_count == 2) {
      return fill_unknown_status(at, Status::No);
    } else if (no_count == 2) {
      return fill_unknown_status(at, Status::Yes);
    }

    return false;
  };

  auto walk = [&](size_t r, size_t c) -> tuple<size_t, size_t, size_t> {
    size_t len = 1;
    char came_from = ' ';

    while (true) {
      Trace &at = board[r][c];

      if (at.top == Status::Yes && came_from != 'T') {
        --r;
        came_from = 'B';
      } else if (at.right == Status::Yes && came_from != 'R') {
        ++c;
        came_from = 'L';
      } else if (at.bottom == Status::Yes && came_from != 'B') {
        ++r;
        came_from = 'T';
      } else if (at.left == Status::Yes && came_from != 'L') {
        --c;
        came_from = 'R';
      } else {
        return {r, c, len}; // no way forward, so this is the other end
      }
      ++len;
    }
  };

  auto forbid_early_loops = [&]() -> bool {
    bool updated = false;
    for (size_t i{0}; i < m; ++i) {
      for (size_t j{0}; j < n; ++j) {
        Trace &at = board[i][j];
        // if 2, then we are certain which ones to go down
        // if 0, then we have no idea
        if (get_status_count(at, Status::Yes) != 1)
          continue;

        auto [r, c, len] = walk(i, j);
        if (len == total_traces)
          continue;

        auto forbid = [&](Status &side) {
          if (side == Status::Unknown) {
            side = Status::No;
            updated = true;
          }
        };

        if (r == i && c == j + 1)
          forbid(at.right);
        if (r == i && c + 1 == j)
          forbid(at.left);
        if (c == j && r == i + 1)
          forbid(at.bottom);
        if (c == j && r + 1 == i)
          forbid(at.top);
      }
    }
    return updated;
  };

  // set corners + edges
  for (size_t i{0}; i < m; ++i) {
    board[i][0].left = Status::No;
    board[i][n - 1].right = Status::No;
  }
  for (size_t i{0}; i < n; ++i) {
    board[0][i].top = Status::No;
    board[m - 1][i].bottom = Status::No;
  }

  bool changed = true;
  while (changed) {
    changed = false;
    for (size_t i{0}; i < m; ++i) {
      for (size_t j{0}; j < n; ++j) {
        changed |= neighbor_update(i, j);
        changed |= current_finalize(i, j);
      }
    }

    if (loop_rule && !changed) {
      changed |= forbid_early_loops();
    }
  }

  ll total = 0;
  for (size_t i{0}; i < m; ++i) {
    for (size_t j{0}; j < n; ++j) {
      if (lines[i][j] == '#')
        continue;
      char at = get_char(board[i][j]);
      if (at == '.') {
        if (loop_rule) cerr << "unsolved: " << i << "," << j << "\n";
        continue;
      }

      ll baseline = get_baseline_time(at);
      ll pos_fac = 1 + i + 1'000 * j;
      total += baseline * pos_fac;
    }
    // cout << "\n";
  }
  // cout << endl;

  return total;
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);)
    lines.push_back(s);

  ll p1 = solve(lines, false), p2 = solve(lines, true);

  cout << p1 << "\n" << p2 << "\n";
}
