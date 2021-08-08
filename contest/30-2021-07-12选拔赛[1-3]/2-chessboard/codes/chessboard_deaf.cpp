//hash可能被卡
#include <bits/stdc++.h>
using namespace std;
#define ull unsigned long long
const int maxn = 3005;
char s[maxn][maxn];
int n, m;
ull val[maxn][maxn], a[maxn], b[maxn];
namespace hash_map {
	const int maxm = 9000005;
	const int mod = 19491001;
	ull num[maxm];
	int last[mod], Next[maxm], cnt;
	inline bool count(ull y) {
		int x = y % mod;
		for(int i = last[x]; i; i = Next[i])
			if(num[i] == y)
				return 1;
		return 0;
	}
	inline void mark(ull y) {
		int x = y % mod;
		Next[++cnt] = last[x], last[x] = cnt;
		num[cnt] = y;
	}
}
const ull lim = 1ull << 63;
ull k1, k2;
ull rnd() {
	ull k3 = k1, k4 = k2;
	k1 = k4;
	k3 ^= (k3 << 23);
	k2 = k3 ^ k4 ^ (k3 >> 17) ^ (k4 >> 26);
	return k2 + k4;
}
void init() {
	srand(time(0));
	k1 = ((1ull * rand()) << 30) | rand();
	k2 = 1ull * rand() * rand();
}
int main() {
	scanf("%d%d", &n, &m);
	for(int i = 1; i <= n; i++)
		scanf("%s", s[i] + 1);
		
	init();
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= m; j++)
			if(s[i][j] == '#')
				val[i][j] = rnd() % lim, a[i] ^= val[i][j], b[j] ^= val[i][j];
	int ans = 0;
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= m; j++) {
			val[i][j] ^= a[i] ^ b[j];
			if(!hash_map :: count(val[i][j])) {
				ans++;
				hash_map :: mark(val[i][j]);
			}
		}
	cout << ans << endl;
	return 0;
}