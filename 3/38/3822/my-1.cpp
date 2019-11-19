#include <bits/stdc++.h>

using namespace std;

int main() {
    const int P = 1000000007;
    int N, K;
    long long ans = 0;
    scanf("%d%d", &N, &K);
    if (K == 1) {
        for (int i = 2; i <= N; i ++) {
            ans = (ans + 1ll * (N - i + 1) * (N - i + 1)) % P;
        }
    } else {
        for (int i = 2; i <= N; i ++) {
            ans = (ans + 1ll * (i - 1) * (N - i + 1) % P * (N - i + 1)) % P;
        }
    }
    printf("%lld\n", ans);
    return 0;
}