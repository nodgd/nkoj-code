#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
const int P = 1000000007;

int inv[MAX_N], fac[MAX_N], ifac[MAX_N];

int main() {
    int N = 1000000, K;
    inv[1] = 1;
    fac[0] = fac[1] = 1;
    ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    while (scanf("%d%d", &N, &K) == 2 && N && K) {
        int ans = 1ll * fac[N + K - 1] * ifac[N] % P * ifac[K - 1] % P;
        printf("%d\n", ans);
    }
    return 0;
}