#include <stdio.h>

int main() {
    typedef long long i64;
    typedef unsigned long long u64;
    typedef __int128_t i128;
    #define A 125000002
    #define B 93749997
    #define CD 906250007
    #define cD 343750004

    #define P 1000000007
    #define NT 500000003
    #define S 32768

    static int u[S], v[S];
    v[0] = 1;
    for (int i = 1; i < S; i ++) {
        v[i] = 1ll * v[i - 1] * 3 % P;
    }
    u[0] = 1;
    for (int i = 1, t = 1ll * v[S - 1] * 3 % P; i < S; i ++) {
        u[i] = 1ll * u[i - 1] * t % P;
    }

    int T, op;
    int ans = 0;
    u64 sd;
    scanf("%d%llu%d", &T, &sd, &op);

    #define ull_rand()      \
        sd ^= sd << 43;     \
        sd ^= sd >> 29;     \
        sd ^= sd << 34;
    #define solve()         \
        register int nn = n % NT;   \
        ans ^= ((u64)u[nn >> 15] * v[nn & 0x7fff] % P * (n % P * A % P + B) + (n & 1 ? cD : CD)) % P;

    if (op == 0) {
        while (T --) {
            ull_rand();
            register u64 n = sd % 0xffff + 1;
            solve();
        }
    } else if (op == 1) {
        while (T --) {
            ull_rand();
            register u64 n = sd % 0xffffffff + 1;
            solve();
        }
    } else {
        while (T --) {
            ull_rand();
            register u64 n = sd;
            solve();
        }
    }
    printf("%d\n", ans);
    return 0;
}