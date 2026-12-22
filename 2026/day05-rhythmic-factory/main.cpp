#include <bits/stdc++.h>
#include <limits>
#include <numeric>
using namespace std;
using ll = long long;

enum Inst_t { APP, MULT, DIV, REPL, OCT, BKSP };

struct Inst {
  Inst_t type;
  ll val1;
  ll val2;
};

vector<Inst> parse_input(const vector<string> &lines) {
  if (lines.empty())
    return {};
  stringstream s(lines[0]);
  string at;
  vector<Inst> out;
  // keep going through inst by inst
  while (s >> at) {
    // cout << at << endl;
    // get current line
    stringstream line(at);
    // check if not digit (mult, div, oct, bksp)
    if (!isdigit(at[1])) {
      char type;
      line >> type >> type;
      ll val;
      // check for oct, bksp, *, /
      switch (type) {
      case 'o':
        out.emplace_back(Inst_t::OCT, 0, 0);
        continue;
      case 'b':
        out.emplace_back(Inst_t::BKSP, 0, 0);
        continue;
      case '*':
        line >> val;
        out.emplace_back(Inst_t::MULT, val, 0);
        continue;
      case '/':
        line >> val;
        out.emplace_back(Inst_t::DIV, val, 0);
        continue;
      default:
        break;
      }
    } else {
      ll val; char type;
      // handle -> and append
      line >> type >> val;
      line >> type;
      if (type == '-') {
        line >> type;
        ll val2; line >> val2;
        out.emplace_back(Inst_t::REPL, val, val2);
      } else {
        out.emplace_back(Inst_t::APP, val, 0);
      }
    }
  }
  return out;
}

ll process(const Inst &at, ll val) {
  switch (at.type) {
    case Inst_t::APP:
      return stoll(to_string(val) + to_string(at.val1));
    case Inst_t::OCT: {
      ll out = 0, place = 1;
      for (; val > 0; val /= 8, place *= 10)
        out += (val % 8) * place;
      return out;
    }
    case Inst_t::BKSP:
      return val / 10;
    case Inst_t::DIV:
      return val / at.val1;
    case Inst_t::MULT:
      return val * at.val1;
    case Inst_t::REPL: {
      string s = to_string(val), a = to_string(at.val1), b = to_string(at.val2);
      for (size_t i = 0; (i = s.find(a, i)) != string::npos; i += b.size())
        s.replace(i, a.size(), b);
      return stoll(s);
    }
  }
  return 0;
}

void explore(const vector<Inst> &input, ll at, int depth, set<ll> &seen) {
  seen.insert(at);
  if (depth == 0) return;
  for (const Inst &i : input)
    explore(input, process(i, at), depth - 1, seen);
}

ll part_1(const vector<Inst> &input) {
  set<ll> seen;
  explore(input, 0, 3, seen);
  return accumulate(seen.begin(), seen.end(), 0LL);
}

ll part_2(const vector<Inst> &input) {
  set<ll> seen{0};
  queue<ll> q;
  q.push(0);
  while (!q.empty()) {
    ll at = q.front();
    q.pop();
    for (const Inst &i : input) {
      ll next = process(i, at);
      if (next > 9999) continue;
      if (seen.insert(next).second) q.push(next);
    }
  }
  return accumulate(seen.begin(), seen.end(), 0LL);
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);)
    lines.push_back(s);

  vector<Inst> inst = parse_input(lines);
  ll p1 = part_1(inst), p2 = part_2(inst);

  cout << p1 << "\n" << p2 << "\n";
}
