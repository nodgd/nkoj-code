#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int P = 1000000007;

int N, n, K;
int len, S;
char str[55];
int c[8][8], F[8], f[8];

void calcul_S() {
    len = strlen(str);
    S = 0;
    for (int i = 0; i < len; i ++) {
        S = S << 1 | str[i] - '0';
        S -= S >= P ? P : 0;
    }

    int ax = (1ll << len) % P, ay = S, cx = 0, cy = 0;
    for (int b = K; b; b >>= 1) {
        if (b & 1) {
            cy = (1ll * cy * ax + ay) % P;
            cx = 1ll * cx * ax % P;
        }
        ay = (1ll * ax * ay + ay) % P;
        ax = 1ll * ax * ax % P;
    }
    S = (1ll * cx * S + cy) % P;
}

struct Matrix {
    int v[8][8];
    void init(int val) {
        for (int i = 0; i <= n; i ++) {
            for (int j = 0; j <= n; j ++) {
                v[i][j] = 0;
            }
            v[i][i] = val;
        }
    }
    void gen(int val) {
        init(0);
        if (val == 0) {
            for (int i = 0; i <= n; i ++) {
                v[i][i] = i ? 1 << i - 1 : 1;
            }
        } else {
            for (int i = 0; i <= n; i ++) {
                for (int j = i; j <= n; j ++) {
                    v[i][j] = c[n - i][n - j] * (i ? 1 << i - 1 : n - j + 1 & 1);
                }
            }
        }
    }
    void rmuleq(const Matrix &b) {
        static i64 t[8][8];
        for (int i = 0; i <= n; i ++) {
            for (int k = 0; k <= n; k ++) {
                for (int j = 0; j <= n; j ++) {
                    t[i][j] += 1ll * v[i][k] * b.v[k][j];
                }
            }
        }
        for (int i = 0; i <= n; i ++) {
            for (int j = 0; j <= n; j ++) {
                v[i][j] = t[i][j] % P;
                t[i][j] = 0;
            }
        }
    }
    void power(int b) {
        static Matrix c;
        c.init(1);
        for (; b; b >>= 1) {
            if (b & 1) c.rmuleq(*this);
            this->rmuleq(*this);
        }
        *this = c;
    }
};

void calcul_F() {
    for (int i = 0; i <= N; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    static Matrix a, b[2];
    for (n = 0; n <= N; n ++) {
        a.init(1);
        b[0].gen(0);
        b[1].gen(1);
        for (int i = 0; i < len; i ++) {
            int si = str[i] - '0';
            a.rmuleq(b[si]);
        }
        a.power(K);
        F[n] = a.v[0][n];
    }
}

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

void calcul_f() {
    static int g[8][8][8], a[8][9];
    g[0][0][0] = 1;
    for (int k = 1; k <= N; k ++) {
        for (int i = k & 1; i <= k; i += 2) {
            for (int j = !i; i + j * 2 <= k; j ++) {
                if (i) g[k][i][j] = g[k - 1][i - 1][j];
                if (i) g[k][i][j] += g[k - 1][i - 1][j + 1] * (j + 1);
                if (j) g[k][i][j] += g[k - 1][i + 1][j - 1] * (i + 1);
            }
        }
    }
    for (int k = 0; k <= N; k ++) {
        for (int i = k & 1; i <= k; i += 2) {
            int t = 1;
            for (int j = k && !i; i + j * 2 <= k; j ++) {
                if (j) t = 1ll * t * (S - i - j + 1 + P) % P;
                a[k][i] = (a[k][i] + 1ll * g[k][i][j] * t) % P;
            }
        }
        a[k][N + 1] = F[k];
    }
    for (int i = 0, k; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (k != i) {
            for (int j = N + 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        if (a[i][i] != 1) {
            int t = power_mod(a[i][i], P - 2);
            for (int j = N + 1; j >= i; j --) {
                a[i][j] = 1ll * a[i][j] * t % P;
            }
        }
        for (k = i + 1; k <= N; k ++) {
            if (!a[k][i]) continue;
            int t = P - a[k][i];
            for (int j = N + 1; j >= i; j --) {
                a[k][j] = (a[k][j] + 1ll * t * a[i][j]) % P;
            }
        }
    }
    for (int i = N; i >= 0; i --) {
        f[i] = a[i][N + 1];
        for (int k = i - 1; k >= 0; k --) {
            if (!a[k][i]) continue;
            int t = P - a[k][i];
            for (int j = N + 1; j >= 1; j --) {
                a[k][j] = (a[k][j] + 1ll * t * a[i][j]) % P;
            }
        }
    }
}

int main() {
    scanf("%d%d%s", &N, &K, str);
    calcul_S();
    calcul_F();
    calcul_f();
    int ans = 1;
    for (int i = 1; i <= N; i ++) {
        ans = 1ll * ans * i % P;
    }
    ans = power_mod(ans, P - 2);
    ans = 1ll * ans * f[N] % P;
    printf("%d\n", ans);
    return 0;
}