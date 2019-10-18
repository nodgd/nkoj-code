#include <stdio.h>

typedef long long i64;

const int MAX_N = 1000000 + 5;

int N, Q;
i64 a[MAX_N], b[MAX_N], c[MAX_N];

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    for (int i = N; i >= 1; i --) {
        b[i] = a[i] - a[i ^ i & -i];
    }
    for (int i = N; i >= 1; i --) {
        a[i] -= a[i - 1];
    }
    for (int i = 1; i <= N; i ++) {
        c[i] = c[i - 1] + i * a[i];
    }
    for (int i = N; i >= 1; i --) {
        c[i] -= c[i ^ i & -i];
    }
    for (int i = 1; i <= Q; i ++) {
        int op, l, r, x;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1) {
            scanf("%d", &x);
            for (int j = l; j <= N; j += j & -j) {
                b[j] += x;
            }
            for (int j = r + 1; j <= N; j += j & -j) {
                b[j] -= x;
            }
            i64 xx = (i64)x * l;
            for (int j = l; j <= N; j += j & -j) {
                c[j] += xx;
            }
            xx = (i64)x * (r + 1);
            for (int j = r + 1; j <= N; j += j & -j) {
                c[j] -= xx;
            }
        } else {
            i64 ans = 0, res = 0;
            for (int j = r; j >= 1; j -= j & -j) {
                res += b[j];
            }
            ans += res * (r + 1);
            res = 0;
            for (int j = r; j >= 1; j -= j & -j) {
                res += c[j];
            }
            ans -= res;
            res = 0;
            for (int j = l - 1; j >= 1; j -= j & -j) {
                res += b[j];
            }
            ans -= res * l;
            res = 0;
            for (int j = l - 1; j >= 1; j -= j & -j) {
                res += c[j];
            }
            ans += res;
            printf("%lld\n", ans);
        }
    }
    return 0;
}