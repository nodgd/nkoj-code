#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef unsigned long long u64;
typedef __int128_t i128;
typedef __uint128_t u128;


inline u64 multi_mod(u64 a, u64 b, u64 p) {
    return (u128)a * b % p;
}

inline u64 power_mod(u64 a, u64 b, u64 p) {
    u64 c = 1;
    while (b) {
        if (b & 1) {
            c = multi_mod(c, a, p);
        }
        a = multi_mod(a, a, p);
        b >>= 1;
    }
    return c;
}

bool miller_rabin(u64 p) {
    static const vector<u64> mr_base = {2, 3, 5, 7, 11};
    if (p <= 6) {
        return p == 2 || p == 3 || p == 5;
    }
    int pb = __builtin_ctzll(p - 1);
    u64 pa = p - 1 >> pb;
    for (auto b: mr_base) {
        if (b >= p) {
            return true;
        }
        u64 t = power_mod(b, pa, p);
        for (int i = 1; i <= pb && t != 1; i ++) {
            u64 nt = multi_mod(t, t, p);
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

int main() {



    
}