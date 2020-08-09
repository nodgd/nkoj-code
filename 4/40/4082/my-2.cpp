#include <bits/stdc++.h>

using namespace std;

const int MAX_T = 1000 + 5;
const int MAX_N = 1000000 + 5;
const int P = 1000000007;

int T, qn[MAX_T][2];
int N, fib[MAX_N], fibinv[MAX_N];
char is_prime[MAX_N];
int np, prime[MAX_N / 10], mu[MAX_N];
int sb[MAX_N], sbinv[MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}
void init_prime() {
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    mu[1] = 1;
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ np] = i;
            mu[i] = -1;
        }
        for (int j = 1, k; j <= np && (k = i * prime[j]) <= N; j ++) {
            is_prime[k] = 0;
            if (i % prime[j]) {
                mu[k] = -mu[i];
            } else {
                mu[k] = 0;
                break;
            }
        }
    }
}
void init_fib() {
    fib[1] = 1;
    for (int i = 2; i <= N; i ++) {
        fib[i] = fib[i - 1] + fib[i - 2];
        fib[i] -= fib[i] >= P ? P : 0;
    }
    sb[1] = 1;
    for (int i = 2; i <= N >> 1; i ++) {
        sb[i] = 1ll * sb[i - 1] * fib[i] % P;
    }
    fibinv[1] = 1;
    int tmp = power_mod(sb[N >> 1], P - 2);
    for (int i = N >> 1; i >= 2; i --) {
        fibinv[i] = 1ll * tmp * sb[i - 1] % P;
        tmp = 1ll * tmp * fib[i] % P;
    }
    for (int i = 0; i <= N; i ++) {
        sb[i] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        int a = fib[i], b = fibinv[i];
        for (int j = 1; i * j <= N; j ++) {
            if (mu[j] == 1) {
                sb[i * j] = 1ll * sb[i * j] * a % P;
            } else if (mu[j] == -1) {
                sb[i * j] = 1ll * sb[i * j] * b % P;
            }
        }
    }
    for (int i = 2; i <= N; i ++) {
        sb[i] = 1ll * sb[i] * sb[i - 1] % P;
    }
}

int main() {
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) {
        scanf("%d%d", &qn[i][0], &qn[i][1]);
        N = max(N, qn[i][0]);
        N = max(N, qn[i][1]);
    }
    init_prime();
    init_fib();
    for (int t = 1; t <= T; t ++) {
        int n = qn[t][0], m = qn[t][1], ans = 1;
        for (int i = 1, ii; i <= n && i <= m; i = ii + 1) {
            int ni = n / i, mi = m / i;
            ii = min(n / ni, m / mi);
            sbinv[i - 1] = sbinv[i - 1] ? sbinv[i - 1] : power_mod(sb[i - 1], P - 2);
            int a = 1ll * sb[ii] * sbinv[i - 1] % P;
            int b = 1ll * ni * mi % (P - 1);
            ans = 1ll * ans * power_mod(a, b) % P;
        }
        printf("%d\n", ans);
    }
    return 0;
}