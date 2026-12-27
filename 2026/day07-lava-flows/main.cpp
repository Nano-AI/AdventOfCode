#include <bits/stdc++.h>
#include <variant>
using namespace std;
using ll = long long;

struct At {
  double x, y;
};

struct Offset {
  double dx, dy; string from;
};

struct Between {
  string a, b;
};

using Node = variant<At, Offset, Between>;
using Graph = unordered_map<string, Node>;

Graph graph;

optional<pair<string, Node>> parse_node(const string &line) {
  char name[32], a[32], b[32];
  int x, y;
  const char *s = line.c_str();

  if (sscanf(s, "%31s is at %d,%d", name, &x, &y) == 3) {
    return pair<string, Node>{name, At{static_cast<double>(x), static_cast<double>(y)}};
  } else if (sscanf(s, "%31s is %d,%d from %31s", name, &x, &y, a) == 4) {
    return pair<string, Node>{name, Offset{static_cast<double>(x), static_cast<double>(y), a}};
  } else if (sscanf(s, "%31s is between %31s and %31s", name, a, b) == 3) {
    return pair<string, Node>{name, Between{a, b}};
  }

  return nullopt;
}

void parse_input(vector<string> &lines) {
  for (const string& line : lines) {
    auto n = parse_node(line);
    if (n.has_value()) {
      graph[n->first] = n->second;
    }
  }
}

optional<At> helper(const string &at) {
  auto it = graph.find(at);
  if (it == graph.end()) {
    return nullopt;
  }

  if (auto *b = get_if<Between>(&it->second)) {
    optional<At> p1 = helper(b->a);
    optional<At> p2 = helper(b->b);
    if (!p1 || !p2) {
      return nullopt;
    }

    int sx = p1->x + p2->x;
    int sy = p1->y + p2->y;
    assert(sx % 2 == 0 && sy % 2 == 0 && "Between needs a double!");

    At updated{sx / 2.0, sy / 2.0};
    graph[at] = updated;
    return updated;
  } else if (auto *o = get_if<Offset>(&it->second)) {
    optional<At> from = helper(o->from);
    if (!from) {
      return nullopt;
    }

    At updated{from->x + o->dx, from->y + o->dy};
    graph[at] = updated;
    return updated;
  } else if (auto *a = get_if<At>(&it->second)) {
    return *a;
  }

  return nullopt;
}

optional<At> part_1() {
  return helper("SHOVEL");
}

struct Expr {
  unordered_map<string, double> terms;
  double cx = 0, cy = 0;
};

unordered_map<string, Expr> formulas;

Expr line_to_expr(const string &name, Node &node) {
  Expr expr;
  if (auto *a = get_if<At>(&node)) {
    // (x, y) = A
    // (x, y) - A = 0
    expr.cx = static_cast<double>(a->x);
    expr.cy = static_cast<double>(a->y);
    expr.terms[name] += -1;
  } else if (auto *b = get_if<Between>(&node)) {
    // (P + Q) / 2 = A -> 0.5P + 0.5Q - A = 0
    expr.terms[b->a] += 0.5;
    expr.terms[b->b] += 0.5;
    expr.terms[name] += -1;
  } else if (auto *o = get_if<Offset>(&node)) {
    // dest - from = offset
    // dest - from - offset = 0
    expr.terms[o->from] += -1;
    expr.terms[name] += 1;
    expr.cx += -o->dx;
    expr.cy += -o->dy;
  }
  return expr;
}

void merge_exprs(Expr &dest, Expr &src, double mult) {
  for (auto &[v, m] : src.terms) {
    dest.terms[v] += mult * m;
  }
  dest.cx += mult * src.cx;
  dest.cy += mult * src.cy;
}

void substitute(Expr &e) {
  stack<string> to_replace;
  // keep replacing till we can't substitute anything else
  while (true) {
    for (auto &[var, mult] : e.terms) {
      if (formulas.contains(var)) {
        to_replace.push(var);
      }    
    }

    if (to_replace.empty()) {
      break;
    }

    while (!to_replace.empty()) {
      auto top = to_replace.top(); to_replace.pop();
      merge_exprs(e, formulas[top], e.terms[top]);
      e.terms.erase(top);
    }
  }

  // handle values with mult ~0
  for (auto &[var, mult] : e.terms) {
    if (abs(mult) < 1e-9) {
      to_replace.push(var);
    }
  }

  while (!to_replace.empty()) {
    auto top = to_replace.top(); to_replace.pop();
    e.terms.erase(top);
  }
}

optional<At> part_2(const vector<string> &lines) {
  // sadly this did not work :(
  // return helper("X");
  for (const auto &line : lines) {
    auto n = parse_node(line);
    if (!n.has_value()) continue;
    Expr e = line_to_expr(n->first, n->second);
    substitute(e);
    // we don't have any terms left
    if (e.terms.empty()) {
      continue;
    }

    // pull a variable out
    string var = e.terms.begin()->first;
    double mult = e.terms.begin()->second;
    // remove it
    e.terms.erase(e.terms.begin());
    // e.x of what we're doing
    // 8x + y - 10 = 0
    // 8x = 10 - y
    // x = 10/8 - y/8 
    for (auto &kv : e.terms) {
      kv.second /= -mult;
    }
    e.cx /= -mult; e.cy /= -mult;
    formulas[var] = e;
  }

  Expr sol;
  sol.terms["X"] = 1;
  substitute(sol);

  if (!sol.terms.empty()) {
    return nullopt;
  }

  return At{sol.cx, sol.cy};
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) lines.push_back(s);

  parse_input(lines);

  auto p1 = part_1();
  if (p1.has_value()) {
    cout << p1->x << "," << p1->y << "\n";
  } else {
    cout << "N/A" << endl;
  }

  auto p2 = part_2(lines);
  if (p2.has_value()) {
    cout << p2->x << "," << p2->y << "\n";
  } else {
    cout << "N/A" << endl;
  }
}
