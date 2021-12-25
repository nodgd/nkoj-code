#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_M = 87 + 5;

int M;
i64 f[MAX_M];

int main() {
    for (M = f[1] = 1; ; M ++) {
        f[M + 1] = f[M] + f[M - 1];
        if (f[M + 1] > 3e18) break;
    }
    // printf("M=%lld\n", M);
    int T;
    for (scanf("%lld", &T); T --; ) {
        i64 N, K, ans;
        scanf("%lld%lld", &K, &N);
        ans = N - 1;
        int k;
        for (k = M; k >= 1; k --) {
            if (f[k - 1] - 1 < K) break;
        }
        // printf("K=%lld, k=%d,f[k]=%lld\n", K, k, f[k]);
        for (int i = M; i >= k; i --) {
            if (N - 1 < f[i]) continue;
            ans -= f[i - k + 2];
            // printf("    N=%lld, i=%d,f[i]=%lld, ans-=%lld\n", N, i, f[i], f[i - k + 1]);
            N -= f[i];
        }
        printf("%lld\n", ans);
    }
    return 0;
}