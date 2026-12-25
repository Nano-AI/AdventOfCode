#include <bits/stdc++.h>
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

pair<int, int> get_adj_corners(const adjmat graph, int a, int n) {
  vector<bool> visited(graph.size(), false);
  visited[a] = true;

  queue<int> q;
  while (n--) {
    int top = q.front(); q.pop();
    if (graph[top].size() == 2) {
      return {a, top};
    }

    for (int neighbor : graph[top]) {
      if (!visited[neighbor]) {
        visited[neighbor] = true;
        q.push(neighbor);
      }
    }
  }

  return {a, -1};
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

void part_2(const adjmat &graph) {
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
  auto corners = get_adj_corners(graph, q[0], n);

  vector<pair<int, int>> distances(graph.size(), {0, 0});
  calculate_dist(graph, corners.first, distances, &dist::first);
  calculate_dist(graph, corners.second, distances, &dist::second);
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) lines.push_back(s);

  adjmat graph(kMaxDigit + 1, vector<int>());
  build_graph(lines, graph);

  ll p1 = part_1(graph), p2 = 0;

  cout << p1 << "\n" << p2 << "\n";
}
