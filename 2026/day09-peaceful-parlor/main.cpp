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
    if (k.top == t.top && k.right == t.right && k.bottom == t.bottom && k.left == t.left)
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
  return (t.bottom == val) + (t.left == val) + (t.right == val) + (t.top == val);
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

ll part_1(const vector<string> &lines) {
  size_t m = lines.size(), n = lines[0].size();
  vector<vector<Trace>> board(m, vector<Trace>(n));

  // setup board
  for (size_t i{0}; i < m; ++i) {
    for (size_t j{0}; j < n; ++j) {
      board[i][j] = get_trace(lines[i][j]);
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
  }

  ll total = 0;
  for (size_t i{0}; i < m; ++i) {
    for (size_t j{0}; j < n; ++j) {
      if (lines[i][j] == '#') continue;
      char at = get_char(board[i][j]);
      if (at == '.') continue;
      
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

  ll p1 = part_1(lines), p2 = 0;

  cout << p1 << "\n" << p2 << "\n";
}
