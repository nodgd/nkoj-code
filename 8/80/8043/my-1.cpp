#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

i64 sgcd(i64 n, i64 a, i64 b, i64 c) {
    i64 res = 0;
    if (a >= c || b >= c) {
        res += (a / c) * (n * (n + 1) >> 1);
        res += (b / c) * (n + 1);
        a %= c, b %= c;
    }
    if (a * n + b >= c) {
        i64 m = (a * n + b) / c - 1;
        res += n * (m + 1);
        res -= sgcd(m, c, c - b - 1, a);
    }
    return res;
}

int main() {
    i64 T, n, a, b, ans;
    scanf("%lld", &T);
    for (; T --; ) {
        scanf("%lld%lld%lld", &n, &a, &b);
        for (i64 k = ans = 0; 1ll << k <= a + (n - 1ll) * b; k ++) {
            i64 t = sgcd(n - 1, b, a, 1ll << k);
            ans |= (t & 1) << k;
        }
        printf("%lld\n", ans);
    }
    return 0;
}