#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

namespace ExLucas {
    const int MAX_PN = 50;
    const int MAX_PQ = 1000000 + 5;

    int PN, pr[MAX_PN][3];
    int f[MAX_PQ];

    void decomposing(i64 m) {
        PN = 0;
        for (int i = 2; i * i <= m; i ++) {
            if (m % i == 0) {
                ++ PN;
                pr[PN][0] = i;
                pr[PN][1] = 0;
                pr[PN][2] = 1;
                while (m % i == 0) {
                    m /= i;
                    pr[PN][1] ++;
                    pr[PN][2] *= i;
                }
            }
        }
        if (m > 1) {
            PN ++;
            pr[PN][0] = m;
            pr[PN][1] = 1;
            pr[PN][2] = m;
        }
    }

    inline int power_mod(int a, int b, int p) {
        int c = 1;
        while (b) {
            if (b & 1) {
                c = 1ll * c * a % p;
            }
            a = 1ll * a * a % p;
            b >>= 1;
        }
        return c;
    }

    int exlucas_fac(i64 n, int p, int pa) {
        i64 A = 1;
        while (n) {
            A = A * power_mod(f[pa], n / pa % (pa / p * (p - 1)), pa) % pa;
            A = A * f[n % pa] % pa;
            n /= p;
        }
        return A;
    }

    int exlucas_one(i64 n, i64 k, int p, int q, int pq) {
        i64 a = 0;
        for (i64 t = n / p; t; a += t, t /= p);
        for (i64 t = k / p; t; a -= t, t /= p);
        for (i64 t = (n - k) / p; t; a -= t, t /= p);
        if (a >= q) {
            return 0;
        }
        int pa = 1;
        for (int i = 1; i <= q - a; i ++, pa *= p);
        for (int i = f[0] = 1; i <= pa; i ++) {
            f[i] = 1ll * f[i - 1] * (i % p ? i : 1) % pa;
        }
        i64 A = 1;
        A = exlucas_fac(k, p, pa);
        A = A * exlucas_fac(n - k, p, pa) % pa;
        A = power_mod(A, pa / p * (p - 1) - 1, pa);
        A = A * exlucas_fac(n, p, pa) % pa;
        A = pq / pa * A;
        return A;
    }

    i64 exgcd(i64 a, i64 b, i64 &x, i64 &y) {
        if (!b) {
            x = 1;
            y = 0;
            return a;
        } else {
            i64 d = exgcd(b, a % b, y, x);
            y -= a / b * x;
            return d;
        }
    }

    i64 exlucas(i64 n, i64 k, i64 m) {
        decomposing(m);
        i64 ans = 0, mi = 1;
        for (int i = 1; i <= PN; i ++) {
            int res = exlucas_one(n, k, pr[i][0], pr[i][1], pr[i][2]);
            i64 x, y;
            exgcd(mi, pr[i][2], x, y);
            x *= res - ans;
            x = (x % pr[i][2] + pr[i][2]) % pr[i][2];
            ans += x * mi;            
            mi *= pr[i][2];
        }
        return ans;
    }
}

int main() {
    i64 N, K, M, ans;
    scanf("%lld%lld%lld", &N, &K, &M);
    ans = ExLucas::exlucas(N, K, M);
    printf("%lld\n", ans);
    return 0;
}