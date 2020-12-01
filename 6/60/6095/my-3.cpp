#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 20 + 3;
const int MAX_2N = 1 << 20 | 5;
const int P = 998244353;

int N, M, ans;
int p[MAX_N][MAX_N];
int g[MAX_2N], f[MAX_2N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

void subset_deconvolution(int n, int n2, int a[], const int b[], const int c[]) {
    static int bc[MAX_2N], bb[MAX_2N][MAX_N], cc[MAX_2N][MAX_N];
    for (int s = n >> 1; s < n2; s ++) {
        bc[s] = bc[s >> 1] + (s & 1);
    }
    for (int s = 0; s < n2; s ++) {
        bb[s][bc[s]] = b[s];
        cc[s][bc[s]] = c[s];
    }
    for (int m = 1; m < n2; m <<= 1) {
        for (register int s = m; s < n2; s ++) {
            if (s & m) {
                register int *b0 = bb[s - m], *b1 = bb[s];
                register int *c0 = cc[s - m], *c1 = cc[s];
                for (register int i = 0; i <= n; i ++) {
                    b1[i] += b0[i], b1[i] -= b1[i] >= P ? P : 0;
                    c1[i] += c0[i], c1[i] -= c1[i] >= P ? P : 0;
                }
            }
        }
    }
    for (int s = 0; s < n2; s ++) {
        register int *bs = bb[s], *cs = cc[s];
        cs[0] = 1;
        for (register int i = 1; i <= n; i ++) {
            register int t = 0;
            for (register int j = 0; j < i; j ++) {
                t = (t + 1ll * cs[j] * bs[i - j]) % P;
            }
            cs[i] -= t, cs[i] += cs[i] < 0 ? P : 0;
        }
    }
    for (int m = 1; m < n2; m <<= 1) {
        for (register int s = m; s < n2; s ++) {
            if (s & m) {
                register int *c0 = cc[s - m], *c1 = cc[s];
                for (register int i = 0; i <= n; i ++) {
                    c1[i] -= c0[i], c1[i] += c1[i] < 0 ? P : 0;
                }
            }
        }
    }
    for (int s = 0; s < n2; s ++) {
        register int *bs = bb[s], *cs = cc[s];
        a[s] = cs[bc[s]];
        for (register int i = 0; i <= n; i ++) {
            bs[i] = cs[i] = 0;
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            p[i][j] = 1;
        }
    }
    for (int i = 1, x, y, z; i <= M; i ++) {
        scanf("%d%d%d", &x, &y, &z);
        if (-- x != -- y) {
            p[x][y] = p[y][x] = power_mod(z, P - 2);
        }
    }
    g[0] = g[0] = 1;
    for (int s = 1, i = 0; s < 1 << N; s ++) {
        i += 1 << i + 1 <= s;
        g[s] = g[s ^ 1 << i];
        register int *pi = p[i];
        for (register int j = 0; j < i; j ++) {
            g[s] = 1ll * g[s] * (s >> j & 1 ? pi[j] : 1) % P;
        }
    }
    for (int i = 0; i < N; i ++) {
        subset_deconvolution(i, 1 << i, f + (1 << i), g, g + (1 << i));
    }
    for (int t = 1, s = (1 << N) - 1; t < 1 << N; t ++) {
        ans = (ans + 1ll * f[t] * g[s ^ t]) % P;
    }
    ans = 1ll * ans * power_mod(g[(1 << N) - 1], P - 2) % P;
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}