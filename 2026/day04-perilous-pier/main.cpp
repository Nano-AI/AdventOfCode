#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool has_period(const string &code, size_t len) {
  string inst(len, '?');
  for (size_t i = 0; i < code.size(); ++i) {
    if (code[i] == '?') continue;
    char &slot = inst[i % len];
    if (slot == '?') slot = code[i];
    else if (slot != code[i]) return false;
  }
  return true;
}

ll part_1(const vector<string> &input) {
  ll out = 0;
  for (const string &code : input) {
    if (code.empty()) continue;
    size_t p = 1;
    while (!has_period(code, p)) ++p;
    out += p;
  }
  return out;
}

ll part_2(const vector<string> &input) {
  string in;
  for (const string &code : input) {
    in += code;
  }

  ll p = 1;
  while (!has_period(in, p)) ++p;

  return p;
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;

  for (string s; getline(in, s);) lines.push_back(s);

  ll p1 = part_1(lines), p2 = part_2(lines);

  cout << p1 << "\n" << p2 << "\n";
}
