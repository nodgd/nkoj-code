#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;
typedef __uint128_t u128;
mt19937_64 Rand(10374);
const int B = 57;

inline u64 mul(u64 a, u64 b) {
    u128 bb = b, c = 0;
    for (int i = 0; i < B; i ++) {
        if (a >> i & 1) {
            c ^= bb << i;
        }
    }
    return c >> B ^ (u64)c;
}

int main() {
    while (1) {
        u64 x = Rand() & (1ull << B) - 1;
        u64 y1 = x, y2 = mul(x, x), d;
        for (d = 1; y1 != y2; d ++) {
            y1 = mul(y1, x);
            y2 = mul(y2, x);
            y2 = mul(y2, x);
            if (d > 1e7) break;
        }
        printf("x=%llu, d=%llu\n", x, d);
        // if (d > 1e7) break;
    }
    return 0;
}