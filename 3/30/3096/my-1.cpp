#include <stdio.h>

int main() {
    long long n, x, a = 0, b[64] = {};
    scanf("%lld", &n);
    while (n --) {
        scanf("%lld", &x);
        a ^= x;
        for (int i = 0; i < 60; i ++) {
            b[i] ^= x >> i & 1 ? x : 0;
        }
    }
    for (n = 0; b[n] == 0 || b[n] == a; n ++);
    a ^= x = b[n];
    if (a > x) x ^= a, a ^= x, x ^= a;
    printf("%lld %lld\n", a, x);
    return 0;
}