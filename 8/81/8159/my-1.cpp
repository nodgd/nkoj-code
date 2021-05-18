#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200000;
const i64 INF64 = 1e18;

int N, a[MAX_N];
i64 f[2][MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N + 2; i ++) {
        f[0][i] = -INF64;
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        i64 *f1 = f[i & 1], *f0 = f[~i & 1];
        for (int j = i; j >= 1; j --) {
            f1[j] = max(f0[j - 1] - a[i], f0[j + 1] + a[i]);
        }
        f1[0] = f0[1] + a[i];
        for (int j = 0; j <= i; j ++) {
            printf("%lld\n", f1[j]);
        }
        printf("\n");
    }
    printf("%lld\n", f[N & 1][N & 1]);
    return 0;
}