#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 1000 + 5;
const int P = 998244353;

int N, M;
int p[MAX_M], q[MAX_M];
int inv[MAX_M], fac[MAX_M], ifac[MAX_M];
struct Matrix {
    int m[MAX_M][MAX_M];
    Matrix() {
        memset(this, 0, sizeof(*this));
    }
    void operator *= (const Matrix &b) {
        static int mt[MAX_M][MAX_M];
        for (int i = 0; i <= M; i ++) {
            for (int k = 0; k <= M; k ++) {
                int mik = m[i][k];
                int* mti = mt[i];
                const int* bmk = b.m[k];
                for (int j = 0; j <= M; j ++) {
                    mti[j] = (mti[j] + 1ll * mik * bmk[j]) % P;
                }
            }
        }
        for (int i = 0; i <= M; i ++) {
            for (int j = 0; j <= M; j ++) {
                m[i][j] = mt[i][j];
                mt[i][j] = 0;
            }
        }
    }
};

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
    static Matrix a, c;
    for (int j = 0; j <= M; j ++) {
        for (int k = max(1, M - j); k <= M; k ++) {
            a.m[j][k] = 1ll * p[j + k - M] * q[M - j] % P * comb(k, M - j) % P;
        }
        c.m[j][j] = 1;
    }
    int b = N;
    while (b) {
        if (b & 1) {
            c *= a;
        }
        a *= a;
        b >>= 1;
    }
    int ans = 0;
    for (int j = 0; j <= M; j ++) {
        ans = (ans + c.m[j][M]) % P;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
