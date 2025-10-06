#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, K, C, a[MAX_N];
int fac[MAX_N], ifac[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int comb(int a, int b) {
    return b < 0 || b > a ? 0 : 1ll * fac[a] * ifac[b] % P * ifac[a - b] % P;
}

int main() {
    scanf("%d%d%d", &N, &K, &C);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
    long long ans = 0;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j < i && a[j] < a[i] - C; j ++);
        ans += comb(i - j, K - 1);
    }
    printf("%lld\n", ans % P);
    return 0;
}