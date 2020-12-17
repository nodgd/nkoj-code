#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

i64 T, W, P;

inline i64 multi_mod(register i64 a, register i64 b) {
    register i64 c = (long double) a * b / P + 0.5;
    c = a * b - c * P;
    return c >= 0 ? c : c + P;
}
inline i64 power_mod(register i64 a, register i64 b) {
    register i64 c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = multi_mod(c, a);
        a = multi_mod(a, a);
    }
    return c;
}
struct Complex {
    i64 r, i;
    Complex(i64 r_ = 0, i64 i_ = 0) : r(r_), i(i_) {}
    inline void operator *= (register const Complex &b) {
        register i64 rr = multi_mod(r, b.r) + multi_mod(multi_mod(i, b.i), W);
        register i64 ii = multi_mod(r, b.i) + multi_mod(i, b.r);
        r = rr < P ? rr : rr - P;
        i = ii < P ? ii : ii - P;
    }
};

Complex power_mod(Complex a, i64 b) {
    Complex c(1, 0);
    for (; b; b >>= 1) {
        if (b & 1) c *= a;
        a *= a;
    }
    return c;
}

i64 sqrt_mod(i64 x) {
    x %= P;
    if (P == 2 || x == 0) return x;
    if (power_mod(x, P - 1 >> 1) == P - 1) return -1;
    while (1) {
        i64 a = rand() % P;
        W = multi_mod(a, a) - x;
        W += W < 0 ? P : 0;
        if (power_mod(W, P - 1 >> 1) == P - 1) {
            a = power_mod(Complex(a, 1), P + 1 >> 1).r;
            return min(a, P - a);
        }
    }
    return -1;
}

int main() {
    srand(12345);
    scanf("%d", &T);
    while (T --) {
        i64 x;
        scanf("%lld%lld", &x, &P);
        x = sqrt_mod(x);
        printf(x >= 0 ? "%lld\n" : "No\n", x);
    }
    return 0;
}