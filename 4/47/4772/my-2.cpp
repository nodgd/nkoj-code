#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 16 + 5;
const int MAX_2N = 1 << 16 | 5;
const int P = 1000000007;

int N, e[MAX_N][MAX_N];
int g[MAX_2N], f[MAX_2N], bc[MAX_2N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll & c & a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

void solve(int c[], const int a[], const int b[], int n) {
    static int bc[MAX_2N];
    static i64 aa[MAX_2N][MAX_N], bb[MAX_2N][MAX_N], ck[MAX_N];
    for (int i = 1; i < n; i ++) {
        bc[i] = bc[i >> 1] + (i & 1);
    }
    for (int i = 0; i < n; i ++) {
        aa[i][bc[i]] = a[i];
        bb[i][bc[i]] = b[i];
    }
    for (int m = 1; m < n; m <<= 1) {
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                for (int j = 0; j <= N; j ++) {
                    aa[i + m][j] += aa[i][j];
                    bb[i + m][j] += bb[i][j];
                }
            }
        }
    }
    for (int k = 0; k < n; k ++) {
        i64 *ak = aa[k], *bk = bb[k];
        for (int i = 0; i <= N; i ++) {
            ak[i] %= P, bk[i] %= P;
        }
        int t = power_mod(bk[0], P - 2);
        for (int i = 0; i <= N; i ++) {
            ck[i] = 0;
            for (int j = 0; j < i; j ++) {
                ck[i] = (ck[i] + 1ll * ck[j] * bk[i - j]) % P;
            }
            ck[i] = 1ll * t * (ak[i] - ck[i] + P) % P;
        }
        for (int i = 0; i <= N; i ++) {
            ak[i] = ck[i];
        }
    }
    for (int m = 1; m < n; m <<= 1) {
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                for (int j = 0; j <= N; j ++) {
                    aa[i + m][j] -= aa[i][j];
                }
            }
        }
    }
    for (int k = 0; k < n; k ++) {
        c[k] = (aa[k][bc[k]] % P + P) % P;
    }
}
int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            scanf("%d", &e[i][j]);
            e[i][j] = (e[i][j] + 1) % P;
        }
    }
    g[0] = 1;
    for (int s = 1, i = 0; s < 1 << N; s ++) {
        i += 1 << i + 1 <= s;
        g[s] = g[s ^ 1 << i];
        for (int j = 0; j < N; j ++) {
            if (s >> j & 1) {
                g[s] = 1ll * g[s] * e[i][j] % P;
            }
        }
    }
    int n = 1 << N - 1;
    solve(f + n, g + n, g, n);
    printf("%d\n", f[(1 << N) - 1]);
    return 0;
}