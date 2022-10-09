#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 10000 + 15;
const int P = 1000000007;

int N;
int a[MAX_N];
int fac[MAX_N], ifac[MAX_N];
char is_prime[MAX_N];
int pn, prime[MAX_N >> 2];
int w[MAX_N], p[MAX_N][2], s[MAX_N][2];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
int power_sum(int l, int r, int n) {
    pn = 0, w[0] = 0, w[1] = 1;
    for (int i = 2; i <= n + 2; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= n + 2; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            w[i] = power_mod(i, n);
        }
        for (int j = 1, k; j < pn && (k = i * prime[j]) <= n + 2; j ++) {
            is_prime[k] = 0;
            w[k] = 1ll * w[i] * w[prime[j]] % P;
            if (i % prime[j] == 0) break;
        }
        w[i] += w[i - 1], w[i] -= w[i] >= P ? P : 0;
    }

    l --;
    printf("l=%d, r=%d, n=%d\n", l, r, n);
    p[0][0] = p[0][1] = 1;
    for (int i = 1; i <= n + 2; i ++) {
        p[i][0] = 1ll * p[i - 1][0] * (l - i + P) % P;
        p[i][1] = 1ll * p[i - 1][1] * (r - i + P) % P;
    }
    s[n + 3][0] = s[n + 3][1] = 1;
    for (int i = n + 2; i >= 1; i --) {
        s[i][0] = 1ll * s[i + 1][0] * (l - i + P) % P;
        s[i][1] = 1ll * s[i + 1][1] * (r - i + P) % P;
    }
    int res = 0;
    for (int i = 1; i <= n + 2; i ++) {
        int t0 = 1ll * p[i - 1][0] * s[i + 1][0] % P;
        int t1 = 1ll * p[i - 1][1] * s[i + 1][1] % P;
        int t2 = 1ll * ifac[i - 1] * ifac[n + 2 - i] % P;
        if (n + 2 - i & 1) t2 = P - t2;
        res = (res + 1ll * w[i] * (t1 - t0 + P) % P * t2) % P;
        printf("  i=%d, w[i]=%d, t0=%d,t1=%d,t2=%d  res=%d\n", i, w[i], t0, t1, t2, res);
    }
    return res;
}
void init_fac(int n) {
    fac[0] = 1;
    for (int i = 1; i <= n; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[n] = power_mod(fac[n], P - 2);
    for (int i = n; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    init_fac(N + 2);

    int ans = 0, suf = 1;
    for (int i = N; i >= 1; i --) {
        int l = a[i - 1] + 1, r = a[i], n = N - i + 1;
        int t1 = power_mod(r, n + 1);
        int t2 = 1ll * power_mod(l - 1, n) * l % P;
        int t3 = power_sum(l, r - 1, n);
        suf = 1ll * suf * a[i] % P;
        printf("l=%d,r=%d,n=%d,  t1=%d,t2=%d,t3=%d,suf=%d\n", l, r, n, t1, t2, t3, suf);
        t1 -= t2, t1 += t1 < 0 ? P : 0;
        t1 -= t3, t1 += t1 < 0 ? P : 0;
        t1 = 1ll * t1 * power_mod(suf, P - 2) % P;
        ans += t1, ans -= ans >= P ? P : 0;
        printf("ans=%d\n", ans);
    }
    printf("%d\n", ans);
    return 0;
}