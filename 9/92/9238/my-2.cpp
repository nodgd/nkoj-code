#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;

int N, M, Q;
i64 a[MAX_N], f[MAX_N], g;

int main() {
    scanf("%d%d%d", &N, &M, &Q);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        scanf("%d%d", &l, &r);
        f[l - 1] = g = 0;
        for (int j = l; j <= r; j ++) {
            f[j] = max(f[j - 1], a[j] + max(g, j < l + M ? 0 : f[j - M]));
            g = max(g, f[j - 1] - a[j]);
        }
        printf("%lld\n", f[r]);
    }
    return 0;
}