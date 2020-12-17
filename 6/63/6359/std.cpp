#include<bits/stdc++.h>
using namespace std;
 
const int N = 15 + 2, K = 1 << 15;
 
int n, m, k, u, v, w, E[N][N], sum;
int f[N][K], g[K], dp[N][K];
 
int main () {
	memset(E, 128, sizeof(E)), memset(dp, 128, sizeof(dp));
 
	scanf("%d%d", &n, &m), k = 1 << n;
	for(int i = 1; i <= m; i++)
		scanf("%d%d%d", &u, &v, &w), E[u][v] = E[v][u] = w, sum += w;
 
	for(int S = 0; S < k; S++)
		for(int i = 1; i <= n; i++)
			for(int j = 1; j <= n; j++)
				if(S & (1 << (j - 1))) f[i][S] += max(0, E[i][j]);
	
	for(int S = 0; S < k; S++)
		for(int i = 1; i <= n; i++)
			for(int j = i + 1; j <= n; j++)
				if((S & (1 << (i - 1))) && (S & (1 << (j - 1)))) g[S] += max(0, E[i][j]);
 
	dp[1][1] = 0;
	for(int S = 0; S < k; S++)
		for(int i = 1; i <= n; i++) if(dp[i][S] >= 0) {
			for(int j = 1; j <= n; j++)
				if(!(S & (1 << (j - 1))) && E[i][j] > 0)
					dp[j][S | (1 << (j - 1))] = max(dp[j][S | (1 << (j - 1))], dp[i][S] + E[i][j]);
			for(int T = ((k - 1) ^ S); T; T = ((T - 1) & ((k - 1) ^ S)))
				dp[i][S | T] = max(dp[i][S | T], dp[i][S] + f[i][T] + g[T]);
		}
 
	printf("%d\n", sum - dp[n][k - 1]);
 
	return 0;
}