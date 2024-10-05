#include <cstdio>
#include <algorithm>
#define int long long

int n[35], m[35], a[2005], cnt;

signed main() {
	freopen("input.txt", "r", stdin);
	int cnt; scanf("%lld", &cnt);
	for (int i = 1; i <= cnt; ++ i) scanf("%lld%lld", n + i, m + i);
	freopen("output.txt", "r", stdin);
	for (int i = 1; i <= cnt; ++ i) {
		for (int j = 1; j <= m[i]; ++ j) if (scanf("%lld", a + j) != 1) return puts("0"), 0;
		std::sort(a + 1, a + m[i] + 1);
		bool uni = true;
		for (int j = 1; j < m[i]; ++ j) uni &= a[j] != a[j + 1];
		if (!uni) return puts("0"), 0;
		if (a[m[i]] != (1ll << n[i]) - 1 || a[1] != 0) return puts("0"), 0;
		for (int j = 1; j <= m[i]; ++ j)
		for (int k = j + 1; k <= m[i]; ++ k) {
			int pos = std::lower_bound(a + 1, a + m[i] + 1, a[j] & a[k]) - a;
			if (pos > m[i] || a[pos] != (a[j] & a[k])) return puts("0"), 0;
			pos = std::lower_bound(a + 1, a + m[i] + 1, a[j] | a[k]) - a;
			if (pos > m[i] || a[pos] != (a[j] | a[k])) return puts("0"), 0;
		}
	}
	puts("1");
	return 0;
}