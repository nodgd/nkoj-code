#include <bits/stdc++.h>

using namespace std;

long long b[2000];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 3;
    int Q = 6;
    int K = 4;
    int n = K - 5 - rand() % 10 + 100;
    n = 3;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= n; i ++) {
        for (int j = 0; j < K; j ++) {
            if (rand() % 2) {
                b[i] ^= 1ll << j;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        long long a = 0;
        for (int j = 1; j <= n; j ++) {
            if (rand() % 2) {
                a ^= b[j];
            }
        }
        printf("%lld%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        long long x = 0;
        for (int j = 0; j < K; j ++) {
            if (rand() % 2) {
                x ^= 1ll << j;
            }
        }
        printf("%lld\n", x);
    }
    return 0;
}