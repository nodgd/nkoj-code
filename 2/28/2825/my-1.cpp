#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 14000000 + 5;
const int P = 1000000007;

int S, K, SK, n0, pr[10], Q;
int f[MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d", &S, &Q);
    int S_ = S;
    for (int i = 2; i * i <= S; i ++) {
        for (; S % i == 0; S /= i) pr[++ K] = i;
    }
    if (S > 1) pr[++ K] = S;
    S = S_;
    for (int i = 1; i <= K; i ++) {
        if (pr[i] == pr[i - 1]) {
            for (int i = 1; i <= Q; i ++) printf("0\n");
            return 0;
        }
        n0 += pr[i];
    }
    int inv_fac_k = 1;
    for (int i = 1; i < K; i ++) {
        inv_fac_k = 1ll * inv_fac_k * i % P;
    }
    inv_fac_k = power_mod(inv_fac_k, P - 2);
    SK = S * K, f[0] = 1;
    for (int i = 1; i <= K; i ++) {
        int p = pr[i];
        for (register int j = p; j <= SK; j ++) {
            f[j] += f[j - p], f[j] -= f[j] >= P ? P : 0;
        }
        for (register int j = SK; j >= S; j --) {
            f[j] -= f[j - S], f[j] += f[j] < 0 ? P : 0;
        }
    }
    for (; Q --; ) {
        i64 n, ans = 0;
        scanf("%lld", &n), n -= n0;
        for (int n1 = n % S; n >= 0 && n1 < SK && n1 <= n; n1 += S) {
            i64 res = f[n1], n2 = (n - n1) / S % P;
            for (int i = 1; i < K; i ++) res = res * (n2 + i) % P;
            ans += res, ans -= ans >= P ? P : 0;
        }
        ans = ans * inv_fac_k % P;
        printf("%lld\n", ans);
    }
    return 0;
}