#include<bits/stdc++.h>
namespace {
using namespace std;
// https://github.com/atcoder/ac-library/
#define rep(i,n) for(int i = 0; i < (int)(n); i++)
#define rrep(i,n) for(int i = (int)(n) - 1; i >= 0; i--)
#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
template<class T> bool chmax(T& a, const T& b) { if (a < b) { a = b; return true; } else return false; }
template<class T> bool chmin(T& a, const T& b) { if (b < a) { a = b; return true; } else return false; }
using ll = long long;
using P = pair<int,int>;
using VI = vector<int>;
using VVI = vector<VI>;
using VL = vector<ll>;
using VVL = vector<VL>;

} int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int tt;
  cin >> tt;
  while(tt--) {
    int n;
    cin >> n;
    VL a(n), b(n), c(n);
    rep(i, n) cin >> a[i];
    rep(i, n) cin >> b[i];
    rep(i, n) cin >> c[i];
    int k1, k2;
    cin >> k1 >> k2;
    rep(i, n) a[i] = max(0LL, a[i] - c[i]);
    rep(i, n) b[i] = max(0LL, b[i] - c[i]);
    ll ans = accumulate(all(c), 0LL);
    if (k1 + k2 >= n) {
      ll mx = -1e18;
      priority_queue<int> q;
      ll now = 0;
      rep(i, n) now += a[i], q.emplace(b[i] - a[i]);
      int ca = n, cb = 0;
      if (ca <= k1 && cb <= k2) chmax(mx, now);
      while(q.size()) {
        now += q.top(); q.pop();
        ca--, cb++;
        if (ca <= k1 && cb <= k2) chmax(mx, now);
      }
      ans += mx;
      cout << ans << '\n';
      continue;
    }
    // cout << ans << endl;
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) {
      return a[i] > a[j];
    });
    // for(int i: ord) cout << i << ' ';
    // cout << endl;
    VL dp(n + 1);
    rep(i, k1 + k2) {
      dp[i+1] += dp[i] + a[ord[i]];
    }
    // rep(i, n) cout << dp[i] << ' ';
    // cout << endl;
    priority_queue<int> q;
    rep(i, k1) q.emplace(b[ord[i]] - a[ord[i]]);
    ll sm = 0;
    for(int i = k1; i < k1 + k2; i++) {
      q.emplace(b[ord[i]] - a[ord[i]]);
      sm += q.top(); q.pop();
      dp[i+1] += sm;
    }
    // rep(i, n) cout << dp[i] << ' ';
    // cout << endl;
    while(q.size()) q.pop();
    sm = 0;
    for(int i = n - 1; i > k1 + k2; i--) q.emplace(b[ord[i]]);
    for(int i = k1 + k2; i >= k1; i--) {
      q.emplace(b[ord[i]]);
      if (i != k1 + k2) {
        int v = q.top(); q.pop();
        sm += v;
      }
      dp[i] += sm;
    }
    ll mx = 0;
    for(int i = k1; i <= k1 + k2; i++) chmax(mx, dp[i]);
    cout << ans + mx << '\n';
  }
}