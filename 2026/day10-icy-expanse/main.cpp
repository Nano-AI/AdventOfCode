#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static int m, n;

static bool in_bounds(int row, int col) {
  return row >= 0 && col >= 0 && row < m && col < n;
}

const static vector<pair<int, int>> dp = {
  { 1,  0},
  { 0,  1},
  {-1,  0},
  { 0, -1}
};

ll bfs(const vector<string> &lines, size_t start_row, size_t start_col) {
  vector<vector<bool>> visited(m, vector<bool>(n, false));
  queue<pair<int, int>> q;
  q.emplace(start_row, start_col);
  visited[start_row][start_col] = true;

  ll depth = 1;
  while (!q.empty()) {
    int size = q.size();
    while (size--) {
      auto [row, col] = q.front(); q.pop();
      for (auto [dr, dc] : dp) {
        auto nr = row + dr, nc = col + dc;
        if (!in_bounds(nr, nc)) continue;
        if (lines[nr][nc] == '@') {
          return depth;
        }
        if (visited[nr][nc] || lines[nr][nc] == '#') continue;
        visited[nr][nc] = true;
        q.emplace(nr, nc);
      }
    }
    ++depth;
  }

  return -1;
}

ll solve_region(const vector<string> &region) {
  m = region.size(), n = region[0].size();
  ll sum = 0;
  for (int i{0}; i < m; ++i) {
    for (int j{0}; j < n; ++j) {
      if (region[i][j] == 'S') {
        sum += bfs(region, i, j);
      }
    }
  }
  return sum;
}

ll part_1(const vector<string> &lines) {
  ll out = 1;
  vector<string> region;
  for (const auto &s : lines) {
    if (!s.empty()) {
      region.push_back(s);
    } else if (!region.empty()) {
      out *= solve_region(region);
      region.clear();
    }
  }
  if (!region.empty()) out *= solve_region(region);
  return out;
}

vector<vector<int>> shelter_dist(const vector<string> &lines) {
  vector<vector<int>> dist(m, vector<int>(n, -1));
  queue<pair<int, int>> q;
  for (int i{0}; i < m; ++i) {
    for (int j{0}; j < n; ++j) {
      if (lines[i][j] == 'S') {
        dist[i][j] = 0;
        q.emplace(i, j);
      }
    }
  }
  while (!q.empty()) {
    auto [row, col] = q.front(); q.pop();
    for (auto [dr, dc] : dp) {
      int nr = row + dr, nc = col + dc;
      if (lines[nr][nc] == '#' || dist[nr][nc] != -1) continue;
      dist[nr][nc] = dist[row][col] + 1;
      q.emplace(nr, nc);
    }
  }
  return dist;
}

// plain BFS took over a minute, using A* cut this down by a lot
ll multibfs(const vector<string> &lines, vector<pair<int, int>> &starts) {
  m = lines.size(), n = lines[0].size();
  auto dist = shelter_dist(lines);

  auto estimate = [&](const vector<pair<int, int>> &robots) {
    int worst = 0;
    for (auto [r, c] : robots) worst = max(worst, dist[r][c]);
    return worst;
  };

  // {moves + estimate, moves, robots}, smallest first
  using State = tuple<int, int, vector<pair<int, int>>>;
  priority_queue<State, vector<State>, greater<State>> pq;
  set<vector<pair<int, int>>> visited;
  pq.emplace(estimate(starts), 0, starts);

  while (!pq.empty()) {
    auto [total, moves, robots] = pq.top(); pq.pop();
    if (!visited.insert(robots).second) continue;
    if (estimate(robots) == 0) return moves;

    for (auto [dr, dc] : dp) {
      auto copy = robots;
      for (auto &np : copy) {
        int nr = np.first + dr, nc = np.second + dc;
        if (lines[nr][nc] == '#') continue;
        np = {nr, nc};
      }
      if (!visited.contains(copy)) {
        pq.emplace(moves + 1 + estimate(copy), moves + 1, copy);
      }
    }
  }

  return -1;
}

ll solve_region_2(const vector<string> &region) {
  m = region.size(), n = region[0].size();
  ll sum = 0;
  vector<pair<int, int>> start_positions;
  for (int i{0}; i < m; ++i) {
    for (int j{0}; j < n; ++j) {
      if (region[i][j] == '@') {
        start_positions.emplace_back(i, j);
      }
    }
  }

  sum += multibfs(region, start_positions);
  return sum;
}

ll part_2(const vector<string> &lines) {
  ll out = 1;
  vector<string> region;
  for (const auto &s : lines) {
    if (!s.empty()) {
      region.push_back(s);
    } else if (!region.empty()) {
      out *= solve_region_2(region);
      region.clear();
    }
  }
  if (!region.empty()) out *= solve_region_2(region);
  return out;
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) lines.push_back(s);

  ll p1 = part_1(lines), p2 = part_2(lines);

  cout << p1 << "\n" << p2 << "\n";
}
