#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef unsigned long long u64;
typedef __int128_t i128;
typedef __uint128_t u128;

inline u64 rand64() {
#ifndef WIN32
    const int r = 3;
    const int o = 30;
#else
    const int r = 5;
    const int o = 14;
#endif
    u64 x = 0;
    for (int i = 0; i < r; i ++) {
        x = x << o ^ rand();
    }
    if ((u64)x < 0) {
        x = ~x;
    }
    return x;
}

inline u64 power_mod(u64 a, u64 b, u64 p) {
    u64 c = 1;
    while (b) {
        if (b & 1) {
            c = (u128)c * a % p;
        }
        a = (u128)a * a % p;
        b >>= 1;
    }
    return c;
}

inline u64 gcd(u64 a, u64 b) {
    u64 c;
    while (b) {
        c = a % b;
        a = b;
        b = c;
    }
    return a;
}

bool miller_rabin(u64 p) {
    static const u64 mr_base[] = {2, 3, 5, 7, 11};
    if (p <= 12) {
        return p == 2 || p == 3 || p == 5 || p == 7 || p == 11;
    }
    int pb = __builtin_ctzll(p - 1);
    u64 pa = p - 1 >> pb;
    for (int k = 0; k < 5; k ++) {
        u64 b = mr_base[k];
        // printf("miller: b=%llu\n", b);
        if (b >= p) {
            return true;
        }
        u64 t = power_mod(b, pa, p);
        for (int i = 1; i <= pb && t != 1; i ++) {
            u64 nt = (u128)t * t % p;
            if (nt == 1 && t != p - 1) {
                return false;
            }
            t = nt;
        }
        if (t != 1) {
            return false;
        }
    }
    return true;
}

void pollard_rho(u64 n, vector<u64> &res) {
    // printf("pollard_rho(%llu)\n", n);
    if (n == 1) {
        return;
    } if (miller_rabin(n)) {
        res.push_back(n);
        return;
    }
    i64 sn = sqrt(n);
    if (sn * sn == n) {
        vector<u64> tmp;
        pollard_rho(sn, tmp);
        for (auto p: tmp) {
            res.push_back(p);
            res.push_back(p);
        }
        return;
    }
    // printf("not prime..\n");
    #define f(x) (((u128)x * x + a) % n);
    u64 p = 1;
    while (p == 1) {
        // u64 a = rand64() % n;
        u64 a = 1;
        u64 x1 = rand64() % n;
        // u64 x2 = f(x1);
        // while (x1 != x2) {
        while (true) {
            u64 d = x1 > x2 ? x1 - x2 : x2 - x1;
            d = gcd(d, n);
            if (d != 1) {
                p = d;
                break;
            }
            x1 = f(x1);
            // x2 = f(x2);
            // x2 = f(x2);
        }
    }
    pollard_rho(p, res);
    pollard_rho(n / p, res);
}

int main() {
    srand(12345);
    int M;
    scanf("%d", &M);
    vector<u64> p;
    for (int i = 1, n = 0; i <= M; i ++) {
        u64 a;
        scanf("%llu", &a);
        pollard_rho(a, p);
        // for (int j = n; j < p.size(); j ++) {
        //     printf("%llu ", p[j]);
        // }
        // printf("\n");
        // n = p.size();
    }
    sort(p.begin(), p.end());
    int ans1 = 0, ans2 = 0;
    for (int i = 0, c = 0; i < p.size(); i ++) {
        c = i == 0 || p[i - 1] == p[i] ? c + 1 : 1;
        if (ans1 < c) {
            ans1 = c;
            ans2 = 1;
        } else if (ans1 == c) {
            ans2 ++;
        }
    }
    static int ans3[1000], ans3len;
    ans3[1] = 1;
    ans3len = 1;
    for (int i = 1; i <= ans2; i ++) {
        for (int j = 1; j <= ans3len + 1; j ++) {
            ans3[j] = ans3[j] * 2 + ans3[j - 1] / 10;
            ans3[j - 1] %= 10;
        }
        ans3len += ans3[ans3len + 1] != 0;
    }
    ans3[1] -= 1;
    printf("%d\n", ans1);
    for (int j = ans3len; j >= 1; j --) {
        printf("%d", ans3[j]);
    }
    printf("\n");
    return 0;
}