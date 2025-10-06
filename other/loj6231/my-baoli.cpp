#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

int N;
i64 K, a[MAX_N];

inline i64 gcd(i64 a, i64 b) {
    for (i64 t; b; t = a, a = b, b = t % a);
    return a;
}
int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    scanf("%lld", &K);
    for (int l = 1; l <= N; l ++) {
        i64 x = 0, y = 0;
        for (int r = l; r <= N; r ++) {
            x = gcd(x, a[r]), y ^= a[r];
            if (1.0 * x * y <= K && x * y == K) {
                printf("%d %d\n", l, r);
                return 0;
            }
        }
    }
    printf("no solution\n");
    return 0;
}