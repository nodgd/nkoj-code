#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 2000 + 5;
const int MAX_A = 1000000 + 5;
const int P = 998244353;

int N, A, a[MAX_N];
int m[MAX_A], f[MAX_A][5];
int M, g[MAX_N << 2];
int fac[MAX_N << 2],ifac[MAX_N << 2];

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
int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_c() {
    M = 0;
    for (int i = 1; i <= N; i ++) {
        M += m[a[i]];
    }
    fac[0] = 1;
    for (int i = 1; i <= M; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[M] = power_mod(fac[M], P - 2);
    for (int i = M; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
}
int get_c(int a, int b) {
    if (a < 0 || b < 0 || a < b) return 0;
    return 1ll * fac[a] * ifac[b] % P * ifac[a - b] % P;
}
void dp() {
    M = 0, g[0] = 1;
    for (int i = 1; i <= N; i ++) {
        int ai = a[i], mi = m[ai], *fi = f[ai];
        for (int j = M + mi; j >= 0; j --) {
            int t = 0;
            for (int k = 0; k <= mi && k <= j; k ++) {
                t = (t + 1ll * g[j - k] * fi[k] % P * get_c(j, k)) % P;
            }
            g[j] = t;
        }
        M += mi;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        A = max(A, a[i]);
    }
    init_f();
    init_c();
    dp();
    int ans = 0;
    for (int j = 0; j <= M; j ++) {
        ans += g[j], ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}