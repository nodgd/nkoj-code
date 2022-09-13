#include <bits/stdc++.h>
using namespace std;
char br[1 << 20], *p1, *p2;
inline char gc() {
	if(p1 == p2) p2 = br + fread(br, 1, 1 << 20, stdin), p1 = br;
	return *p1++;
}
template<class T> inline void read(T &n) {
	T x = 0, w = 1;
	char ch = gc();
	while(!isdigit(ch)) {
		if(ch == '-') w = -1;
		ch = gc();
	}
	while(isdigit(ch)) {
		x = x * 10 + (ch ^ 48);
		ch = gc();
	}
	n = x * w;
}

#define ll long long
const int maxn = 300005;
const int maxp = maxn * 19 * 4;
const int mod = 998244353;
const ll inf = 1e18;
int n, q;
int last[maxn], Next[maxn << 1], to[maxn << 1], cnt;
inline void addedge(int x, int y) {
	Next[++cnt] = last[x], last[x] = cnt;
	to[cnt] = y;
}

int dep[maxn], fa[maxn], son[maxn], size[maxn];
void dfs_first(int x) {
	size[x] = 1;
	dep[x] = dep[fa[x]] + 1;
	for(int i = last[x]; i; i = Next[i]) {
		int v = to[i];
		if(v != fa[x]) {
			fa[v] = x;
			dfs_first(v);
			size[x] += size[v];
			if(size[v] > size[son[x]])
				son[x] = v;
		}
	}
}
int Top[maxn];
void dfs_second(int x) {
	if(!son[x])
		return;
	Top[son[x]] = Top[x];
	dfs_second(son[x]);
	for(int i = last[x]; i; i = Next[i]) {
		int v = to[i];
		if(v != fa[x] && v != son[x]) {
			Top[v] = v;
			dfs_second(v);
		}
	}
}
int getlca(int x, int y) {
	while(Top[x] != Top[y]) {
		if(dep[Top[x]] < dep[Top[y]])
			swap(x, y);
		x = fa[Top[x]];
	}
	return dep[x] < dep[y] ? x : y;
}

vector<pair<int, int> > C[maxn];
vector<pair<int, ll> > Q[maxn];

// segment trees
int rt[maxn], lc[maxp], rc[maxp], totp;
ll Min[maxp], Max[maxp], sum[maxp];
inline void pushup(int rt) {
	sum[rt] = sum[lc[rt]] + sum[rc[rt]];
	Min[rt] = min(Min[lc[rt]], sum[lc[rt]] + Min[rc[rt]]);
	Max[rt] = max(Max[lc[rt]], sum[lc[rt]] + Max[rc[rt]]);
}

int ok = -1; // ok = 1 > pos => min
bool getpos(int rt, int l, int r, ll &qMin, ll &qMax, ll qsum, ll lim) {
	if(l == r) 
		return qMin > qsum + Min[rt];
	int mid = (l + r) >> 1;
	if(max(qMax, qsum + sum[lc[rt]] + Max[rc[rt]]) - min(qMin, qsum + sum[lc[rt]] + Min[rc[rt]]) <= lim) {
		qMax = max(qMax, qsum + sum[lc[rt]] + Max[rc[rt]]);
		qMin = min(qMin, qsum + sum[lc[rt]] + Min[rc[rt]]);
		return getpos(lc[rt], l, mid, qMin, qMax, qsum, lim);
	}
	return getpos(rc[rt], mid + 1, r, qMin, qMax, qsum + sum[lc[rt]], lim);
}
void findpos(int rt, int l, int r, ll &qMin, ll &qMax, ll qsum, ll lim, int t) {
	if(~ok)
		return;
	if(r <= t) {
		if(max(qMax, qsum + Max[rt]) - min(qMin, qsum + Min[rt]) <= lim) {
			qMax = max(qMax, qsum + Max[rt]);
			qMin = min(qMin, qsum + Min[rt]);
		}
		else
			ok = getpos(rt, l, r, qMin, qMax, qsum, lim);
		return;
	}
	int mid = (l + r) >> 1;
	if(t > mid)
		findpos(rc[rt], mid + 1, r, qMin, qMax, qsum + sum[lc[rt]], lim, t);
	findpos(lc[rt], l, mid, qMin, qMax, qsum, lim, t);
}

