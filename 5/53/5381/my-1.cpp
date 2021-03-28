#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;
const i64 INF64 = 1e18;

int N, a[MAX_N];
i64 f[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        // for (int j = 1; j <= i; j ++) {
        //     printf("%d", j < i && f[j] >= f[j - 1] + 1ll * j * a[i]);
        // }
        // printf("\n");
        for (int j = i; j >= 1; j --) {
            f[j] = max(
                j < i ? f[j] : -INF64,
                f[j - 1] + 1ll * j * a[i]
            );
        }
        for (int j = 1; j <= i; j ++) {
            printf("%d%c", f[j], j < i ? ' ' : '\n');
        }
    }
    return 0;
}