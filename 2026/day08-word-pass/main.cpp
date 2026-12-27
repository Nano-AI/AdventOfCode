#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void get_input(const vector<string> &lines, char *seed, int *passwd_start, int *passwd_len) {
  if (sscanf(lines[0].c_str(), "Seed: %31s", seed) != 1) {
    cerr << "ERROR: Unable to read seed" << endl;
    return;
  }
  if (sscanf(lines[1].c_str(), "Password start: %d", passwd_start) != 1) {
    cerr << "ERROR: Unable to read password start" << endl;
    return;
  }
  if (sscanf(lines[2].c_str(), "Password length: %d", passwd_len) != 1) {
    cerr << "ERROR: Unable to read password length" << endl;
    return;
  }
}

string part_1(const string &seed, size_t passwd_start, size_t passwd_len) {
  int step = 1;
  string password(seed);

  while (password.size() < passwd_start + passwd_len) {
    // cout << "Step " << step << ":\n";
    // cout << password << endl;
    // need to go from step + step to step
    // so 2 * step - 2 to step - 1
    for (int i = 2 * step - 2; i >= step - 1; --i) {
      password.push_back(password[i]);
    }
    ++step;
  }

  return password.substr(passwd_start - 1, passwd_len);
}

ll approx_steps(ll P, ll L) {
  double det = 1 + 8 * (P - L);
  double approx_steps = (sqrt(det) - 1.0) / 2.0;
  ll s = floor(approx_steps) + 1;

  ll start = L + ((s - 1)*s)/2;
  assert(start <= P && "Error with start <= P");
  assert(P < start + s && "Error with P < start + s");

  return static_cast<ll>(s);
}

string part_2(const string &seed, size_t passwd_start, size_t passwd_len) {
  /*
  since the step size only adds n per step,
  we know that the total length given a step size
  is the initial length (L) plus the sum of the step sizes.

  len = L + s(s + 1)/2

  given the previous step size (s - 1):
  start = L + (s - 1)(s) / 2
  offset = i - start

  given the for loop in part 1:
  source = 2s - 2 - offset 
         = 2s - 2 - i + start

  find smallest value for s that satisfies this equation:
  L + s(s + 1)/2 > passwd_start + passwd_len
  s^2 + s + 2(L - P) > 0
  s ~= (-1 +- sqrt(1^2 - 8(1)(L - P))) / 2
  s ~= (-1 + sqrt(1 + 8(P - L))) / 2
  */
  string out;
  ll L = seed.size();
  for (size_t i{0}; i < passwd_len; ++i) {
    ll index = passwd_start - 1 + i;
    while (index >= L) {
      ll s = approx_steps(index, L);
      ll start = L + ((s - 1)*s)/2;
      ll offset = index - start;
      index = 2*s - 2 - offset;
    }
    out.push_back(seed[index]);
  }
  return out;
}

int main() {
  ifstream in("input.txt");
  vector<string> lines;
  for (string s; getline(in, s);) lines.push_back(s);

  char raw_seed[32];
  int passwd_start, passwd_len;

  get_input(lines, raw_seed, &passwd_start, &passwd_len);
  string seed(raw_seed);

  string p1 = part_1(seed, passwd_start, passwd_len);
  ll new_passwd = static_cast<ll>(passwd_start) + 100000000000000LL;

  string p2 = part_2(seed, new_passwd, passwd_len);

  cout << p1 << "\n" << p2 << endl;
}
