#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2005;
const int mod = 998244353;

long long dp[MAXN][MAXN], f[MAXN][MAXN];
long long C[MAXN][MAXN], h[MAXN], g[MAXN];

long long ksm(long long x, long long y) {
	long long ans = 1;
	for (; y; y >>= 1, x = x * x % mod)
		if (y & 1) ans = ans * x % mod;
	return ans;
}


int main() {
	int T;
	int n = 500, m = 1000, t = 500;
	h[0] = g[0] = 1;
	for (int i = 1; i <= m; i++) h[i] = h[i - 1] * i % mod;
	g[m] = ksm(h[m], mod - 2);
	for (int i = m - 1; i; i--) g[i] = g[i + 1] * (i + 1) % mod;
	C[0][0] = 1;
	for (int i = 1; i <= n + t; i++) {
		C[i][0] = 1;
		for (int j = 1; j <= i; j++) C[i][j] = (C[i - 1][j] + C[i - 1][j - 1]) % mod;
	}
	f[0][0] = 1;
	for (int i = 1; i <= n; i++)
		for (int j = 0; j <= i; j++) 
			for (int k = 0; k <= j; k++)
				f[i][j] = (f[i][j] + f[i - 1][j - k] * g[k]) % mod;
	for (int i = 1; i <= n; i++)
		for (int j = 0; j <= i; j++) f[i][j] = f[i][j] * h[j] % mod;
	dp[0][0] = 1;
	for (int i = 1; i <= n; i++)
		for (int j = 0; j <= t; j++) {
			if (j) dp[i][j] = dp[i][j - 1] * i % mod;
			for (int k = 1; k <= i; k++) 
				dp[i][j] = (dp[i][j] + (((dp[k - 1][j] * dp[i - k][0] % mod) * C[i + j - 1][k + j - 1]) % mod) * (i - k + 1)) % mod;
		}
	cin >> T;
	while (T--) {
		cin >> n >> m >> t;
		if (t == 0) cout << f[n][m] << endl;
		else if (n + t == m) cout << dp[n][t] << endl;
		else {
			long long ans = 0;
			for (int i = 1; i < n; i++) 
				ans = (ans + (dp[i][t] * f[n - i - 1][m - i - t] % mod) * C[m][i + t]) % mod;
			cout << ans << endl;
		}
	}
}

