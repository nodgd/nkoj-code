#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_M = 1 << 20 | 5;
const int P = 998244353;

long long N;
int M;
i64 f[MAX_M];
char is_prime[MAX_M];
int pn, prime[MAX_M >> 3];
int pw[MAX_M];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void fwt(i64 a[], int n) {
    for (int m = 1; m < n; m <<= 1) {
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                i64 t0 = a[i], t1 = a[i + m];
                a[i] = t0 + t1, a[i + m] = t0 - t1; 
            }
        }
    }
    for (int i = 0; i < n; i ++) {
        a[i] %= P, a[i] += a[i] < 0 ? P : 0;
    }
}

int main() {
    scanf("%lld%d", &N, &M);
    N %= P - 1;
    for (int m = M, k = 1; m > 0; m -= k, k <<= 1) {
        for (int i = 1; i <= k && i <= m; i ++) {
            f[i] ++;
        }
    }
    for (int i = 2; i <= M; i ++) {
        is_prime[i] = 1;
    }
    pw[1] = 1;
    for (int i = 2; i <= M; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            pw[i] = power_mod(i, N);
        }
        for (int j = 1; j <= pn && i * prime[j] <= M; j ++) {
            is_prime[i * prime[j]] = 0;
            pw[i * prime[j]] = 1ll * pw[i] * pw[prime[j]] % P;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    int m = 1;
    for (; m <= M; m <<= 1);
    fwt(f, m);
    long long ans = 0;
    for (int i = 0; i < m; i ++) {
        if (f[i] <= M) {
            f[i] = pw[f[i]];
        } else {
            f[i] = pw[P - f[i]];
            f[i] = N & 1 ? P - f[i] : f[i];
        }
        ans += f[i];
    }
    ans = ans % P * power_mod(m, P - 2) % P;
    ans = (power_mod(M, N) - ans + P) % P;
    printf("%lld\n", ans);
    return 0;
}