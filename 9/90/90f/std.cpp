#pragma GCC optimize ("Ofast")
#pragma GCC optimize ("unroll-loops")

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <bitset>
#include <complex>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

using Int = long long;

template <class T1, class T2> ostream &operator<<(ostream &os, const pair<T1, T2> &a) { return os << "(" << a.first << ", " << a.second << ")"; };
template <class T> void pv(T a, T b) { for (T i = a; i != b; ++i) cerr << *i << " "; cerr << endl; }
template <class T> bool chmin(T &t, const T &f) { if (t > f) { t = f; return true; } return false; }
template <class T> bool chmax(T &t, const T &f) { if (t < f) { t = f; return true; } return false; }

////////////////////////////////////////////////////////////////////////////////
template <unsigned M_> struct ModInt {
  static constexpr unsigned M = M_;
  unsigned x;
  constexpr ModInt() : x(0U) {}
  constexpr ModInt(unsigned x_) : x(x_ % M) {}
  constexpr ModInt(unsigned long long x_) : x(x_ % M) {}
  constexpr ModInt(int x_) : x(((x_ %= static_cast<int>(M)) < 0) ? (x_ + static_cast<int>(M)) : x_) {}
  constexpr ModInt(long long x_) : x(((x_ %= static_cast<long long>(M)) < 0) ? (x_ + static_cast<long long>(M)) : x_) {}
  ModInt &operator+=(const ModInt &a) { x = ((x += a.x) >= M) ? (x - M) : x; return *this; }
  ModInt &operator-=(const ModInt &a) { x = ((x -= a.x) >= M) ? (x + M) : x; return *this; }
  ModInt &operator*=(const ModInt &a) { x = (static_cast<unsigned long long>(x) * a.x) % M; return *this; }
  ModInt &operator/=(const ModInt &a) { return (*this *= a.inv()); }
  ModInt pow(long long e) const {
    if (e < 0) return inv().pow(-e);
    ModInt a = *this, b = 1U; for (; e; e >>= 1) { if (e & 1) b *= a; a *= a; } return b;
  }
  ModInt inv() const {
    unsigned a = M, b = x; int y = 0, z = 1;
    for (; b; ) { const unsigned q = a / b; const unsigned c = a - q * b; a = b; b = c; const int w = y - static_cast<int>(q) * z; y = z; z = w; }
    assert(a == 1U); return ModInt(y);
  }
  ModInt operator+() const { return *this; }
  ModInt operator-() const { ModInt a; a.x = x ? (M - x) : 0U; return a; }
  ModInt operator+(const ModInt &a) const { return (ModInt(*this) += a); }
  ModInt operator-(const ModInt &a) const { return (ModInt(*this) -= a); }
  ModInt operator*(const ModInt &a) const { return (ModInt(*this) *= a); }
  ModInt operator/(const ModInt &a) const { return (ModInt(*this) /= a); }
  template <class T> friend ModInt operator+(T a, const ModInt &b) { return (ModInt(a) += b); }
  template <class T> friend ModInt operator-(T a, const ModInt &b) { return (ModInt(a) -= b); }
  template <class T> friend ModInt operator*(T a, const ModInt &b) { return (ModInt(a) *= b); }
  template <class T> friend ModInt operator/(T a, const ModInt &b) { return (ModInt(a) /= b); }
  explicit operator bool() const { return x; }
  bool operator==(const ModInt &a) const { return (x == a.x); }
  bool operator!=(const ModInt &a) const { return (x != a.x); }
  friend std::ostream &operator<<(std::ostream &os, const ModInt &a) { return os << a.x; }
};
////////////////////////////////////////////////////////////////////////////////

constexpr unsigned MO = 998244353;
using Mint = ModInt<MO>;


// floor(sqrt(a))
long long floorSqrt(long long a) {
  long long b = a, x = 0, y = 0;
  for (int e = (63 - __builtin_clzll(a)) & ~1; e >= 0; e -= 2) {
    x <<= 1;
    y <<= 1;
    if (b >= (y | 1) << e) {
      b -= (y | 1) << e;
      x |= 1;
      y += 2;
    }
  }
  return x;
}


constexpr int E = 41;
constexpr int LIM = 1'000'010;
int lpf[LIM], moe[LIM];

int N;
Int K;
vector<int> P;

vector<vector<int>> graph;
Mint dp[1010][E][E], work[E][E];
Mint fs[E];

int main() {
  iota(lpf, lpf + LIM, 0);
  fill(moe + 1, moe + LIM, 1);
  for (int p = 2; p < LIM; ++p) if (lpf[p] == p) {
    for (int n = p; n < LIM; n += p) {
      chmin(lpf[n], p);
      moe[n] = (n / p % p == 0) ? 0 : -moe[n];
    }
  }
  
  for (; ~scanf("%d%lld", &N, &K); ) {
    P.assign(N, -1);
    for (int u = 1; u < N; ++u) {
      scanf("%d", &P[u]);
      --P[u];
    }
    
    graph.assign(N, {});
    for (int u = 1; u < N; ++u) {
      graph[P[u]].push_back(u);
    }
    
    // ub, sum
    memset(dp, 0, sizeof(dp));
    memset(fs, 0, sizeof(fs));
    fs[0] = 1;
    for (int u = N; --u >= 0; ) {
      for (int a = 0; a < E; ++a) {
        dp[u][a][0] = 1;
      }
      for (const int v : graph[u]) {
        memset(work, 0, sizeof(work));
        for (int a = 0; a < E; ++a) for (int b = 0; a + b < E; ++b) {
          for (int c = 0; a + b + c < E; ++c) {
            work[a][b + c] += dp[u][a][b] * dp[v][a][c];
          }
        }
        memcpy(dp[u], work, sizeof(work));
      }
      if (u == 0) {
        for (int a = 1; a < E; ++a) for (int b = 0; a + b < E; ++b) {
          fs[a + b] += (dp[u][a][b] - dp[u][a - 1][b]);
        }
      } else {
        memset(work, 0, sizeof(work));
        for (int a = 0; a < E; ++a) for (int b = 0; a + b < E; ++b) {
          work[a][a + b] += dp[u][a][b];
        }
        memcpy(dp[u], work, sizeof(work));
        for (int a = 1; a < E; ++a) for (int b = 0; b < E; ++b) {
          dp[u][a][b] += dp[u][a - 1][b];
        }
      }
    }
// cerr<<"fs = ";pv(fs,fs+E);
    
    Mint ans = 0;
    for (Int a = 1; a * a * a <= K; ++a) if (moe[a]) {
      for (Int b = 1; a * a * a * b * b <= K; ++b) {
        Mint num = 1;
        Int aa = a, bb = b;
        auto check = [&](Int p) -> void {
          int e = 0;
          for (; aa % p == 0; aa /= p) e += 3;
          for (; bb % p == 0; bb /= p) e += 2;
          num *= fs[e];
        };
        for (; aa > 1; ) check(lpf[aa]);
        for (; bb > 1; ) check(lpf[bb]);
        num *= (K / (a * a * a * b * b));
        ans += num;
      }
    }
    printf("%u\n", ans.x);
  }
  return 0;
}
