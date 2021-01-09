#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 998244353;

int N, M, K, ans;
int inv[MAX_N], fac[MAX_N], ifac[MAX_N];

int phi(int n) {
    int res = n;
    for (int i = 2; i * i <= n; i ++) {
        if (n % i == 0) {
            res = res / i * (i - 1);
            for (; n % i == 0; n /= i);
        }
    }
    if (n > 1) {
        res = res / n * (n - 1);
    }
    return res;
}
int comb(int n, int m) {
    if (n < 0 || m < 0 || n < m) {
        return 0;
    } else {
        return 1ll * fac[n] * ifac[m] % P * ifac[n - m] % P;
    }
}
int g(int x, int y) {
    if (y == 0) {
        return x == 0;
    }
    int res = 0;
    for (int i = 0; i <= y && i * (K + 1) <= x; i ++) {
        int t0 = comb(y, i);
        int t1 = comb(x - i * (K + 1) + y - 1, y - 1);
        int tmp = 1ll * t0 * t1 % P;
        res += i & 1 ? P - tmp : tmp;
        res -= res >= P ? P : 0;
    }
    return res;
}
int f(int n) {
    if (M % (N / n)) {
        return 0;
    }
    int m = M / (N / n), res = 0;
    for (int j = 0; j <= K && j <= m; j ++) {
        res = (res + (j + 1ll) * g(m - j, n - m - 1)) % P;
    }
    return res;
}
int main() {
    scanf("%d%d%d", &N, &M, &K);
    if (M == 0 || M == N) {
        printf("%d\n", M <= K);
        return 0;
    }
    inv[1] = fac[0] = fac[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    for (int d = 1; d * d <= N; d ++) {
        if (N % d == 0) {
            ans = (ans + 1ll * f(d) * phi(N / d)) % P;
            if (d * d < N) {
                ans = (ans + 1ll * f(N / d) * phi(d)) % P;
            }
        }
    }
    ans = 1ll * ans * inv[N] % P;
    printf("%d\n", ans);
    return 0;
}