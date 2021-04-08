#include <bits/stdc++.h>

using namespace std;
const int MAXN = 1e5 + 5;

int n, m;
int a[MAXN];
int block, blo[MAXN];
int ans[MAXN];
int limit = 300;

struct Data{
	int l, r, x, i, t;
	Data() {}
	Data(int l, int r, int x, int i, int t) : l(l), r(r), x(x), i(i), t(t) {}
};

Data qs[MAXN];
int qcnt;
int cnt[MAXN];
bitset<MAXN> bs1, bs2;

int Comp(const Data &a, const Data &b) {
	if (blo[a.l] != blo[b.l]) return a.l < b.l;
	return (blo[a.l] & 1) ? a.r < b.r : a.r > b.r;
}

void Ins(int x) {
	if (!cnt[x]) bs1[x] = 1, bs2[100000 - x] = 1;
	cnt[x]++;
}

void Del(int x) {
	cnt[x]--;
	if (!cnt[x]) bs1[x] = 0, bs2[100000 - x] = 0;
}

int CalcMul(int x) {
	for (int i = 1; i * i <= x; i++)
		if (x % i == 0 && bs1[i] && bs1[x / i])
			return 1;
	return 0;
}

int CalcDiv(int x) {
	for (int i = 1; i * x <= 100000; i++)
		if (bs1[i] && bs1[i * x])
			return 1;
	return 0;
}

void CaptainMo() {
	sort(qs + 1, qs + qcnt + 1, Comp);
	int nl = 1, nr = 0;
	for (int i = 1; i <= qcnt; i++) {
		int l = qs[i].l, r = qs[i].r, x = qs[i].x;
		while (nr < r) Ins(a[++nr]);
		while (nr > r) Del(a[nr--]);
		while (nl > l) Ins(a[--nl]);
		while (nl < l) Del(a[nl++]);
		if (qs[i].t == 1) ans[qs[i].i] = ((bs1 << x) & bs1).any();
		else if (qs[i].t == 2) ans[qs[i].i] = ((bs1 << (100000 - x)) & bs2).any();
		else if (qs[i].t == 3) ans[qs[i].i] = CalcMul(x);
		else ans[qs[i].i] = CalcDiv(x);
	}
}

vector<int> ql[MAXN], qr[MAXN], qi[MAXN];
int pre[MAXN], maxl[MAXN];

void Solve() {
	for (int x = 1; x <= limit; x++) {
		if (ql[x].empty()) continue;
		int l = 0;
		for (int i = 1; i <= n; i++) {
			int y = a[i];
			pre[y] = i;
		    if (x * y <= 100000) l = max(l, pre[x * y]);
			if (y % x == 0) l = max(l, pre[y / x]);
			maxl[i] = l;
		}
		for (unsigned i = 0; i < ql[x].size(); i++)
			ans[qi[x][i]] = (ql[x][i] <= maxl[qr[x][i]]);
		memset(pre, 0, sizeof(pre));
		memset(maxl, 0, sizeof(maxl));
	}
}

int main() {
	scanf("%d%d", &n, &m);
	block = sqrt(n);
	for (int i = 1; i <= n; i++) blo[i] = (i - 1) / block + 1;
	for (int i = 1; i <= n; i++) scanf("%d", a + i);
	for (int i = 1; i <= m; i++) {
		int opt, l, r, x;
		scanf("%d%d%d%d", &opt, &l, &r, &x);
		if (opt == 4 && x <= limit)
			ql[x].push_back(l), qr[x].push_back(r), qi[x].push_back(i);
		else
			qs[++qcnt] = Data(l, r, x, i, opt);
	}
	CaptainMo();
	Solve();
	for (int i = 1; i <= m; i++) puts(ans[i] ? "yuno" : "yumi");
	return 0;
}