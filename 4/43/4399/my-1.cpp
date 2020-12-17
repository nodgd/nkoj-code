#include <bits/stdc++.h>

using namespace std;

const int MAX_K = 3000000 + 15;

int N, K, P;
char str[1 << 20];

char is_prime[MAX_K];
int pn, prime[MAX_K >> 3];
int f[MAX_K];
int inv[MAX_K], ifac[MAX_K];
int ysuf[MAX_K];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_all() {
    for (int i = 2; i <= K; i ++) {
        is_prime[i] = 1;
    }
    f[1] = 1;
    for (int i = 2; i <= K; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            f[i] = power_mod(i, K - 1);
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= K; j ++) {
            is_prime[k] = 0;
            f[k] = 1ll * f[i] * f[prime[j]] % P;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    inv[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= K; i ++) {
        f[i] += f[i - 1], f[i] -= f[i] >= P ? P : 0;
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
}
int solve(int x) {
    if (x <= K) {
        return f[x];
    }
    ysuf[K + 1] = 1;
    for (int i = K; i >= 0; i --) {
        ysuf[i] = 1ll * ysuf[i + 1] * (x - i + P) % P;
    }
    int res = 0, ypre = 1;
    for (int i = 0; i <= K; i ++) {
        int t = 1ll * f[i] * ypre % P * ysuf[i + 1] % P * ifac[i] % P * ifac[K - i] % P;
        t = K - i & 1 ? P - t : t;
        res += t, res -= res >= P ? P : 0;
        ypre = 1ll * ypre * (x - i + P) % P;
    }
    return res;
}

int main() {
    scanf("%s%d%d", str, &K, &P);
    K ++;
    for (int i = 0; str[i]; i ++) {
        N = (N * 10ll + (str[i] - '0')) % P;
    }
    init_all();
    int ans = solve(N);
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}