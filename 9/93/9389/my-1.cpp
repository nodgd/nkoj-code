#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    i64 N, P, V, ans = 1e18;
    scanf("%lld%lld%lld", &N, &P, &V);
    for (int k = 1; 1ll << k <= N; k ++) {
        i64 x = pow(N - 1, 1.0 / k), n = 1;
        for (int i = 1; i <= k; i ++) n *= x;
        for (int i = 1; i <= k; i ++) {
            n = n / x * (x + 1);
            if (n >= N) {
                ans = min(ans, k * V + (k * x + i) * P);
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}