#include <cstdio>
#include <algorithm>
#include <cstring>
using namespace std;
const int maxn = 1024;
const int mod = 998244353;
const long long base = (long long)mod * mod * 2;
int d[2][1024][512];
int C[maxn][maxn];
int main() {
    for (int i = 0; i < maxn; ++i)
        C[i][0] = 1;
    for (int i = 1; i < maxn; ++i)
        for (int j = 1; j <= i; ++j)
            C[i][j] = (C[i - 1][j] + C[i - 1][j - 1]) % mod;
    int N = 18, M = 30, K = 18, cur = 0, T;
    scanf("%d",&T);
	while(T--) {
		cur = 0;
	    scanf("%d %d %d", &N, &M, &K);
	    memset(d[cur], 0, sizeof(d[cur]));
	    d[cur][0][K] = 1;
	    for (int i = 1; i <= N; ++i) {
	        cur ^= 1;
	        memset(d[cur], 0, sizeof(d[cur]));
	        for (int j = 0; j <= M; ++j) {
	            for (int k = 0; j + k <= M; ++k) {
	                if (j - i + k > K) continue;
	                if (K > 0 && k + j - 1 < K) continue;
	                long long val = d[cur^1][j][max(k - 1, 0)];
	                for (int a = 1; a <= j; ++a) {
	                    auto x = d[cur^1][j - a][k + a - 1];
	                    if (i > 1 && x == 0) break;
	                    val += 1LL * x * C[j][a];
	                    if (val > base) val -= base;
	                }
	                d[cur][j][k] = val % mod;
	            }
	        }
	    }
	    printf("%d\n", d[cur][M][0]);
	}
    return 0;
}
