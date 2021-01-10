#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N0 = 640000 + 5;

i64 N, N0;
char is_prime[MAX_N0];
int pn, prime[MAX_N0];
i64 gp[MAX_N0], g[MAX_N0];

int main() {
    scanf("%lld", &N);
    N0 = sqrt(N);
    
    for (int i = 2; i <= N0; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N0; i ++) {
        gp[i] = gp[i - 1];
        if (is_prime[i]) {
            prime[++ pn] = i;
            gp[i] ++;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= N0; j ++) {
            is_prime[k] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    printf("pn=%d\n", pn);

    #define idx(k) ((k) <= N0 ? (k) : N0 + N / (k))
    for (i64 k = N; k >= 1; k = N / (N / k + 1)) {
        g[idx(k)] = k - 1;
        printf("g[%3lld]=%lld\n", k, g[idx(k)]);
    }
    printf("\n");
    for (i64 i = 1; i <= pn; i ++) {
        i64 pi = prime[i];
        printf("i=%lld, pi=%lld\n", i, pi);
        for (i64 k = N; k >= pi; k = N / (N / k + 1)) {
            g[idx(k)] -= 1;
            if (k >= pi * pi) {
                i64 kk = k / pi;
                g[idx(k)] -= g[idx(kk)];
            }
        }
        for (i64 k = N; k >= 1; k = N / (N / k + 1)) {
            printf("g[%3lld]=%lld\n", k, g[idx(k)]);
        }
        printf("\n");
    }
    printf("%lld+%lld=", g[N0 + 1], gp[N0]);
    printf("%lld\n", g[N0 + 1] + gp[N0]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}