#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;

int get_fib(int n) {
    int a0 = 0, a1 = 1, c0 = 1, c1 = 1, t0, t1;
    for (; n; n >>= 1) {
        if (n & 1) {
            t0 = (1ll * c0 * a0 + 1ll * c1 * a1) % P;
            t1 = (1ll * c0 * a1 + 1ll * c1 * (a0 + a1)) % P;
            c0 = t0, c1 = t1;
        }
        t0 = (1ll * a0 * a0 + 1ll * a1 * a1) % P;
        t1 = (1ll * a0 * a1 + 1ll * a1 * (a0 + a1)) % P;
        a0 = t0, a1 = t1;
    }
    return c1;
}

int main() {
    int n, a, b;
    scanf("%d", &n);
    a = get_fib(n >> 1);
    b = get_fib(n + 1 >> 1);
    a = 1ll * a * b % P;
    printf("%d\n", a);
    return 0;
}