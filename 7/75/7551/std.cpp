#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
#define N 100010
#define ll long long
int a[N], la[N], A[N], B[N];
struct node {
	int x, i;
}b[N];
struct S{
	int x, s;
}f[N * 4];
int bz[N * 4];
int cmp(node x, node y) {
	if(x.x == y.x) return x.i < y.i;
	return x.x < y.x;
}
void update(int v) {
	f[v] = f[v * 2];
	if(f[v * 2 + 1].x < f[v].x) f[v] = f[v * 2 + 1]; else if(f[v * 2 + 1].x == f[v].x) f[v].s += f[v * 2 + 1].s;
}
void down(int v) {
	if(bz[v]) {
		f[v * 2].x += bz[v], f[v * 2 + 1].x += bz[v];
		bz[v * 2] += bz[v], bz[v * 2 + 1] += bz[v];
		bz[v] = 0;
	}
}
void make(int v, int l, int r) {
	if(l == r) {
		f[v].x = 0 ,f[v].s = 1;
	}
	else {
		int mid = (l + r) / 2;
		make(v * 2, l, mid), make(v * 2 + 1, mid + 1, r);
		update(v);
	}
}
void add(int v, int l, int r, int x, int y, int c) {
	if(l == x && r == y) {
		f[v].x += c;
		bz[v] += c;
	}
	else {
		int mid = (l + r) / 2;
		down(v);
		if(y <= mid) add(v * 2, l, mid, x, y, c);
		else if(x > mid) add(v * 2 + 1, mid + 1, r, x, y, c);
		else add(v * 2, l, mid, x, mid ,c), add(v * 2 + 1, mid + 1, r, mid + 1, y, c);
		update(v);
	}
}
S find(int v, int l, int r, int x, int y) {
	if(l == x && r == y) return f[v];
	int mid = (l + r) / 2;
	down(v);
	S t;
	if(y <= mid) t = find(v * 2, l, mid, x, y);
	else if(x > mid) t = find(v * 2 + 1, mid + 1, r, x, y);
	else {
		t = find(v * 2, l, mid, x, mid);
		S tt = find(v * 2 + 1, mid + 1, r, mid + 1, y);
		if(tt.x < t.x) t = tt; else if(tt.x == t.x) t.s += tt.s;
	}
	update(v);
	return t;
}
int main() {
	int n, i;
	scanf("%d", &n);
	for(i = 1; i <= n; i++) {
		scanf("%d", &a[i]);
		b[i].x = a[i], b[i].i = i;
	}
	sort(b + 1, b + n + 1, cmp);
	for(i = 1; i <= n; i++) if(i == 1 || b[i].x > b[i - 1].x) la[b[i].i] = 0; else la[b[i].i] = b[i - 1].i;
	make(1, 1, n);
	ll ans = 0;
	int sa = 0, sb = 0, s = 0;
	for(i = 1; i <= n; i++) {
		add(1, 1, n, i, i, i);
		while(sa && a[i] > a[A[sa]]) {
			add(1, 1, n, A[sa - 1] + 1, A[sa], a[i] - a[A[sa]]);
			sa--;
		}
		while(sb && a[i] < a[B[sb]]) {
			add(1, 1, n, B[sb - 1] + 1, B[sb], a[B[sb]] - a[i]);
			sb--;
		}
 		A[++sa] = i;
		B[++sb] = i;
		if(la[i]) {
			add(1, 1, n, 1, la[i], 1);	
		}
		S t = find(1, 1, n, 1, i);
		if(t.x == i) ans += t.s;
	}
	printf("%lld\n", ans);
	return 0;
}