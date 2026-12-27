#include <bits/stdc++.h>
#include <cstddef>
using namespace std;
using ll = long long;

size_t kMaxDigit = 2026;

using adjmat = vector<vector<int>>;
using dist = pair<int, int>;

void build_graph(vector<string> &lines, adjmat &graph) {
  for (const string& line : lines) {
    stringstream s(line);
    int source; s >> source;
    char _;
    s >> _;
    int dest;
    while (s >> dest) {
      graph[source].push_back(dest);
      graph[dest].push_back(source);
      s >> _;
    }
  }
}

// returns node with max hits
void bfs(const adjmat &graph, vector<int> &hits,
    int start, int iters) {
  vector<bool> visited(graph.size(), false);
  queue<int> q;

  q.push(start);
  visited[start] = true;
  ++hits[start];

  while (iters-- > 0) {
    size_t curr = q.size();
    while (curr-- > 0) {
      int top = q.front(); q.pop();
      for (int neighbor : graph[top]) {
        if (!visited[neighbor]){
          q.push(neighbor);
          visited[neighbor] = true;
          ++hits[neighbor];
        }
      }
    }
  }
}

ll part_1(const adjmat &graph) {
  // count how many nodes are in the graph
  int total_nodes = 0;
  vector<int> q;
  vector<int> hits(graph.size(), 0);

  for (size_t i{0}; i < graph.size(); ++i) {
    const vector<int> &node = graph[i];
    if (node.size() > 0) ++total_nodes;
    // corner, MUST be only 4 nodes with only 2 edges
    if (node.size() == 2) {
      q.push_back(i);
    }
  }
  // 4 corners on a square
  assert(q.size() == 4);

  // size of the square
  // we have to do BFS n/2 times
  int to_traverse = sqrt(total_nodes) - 1;

  for (int start : q) {
    bfs(graph, hits, start, to_traverse);
  }

  size_t max_idx = 0;
  for (size_t i{0}; i < hits.size(); ++i) {
    // cout << hits[i] << " ";
    if (hits[i] > hits[max_idx]) max_idx = i;
  }
  // cout << endl;

  return max_idx;
}

pair<int, int> get_adj_corners(const adjmat &graph, int n) {
  pair<int, int> corners(-1, -1);
  for (size_t i{0}; i < graph.size(); ++i) {
    if (graph[i].size() == 2) {
      corners.first = i;
      break;
    }
  }

  queue<int> q;
  vector<bool> visited(graph.size(), false);
  visited[corners.first] = true;
  q.push(corners.first);

  while (n--) {
    size_t len = q.size();
    for (size_t i{0}; i < len; ++i) {
      int top = q.front(); q.pop();
      for (int v : graph[top]) {
        if (visited[v]) continue;
        if (graph[v].size() == 2) {
          corners.second = v;
          return corners;
        }
        q.push(v);
        visited[v] = true;
      }
    }
  }

  return corners;
}

void calculate_dist(const adjmat &graph, int src, vector<dist> &distances, int dist::*field) {
  vector<int> visited(graph.size(), false);
  queue<int> q;
  q.push(src); visited[src] = true;
  distances[src].*field = 0;

  while (!q.empty()) {
    int top = q.front(); q.pop();
    for (int v : graph[top]) {
      if (!visited[v]) {
        visited[v] = true;
        distances[v].*field = distances[top].*field + 1;
        q.push(v);
      }
    }
  }
}

void convert_coords(pair<int, int> &point, pair<int, int> &dir, bool flipped) {
  if (flipped) {
    swap(point.first, point.second);
  }
  point.first *= dir.first;
  point.second *= dir.second;
}

pair<int, int> part_2(const adjmat &graph) {
  // count how many nodes are in the graph
  int total_nodes = 0;
  vector<int> q;
  vector<int> hits(graph.size(), 0);

  for (size_t i{0}; i < graph.size(); ++i) {
    const vector<int> &node = graph[i];
    if (node.size() > 0) ++total_nodes;
    // corner, MUST be only 4 nodes with only 2 edges
    if (node.size() == 2) {
      q.push_back(i);
    }
  }

  // 4 corners on a square
  assert(q.size() == 4);

  int n = sqrt(total_nodes);
  // pick corner 0, then an adjacent corner
  auto corners = get_adj_corners(graph, n);

  vector<pair<int, int>> distances(graph.size(), {0, 0});
  calculate_dist(graph, corners.first, distances, &dist::first);
  calculate_dist(graph, corners.second, distances, &dist::second);

  /*
   * (0, 2), (1, 1), (2, 0)
   * (1, 3), (2, 2), (3, 1)
   * (2, 4), (3, 3), (4, 2)
   *
   * given any point (r, c):
   * (r + c) = the current row it's on, offset by the width of the array (since corners have dist of n - 1 away). divide by two since it gets counted twice by r and c
   * (r - c) = the current col it's on. same logic for rest of it. this will push into negatives, but that's fine since the offset will account for it regardless
   */
  vector<pair<int, int>> coords(graph.size(), {0, 0});
  for (size_t i{0}; i < distances.size(); ++i) {
    coords[i].first  = (distances[i].first + distances[i].second - (n - 1)) / 2;
    coords[i].second = (distances[i].first - distances[i].second - (n - 1)) / 2;
  }

  // now we need to find distance between point 1 and point 2
  // since we were given those two points
  // note: rotation is only 0, 90, 180, or 270 degrees
  pair<int, int> dA(coords[2].first - coords[1].first, coords[2].second - coords[1].second);
  // distance between them MUST be [-18, +29]
  // and we have to transform it into elf's coordinates
  // this line checks if it's mirrored
  bool flipped = abs(dA.second) == 18;
  // this is the direction mapping to figure out rotation AFTER flipping it
  pair<int, int> direction;

  if (flipped) {
    swap(dA.first, dA.second);
  }
  direction.first = (dA.first > 0) ? -1 : 1;
  direction.second = (dA.second < 0) ? -1 : 1;

  pair<int, int> dB(coords[3].first - coords[1].first, coords[3].second - coords[1].second);
  convert_coords(dB, direction, flipped);
  assert(dB.first == 9 && dB.second == 5);

  pair<int, int> dC(coords[2026].first - coords[1].first, coords[2026].second - coords[1].second);
  convert_coords(dC, direction, flipped);
  dC.first += 47;
  dC.second += 30;

  return dC;
}


int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) lines.push_back(s);

  adjmat graph(kMaxDigit + 1, vector<int>());
  build_graph(lines, graph);

  ll p1 = part_1(graph);
  pair<int, int> p2 = part_2(graph);

  cout << p1 << "\n" << p2.first << "," << p2.second << "\n";
}
