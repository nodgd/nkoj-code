#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

i64 K, n, ans[1 << 20];

int main() {
    scanf("%lld", &K);
    for (i64 a = 1, b = sqrt(K) + 0.5; a * a <= K; a ++) {
        for (; a * a + b * b > K; b --);
        if (b > 0 && a * a + b * b == K) {
            ans[++ n] = -a * a;
        }
    }
    for (i64 a = 1; a * a < K; a ++) {
        if (K % a == 0) {
            i64 b = K / a;
            if (a + b + 1 & 1) {
                ans[++ n] = (b - a >> 1) * (b - a >> 1); 
                ans[++ n] = -(a + b >> 1) * (a + b >> 1);
            }
        }
    }
    sort(ans + 1, ans + 1 + n);
    n = unique(ans + 1, ans + 1 + n) - ans - 1;
    printf("%lld\n", n);
    for (int i = 1; i <= n; i ++) {
        printf("%lld%c", ans[i], i < n ? ' ' : '\n');
    }
    return 0;
}