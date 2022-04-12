#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef unsigned long long u64;
typedef __int128_t i128;
typedef __uint128_t u128;
mt19937_64 Rand(19260718);

i64 P;
i64 phi, phiphi, g;
vector<i64> phi_fac;
const int MAX_TABLE = 1000000 + 5;
int lg[MAX_TABLE];
const int B = 550, MAX_B = B + 5;
i64 bp[MAX_B], bpi[MAX_B], bv[MAX_B];

inline i64 power_mod(i64 a, i64 b, i64 p) {
    i64 c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = (i128)c * a % p;
        a = (i128)a * a % p;
    }
    return c;
}
inline i64 gcd(i64 a, i64 b) {
    for (i64 t; b; t = a, a = b, b = t % a);
    return a;
}
inline i64 exgcd(i64 a, i64 b, i64 &x, i64 &y) {
    for (x = 1, y = 0; b; ) {
        swap(x -= a / b * y, y);
        swap(a %= b, b);
    }
    return a;
}
inline i64 get_inv(i64 a, i64 p) {
    i64 x, y, d = exgcd(a, p, x, y);
    return d > 1 ? 0 : x > 0 ? x : x + p;
}

bool is_prime(i64 m) {  // Miller-Rabin
    const int na = 13;
    static int a[20] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41};
    if (m == 2) return true;
    if (m < 2 || (~m & 1)) return false;
    int m0 = __builtin_ctzll(m - 1);
    i64 m1 = m - 1 >> m0;
    for (int k = 0; k < na; k ++) {
        if (m <= a[k]) break;
        i64 x = power_mod(a[k], m1, m), y = 0;
        for (int i = 0; i < m0 && x != 1; i ++, x = y) {
            y = (i128)x * x % m;
            if (y == 1 && x != m - 1) return false;
        }
        if (x != 1) return false;
    }
    return true;
}
vector<i64> decompose(i64 m, int ty = 1) {  // Pollord-rho
    vector<i64> fac, fac_;
    if (m == 1) return fac;
    if (is_prime(m)) return vector<i64>(1, m);
    i64 t = sqrt(m) + 0.5;
    if (t * t != m) {
        i64 x = 0, y = 0, a;
        for (int rd = 0; clock() < 1000; rd += rd < 6) {
            if (x == y) x = Rand() % m, y = x, a = Rand() % m;
            t = 1;
            for (int i = 0; i < 1 << rd; i ++) {
                x = ((i128)x * x + a) % m;
                y = ((i128)y * y + a) % m;
                y = ((i128)y * y + a) % m;
                if (x == y) break;
                t = (i128)t * abs(x - y) % m;
            }
            t = gcd(m, t);
            if (t > 1) break;
        }
    }
    fac = decompose(t, 0);
    fac_ = t * t == m ? fac : decompose(m / t, 0);
    fac.insert(fac.end(), fac_.begin(), fac_.end());
    if (ty) sort(fac.begin(), fac.end());
    return fac;
}

