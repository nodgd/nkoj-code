#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30 + 5;
const int P = 998244353;

int N, K;
int co[MAX_N][MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

struct Poly {
    int f[MAX_N];
    Poly();
    Poly(int w);
};
Poly::Poly() {
    for (int i = 0; i <= K; i ++) {
        f[i] = 0;
    }
}
Poly::Poly(int w) {
    for (int i = f[0] = 1; i <= K; i ++) {
        f[i] = 1ll * f[i - 1] * w % P;
    }
}
void operator -= (Poly &a, const Poly &b) {
    for (int i = 0; i <= K; i ++) {
        a.f[i] -= b.f[i], a.f[i] += a.f[i] < 0 ? P : 0;
    }
}
Poly operator * (const Poly &a, int b) {
    Poly c;
    for (int i = 0; i <= K; i ++) {
        c.f[i] = 1ll * a.f[i] * b % P;
    }
    return c;
}
Poly operator * (const Poly &a, const Poly &b) {
    Poly c;
    for (int i = 0; i <= K; i ++) {
        for (int j = 0; j <= i; j ++) {
            c.f[i] = (c.f[i] + 1ll * a.f[j] * b.f[i - j] % P * co[i][j]) % P;
        }
    }
    return c;
}
Poly get_inv(const Poly &a) {
    Poly c;
    c.f[0] = power_mod(a.f[0], P - 2);
    for (int i = 1; i <= K; i ++) {
        for (int j = 1; j <= i; j ++) {
            c.f[i] = (c.f[i] + 1ll * a.f[j] * c.f[i - j] % P * co[i][j]) % P;
        }
        c.f[i] = (1ll * P * P - 1ll * c.f[i] * c.f[0]) % P;
    }
    return c;
}

Poly mt[MAX_N][MAX_N], ans;

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1, w; j <= N; j ++) {
            scanf("%d", &w);
            if (i != j) {
                Poly t(w);
                mt[i][j] -= t, mt[i][i] -= t * (P - 1);
            }
        }
    }
    for (int i = 0; i <= K; i ++) {
        co[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            co[i][j] = co[i - 1][j - 1] + co[i - 1][j];
            co[i][j] -= co[i][j] >= P ? P : 0;
        }
    }
    ans = Poly(0);
    N --;
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !mt[k][i].f[0]; k ++);
        if (k > N) {
            ans = Poly();
            break;
        }
        if (k != i) {
            ans = ans * (P - 1);
            for (int j = N; j >= i; j --) {
                swap(mt[i][j], mt[k][j]);
            }
        }
        ans = ans * mt[i][i];
        Poly t = get_inv(mt[i][i]);
        for (int j = N; j >= i; j --) {
            mt[i][j] = mt[i][j] * t;
        }
        for (k = i + 1; k <= N; k ++) {
            for (int j = N; j >= i; j --) {
                mt[k][j] -= mt[k][i] * mt[i][j];
            }
        }
    }
    printf("%d\n", ans.f[K]);
    return 0;
}