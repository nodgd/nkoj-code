#include <bits/stdc++.h>

using namespace std;

const int P = 65521;

long long N;
int K, M;
int n, f[205];
int a[105][105], b[105];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
int init_solve() {
    for (int i = 1; i <= n; i ++) {
        a[i][i] = 0;
        for (int j = 1; j <= n; j ++) {
            if (i - j >= -K && i - j <= K && i != j) {
                a[i][i] ++;
                a[i][j] = P - 1;
            } else if (i != j) {
                a[i][j] = 0;
            }
        }
    }
    int res = 1;
    for (int i = 1, k; i < n; i ++) {
        for (k = i; k < n && !a[k][i]; k ++);
        if (k >= n) {
            return 0;
        }
        if (k != i) {
            for (int j = n - 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
            res = P - res;
        }
        res = 1ll * res * a[i][i] % P;
        int t = power_mod(a[i][i], P - 2);
        for (int j = n - 1; j >= i; j --) {
            a[i][j] = 1ll * a[i][j] * t % P;
        }
        for (k = i + 1; k < n; k ++) {
            if (a[k][i]) {
                t = P - a[k][i];
                for (int j = n - 1; j >= i; j --) {
                    a[k][j] = (a[k][j] + 1ll * a[i][j] * t) % P;
                }
            }
        }
    }
    return res;
}
bool init() {
    for (; n < K + M + M; n ++, f[n] = init_solve());
    for (int i = 1; i <= M; i ++) {
        for (int j = 1; j <= M + 1; j ++) {
            a[i][j] = f[K - 2 + i + j];
        }
    }
    for (int i = 1, k; i <= M; i ++) {
        for (k = i; k <= M && !a[k][i]; k ++);
        if (k > M) {
            continue;
        }
        if (k != i) {
            for (int j = M + 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        int t = power_mod(a[i][i], P - 2);
        for (int j = M + 1; j >= 1; j --) {
            a[i][j] = 1ll * a[i][j] * t % P;
        }
        for (k = i + 1; k <= M; k ++) {
            if (a[k][i]) {
                int t = P - a[k][i];
                for (int j = M + 1; j >= i; j --) {
                    a[k][j] = (a[k][j] + 1ll * a[i][j] * t) % P;
                }
            }
        }
    }
    for (int i = M; i >= 1; i --) {
        if (a[i][i]) {
            b[i] = 1ll * a[i][M + 1] * power_mod(a[i][i], P - 2) % P;
        } else if (a[i][M + 1]){
            return false;
        } else {
            b[i] = 0;
        }
        int t = P - b[i];
        for (int k = i - 1; k >= 1; k --) {
            a[k][M + 1] = (a[k][M + 1] + 1ll * t * a[k][i]) % P;
        }
    }
    for (int i = K + 2; i <= K + M + 1; i ++) {
        int t = 0;
        for (int j = 1; j <= M; j ++) {
            t = (t + 1ll * b[j] * f[i + j - 1]) % P;
        }
    }
    int t = 0, i = K + M;
    for (int j = 1; j <= M; j ++) {
        t = (t + 1ll * b[j] * f[i + j - 1]) % P;
    }
    return t == f[i + M];
}

struct Matrix {
    int x[45][45];
    Matrix(int v) {
        memset(x, 0, sizeof(x));
        for (int i = 1; i <= M; i ++) {
            x[i][i] = v;
        }
    }
    void operator *= (const Matrix &b) {
        static long long y[45][45];
        for (int i = 1; i <= M; i ++) {
            for (int k = 1; k <= M; k ++) {
                for (int j = 1; j <= M; j ++) {
                    y[i][j] += 1ll * x[i][k] * b.x[k][j];
                }
            }
        }
        for (int i = 1; i <= M; i ++) {
            for (int j = 1; j <= M; j ++) {
                x[i][j] = y[i][j] % P;
                y[i][j] = 0;
            }
        }
    }
    void power(long long n) {
        Matrix mc(1);
        for (; n; n >>= 1) {
            if (n & 1) {
                mc *= *this;
            }
            *this *= *this;
        }
        *this = mc;
    }
};

int main() {
    scanf("%d%lld", &K, &N);
    n = 0;
    for (M = 1; !init(); M ++);
    if (N <= K) {
        printf("%d\n", f[N]);
        return 0;
    }
    Matrix ma(0);
    for (int i = 1; i <= M; i ++) {
        ma.x[M][i] = b[i];
        ma.x[i][i + 1] = 1;
    }
    ma.power(N - K);
    long long ans = 0;
    for (int i = 1; i <= M; i ++) {
        ans += 1ll * ma.x[1][i] * f[K + i - 1];
    }
    ans %= P;
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}