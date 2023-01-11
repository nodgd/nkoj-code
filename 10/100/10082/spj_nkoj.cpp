#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;

mt19937_64 Rand(10082);
FILE *fin, *fout;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef unsigned long long u64;
typedef __uint128_t u128;

u64 N;

u64 power_mod(u64 a, u64 b, u64 p) {
    u64 c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = (u128)c * a % p;
        a = (u128)a * a % p;
    }
    return c;
}
u64 gcd(u64 x, u64 y) {
    for (u64 t; y; t = x, x = y, y = t % x);
    return x;
}

bool miller_rabin(u64 n) {
    static vector<u64> base = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2 || n > 2 && (~n & 1)) return false;
    u64 n0 = __builtin_ctzll(n - 1), n1 = n - 1 >> n0;
    for (u64 b: base) {
        if (b >= n) break;
        u64 x = power_mod(b, n1, n), y;
        for (int i = 1; i <= n0 && x != 1; i ++, x = y) {
            y = (u128)x * x % n;
            if (y == 1 && x != n - 1) return false;
        }
        if (x != 1) return false;
    }
    return true;
}
void pollard_rho(u64 n, vector<u64> &d) {
    if (n == 1) return;
    if (miller_rabin(n)) {
        return d.push_back(n);
    }
    u64 t = sqrt(n);
    if (t * t == n) return pollard_rho(t, d), pollard_rho(t, d);
    u64 a = Rand() % (n - 1) + 1;
    auto go = [&] (u64 x) {
        return ((u128)x * x + a) % n;
    };
    u64 x = Rand() % (n - 1) + 1, y = go(x);
    for (; x != y; x = go(x), y = go(go(y))) {
        t = x > y ? x - y : y - x;
        t = gcd(n, t);
        if (t > 1) break;
    }
    pollard_rho(t, d), pollard_rho(n / t, d);
}


int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%llu", &N);
    u64 x, y;
    vector<u64> d;
    if (fscanf(fout, "%llu", &x) != 1) {
        judge_exit(0, "invalid output");
    }
    pollard_rho(x, d);
    sort(d.begin(), d.end());
    y = x;
    for (int i = 0; i < d.size(); i ++) {
        if (!i || d[i] != d[i - 1]) {
            y = y / d[i] * (d[i] - 1);
        }
    }
    if (x - y != N) judge_exit(0, "wrong answer");
    judge_exit(1, "ok");
    return 0;
}