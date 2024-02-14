#include <bits/stdc++.h>

using namespace std;

const int MAX_T = 1e5 + 5;

bool is_prime[MAX_T];
int m, prime[MAX_T];
long long N, T, fs[MAX_T], fb[MAX_T];
#define f(n) ((n) <= T ? fs[n] : fb[N / (n)])
void euler_sieve(int n) {
    // ...
    for (int i = 2; i <= n; i ++) is_prime[i] = 1;
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) prime[++ m] = i;
        for (int j = 1; j <= m && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) break;
        }
    }
}
void min25_sieve(long long N) {
    euler_sieve(T = sqrt(N));
    for (long long i = 1; i <= T; i ++) fs[i] = i - 1;
    for (long long i = 1; i <= T; i ++) fb[i] = N / i - 1;
    for (int j = 1; j <= m; j ++) {
        long long p = prime[j];
        for (long long i = 1; i <= T && N / i >= p * p; i ++) fb[i] -= f(N / (i * p)) - j + 1;
        for (long long i = T; i >= p && i >= p * p; i --) fs[i] -= fs[i / p] - j + 1;
    }
    printf("%lld\n", f(N));
}

// long long M, n[MAX_T * 2], f[MAX_T * 2];
// void min25_sieve() {
//     M = 0;
//     for (long long x = 1; x <= N; x = n[M] + 1) n[++ M] = N / (N / x);
//     for (int i = 1; i <= M; i ++) f[i] = n[i] - 1;
//     for (int k = 1; k <= m; k ++) {
//         long long p = prime[k];
//         for (int i = M, j = M - p + 1; i >= 1 && n[i] >= p * p; i --) {
//             for (; n[j - 1] >= n[i] / p; j --);
//             f[i] -= f[j] - k + 1;
//         }
//     }
//     for (int i = 1; i <= M; i ++) printf("f[%lld]=%lld\n", n[i], f[i]);
//     fprintf(stderr, "%lld\n", f[M]);
// }

int main() {
    min25_sieve(1e4);
    fprintf(stderr, "clock=%d\n", (int)clock());
    return 0;
}