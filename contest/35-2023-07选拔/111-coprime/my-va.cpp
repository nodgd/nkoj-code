#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 1000000 + 5;
const int P = 1000000007;

char is_prime[MAX_N];
int pn, prime[MAX_N / 10];

void init_prime(int n) {
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

// (x^n) mod (x%2 - x - k)
int solve(int k, i64 n) {
    auto poly_mul = [&] (int &c1, int &c0, int a1, int a0) {
        int t2 = 1ll * c1 * a1 % P;
        int t1 = (1ll * c1 * a0 + 1ll * c0 * a1) % P;
        int t0 = 1ll * c0 * a0 % P;
        c1 = t1 + t2, c1 -= c1 >= P ? P : 0;
        c0 = (t0 + 1ll * t2 * k) % P;
    };
    int a1 = 1, a0 = 0, c1 = 0, c0 = 1;
    for (; n; n >>= 1) {
        if (n & 1) poly_mul(c1, c0, a1, a0);
        if (n > 1) poly_mul(a1, a0, a1, a0);
    }
    c1 += c0, c1 -= c1 >= P ? P : 0;
    return c1;
}

int main() {
    i64 T, N, M, ans;
    init_prime(1e6);
    assert(scanf("%lld", &T) == 1);
    assert(1 <= T && T <= 100);
    for (; T --; ) {
        assert(scanf("%lld%lld", &N, &M) == 2);
        assert(1 <= N && N <= 1e18);
        assert(1 <= M && M <= 1e12);
        int cnt[40] = {};
        for (int i = 0; i < 40; i ++) cnt[i] = 0;
        for (int i = 1; i <= pn; i ++) {
            int p = prime[i], k = 0;
            for (; M % p == 0; M /= p, k ++);
            if (k) cnt[k] ++;
        }
        if (M > 1) cnt[1] ++;
        ans = 1;
        for (int i = 1; i < 40; i ++) {
            if (!cnt[i]) continue;
            int res = solve(i, N + 1);
            for (; cnt[i]; cnt[i] --) {
                ans = ans * res % P;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}