#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<int, int> P;
template<typename T> inline void chkmin(T &a, const T &b) { a = a < b ? a : b; }
template<typename T> inline void chkmax(T &a, const T &b) { a = a > b ? a : b; }

const int MAXN = 10005, MOD = 1e9 + 9;
int aa[MAXN], n;

int fail[MAXN], dt[MAXN];
int pp[MAXN], tot;
vector<int> R[MAXN], pla;
LL modpow(LL a, int b) {
	LL res = 1;
	for (; b; b >>= 1) {
		if (b & 1) res = res * a % MOD;
		a = a * a % MOD;
	}
	return res;
}

struct Poly {
	LL a[MAXN]; int *pp, tot;
	Poly() { memset(a, 0, sizeof(a)); }
	
	Poly operator*(const Poly &p) const {
		static LL tmp[MAXN];
		memset(tmp, 0, sizeof(tmp));
		Poly res;
		res.pp = pp, res.tot = tot;
		for (int i = 0; i < tot; i++) if (a[i])
		for (int j = 0; j < tot; j++)
			tmp[i + j] = (tmp[i + j] + (LL)a[i] * p.a[j]);
		for (int i = tot + tot - 2; i >= tot; i--)
		for (int j : pla)
			tmp[i - j] = (tmp[i - j] + tmp[i] * pp[j]);
		for (int i = 0; i < tot; i++) res.a[i] = tmp[i];
		return res;
	}
} base, mul;

int solve(LL m) {
	int c = 0;
	for (int i = 0; i < n; i++) {
		int delta = aa[i];
		for (int j = 0; j < (int)R[c].size(); j++)
			delta = (delta + (LL)(MOD - aa[i - j - 1]) * R[c][j]) % MOD;
		if (!delta) continue;
		dt[i] = delta;
		fail[c] = i;
		if (c == 0) {
			R[++c].resize(i + 1, 0);
			fail[c] = i;
			continue;
		}
		int mv = 1e9, mn = -1;
		for (int j = 0; j < c; j++) {
			int t = i - fail[j] + R[j].size();
			if (t < mv) mv = t, mn = j;
		}
		R[c + 1].resize(max((int)R[c].size(), mv), 0);
		int tmp = dt[i] * modpow(dt[fail[mn]], MOD - 2) % MOD;
		R[c + 1][i - fail[mn] - 1] = tmp;
		for (int j = i - fail[mn]; j < mv; j++)
			R[c + 1][j] = (LL)(MOD - tmp) * R[mn][j - i + fail[mn]] % MOD;
		for (int j = 0; j < (int)R[c].size(); j++)
			R[c + 1][j] = (R[c + 1][j] + R[c][j]) % MOD;
		++c;
	}
	tot = R[c].size();
	base.tot = mul.tot = tot;
	base.pp = mul.pp = pp;
//	assert(tot <= 5);
	for (int i = 0; i < tot; i++) {
		pp[i + 1] = R[c][i];
		if (pp[i + 1] > 9e8) pp[i + 1] -= MOD;
		if (pp[i + 1] != 0) pla.push_back(i + 1);
//			printf("%d ", pp[i + 1]);
	}
	base.a[1] = 1, mul.a[0] = 1;
	for (LL i = m; i; i >>= 1) {
		if (i & 1) mul = mul * base;
		base = base * base;
	}
	LL ans = 0;
	for (int i = 0; i < tot; i++) ans = ans + (LL)mul.a[i] * aa[i];
	printf("%lld\n", ans);
}

char mp[] = "01110110";
string get_next(const string &s) {
	string ans = s[0] + s;
	for (int i = 0; i < (int)s.length(); i++) {
		int x = (i == 0 ? 0 : (s[i - 1] - '0') << 2) | (s[i] - '0') << 1 | (i + 1 == (int)s.length() ? 0 : s[i + 1] - '0');
		ans[i + 1] = mp[x];
	}
	return ans;
}

int cnt(const string &s) {
	int c = 0;
	for (int i = 0; i < (int)s.length(); i++)
		c += s[i] - '0';
	return c;
}

int main() {
	string s;
	cin >> s;
	const int B = 10000;
	clock_t cl = clock();
	LL step; cin >> step;
	if (step <= B) {
		for (int i = 1; i <= step; i++) s = get_next(s);
		printf("%d\n", cnt(s));
		return 0;
	}
	step -= B;
	for (int i = 1; i <= B; i++) s = get_next(s);
	aa[0] = cnt(s);
	n = 10000;
	for (int i = 1; i < n; i++) {
		s = get_next(s);
		aa[i] = cnt(s);
//		cout << s << " " << aa[i] << endl;
	}
	solve(step);
    fprintf(stderr, "clock=%d\n", clock());
	return 0;
}