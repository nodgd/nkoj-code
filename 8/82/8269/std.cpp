#include <bits/stdc++.h>
#define PB emplace_back
using namespace std;
typedef long long LL;
typedef tuple<int, int, int> tiii;
const int N = 1111111, X = 19260817;
const int P = 1e9 + 7;
template<typename T>
void read(T &x) {
	int ch = getchar();
	x = 0;
	bool f = false;

	for (; ch < '0' || ch > '9'; ch = getchar())
		f |= ch == '-';

	for (; ch >= '0' && ch <= '9'; ch = getchar())
		x = x * 10 + ch - '0';

	if (f)
		x = -x;
}
vector<tiii> runs;
char S[N], s[N];
int n;
LL pw[N], pre[N];
void getHash() {
	for (int i = 1; i <= n; ++ i)
		pre[i] = (pre[i - 1] * X + S[i]) % P;
}
LL calc(int L, int R) {
	return (pre[R] + (P - pre[L - 1]) * pw[R - L + 1]) % P;
}
int LCS(int r1, int r2) {
	int l = 1, r = min(r1, r2), mid, ans = 0;

	while (l <= r) {
		mid = l + r >> 1;

		if (calc(r1 - mid + 1, r1) == calc(r2 - mid + 1, r2)) {
			l = mid + 1;
			ans = mid;
		} else
			r = mid - 1;
	}

	return ans;
}
int LCP(int l1, int l2) {
	int l = 1, r = n - max(l1, l2) + 1, mid, ans = 0;

	while (l <= r) {
		mid = l + r >> 1;

		if (calc(l1, l1 + mid - 1) == calc(l2, l2 + mid - 1)) {
			l = mid + 1;
			ans = mid;
		} else
			r = mid - 1;
	}

	return ans;
}
bool cmp(int l1, int r1, int l2, int r2) {
	int ans = LCP(l1, l2), c1 = (l1 + ans <= r1) ? S[l1 + ans] : -1, c2 = (l2 + ans <= r2) ? S[l2 + ans] : -1;
	return c1 < c2;
}

int stk[N], run[N], top;
void Lyndon() {
	stk[top = 1] = run[n] = n;

	for (int i = n - 1; i; -- i) {
		stk[++top] = i;

		while (top > 1 && cmp(i, stk[top], stk[top] + 1, stk[top - 1]))
			--top;

		run[i] = stk[top];
	}
}
void getRuns() {
	for (int i = 1; i <= n; ++ i) {
		int l1 = i, r1 = run[i], l2 = l1 - LCS(l1 - 1, r1), r2 = r1 + LCP(r1 + 1, l1);

		if (r2 - l2 + 1 >= 2 * (r1 - l1 + 1))
			runs.PB(l2, r2, r1 - l1 + 1);
	}
}

vector<pair<int, int> > vec;
#define fi first
#define se second
bool cmp1(pair<int, int> a, pair<int, int> b) {
	return cmp(a.fi, a.se, b.fi, b.se);
}

template<typename F>
inline void write(F x, char ed = '\n') {
	static short st[30];short tp=0;
	if(x<0) putchar('-'),x=-x;
	do st[++tp]=x%10,x/=10; while(x);
	while(tp) putchar('0'|st[tp--]);
	putchar(ed);
}

pair<int, int> ans[N];
int f[N];
inline int find(int x) { return f[x] == x ? x : f[x] = find(f[x]); }
void realwork(void) {
	for (int i = 1;i <= n; ++i) f[i] = i;
	f[n + 1] = n + 1;
	for (auto t: runs) {
		auto a = get<0>(t), b = get<2>(t), c = get<1>(t);
		for (int j = find(a); j + 2 * b - 1 <= c; j = find(j + 1))
			ans[j] = make_pair(j, j + 2 * b - 1), f[j] = j + 1;
	}
	for (int i = 2;i <= n; ++i) {
		if (!ans[i - 1].first) continue;
		if (!ans[i].first || cmp(ans[i - 1].first, ans[i - 1].second, ans[i].first, ans[i].second)) 
			ans[i] = ans[i - 1];
		if (!cmp(ans[i].first, ans[i].second, ans[i - 1].first, ans[i - 1].second)) ans[i] = ans[i - 1];
	}
	int m; read(m);
	for (int i = 1, r;i <= m; ++i) {
		read(r); if (!ans[r].first) { write(-1); continue; }
		write(ans[r].first, ' '), write(ans[r].second);
	}
}

int main() {
	//	freopen ("hs.in","r",stdin);
	//	freopen ("hs.out","w",stdout);
	scanf("%s", S + 1);
	n = strlen(S + 1);
	pw[0] = 1;

	for (int i = 1; i <= n; ++ i)
		pw[i] = pw[i - 1] * X % P;

	getHash();
	Lyndon();
	getRuns();

	for (int i = 1; i <= n; ++ i) s[i] = S[i], S[i] = 'a' + 'z' - S[i];

	getHash();
	Lyndon();
	getRuns();

	for (int i = 1;i <= n; ++i) S[i] = s[i];

	getHash();

	sort(runs.begin(), runs.end());
	runs.erase(unique(runs.begin(), runs.end()), runs.end());
	sort(runs.begin(), runs.end(), [&](tiii a, tiii b) { return get<2>(a) < get<2>(b); });
	realwork();
	return 0;
}
