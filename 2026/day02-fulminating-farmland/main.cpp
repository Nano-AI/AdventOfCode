#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static int get_position(char c) {
  switch (c) {
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    case 'v':
      return 5;
  }
  return 0;
}

// sequence = "roygbv"
static int distance_to(char at, char to) {
  if (at == to) return 6;
  int rem = ((get_position(to) - get_position(at)) % 6 + 6) % 6;
  return (rem >= 0) ? rem : rem + 6;
}

ll part_1(vector<string> &lines) {
  ll dist = 0;
  char prev = 'r';
  for (char c : lines[0]) {
    dist += distance_to(prev, c);
    prev = c;
  }
  return dist;
}

ll part_2(vector<string> &lines) {
  const string seq = "roygbv";
  vector<int> counts(6, 0);
  int total = 0;
  string &program = lines[0];

  for (char c : program) {
    ++counts[get_position(c)];
    ++total;
  }

  string path = "";
  char at = 'r';
  int dist = 0;
  while (total > 0) {
    int target = get_position(at);
    while (counts[target] == 0) {
      target = (target + 5) % 6;
    }
    path += seq[target];
    dist += distance_to(at, seq[target]);
    at = seq[target];
    --counts[target];
    --total;
  }

  return dist;
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) lines.push_back(s);

  ll p1 = part_1(lines), p2 = part_2(lines);

  cout << p1 << "\n" << p2 << "\n";
}
