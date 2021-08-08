#include <bits/stdc++.h>
using namespace std;
 
#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
#define debug(...) //ignore
typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long double ld;
 
const ll MAGIC1 = 8000;
const ll MAGIC2 = 7000;
 
 
//const ll mod = 1000000007; // faster if const
template<ll MOD>
struct STUFF {
  const ll mod = MOD;
 
  ll modpow(ll b, ll e) {
    ll ans = 1;
    for (; e; b = b * b % mod, e /= 2)
      if (e & 1) ans = ans * b % mod;
    return ans;
  }
 
  ll inv(ll a, ll md) { return 1<a ? md - inv(md%a,a)*md/a : 1; }
 
  vector<ll> berlekampMassey(vector<ll> s) {
    int n = sz(s), L = 0, m = 0;
    vector<ll> C(n), B(n), T;
    C[0] = B[0] = 1;
 
    ll b = 1;
    rep(i,0,n) { ++m;
      ll d = s[i] % mod;
      rep(j,1,L+1) d = (d + C[j] * s[i - j]) % mod;
      if (!d) continue;
      T = C; ll coef = d * modpow(b, mod-2) % mod;
      rep(j,m,n) C[j] = (C[j] - coef * B[j - m]) % mod;
      if (2 * L > i) continue;
      L = i + 1 - L; B = T; b = d; m = 0;
    }
 
    C.resize(L + 1); C.erase(C.begin());
    for (ll& x : C) x = (mod - x) % mod;
    return C;
  }
 
 
  typedef vector<unsigned long long> Poly;
  ll linearRec(vector<ll> S, vector<ll> tr, ll k) {
    int n = sz(tr);
 
    auto combine = [&](auto a, auto b) {
      Poly res(n * 2 + 1);
      rep(i,0,n+1) rep(j,0,n+1)
        res[i + j] = (res[i + j] + a[i] * b[j]); //% mod;
      for (int i = 2 * n; i > n; --i) rep(j,0,n)
        res[i - 1 - j] = (res[i - 1 - j] + res[i] * tr[j]);//% mod;
      res.resize(n + 1);
      return res;
    };
 
    Poly pol(n + 1), e(pol);
    pol[0] = e[1] = 1;
 
    for (++k; k; k /= 2) {
      if (k % 2) pol = combine(pol, e);
      e = combine(e, e);
    }
 
    ll res = 0;
    rep(i,0,n) res = (res + pol[i + 1] * S[i]);// % mod;
    return res;
  }
 
  ll solve(vector<ll> seq, ll n) {
    assert(sz(seq) >= MAGIC1+MAGIC2);
 
    rep(i,0,sz(seq)) seq[i] %= mod;
    if(n < sz(seq)) return seq[n];
    vector<ll> s2;
    rep(i,MAGIC1,sz(seq)) s2.emplace_back(seq[i]);
    auto rec = berlekampMassey(s2);
    debug(sz(rec));
    assert(sz(rec) < MAGIC2/2-5);
    //debug(rec);
    //rep(i,0,sz(rec)) assert(rec[i] == 0 || rec[i] == 1 || rec[i] == mod-1);
    rep(i,0,sz(rec)) if(mod-rec[i] < rec[i]) rec[i] = -(mod-rec[i]);
    debug(rec);
    return linearRec(s2, rec, n-MAGIC1);
  }
};
 
 
STUFF<ll(1e9)+7> s1;
STUFF<ll(1e9)+9> s2;
 
 
ll euclid(ll a, ll b, ll &x, ll &y) {
  if (b) { ll d = euclid(b, a % b, y, x);
    return y -= a/b * x, d; }
  return x = 1, y = 0, a;
}
 
ll crt(ll a, ll m, ll b, ll n) {
  if (n > m) swap(a, b), swap(m, n);
  ll x, y, g = euclid(m, n, x, y);
  assert((a - b) % g == 0); // else no solution
  x = (b - a) % n * x % n / g * m + a;
  return x < 0 ? x + m*n/g : x;
}
 
void solve(vector<ll> seq, ll n) {
  ll a1 = s1.solve(seq, n);
  //ll a2 = s2.solve(seq, n);
  //ll t = crt(a1, s1.mod, a2, s2.mod);
  cout << a1 << endl;
  //exit(0);
}
 
map<string, char> remap;
 
string iterate(string s) {
  s = "0" + s;
  string retvalue(sz(s), '0');
  rep(i,0,sz(s)) {
    if (i == 0 || i == sz(s) - 1) {
      retvalue[i] = '1';
    }
    else {
      if(s[i-1] == '1' && s[i] == '1' && s[i+1] == '1') retvalue[i] = '0';
      if(s[i-1] == '1' && s[i] == '1' && s[i+1] == '0') retvalue[i] = '1';
      if(s[i-1] == '1' && s[i] == '0' && s[i+1] == '1') retvalue[i] = '1';
      if(s[i-1] == '1' && s[i] == '0' && s[i+1] == '0') retvalue[i] = '0';
      if(s[i-1] == '0' && s[i] == '1' && s[i+1] == '1') retvalue[i] = '1';
      if(s[i-1] == '0' && s[i] == '1' && s[i+1] == '0') retvalue[i] = '1';
      if(s[i-1] == '0' && s[i] == '0' && s[i+1] == '1') retvalue[i] = '1';
      if(s[i-1] == '0' && s[i] == '0' && s[i+1] == '0') retvalue[i] = '0';
    }
  }
  return retvalue;
}
 
int main() {
  cin.sync_with_stdio(0); cin.tie(0);
  cin.exceptions(cin.failbit);
 
  remap["111"] = '0';
  remap["110"] = '1';
  remap["101"] = '1';
  remap["100"] = '0';
  remap["011"] = '1';
  remap["010"] = '1';
  remap["001"] = '1';
  remap["000"] = '0';
 
 
 
  string s; cin >> s;
  ll n; cin >> n;
  //ll n = 1e18; string s;
  rep(_,0,1) {
    //s.resize(16);
    //rep(i,0,sz(s)) s[i] = '0'+rand()%2;
    debug(s,n);
 
    if (count(all(s), '1') == 0) {
      cout << 0 << endl;
      return 0;
    }
 
    rep(i,0,sz(s)) if (s[i] == '1') {
      s = s.substr(i);
      break;
    }
    while(s.back() == '0') s.pop_back();
 
    vector<ll> values;
    rep(_,0,MAGIC1+MAGIC2) {
      values.push_back(count(all(s), '1'));
      s = iterate(s);
    }
    //rep(i,0,20) cerr << values[i] << endl;
 
    solve(values, n);
  }
  fprintf(stderr, "clock=%d\n", clock());
}