#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

inline i64 multi_mod(register i64 a, register i64 b, register i64 p) {
    register i64 c = (long double) a * b / p + 0.5;
    c = a * b - c * p, c += c < 0 ? p : 0;
    return c;
}
inline i64 power_mod(register i64 a, register i64 b, register i64 p) {
    register i64 c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? multi_mod(c, a, p) : c;
        a = multi_mod(a, a, p);
    }
    return c;
}

int main() {
    i64 N, M, n, m;
    while (scanf("%lld", &N) == 1) {
        M = N << 1 | 1, n = 1;
        for (register i64 i = 2; i * i <= M; i += 1 + (i & 1)) {
            if (M % i == 0) {
                n *= i - 1, M /= i;
                for (; M % i == 0; M /= i, n *= i);
            }
        }
        m = n *= M == 1 ? 1 : M - 1;
        M = N << 1 | 1;
        for (register i64 i = 2; i * i <= n; i += 1 + (i & 1)) {
            if (n % i == 0) {
                for (; m % i == 0 && power_mod(2, m / i, M) == 1; m /= i);
                for (; n % i == 0; n /= i);
            }
        }
        if (n > 1 && power_mod(2, m / n, M) == 1) m /= n;
        printf("%lld\n", m);
    }
    return 0;
}