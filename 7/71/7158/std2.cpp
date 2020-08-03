#include <bits/stdc++.h>
#define ri register int
using namespace std;
const int rlen = 1 << 20 | 5, inf = 0x3f3f3f3f;
char buf[rlen], *ib = buf, *ob = buf;
#define gc() (((ib == ob) && (ob = (ib = buf) + fread(buf, 1, rlen, stdin))), ib == ob ? -1 : *ib++)
inline int read() {
  static int ans;
  static char ch;
  for (ans = 0, ch = gc(); !isdigit(ch); ch = gc());
  while (isdigit(ch)) ans = ((ans << 2) + ans << 1) + (ch ^ 48), ch = gc();
  return ans;
}
typedef long long ll;
template <typename T> inline void exgcd(T a, T b, T &x, T &y) {
  if (!b) { x = 1, y = 0; return; }
  exgcd(b, a - a / b * b, y, x);
  y -= a / b * x;
}
template <typename T> inline void ckmin(T &a, T b) { a > b ? a = b : 0; }
template <typename T> inline void ckmax(T &a, T b) { a < b ? a = b : 0; }
namespace modular {
  const int mod = 1e9 + 7;
  int ret;
  inline int add(int a, int b) { return a < mod - b ? a + b : a - mod + b; }
  inline int dec(int a, int b) { return a < b ? a - b + mod : a - b; }
  inline int mul(int a, int b) { return (ll)a * b % mod; }
  inline void Add(int &a, int b) { a = a < mod - b ? a + b : a - mod + b; }
  inline void Dec(int &a, int b) { a = a < b ? a - b + mod : a - b; }
  inline void Mul(int &a, int b) { a = (ll) a * b % mod; }
  inline int ksm(int a, int p) { for (ret = 1; p; p >>= 1, Mul(a, a)) (p & 1) && (Mul(ret, a), 1); return ret; }
  inline int fix(int x) {
    x <= - mod || x >= mod ? x %= mod : 0;
    return x < 0 ? x + mod : x;
  }
  inline int Inv(int a) {
    static int x, y;
    return exgcd(a, mod, x, y), fix(x);
  }
}  using namespace modular;
const int N = 45;
int n, m, mn[N], a[N][N];
map <int, int> e[N][N];
bool vs[N], cnc[N][N];
inline int cal(int s, int dt, int lm) {
  int res = 1;
  for (ri i = 0, x, y, ix, iy; i < lm; ++i) {
    x = i + dt, ix = s >> i & 1;
    if (!ix) Mul(res, mn[x]);
    for (ri j = 0; j < lm; ++j) {
      y = j + dt, iy = s >> j & 1;
      if (!cnc[x][y]) continue;
      if (!ix && !iy) return 0;
      int mx = max(ix ? mn[x] : 0, iy ? mn[y] : 0);
      if (mx != a[x][y]) return 0;
    }
  }
  return res;
}
inline int solve() {
  static int f[1 << 21 | 5];
  int X = n / 2, Y = n - X;
  int l1 = 1 << X, l2 = 1 << Y;
  for (ri s = 0; s < l1; ++s) f[s] = cal(s, 0, X);
  for (ri i = 1; i < l1; i <<= 1) for (ri j = 0; j < l1; j += i << 1) for (ri k = 0; k < i; ++k) Add(f[j + k], f[j + k + i]);
  int res = 0;
  for (ri s = 0, t, S; s < l2; ++s) if (t = cal(s, X, Y)) {
    S = 0;
    for (ri y = 0; y < Y; ++y) for (ri x = 0; x < X; ++x) if (cnc[y + X][x]) {
      if (!(s >> y & 1) || mn[y + X] != a[y + X][x]) {
        if (mn[x] != a[y + X][x]) return 0;
        S |= 1 << x;
      }
    }
    Add(res, mul(t, f[S]));
  }
  return res;
}
int main() {
//   #ifdef ldxcaicai
//   freopen("lx.in", "r", stdin);
//   #endif
  for (ri tt = read(); tt; --tt) {
    n = read(), m = read();
    assert(1 <= n && n <= 38);
    assert(0 <= m && m <= 10000);
    map <int, int> vl;
    memset(cnc, 0, sizeof(cnc));
    memset(vs, 0, sizeof(vs));
    bool ff = 1;
    for (ri x, y; m; --m) {
      x = read() - 1, y = read() - 1;
      assert(0 <= x && x < n);
      assert(0 <= y && y < n);
      vs[x] = vs[y] = 1;
      map <int, int> Vl;
      ri tt = read();
      assert(0 <= tt <= 200);
      for (ri p, t; tt; --tt) {
        p = read(), t = read(), vl[p] = 1;
        if (Vl.count(p)) Vl[p] += t;
        else Vl[p] = t;
        assert(p <= 1000000);
        assert(t <= 1000000);
      }
      if (cnc[x][y]) { if (e[x][y] != Vl) ff = 0; }
      else cnc[x][y] = cnc[y][x] = 1, e[x][y] = e[y][x] = Vl;
    }
    if (!ff) { 
      puts("0"); 
      // fprintf(stderr, "???\n");
      continue;  
    }
    ff = 1;
    for (ri i = 0; i < n; ++i) if (!vs[i]) { ff = 0; break; }
    if (!ff) { puts("-1"); continue; }
    int res = 1;
    for (map <int, int> :: iterator it = vl.begin(); it != vl.end(); ++it) {
      for (ri i = 0; i < n; ++i) mn[i] = inf;
      for (ri i = 0; i < n; ++i) for (ri j = 0; j < n; ++j) if (cnc[i][j]) {
        a[i][j] = e[i][j][it -> first];
        ckmin(mn[i], a[i][j]);
      }
      Mul(res, solve());
      if (!res) {
        // fprintf(stderr, "prime=%d\n", it->first);
      }
      if (!res) break;
    }
    cout << res << '\n';
    // fprintf(stderr, "!!!\n");
  }
  return 0;
}