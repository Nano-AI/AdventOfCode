#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll part_1(vector<string> &lines) {
  unordered_map<string, int> counts;
  for (string &s : lines) {
    ++counts[s];
  }

  vector<pair<int, string>> occ;
  for (auto& [r, c] : counts) {
    occ.emplace_back(c, r);
  }

  sort(occ.rbegin(), occ.rend());

  return stoi(occ[0].second) * stoi(occ[1].second) * stoi(occ[2].second);
}

ll part_2(vector<string> &lines) {
  unordered_map<string, int> counts;
  for (string &s : lines) {
    ++counts[s];
  }

  vector<pair<int, string>> occ;
  for (auto& [r, c] : counts) {
    occ.emplace_back(c, r);
  }

  sort(occ.begin(), occ.end());

  return stoi(occ[0].second) * stoi(occ[1].second) * stoi(occ[2].second);
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) {
    lines.push_back(s);
  }

  ll p1 = part_1(lines);
  ll p2 = part_2(lines);

  cout << p1 << "\n" << p2 << "\n";
}