ll nSum = 0;
void query(int rt, int l, int r, ll &qMin, ll &qMax, ll qsum, int t) {
	if(!rt)
		return;
	if(r <= t) {
		qMax = max(qMax, qsum + Max[rt]);
		qMin = min(qMin, qsum + Min[rt]);
		nSum += sum[rt];
		return;
	}
	int mid = (l + r) >> 1;
	query(lc[rt], l, mid, qMin, qMax, qsum, t);
	if(t > mid)
		query(rc[rt], mid + 1, r, qMin, qMax, qsum + sum[lc[rt]], t);
}
void modify(int &rt, int l, int r, int x, int y) {
	if(!rt)
		rt = ++totp;
	if(l == r) {
		sum[rt] += y;
		Min[rt] = Max[rt] = sum[rt];
		return;
	}
	int mid = (l + r) >> 1;
	if(x <= mid)
		modify(lc[rt], l, mid, x, y);
	else
		modify(rc[rt], mid + 1, r, x, y);
	pushup(rt);
}
int merge(int x, int y, int l, int r) {
	if(!x || !y)
		return x + y;
	if(l == r) {
		sum[x] += sum[y];
		Min[x] = Max[x] = sum[x];
		return x;
	}
	int mid = (l + r) >> 1;
	lc[x] = merge(lc[x], lc[y], l, mid);
	rc[x] = merge(rc[x], rc[y], mid + 1, r);
	pushup(x);
	return x;
}

int mk[maxn], ans[maxn];
void dfs_third(int x) {
	for(auto u : C[x]) 
		modify(rt[x], 0, q, u.first, u.second);
	for(int i = last[x]; i; i = Next[i]) {
		int v = to[i];
		if(v != fa[x]) {
			dfs_third(v);
			rt[x] = merge(rt[x], rt[v], 0, q);
		}
	}
	
	ll nMin = inf, nMax = -inf;
	ll qMin = inf, qMax = -inf;
	
	auto calc = [&](int id, ll lim) -> ll {
		if(lim == nMax - nMin)
			return nSum - nMin;
		qMin = inf, qMax = -inf, ok = -1;
		findpos(rt[x], 0, q, qMin, qMax, 0, lim, id);
		if(ok == 1) 
			return lim + (nSum - qMax);
		else
			return nSum - qMin;
	}; 
	
	auto calc_ans = [&](ll l, ll r) -> int {
		ll x = l + r, y = r - l + 1;
		(x % 2 == 0) ? x /= 2 : y /= 2;
		return 1ll * (x % mod) * (y % mod) % mod;
	};
	
	for(auto u : Q[x]) {
		int id = u.first;
		
		ll ask = u.second, resl = ask, resr = inf;
		nMin = inf, nMax = -inf, nSum = 0;
		query(rt[x], 0, q, nMin, nMax, 0, id);
		
		if(nSum - nMin < ask) {
			ans[id] = -1;
			continue;
		}
		
		ll l = ask, r = nMax - nMin;
		while(l <= r) {
			ll mid = (l + r) >> 1;
			if(calc(id, mid) < ask)
				l = mid + 1;
			else
				resl = mid, r = mid - 1;
		}
		
		if(nSum - nMin > ask) {
			l = resl, r = nMax - nMin;
			while(l <= r) {
				ll mid = (l + r) >> 1;
				if(calc(id, mid) > ask)
					r = mid - 1;
				else
					resr = mid, l = mid + 1;
			}
		}
		
		ans[id] = calc_ans(resl, resr);
	}
}

int main() {
	// freopen("candy.in", "r", stdin);
	// freopen("candy.out", "w", stdout);
//	freopen("sample2.in", "r", stdin);
//	freopen("my.out", "w", stdout);

	read(n), read(q);
	for(int i = 1, x, y; i < n; i++) {
		read(x), read(y);
		addedge(x, y), addedge(y, x);
	}
	dfs_first(1);
	Top[1] = 1;
	dfs_second(1);
	
	ll ask = 0;
	auto add_pos = [&](int x, int y, int z) -> void {
		C[x].push_back(make_pair(y, z));	
	};
	for(int i = 1, opt, x, y, z; i <= q; i++) {
		read(opt);
		if(opt <= 2) {
			read(x), read(y), read(z);
			if(opt == 2)
				z = -z;
			int lca = getlca(x, y);
			if(dep[x] > dep[y])
				swap(x, y);
			if(x != lca) 
				add_pos(x, i, z), add_pos(lca, i, -z);
			add_pos(y, i, z), add_pos(fa[lca], i, -z);
		}
		else {
			mk[i] = 1;
			read(x), read(ask);
			Q[x].push_back(make_pair(i, ask));
		}
	}
	
	dfs_third(1);
	for(int i = 1; i <= q; i++)
		if(mk[i]) 
			printf("%d\n", ans[i]);	
	
	fprintf(stderr, "clock=%d totp=%d\n", clock(), totp);
	return 0;
}
