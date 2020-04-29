#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1 << 10 | 5;
const i64 INF64 = 999999999999999999;

int N, K, A, B;
i64 a[MAX_N], f[MAX_N][MAX_N];

int main() {
    scanf("%d%d%d%d", &N, &K, &A, &B);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    for (int S = 0; S < 1 << K; S ++) {
        int sn = 0;
        i64 sa = 0;
        for (int i = 0; i < K; i ++) {
            sn += S >> i & 1;
            sa += S >> i & 1 ? a[K - i] : -a[K - i];
        }
        if (A <= sn && sn <= B) {
            f[K][S] = sa;
        } else {
            f[K][S] = -INF64;
        }
    }
    for (int i = K + 1; i <= N; i ++) {
        for (int S = 0; S < 1 << K; S ++) {
            int sn = __builtin_popcount(S);
            if (A <= sn && sn <= B) {
                int T0 = S >> 1;
                int T1 = T0 | 1 << K - 1;
                f[i][S] = max(f[i - 1][T0], f[i - 1][T1]) + (S & 1 ? a[i] : -a[i]);
            } else {
                f[i][S] = -INF64;
            }
        }
    }
    i64 ans = -INF64;
    for (int S = 0; S < 1 << K; S ++) {
        ans = max(ans, f[N][S]);
    }
    printf("%lld\n", ans);
    return 0;
}