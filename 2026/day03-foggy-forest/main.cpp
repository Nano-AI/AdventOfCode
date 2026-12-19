#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Square {
  size_t row;
  size_t col;
};

static bool is_square(const vector<string> &lines, Square candidate, size_t len) {
  auto [row, col] = candidate;
  if (row + len >= lines.size() || col + len >= lines.size()) {
    return false;
  }

  return (
    lines[row][col] == '#' &&
    lines[row + len][col] == '#' &&
    lines[row][col + len] == '#' &&
    lines[row + len][col + len] == '#'
  );
}


ll part_1(const vector<string> &lines) {
  ll out = 0;
  vector<Square> candidates;
  candidates.reserve(lines.size());

  for (size_t r = 0; r < lines.size(); ++r) {
    for (size_t c = 0; c < lines.size(); ++c) {
      if (lines[r][c] == '#') {
        for (Square &cand : candidates) {
          if (is_square(lines, {cand.row, cand.col}, c - cand.col)) {
            ++out;
          }
        }
        candidates.emplace_back(r, c);
      }
    }
    candidates.clear();
  }

  return out;
}

struct Diff {
  int d_row;
  int d_col;
};

ll part_2(const vector<string> &lines) {
  size_t n = lines.size();
  vector<pair<int, int>> trees;

  for (size_t r{0}; r < n; ++r) {
    for (size_t c{0}; c < n; ++c) {
      if (lines[r][c] == '#') trees.emplace_back(r, c);
    }
  }

  auto has = [&](int r, int c) {
    return r >= 0 && c >= 0 && r < n && c < n && lines[r][c] == '#';
  };

  ll out = 0;
  for (size_t i{0}; i < trees.size(); ++i) {
    for (size_t j{i + 1}; j < trees.size(); ++j) {
      pair<int, int> a = trees[i], b = trees[j];
      int dr = b.first - a.first, dc = b.second - a.second;
      out += (has(a.first + dc, a.second - dr) && has(b.first + dc, b.second - dr))
        + (has(a.first - dc, a.second + dr) && has(b.first - dc, b.second + dr));
    }
  }

  return out / 4;
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) lines.push_back(s);

  ll p1 = part_1(lines), p2 = part_2(lines);

  cout << p1 << "\n" << p2 << "\n";
}
