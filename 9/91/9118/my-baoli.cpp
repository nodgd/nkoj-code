#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N, M;
int a[MAX_N], p[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    if (1ll * N * M > 1e9) return 0;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        p[a[i]] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int l, r, k = 0;
        scanf("%d%d", &l, &r);
        long long ans = 0;
        for (int j = 1; j <= N; j ++) {
            if (l <= p[j] && p[j] <= r) {
                if (k) ans += abs(p[j] - k);
                k = p[j];
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}