//https://www.codechef.com/viewsolution/27823004

#include <bits/stdc++.h>
#define ll long long
#define maxn 200005 /*rem*/
#define mod 1000000007
#define db double
#define vi vector<int>
#define pb push_back
#define mp make_pair
#define pi pair<int, int>
#define fi first
#define se second
using namespace std;
pi r[maxn]; 
int w[maxn];
int fl[maxn];
// 0:小 1:大
const int inf = 1e9; 
struct info {
	int mns; // 最小值
	pi mx[2]; // 最小，最大 
	pi qq[2]; // 左边最小及位置，右边最大及其位置
	pair<int, pi> nans, tans; // 当前最优解, 不允许跨过mns 当前最优解，无要求 
	int lz;
	info(){}
	info(int x, int mn) {
		mns = mn, lz = 0;
		mx[0] = mx[1] = mp(w[x], x);
		qq[0] = mp(w[x], x), qq[1] = mp(-inf, 0);
		if (fl[x]) qq[0] = mp(inf, 0), mx[0] = qq[0], mx[1] = qq[1];
		nans = mp(-inf, mp(0, 0));
		tans = mp(-inf, mp(0, 0));
	}
};
void otp(pair<int, pi> g) {
	cout << g.fi << ' ' << g.se.fi << ' ' << g.se.se << endl;
} 

struct ST {
	int l, r;
	ST *ch[2];
	info th;
}p[maxn << 1], *root;
void otp(ST *a) {
	cout << a->l << ' ' << a->r << ": " << ' ' << a->th.mns << ' ' << endl;
	otp(a->th.nans);
	cout << endl;
}
int stcnt = 0;
void actlz(ST *x, int lz) {
	x->th.lz += lz, 
	x->th.mns += lz;
}
void upd(ST *a) {
	info q[2] = {a->ch[0]->th, a->ch[1]->th};
	info fn;
	fn.lz = 0;
	fn.mns = min(q[0].mns, q[1].mns);
	for (int i = 0; i < 2; i++)
		if (q[i].mns == fn.mns)
			fn.qq[i] = q[i].qq[i];
		else {
			if (i == 0) fn.qq[i] = min(q[i].mx[0], q[i ^ 1].qq[i]);
			else fn.qq[i] = max(q[i].mx[1], q[i ^ 1].qq[i]);
		} 
	fn.mx[0] = min(q[0].mx[0], q[1].mx[0]);
	fn.mx[1] = max(q[0].mx[1], q[1].mx[1]);
	fn.nans = max(q[0].nans, q[1].nans);

	pair<int, pi> g = mp(q[1].mx[1].fi - q[0].mx[0].fi, mp(q[1].mx[1].se, q[0].mx[0].se));
	if (fn.nans < g) fn.nans = g;
	
	pi rs = q[0].qq[1],
	   ls = q[1].qq[0];
	if (q[0].mns > fn.mns) rs = q[0].mx[1], fn.nans = max(fn.nans, q[0].tans);
	if (q[1].mns > fn.mns) ls = q[1].mx[0], fn.nans = max(fn.nans, q[1].tans);
	
	g = mp(rs.fi - ls.fi, mp(rs.se, ls.se));
	if (fn.nans < g) fn.nans = g;
//	cout << "!!!" << fn.mns << ' ' << q[0].mns << ' ' << q[1].mns << endl; 
	a->th = fn;
	a->th.tans = mp(fn.mx[1].fi - fn.mx[0].fi, mp(fn.mx[1].se, fn.mx[0].se));
}
void bdtree(ST *a, int l, int r) {
	a->l = l, a->r = r;
	int mid = (l + r) >> 1;
	if (l == r) {
		a->th = info(l, 0);
		return ;
	}
	a->ch[0] = &p[stcnt++], a->ch[1] = &p[stcnt++];
	bdtree(a->ch[0], l, mid), 
	bdtree(a->ch[1], mid + 1, r);
	upd(a);
//	otp(a);
}
void pushdown(ST *a) {
	if (a->th.lz)
		actlz(a->ch[0], a->th.lz), 
		actlz(a->ch[1], a->th.lz), 
		a->th.lz = 0;
}
void ch(ST *a, int l, int r, int num) {
	if (a->l == l && a->r == r) {
		actlz(a, num);
		return ;
	}
	int mid = (a->l + a->r) >> 1;
	pushdown(a);
	if (r <= mid) ch(a->ch[0], l, r, num);
	else if (l > mid) ch(a->ch[1], l, r, num);
	else ch(a->ch[0], l, mid, num), 
		ch(a->ch[1], mid + 1, r, num);
	upd(a);
//	otp(a); 
}
void ch(ST *a, int pl) {
	if (a->l == a->r) {
		a->th = info(pl, a->th.mns);
		return ;
	}
	int mid = (a->l + a->r) >> 1;
	pushdown(a);
	if (pl <= mid) ch(a->ch[0], pl);
	else ch(a->ch[1], pl);
	upd(a);
}	
void ser(ST *a) {
	otp(a);
	if (a->l == a->r) return ;
	pushdown(a);
	ser(a->ch[0]), ser(a->ch[1]);
}
int n;
int work() {
	pair<int, pi> x = root->th.nans;	
//	if (root->th.mns > 0) x = root->th.tans;
	if (fl[x.se.fi] || fl[x.se.se]) while(1);
	fl[x.se.fi] = fl[x.se.se] = 1;
	ch(root, x.se.fi), 
	ch(root, x.se.se);	
	
	ch(root, x.se.fi, n, -1);
	ch(root, x.se.se, n, 1);	
	return x.fi;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) 
		scanf("%d%d", &r[i].fi, &r[i].se);
	sort(r + 1, r + n + 1);
	for (int i = 1; i <= n; i++)
		w[i] = r[i].se;
	root = &p[stcnt++];
	bdtree(root, 1, n);
	ll lans = 0;
	for (int i = 0; i < n / 2; i++)
		lans += max(work(), 0), 
		printf("%lld\n", lans);
	return 0;
}
/*
4
1 1
2 3
3 2
4 4
*/
