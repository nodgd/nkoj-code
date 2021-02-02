#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 1e5 + 5;
int n;
ll a[N], k, sum[N];
struct node {
	int l, r;
	ll v;
};
vector<node> v;
unordered_map<ll, int> m;

ll gcd(ll a, ll b) {return b == 0 ? a : gcd(b, a % b);}

int main() {
    scanf("%d", &n);
	for (int i = 1; i <= n; i++) scanf("%lld", &a[i]), sum[i] = sum[i - 1] ^ a[i];
	m[0] = 0;
	for (int i = 1; i <= n; i++) if (!m.count(sum[i])) m[sum[i]] = i;
	scanf("%lld", &k);
    for (int j = 1; j <= n; j++) {
		v.push_back({j, j, a[j]});
		for (int i = (int)(v.size()) - 2; i >= 0; i--) {
			v[i].v = gcd(v[i].v, a[j]);
			if (v[i].v == v[i + 1].v) {
				v[i].r = v[i + 1].r;
				v.erase(v.begin() + i + 1);
			}
		}
		for (int i = 0; i < v.size(); i++) {
			ll now = v[i].v;
			if (k % now != 0) continue;
			now = k / now;
			now ^= sum[j];
			if (!m.count(now)) continue;
			int pos = m[now];
			if (pos < j && pos + 1 >= v[i].l && pos + 1 <= v[i].r) {
				printf("%d %d\n", pos + 1, j);
				return 0;
			}
		}
	}
	printf("no solution\n");
	return 0;
}