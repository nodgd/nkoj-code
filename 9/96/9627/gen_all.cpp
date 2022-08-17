#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(9627);

typedef long long i64;
typedef __int128_t i128;

int T;
i64 MAX_N;
vector<i64> p1, p3;

i64 power_mod(i64 a, i64 b, i64 p) {
    i64 c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = (i128)c * a % p;
        a = (i128)a * a % p;
    }
    return c;
}
i64 gcd(i64 a, i64 b) {
    for (i64 t; b; t = a, a = b, b = t % a);
    return a;
}
bool is_prime(i64 n) {
    vector<int> base({2, 325, 9375, 28178, 450775, 9780504, 1795265022});
    if (n < 2 || n > 2 && (~n & 1)) {
        return false;
    }
    int n0 = __builtin_ctz(n - 1);
    i64 n1 = n >> n0;
    for (int b: base) {
        if (b % n == 0) continue;
        i64 t = power_mod(b, n1, n);
        if (t == 1) continue;
        for (int i = 1; i <= n0; i ++) {
            i64 tt = (i128)t * t % n;
            if (tt == 1 && t != n - 1) return false;
            if ((t = tt) == 1) break;
        }
        if (t != 1) return false;
    }
    return true;
}
void init() {
    for (int i = 1; i <= 120; i += 4) {
        if (is_prime(i)) {
            p1.push_back(i);
        }
    }
    for (int i = 2; i <= 200; i ++) {
        if (is_prime(i)) {
            p3.push_back(i);
        }
    }
}
i64 get_big_prime(i64 r) {
    i64 l = r - min(1e7, max(r * 0.1, 1e4));
    if (l < 1) l = 1;
    while (1) {
        i64 x = Rand() % (r - l + 1) + l;
        if (is_prime(x)) return x;
    }
    return 0;
}

set<i64> ns;
void gen1(i64 n) {
    i64 n0 = n;
    do {
        n = n0;
        for (i64 p: p1) {
            for (; (Rand() & 1) && n <= MAX_N / p; n *= p);
        }
        if (n < MAX_N / 41) {
            i64 p;
            do {
                p = get_big_prime(MAX_N / n);
            } while (p % 4 != 1);
            n *= p;
        }
    } while (ns.count(n));
    ns.insert(n);
    i64 k = MAX_N / n, N, M;
    do {
        N = n * (Rand() % k + 1);
        M = n * (Rand() % k + 1);
    } while (gcd(N, M) != n);
    printf("%lld %lld\n", N, M);
}
void gen2(i64 n) {
    i64 n0 = n;
    do {
        n = n0;
        for (i64 p: p3) {
            for (; (Rand() & 1) && n <= MAX_N / p; n *= p);
        }
        if (n < MAX_N / 20) {
            i64 p = get_big_prime(MAX_N / n);
            n *= p;
        }
    } while (ns.count(n));
    ns.insert(n);
    i64 k = MAX_N / n, N, M;
    do {
        N = n * (Rand() % k + 1);
        M = n * (Rand() % k + 1);
    } while (gcd(N, M) != n);
    printf("%lld %lld\n", N, M);
}
void gen3() {
    static int ca;
    i64 k = ca % 3 + 1, n, N, M;
    ca ++;
    do {
        n = get_big_prime(MAX_N / k);
    } while (ns.count(n));
    ns.insert(n);
    do {
        N = n * (Rand() % k + 1); 
        M = n * (Rand() % k + 1); 
    } while (gcd(N, M) != n);
    printf("%lld %lld\n", N, M);
}
void gen4() {
    i64 k = 1, n, N, M;
    N = sqrt(MAX_N);
    do {
        n = get_big_prime(N) * get_big_prime(N);
    } while (ns.count(n));
    ns.insert(n);
    k = MAX_N / n;
    do {
        N = n * (Rand() % k + 1); 
        M = n * (Rand() % k + 1); 
    } while (gcd(N, M) != n);
    printf("%lld %lld\n", N, M);
}

int main() {
    freopen("1.in", "w", stdout);

    T = 10000;
    MAX_N = 1e18;
    printf("%d\n", T);

    init();
    gen1(1), gen1(1);
    gen1(2), gen1(2);
    gen2(1), gen2(1);
    gen3(), gen3();
    gen4(), gen4();

    MAX_N = 1e9;
    T -= 10;
    for (int tid = 1; tid <= T; tid ++) {
        if (tid <= T * 0.2) gen1(1);
        else if (tid <= T * 0.4) gen1(2);
        else if (tid <= T * 0.6) gen2(1);
        else if (tid <= T * 0.8) gen3();
        else gen4();
        fflush(stdout);
    }
    return 0;
}