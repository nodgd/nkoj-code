#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

inline i64 gcd(i64 a, i64 b) {
    for (register i64 t; b; t = a, a = b, b = t % a);
    return a;
}

int main() {
    i64 T, a, b, c, d, g;
    scanf("%lld", &T);
    while (T --) {
        scanf("%lld%lld%lld%lld", &a, &b, &c, &d);
        g = gcd(a, gcd(b, c));
        printf(g && d % g == 0 || g == 0 && d == 0 ? "YES\n" : "NO\n");
    }
    return 0;
}