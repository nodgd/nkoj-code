#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
const int P = 998244353;

typedef long long i64;

int N;
i64 f[MAX_N], g[MAX_N], sg[MAX_N];
int inv2, inv6;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d", &N);
    inv2 = power_mod(2, P - 2);
    inv6 = power_mod(6, P - 2);
    f[0] = g[0] = sg[0] = 1;
    for (int n = 1; n <= N; n ++) {
        g[n] = g[n - 1];
        i64 t = sg[n - 1] * sg[n - 1] % P;
        if (n >= 2) t = (t - sg[n - 2] * sg[n - 2] % P + P) % P;
        t = (t + g[n - 1]) % P;
        t = t * inv2 % P;
        g[n] = (g[n] + t) % P;
        sg[n] = (sg[n - 1] + g[n]) % P;
        printf("n=%d, g=%lld\n", n, g[n]);
    }
    i64 a = sg[N - 1] * sg[N - 1] % P * sg[N - 1] % P;
    if (N >= 2) a = (a - sg[N - 2] * sg[N - 2] % P * sg[N - 2] % P + P) % P;
    i64 b = sg[N - 1] * sg[N - 1] % P;
    if (N >= 2) b = (b - sg[N - 2] * sg[N - 2] % P + P) % P;
    i64 fn = (a + b * 3 + 2 * g[N - 1]) % P * inv6 % P;
    fn = (fn + g[N]) % P;
    i64 ans = (fn * 2 - 1 + P) % P;
    printf("%lld\n", ans);
    return 0;
}