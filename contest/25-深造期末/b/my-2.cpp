#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 20 | 5;
const int P = 998244353;

typedef long long i64;

i64 N, ff[MAX_N];
int M, f[MAX_N];
char is_prime[MAX_N];
int pn, prime[MAX_N / 5];
int g[MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%lld%d", &N, &M);
    int n;
    for (n = 1; n <= M; n <<= 1);
    for (int i = 1, j; i <= M; i ++) {
        f[j = i & i - 1 ? j + 1 : 1] ++;
    }
    for (int m = 1; m < n; m <<= 1) {
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = f[i], t1 = f[i + m];
                f[i] = t0 + t1, f[i + m] = t0 - t1;
            }
        }
    }
    N %= P - 1;
    for (int i = 2; i <= M; i ++) {
        is_prime[i] = 1;
    }
    g[1] = 1;
    for (int i = 2; i <= M; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            g[i] = power_mod(i, N);
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= M; j ++) {
            is_prime[k] = 0;
            g[k] = 1ll * g[i] * g[prime[j]] % P;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    for (int i = 0; i < n; i ++) {
        if (f[i] > 0) {
            ff[i] = g[f[i]];
        } else if (f[i] < 0) {
            ff[i] = N & 1 ? P - g[-f[i]] : g[-f[i]];
        }
    }
    for (int m = 1; m < n; m <<= 1) {
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register i64 t0 = ff[i], t1 = ff[i + m];
                ff[i] = t0 + t1, ff[i + m] = t0 - t1;
            }
        }
    }
    N = 0;
    for (int i = 1; i < n; i ++) {
        N = (N + ff[i]) % P;
    }
    N += N < 0 ? P : 0;
    N = N * power_mod(n, P - 2) % P;
    printf("%lld\n", N);
    return 0;
}