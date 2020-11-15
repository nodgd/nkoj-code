#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
const int P = 998244353;

int N, ans, inv[MAX_N], fac[MAX_N], ifac[MAX_N];

int main() {
    scanf("%d", &N);
    inv[1] = fac[0] = fac[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= N + N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    for (int i = 1, t = inv[N]; i <= N; i ++) {
        int c = 1ll * fac[N + i - 1] * ifac[i + i - 1] % P * ifac[N - i] % P;
        ans = (ans + 2ll * c * (N - i) % P * t) % P;
        t = 1ll * t * N % P;
    }
    printf("%d\n", ans);
    return 0;
}