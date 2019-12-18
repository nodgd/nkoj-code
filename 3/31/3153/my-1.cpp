#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    i64 N, K;
    while (scanf("%lld%lld", &N, &K) == 2) {
        i64 l = 1, r, a = 1, b = 0, ans = 1;
        for (l = 1; l << 1 <= N; l <<= 1);
        r = l + l - 1;
        for (i64 x = N; x >= 1; x >>= 1, l >>= 1, r >>= 1, b = b << 1 | 1) {
            if (~x & 1) {
                if (b >= K) ans = max(ans, r);
                if (a + b >= K) ans = max(ans, x);
                if (x - 1 >= l && b + b + 1 >= K) ans = max(ans, x - 1);
                if (x - 2 >= l && b * 4 + 2 >= K) ans = max(ans, x - 2);
                a = a + b + 1;
            } else {
                if (b >= K) ans = max(ans, r);
                if (a >= K) ans = max(ans, x);
                if (b + b + 1 + a >= K) ans = max(ans, x - 1);
                if (x - 3 >= l && b * 4 + 2 >= K) ans = max(ans, x - 3);
                a = a + b + b + 2;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
