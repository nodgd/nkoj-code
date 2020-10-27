#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

i64 get_s(i64 x) {
    i64 sx = 0;
    for (; x; x /= 10) {
        sx += x % 10;
    }
    return sx;
}

int main() {
    i64 K, x = 1, sx = 1;
    scanf("%lld", &K);
    for (int i = 1; i <= K; i ++) {
        printf("%lld\n", x);
        i64 y = x + 1e15, sy = sx + 1;
        for (i64 p = 1e14; p >= 1; p /= 10) {
            i64 z = x + p, sz = get_s(z);
            if (z * sy <= y * sz) {
                y = z, sy = sz;
            }
        }
        x = y, sx = sy;
    }
    return 0;
}