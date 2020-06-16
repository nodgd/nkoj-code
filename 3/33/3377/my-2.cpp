#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    static int Case, N, n, bc[1 << 19 | 5];
    static i64 a[1 << 22 | 5], b[1 << 19 | 5][20], c[1 << 19 | 5][20], ans;
    int A, B, C, D, E;
    scanf("%d%d", &Case, &N);
    n = 1 << N;
    scanf("%d%d", &a[0], &a[1]);
    scanf("%d%d%d%d%d", &A, &B, &C, &D, &E);
    for (register int i = 2; i < n; i ++) {
        a[i] = A * a[i - 1] + B * a[i - 2] + C & D ^ E;
    }
    if (Case <= 2) {
        while (Case --) {
            for (int m = 1; m < n; m <<= 1) {
                for (register int k = m << 1; k <= n; k += m << 1) {
                    for (register int i = k - m; i < k; i ++) {
                        a[i] += a[i - m];
                    }
                }
            }
        }
        for (register int i = 0; i < n; i ++) {
            ans ^= a[i];
        }
        printf("%lld\n", ans);
    } else {
        for (register int i = 1; i < n; i ++) {
            bc[i] = bc[i >> 1] + (i & 1);
        }
        for (register int i = 0; i < n; i ++) {
            b[i][bc[i]] = a[i];
        }
        for (int m = 1; m < n; m <<= 1) {
            for (register int k = m << 1; k <= n; k += m << 1) {
                for (register int i = k - m; i < k; i ++) {
                    for (register int j = 0; j <= bc[i]; j ++) {
                        b[i][j] += b[i - m][j];
                    }
                }
            }
        }
        for (int k = 0; k < n; k ++) {
            register i64 *bk = b[k], *ck = c[k];
            for (register int i = 0; i <= bc[k]; i ++) {
                for (register int j = 0; i + j <= N; j ++) {
                    ck[i + j] += bk[i] * bk[j];
                }
            }
        }
        for (int m = 1; m < n; m <<= 1) {
            for (register int k = m << 1; k <= n; k += m << 1) {
                for (register int i = k - m; i < k; i ++) {
                    for (register int j = 0; j <= N; j ++) {
                        c[i][j] -= c[i - m][j];
                    }
                }
            }
        }
        for (register int i = 0; i < n; i ++) {
            ans ^= c[i][bc[i]];
        }
        printf("%lld\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}