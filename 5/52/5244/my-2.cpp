#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N0 = 640000 + 5;

i64 N, N0;
char is_prime[MAX_N0];
int pn, prime[MAX_N0];

int ps[MAX_N0], pb[MAX_N0];
#define pos(k) ((k) <= N0 ? ps[k] : pb[N / (k)])
i64 V, val[MAX_N0], g[MAX_N0];

int main() {
    scanf("%lld", &N);
    N0 = sqrt(N);
    
    for (int i = 2; i <= N0; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N0; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= N0; j ++) {
            is_prime[k] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    for (i64 k = N; k >= 1; k = N / (N / k + 1)) {
        val[++ V] = k;
        pos(k) = V;
        g[V] = k - 1;
    }
    for (int i = 1; i <= pn; i ++) {
        register i64 pi = prime[i];
        for (register i64 ki = 1; ki <= V && val[ki] >= pi * pi; ki ++) {
            register i64 kk = val[ki] / pi;
            g[ki] -= g[pos(kk)] - i + 1;
        }
    }
    printf("%lld\n", g[1]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}