#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 5000 + 5;
const i64 INF64 = 999999999999999999;

int N, a[MAX_N], b[MAX_N], c[MAX_N];
i64 f[MAX_N], ans[MAX_N];

void dp(int ka, int kb, int kc) {
    for (int i = 1; i <= N; i ++) {
        f[i] = -INF64;
    }
    f[0] = 0;
    for (int i = 1; i <= N; i ++) {
        i64 v = 1ll * ka * a[i] + kb * b[i] + kc * c[i];
        for (int j = i; j >= 1; j --) {
            f[j] = max(f[j], f[j - 1] + v);
        }
    }
    for (int i = 1; i <= N; i ++) {
        ans[i] = max(ans[i], f[i]);
    }
    // for (int i = 1; i <= N; i ++) {
    //     printf("%lld,", f[i]);
    // }
    // printf("\n");
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i], &b[i], &c[i]);
        ans[i] = -INF64;
    }
    dp(1, 1, 1);
    dp(1, 1, -1);
    dp(1, -1, 1);
    dp(1, -1, -1);
    dp(-1, 1, 1);
    dp(-1, 1, -1);
    dp(-1, -1, 1);
    dp(-1, -1, -1);
    for (int i = 1; i <= N; i ++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}