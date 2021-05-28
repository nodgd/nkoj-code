#ifndef ANS_VALUE_
#define ANS_VALUE_
long long Ans = 0;
#endif

#include <cstdio>
#include <iostream>
#include <algorithm>
using namespace std;
#define ll long long

int n, K;
struct point {
	ll x, y;
	point() {}
	point(ll _x, ll _y) {
		x = _x, y = _y;
	}
};
const int maxn = 100005;
point p[maxn];
struct sq {
	ll x, y, len;
	sq() {}
	sq(ll _x, ll _y, ll _l) {
		x = _x, y = _y, len = _l;
	}
	bool inside(point a) {
		return x <= a.x && a.x - x <= len && y <= a.y && a.y - y <= len;
	}
}; 
bool overlap(sq A, sq B) {
	return A.inside(point(B.x, B.y)) || A.inside(point(B.x + B.len, B.y)) 
		|| A.inside(point(B.x, B.y + B.len)) || A.inside(point(B.x + B.len, B.y + B.len))
		|| B.inside(point(A.x, A.y)) || B.inside(point(A.x + A.len, A.y))
		|| B.inside(point(A.x, A.y + A.len)) || B.inside(point(A.x + A.len, A.y + A.len));
}
sq s[3];
int main() {
	freopen("input.txt", "r", stdin);
	scanf("%d%d", &n, &K);
	for(int i = 1; i <= n; i++)
		scanf("%lld%lld", &p[i].x, &p[i].y);
	fclose(stdin);

	freopen("output.txt", "r", stdin);
	ll limx = 3e9;
	for(int i = 1; i <= K; i++) {
		ll x, y, len;
		if(scanf("%lld %lld %lld", &x, &y, &len) != 3)
			puts("0"), exit(0);
		if(abs(x) > limx || abs(y) > limx) 
			puts("0"), exit(0);
		if(len > Ans || len <= 0)
			puts("0"), exit(0);
		s[i] = sq(x, y, len);
	}
	for(int i = 1; i <= K; i++)
		for(int j = i + 1; j <= K; j++)
			if(overlap(s[i], s[j]))
				puts("0"), exit(0);
	for(int i = 1; i <= n; i++) {
		int flag = 0;
		for(int j = 1; j <= K; j++)
			flag |= s[j].inside(p[i]);
		if(!flag) 
			puts("0"), exit(0);
	}
	puts("1");
	return 0;
}
