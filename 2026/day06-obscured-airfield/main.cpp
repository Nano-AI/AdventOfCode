#include <bits/stdc++.h>
using namespace std;
using ll = long long;

size_t kMaxDigit = 2026;

void build_graph(vector<string> &lines, vector<vector<int>> &graph) {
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
void bfs(const vector<vector<int>> &graph, vector<int> &hits,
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

ll part_1(const vector<vector<int>> &graph) {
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

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) lines.push_back(s);

  vector<vector<int>> graph(kMaxDigit + 1, vector<int>());
  build_graph(lines, graph);

  ll p1 = part_1(graph), p2 = 0;

  cout << p1 << "\n" << p2 << "\n";
}
