#include<bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
#define rep(i, a, b) for(int i = (a); i <= (b); i ++)
#define per(i, a, b) for(int i = (a); i >= (b); i --)
#define Ede(i, u) for(int i = head[u]; i; i = e[i].nxt)
using namespace std;

const int N = 1e5 + 10;
const int inf = 1e9;
int n, m, ans[N]; ull v[N];
struct node {ull x, y, z; int idx;} a[N], b[N];

ull k1, k2;
ull CoronavirusBeats() {
    ull k3 = k1, k4 = k2;
    k1 = k4;
    k3 ^= k3 << 23;
    k2 = k3 ^ k4 ^ (k3 >> 17) ^ (k4 >> 26);
    return k2 + k4;
}

void init() {
	scanf("%d %llu %llu", &n, &k1, &k2);
	rep(i, 1, n) {
	    a[i].x = CoronavirusBeats();
	    a[i].y = CoronavirusBeats();
	    a[i].z = CoronavirusBeats();
	    a[i].idx = i, v[i] = a[i].z;
	}
	sort(v + 1, v + n + 1);
	m = unique(v + 1, v + n + 1) - (v + 1);
	rep(i, 1, n) a[i].z = lower_bound(v + 1, v + m + 1, a[i].z) - v;
}

int c[N];
inline void cmax(int &x, int y) {x = x > y ? x : y;}
inline void add(int x, int v) {for(; x <= m; x += x & -x) cmax(c[x], v);}
inline void clr(int x) {for(; x <= m; x += x & -x) c[x] = -inf;}
inline int ask(int x) {int s = -inf; for(; x; x -= x & -x) cmax(s, c[x]); return s;}

void solve(int l, int r) {
	if(l == r) return;
	int mid = (l + r) >> 1;
	solve(l, mid);
	
	rep(i, mid + 1, r) b[i] = a[i];
	
	sort(a + mid + 1, a + r + 1, [](node p, node q) {return p.y < q.y;});
	
	int p = l, q = mid + 1;
	while(p <= mid && q <= r) {
		if(a[p].y <= a[q].y) add(a[p].z, ans[a[p].idx]), p ++;
		else cmax(ans[a[q].idx], ask(a[q].z) + 1), q ++;
	}
	while(q <= r) cmax(ans[a[q].idx], ask(a[q].z) + 1), q ++;	
	rep(i, l, p - 1) clr(a[i].z);

	rep(i, mid + 1, r) a[i] = b[i];
	solve(mid + 1, r);
	
	int t = 0; p = l, q = mid + 1;
	while(p <= mid && q <= r)
		if(a[p].y <= a[q].y) b[++ t] = a[p ++]; else b[++ t] = a[q ++];
	while(p <= mid) b[++ t] = a[p ++];
	while(q <= r) b[++ t] = a[q ++];
	rep(i, l, r) a[i] = b[i - l + 1];
}

int main() {
	init();
	sort(a + 1, a + n + 1, [](node p, node q) {
		if(p.x ^ q.x) return p.x < q.x;
		if(p.y ^ q.y) return p.y < q.y;
		return p.z < q.z;
	});
	rep(i, 1, n) c[i] = -inf;
	solve(1, n);

	int dat = 1;
	rep(i, 1, n) dat = max(dat, ans[i] + 1);
	printf("%d\n", dat);
	rep(i, 1, n) printf("%d%c", ans[i], i == n ? '\n' : ' ');
	return 0;
}