#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 1000000007;

int fac[MAX_N], ifac[MAX_N], f[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_fac(int n) {
    fac[0] = 1;
    for (int i = 1; i <= n; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[n] = power_mod(fac[n], P - 2);
    for (int i = n; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
}
inline int comb(int n, int m) {
    if (n < 0 || m < 0 || n < m) return 0;
    return 1ll * fac[n] * ifac[m] % P * ifac[n - m] % P;
}
int solve(int N, int M, int K) {
    for (int k = 0, m = M - K; k <= K; k ++, m ++) {
        f[k] = (N + k + 1ll - m) * power_mod(N + k + 1, m - 1) % P;
        for (int x = 1, pw = 1; x <= k; x ++) {
            int t = (k + 1ll - x) * pw % P;
            pw = pw * (k + 1ll) % P;
            t = 1ll * t * comb(m, x) % P;
            t = 1ll * t * f[k - x] % P;
            f[k] -= t, f[k] += f[k] < 0 ? P : 0;
        }
    }
    return f[K];
}

int main() {
    int N, M, K;
    scanf("%d%d%d", &N, &M, &K);
    init_fac(max(max(N, K), M));
    int ans = solve(N, M, K) - solve(N, M, K - 1);
    ans += ans < 0 ? P : 0;
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}