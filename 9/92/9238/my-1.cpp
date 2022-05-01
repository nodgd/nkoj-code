#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;

int N, M, Q, n;
i64 a[MAX_N], b[MAX_N], f[MAX_N];

int main() {
    scanf("%d%d%d", &N, &M, &Q);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        scanf("%d%d", &l, &r);
        n = 0;
        for (int j = l; j <= r; j ++) {
            b[++ n] = a[j];
        }
        long long ans = 0;
        for (int j = 1; j <= n; j ++) {
            ans += b[j];
            i64 s = b[j], t = 0, ss;
            for (int k = j; k < j + M; k ++) {
                ss = b[k] < t ? 0 : b[k] > s + t ? s : b[k] - t;
                s = ss, t = b[k] - ss, b[k] -= ss;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}