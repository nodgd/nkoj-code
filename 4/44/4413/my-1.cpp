#include <bits/stdc++.h>

using namespace std;

const int MAX_K = 1000000 + 5;
const int P = 1000000007;

int T, N, M, K;
char is_prime[MAX_K];
int pn, prime[MAX_K];
int mp[MAX_K], f[MAX_K];
int inv[MAX_K], fac[MAX_K], ifac[MAX_K];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    K = 1e6;
    for (int i = 2; i <= K; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= K; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mp[i] = i;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= K; j ++) {
            is_prime[k] = 0;
            mp[k] = prime[j];
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    inv[1] = fac[0] = fac[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= K; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    scanf("%d", &T);
    for (int t = 1; t <= T; t ++) {
        scanf("%d%d%d", &N, &M, &K);
        f[0] = N == 1, f[1] = 1;
        for (int i = 2; i <= K; i ++) {
            if (mp[i] == i) {
                f[i] = power_mod(i, N - 1);
            } else {
                f[i] = 1ll * f[mp[i]] * f[i / mp[i]] % P;
            }
        }
        for (int i = K; i >= 1; i --) {
            f[i] = 1ll * f[i - 1] * i % P;
        }
        long long ans = 0;
        for (int i = 1; i <= K; i ++) {
            int tmp = 1ll * ifac[i] * ifac[K - i] % P * f[i] % P;
            ans += K - i & 1 ? -tmp : tmp;
        }
        ans = (ans % P + P) % P;
        for (int i = 0; i < K; i ++) {
            ans = ans * (M - i) % P;
        }
        printf("Case #%d: %d\n", t, ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}