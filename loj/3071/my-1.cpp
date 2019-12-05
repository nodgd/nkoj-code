#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 100 + 5;
const int P = 998244353;

int N, M;
int p[MAX_M], q[MAX_M];
int inv[MAX_M], fac[MAX_M], ifac[MAX_M];
int f[2][MAX_M];

void init(int n) {
    inv[1] = 1;
    for (int i = 2; i <= n; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    fac[0] = 1;
    for (int i = 1; i <= n; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[0] = 1;
    for (int i = 1; i <= n; i ++) {
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    p[0] = 1;
    for (int i = 2; i <= n; i ++) {
        p[i] = 1ll * p[i - 1] * p[1] % P;
    }
    q[0] = 1;
    for (int i = 2; i <= n; i ++) {
        q[i] = 1ll * q[i - 1] * q[1] % P;
    }
}

int comb(int n, int m) {
    if (n < 0 || m < 0 || n < m) {
        return 0;
    } else {
        return 1ll * fac[n] * ifac[m] % P * ifac[n - m] % P;
    }
}

int main() {
    scanf("%d%d%d%d", &N, &M, &p[1], &q[1]);
    init(M);
    f[0][M] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= M; j ++) {
            f[i & 1][j] = 0;
            for (int k = 0; k <= j && k < M; k ++) {
                f[i & 1][j] = (f[i & 1][j] + 1ll * f[~i & 1][M - k] * p[j - k] % P * q[M - j] % P * comb(M - k, M - j)) % P;
            }
        }
    }
    int ans = 0;
    for (int j = 0; j <= M; j ++) {
        ans = (ans + f[N & 1][j]) % P;
    }
    printf("%d\n", ans);
    return 0;
}