void init_root() {
    phi = P - 1, phiphi = 1;
    phi_fac = decompose(phi);

    fprintf(stderr, "init: phi_fac=");
    for (i64 p: phi_fac) fprintf(stderr, "%lld,", p);
    fprintf(stderr, "\n");

    for (int i = 0; i < (int)phi_fac.size(); i ++) {
        i64 p = phi_fac[i];
        if (!i || p != phi_fac[i - 1]) p --;
        phiphi *= p;
    }
    fprintf(stderr, "init: phiphi=%lld\n", phiphi);
    for (g = 2; ; g ++) {
        int ok = 1;
        for (int i = 0; i < (int)phi_fac.size() && ok; i ++) {
            i64 p = phi_fac[i];
            if (i && p == phi_fac[i - 1]) continue;
            ok = power_mod(g, phi / p, P) != 1;
        }
        if (ok) break;
    }
    fprintf(stderr, "init: g=%lld\n", g);
}
void init_table() {
    for (i64 i = 0, t = 1; i < phi; i ++, t = t * g % P) lg[t] = i;
}
void init_base() {
    for (int i = 1; i <= B; i ++) {
        bp[i] = bp[i - 1] + 1;
        for (i64 &x = bp[i]; !is_prime(x); x ++);
        u64 a = bp[i], c = 1;
        for (int j = 1; j <= 63; j ++) c *= a, a *= a;
        bpi[i] = c;
    }
    static i64 a[MAX_B][MAX_B];
    static int am[MAX_B], vis[MAX_B];
    for (int k = 1, kk; k <= B;) {
        i64 *ak = a[k];
        i64 s = Rand() % (phi - 1) + 1, t;
        i64 xs = power_mod(g, s, P), xt, x = 0;
        for (kk = 1; vis[kk]; kk ++);
        while (1) {
            t = Rand() % (phi - 1) + 1;
            x = xt = (i128)xs * power_mod(bp[kk], t, P) % P;
            xt >>= __builtin_ctzll(xt);
            for (int i = 2; i <= B; i ++) {
                for (; (u64)(xt * bpi[i]) < (u64)xt; xt *= bpi[i]);
            }
            if (xt != 1) continue;
            ak[1] = __builtin_ctzll(x), x >>= ak[1];
            for (int i = 2; i <= B; i ++) {
                ak[i] = 0;
                for (; x % bp[i] == 0; x *= bpi[i]) ak[i] ++;
            }
            if (x == 1) break;
        }
        ak[B + 1] = s;
        ak[kk] -= t, ak[kk] += ak[kk] < 0 ? phi : 0;
        for (int i = 1, ii; i < k; i ++) {
            i64 *ai = a[i], w = ak[ii = am[i]];
            for (int j = B + 1; j >= 1; j --) {
                ak[j] -= (i128)w * ai[j] % phi;
                ak[j] += ak[j] < 0 ? phi : 0;
            }
        }
        for (kk = 1; kk <= B && (vis[kk] || gcd(phi, ak[kk]) != 1); kk ++);
        if (kk > B) continue;
        am[k] = kk, vis[kk] = 1;
        t = get_inv(ak[kk], phi);
        for (int j = B + 1; j >= 1; j --) ak[j] = (i128)ak[j] * t % phi;
        k ++;
    }
    for (int k = B, kk; k >= 1; k --) {
        kk = am[k], bv[kk] = a[k][B + 1];
        for (int i = k - 1; i >= 1; i --) {
            a[i][B + 1] -= (i128)bv[kk] * a[i][kk] % phi;
            a[i][B + 1] += a[i][B + 1] < 0 ? phi : 0;
            a[i][kk] = 0;
        }
    }
    fprintf(stderr, "init: bp[1..%d] clock=%d\n", B, clock());
}

i64 solve_one(i64 a) {
    if (P < 1e6) return lg[a];
    i64 t, x, xt, res;
    while (1) {
        t = Rand() % phi;
        x = xt = (i128)a * power_mod(g, t, P) % P;
        xt >>= __builtin_ctzll(xt);
        for (int i = 2; i <= B; i ++) {
            for (; (u64)(xt * bpi[i]) < (u64)xt; xt *= bpi[i]);
        }
        if (xt != 1) continue;
        for (res = phi - t; ~x & 1; x >>= 1) {
            res += bv[1], res -= res >= phi ? phi : 0;
        }
        for (int i = 2; i <= B; i ++) {
            for (; x % bp[i] == 0; x *= bpi[i]) {
                res += bv[i], res -= res >= phi ? phi : 0;
            }
        }
        if (x == 1) break;
    }
    return res;
}
i64 solve(i64 a, i64 b) {
    a %= P, b %= P;
    if (!a || !b) return a == b ? 0 : -1;
    a = solve_one(a);
    b = solve_one(b);
    i64 x, y, d;
    d = exgcd(a, phi, x, y);
    if (b % d) return -1;
    if (x < 0) x += phi / d, y -= a / d;
    x = (i128)x * (b / d) % (phi / d);
    return x;
}

int main() {
    int T;
    scanf("%d%lld", &T, &P);
    init_root();
    P < 1e6 ? init_table() : init_base();
    for (i64 a, b; T --; ) {
        scanf("%lld%lld", &a, &b);
        printf("%lld\n", solve(a, b));
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}