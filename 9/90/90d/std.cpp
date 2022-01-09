/**
 *    author:  tourist
 *    created: 05.12.2021 19:18:42       
**/
#include <bits/stdc++.h>

using namespace std;

vector<int> Solve(vector<int> p, vector<int> s) {
  int n = (int) p.size();
  if (p[0] != 1 || s[n - 1] != 1) return vector<int>();
  for (int i = 0; i < n - 1; i++) {
    if (p[i + 1] != p[i] && p[i + 1] != p[i] + 1) {
      return vector<int>();
    }
    if (s[i + 1] != s[i] && s[i + 1] != s[i] - 1) {
      return vector<int>();
    }
  }
  int L = p[n - 1];
  if (s[0] != L) {
    return vector<int>();
  }
  for (int i = 0; i < n; i++) {
    if (p[i] + s[i] <= L) {
      return vector<int>();
    }
  }
  for (int i = 0; i < n; i++) {
    if (i == 0 || p[i] > p[i - 1]) {
      if (i == n - 1 || s[i] > s[i + 1]) {
        if (p[i] + s[i] != L + 1) {
          return vector<int>();
        }
      }
    }
  }
  string zp = "";
  for (int i = 0; i < n; i++) if (i == 0 || p[i] > p[i - 1]) zp += "1"; else zp += "0";
  string zs = "";
  for (int i = 0; i < n; i++) if (i == n - 1 || s[i] > s[i + 1]) zs += "1"; else zs += "0";
  vector<int> sz;
  vector<int> idx(n);
  int ptr = 0;
  for (int i = 0; i < n; i++) {
    if (zp[i] == '1') {
      sz.push_back(0);
    }
    if (zs[i] == '1') {
      idx[i] = ptr;
      ptr++;
    } else {
      idx[i] = (int) sz.size() - 1;
    }
    sz[idx[i]] += 1;
  }
  for (int i = 0; i < (int) sz.size() - 1; i++) {
    sz[i + 1] += sz[i];
  }
  for (int i = 0; i < n; i++) {
    idx[i] = --sz[idx[i]];
  }
  return idx;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int tt;
  cin >> tt;
  while (tt--) {
    int n;
    cin >> n;
    vector<int> p(n);
    vector<int> s(n);
    for (int i = 0; i < n; i++) {
      cin >> p[i];
    }
    for (int i = 0; i < n; i++) {
      cin >> s[i];
    }
    auto a = Solve(p, s);
    if (a.empty()) {
      cout << "No" << '\n';
    } else {
      cout << "Yes" << '\n';
      for (int i = 0; i < n; i++) {
        if (i > 0) {
          cout << " ";
        }
        cout << a[i] + 1;
      }
      cout << '\n';
    }
  }
  return 0;
}
