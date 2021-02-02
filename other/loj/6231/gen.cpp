#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

int N;
i64 a[MAX_N], K;

inline i64 gcd(i64 a, i64 b) {
    for (i64 t; b; t = a, a = b, b = t % a);
    return a;
}

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    N = 100000;
    i64 x = 2572970400ll;
    i64 A = 1e12;
    for (int i = 1; i <= N; i ++) {
        for (a[i] = x; rand() % 10 == 0; ) {
            i64 t = rand() % 10 + 1;
            if (a[i] % t == 0) a[i] /= t;
        }
        i64 t = rand() % (A / a[i]) + 1;
        a[i] *= t;
    }
    while (1) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        i64 u = 0, v = 0;
        for (int i = l; i <= r; i ++) {
            u = gcd(u, a[i]), v ^= a[i];
        }
        if (1.0 * u * v <= 0.9e18) {
            K = u * v;
            break;
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%lld%c", a[i], i < N ? ' ' : '\n');
    }
    printf("%lld\n", K);
    return 0;
}