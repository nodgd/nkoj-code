#include <bits/stdc++.h>

using namespace std;

int main() {
    long long T, N, M;
    for (scanf("%lld", &T); T --; ) {
        scanf("%lld%lld", &N, &M);
        long long ans = 0, x;
        for (x = 1; x * M <= N; x <<= 1);
        for (; x; x >>= 1) {
            if ((x - 1) * M < N) {
                ans |= x;
                N -= min(M, N / x) * x;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}