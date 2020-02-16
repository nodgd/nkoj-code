#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef vector<i64> v64;
typedef unsigned long long u64;
typedef __uint128_t u128;

u64 power_mod(u64 a, u64 b, u64 p) {
    u64 c = 1;
    while (b) {
        if (b & 1) {
            c = (u128) c * a % p;
        }
        a = (u128) a * a % p;
        b >>= 1;
    }
    return c;
}

bool is_prime(u64 p) {
    static const u64 mr_base[5] = {2, 3, 5, 7, 11};
    if (p <= 6) {
        return p == 2 || p == 3 || p == 5;
    }
    int pb = __builtin_ctzll(p - 1);
    u64 pa = p - 1 >> pb;
    for (int k = 0; k < 5; k ++) {
        u64 b = mr_base[k];
        if (b >= p) {
            return true;
        }
        u64 t = power_mod(b, pa, p);
        for (int i = 1; i <= pb && t != 1; i ++) {
            u64 nt = (u128) t * t % p;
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

v64 solve(i64 a, i64 b) {
    if (a == 2) {
        if (is_prime(b - a)) {
            return v64({a, b});
        } else if (is_prime(b + 2)) {
            return v64({a, b + 2, b});
        } else if (is_prime(b - 2) && is_prime(b - 2 - a)) {
            return v64({a, b - 2, b});
        } else {
            return v64();
        }
    } else if (b == 2) {
        v64 tmp = solve(b, a);
        reverse(tmp.begin(), tmp.end());
        return tmp;
    } else {
        if (abs(a - b) == 2) {
            return v64({a, b});
        } else {
            v64 tmp1 = solve(a, 2);
            v64 tmp2 = solve(2, b);
            if (tmp1.empty() || tmp2.empty()) {
                return v64();
            }
            for (int i = 1; i < tmp2.size(); i ++) {
                tmp1.push_back(tmp2[i]);
            }
            return tmp1;
        }
    }
}

int main() {
    i64 a, b;
    scanf("%lld%lld", &a, &b);
    v64 ans = solve(a, b);
    if (ans.empty()) {
        printf("-1\n");
    } else {
        printf("%d\n", ans.size());
        for (i64 x: ans) {
            printf("%lld ", x);
        }
        printf("\n");
    }
    return 0;
}