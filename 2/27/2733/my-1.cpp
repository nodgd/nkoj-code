#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

i64 exgcd(i64 a, i64 b, i64 &x, i64 &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    } else {
        i64 d = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
}

int main() {
    i64 n;
    scanf("%d", &n);
    while (n --) {
        i64 x, y, m, n, L, k, t;
        scanf("%lld%lld%lld%lld%lld", &x, &y, &m, &n, &L);
        m = ((m - n) % L + L) % L;
        y = ((y - x) % L + L) % L;
        if (y == 0) {
            printf("0\n");
        } else if (m == 0) {
            printf("Impossible\n");
        } else {
            i64 d = exgcd(m, L, k, t);
            if (k < 0) {
                k += L / d;
            }
            if (y % d != 0) {
                printf("Impossible\n");
            } else {
                k = y / d * k % (L / d);
                printf("%lld\n", k);
            }
        }
    }
    return 0;
}