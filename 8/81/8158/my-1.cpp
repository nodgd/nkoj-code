#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef long double f80;

int T, P, Q, K, S, N;
char vis[10000000 + 5];

inline i64 multi_mod(i64 a, i64 b, i64 p) {
    i64 c = (f80) a * b / p + 0.5;
    i64 d = a * b - c * p;
    d += d < 0 ? p : 0;
    return d;
}
inline i64 power_mod(i64 a, i64 b, i64 p) {
    i64 c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? multi_mod(c, a, p) : c;
        a = multi_mod(a, a, p);
    }
    return c;
}

int main() {
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) {
        scanf("%d%d", &P, &Q);
        for (S = 1, K = 0; S != Q && vis[S] != i; K ++, S = S * 10 % P) vis[S] = i;
        if (S != Q) {
            printf("-1\n");
        } else {
            const i64 F = 10000000000ll;
            i64 x = power_mod(10, K, P * F) / P;
            double t = K - log10(P);
            if (t < 10) {
                printf("%lld\n", x);
            } else {
                printf("%010lld\n", x);
            }
        }
    }
    return 0;
}