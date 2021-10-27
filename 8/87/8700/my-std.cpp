#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_A = 1000000 + 5;
const int P = 998244353;

int N, A, a[MAX_N];
int m[MAX_A], f[MAX_A][5];
int M, c[MAX_N << 2][5], g[MAX_N << 2];

void init_f() {
    for (int i = 1; i <= A; i ++) {
        if (!m[i]) {
            f[i][0] = 1;
        }
        for (int j = i + i; j <= A; j += i) {
            if ((j & i) == i) {
                m[j] = max(m[j], m[i] + 1);
                for (int k = 0; k <= m[i]; k ++) {
                    f[j][k + 1] += f[i][k];
                }
            }
        }
    }
}
void init_c() {
    M = 0;
    for (int i = 1; i <= N; i ++) {
        M += m[a[i]];
    }
    for (int i = 0; i <= M; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= 4 && j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
}
void dp() {
    M = 0, g[0] = 1;
    for (int i = 1; i <= N; i ++) {
        int ai = a[i], mi = m[ai], *fi = f[ai];
        for (int j = M + mi; j >= 0; j --) {
            i64 t = 0;
            for (int k = 0; k <= mi && k <= j; k ++) {
                t += 1ll * g[j - k] * fi[k] % P * c[j][k];
            }
            g[j] = t % P;
        }
        M += mi;
    }
}

int main() {
    // freopen("array.in", "r", stdin);
    // freopen("array.out", "w", stdout);
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        A = max(A, a[i]);
    }
    init_f();
    init_c();
    dp();
    i64 ans = 0;
    for (int j = 0; j <= M; j ++) {
        ans += g[j];
    }
    printf("%lld\n", ans % P);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}