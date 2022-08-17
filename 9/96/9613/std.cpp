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
template <class T> ostream &operator<<(ostream &os, const vector<T> &as) { const int sz = as.size(); os << "["; for (int i = 0; i < sz; ++i) { if (i >= 256) { os << ", ..."; break; } if (i > 0) { os << ", "; } os << as[i]; } return os << "]"; }
template <class T> void pv(T a, T b) { for (T i = a; i != b; ++i) cerr << *i << " "; cerr << endl; }
template <class T> bool chmin(T &t, const T &f) { if (t > f) { t = f; return true; } return false; }
template <class T> bool chmax(T &t, const T &f) { if (t < f) { t = f; return true; } return false; }

////////////////////////////////////////////////////////////////////////////////
struct ModInt {
  static unsigned M;
  unsigned x;
  ModInt() : x(0U) {}
  ModInt(unsigned x_) : x(x_ % M) {}
  ModInt(unsigned long long x_) : x(x_ % M) {}
  ModInt(int x_) : x(((x_ %= static_cast<int>(M)) < 0) ? (x_ + static_cast<int>(M)) : x_) {}
  ModInt(long long x_) : x(((x_ %= static_cast<long long>(M)) < 0) ? (x_ + static_cast<long long>(M)) : x_) {}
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
unsigned ModInt::M;
////////////////////////////////////////////////////////////////////////////////

using Mint = ModInt;

int N, M;

Mint bn[60][60];

Mint pw0[60], pw2[60];
Mint tail[60][60];

int main() {
  for (; ~scanf("%d%d%u", &N, &M, &Mint::M); ) {
    memset(bn, 0, sizeof(bn));
    for (int n = 0; n <= N; ++n) {
      bn[n][0] = bn[n][n] = 1;
      for (int k = 1; k < n; ++k) {
        bn[n][k] = bn[n - 1][k - 1] + bn[n - 1][k];
      }
    }
    
    const int med = (N + 1) / 2;
    
    Mint ans = 0;
    // fix m := median(A)
    for (int m = 0; m < M; ++m) {
      pw0[0] = 1;
      pw2[0] = 1;
      for (int i = 1; i <= N; ++i) {
        pw0[i] = pw0[i - 1] * m;
        pw2[i] = pw2[i - 1] * (M - 1 - m);
      }
      Mint crit[3][3] = {};
      crit[0][0] = m * (m - 1) / 2;
      crit[0][1] = m;
      crit[0][2] = m * (M - 1 - m);
      crit[1][1] = 0;
      crit[1][2] = (M - 1 - m);
      crit[2][2] = (M - 1 - m) * ((M - 1 - m) - 1) / 2;
      for (int c = 0; c <= N - 1; ++c) {
        const int d = N - 1 - c;
        for (int d0 = 0; d0 <= d; ++d0) for (int d2 = 0; d2 <= d; ++d2) {
          const Mint here = (d0 + d2 <= d) ? (bn[d][d0] * bn[d - d0][d2] * pw0[d0] * pw2[d2]) : 0;
          tail[d0 + 1][d2 + 1] = tail[d0 + 1][d2] + tail[d0][d2 + 1] - tail[d0][d2] + here;
        }
        for (int c0 = 0; c0 <= c; ++c0) for (int c1 = 0; c0 + c1 <= c; ++c1) {
          const int c2 = c - c0 - c1;
          const Mint num = bn[c][c0] * bn[c - c0][c1] * pw0[c0] * pw2[c2];
          for (int s = 0; s <= 2; ++s) for (int t = s; t <= 2; ++t) {
            /*
              c0 + [s=0] + a0 < med <= c0+c1 + [s<=1] + a0+a1
              c0 + [t=0] + b0 < med
            */
            int a0U = med - c0 - ((s == 0) ? 1 : 0);
            int a2U = c0 + c1 + ((s <= 1) ? 1 : 0) + d - med + 1;
            int b0U = med - c0 - ((t == 0) ? 1 : 0);
            if (0 < a0U && 0 < a2U && 0 < b0U) {
              chmin(a0U, d + 1);
              chmin(a2U, d + 1);
              chmin(b0U, d + 1);
              ans += num * crit[s][t] * tail[a0U][a2U] * tail[b0U][d + 1];
            }
          }
        }
      }
    }
    
    printf("%u\n", ans.x);
  }
  return 0;
}
