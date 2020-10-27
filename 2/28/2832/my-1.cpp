#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const i64 INF32 = 1ll << 32;

i64 get_f(i64 d, i64 b) {
    if (d <= b) {
        return min(d <= 31 ? 1ll << d : INF32, INF32);
    }
    i64 f = 0, c = 1;
    for (i64 i = 0; i <= b && f < INF32; i ++) {
        f = min(f + c, INF32);
        c = min(c * (d - i) / (i + 1), INF32);
    }
    return f;
}
i64 get_b(i64 f, i64 d) {
    if (d <= 31 && 1ll << d <= f) {
        return INF32;
    }
    i64 ff = 0, c = 1;
    for (i64 b = 0; b <= d; b ++) {
        ff = min(ff + c, INF32);
        if (ff > f) {
            return b;
        }
        c = min(c * (d - b) / (b + 1), INF32);
    }
    return INF32;
}
i64 get_d(i64 f, i64 b) {
    if (b == 1) {
        return f;
    }
    i64 dl = 1, dr = ceil(sqrt(f) * 2);
    while (dl < dr) {
        i64 dm = dl + dr >> 1;
        i64 ff = get_f(dm, b);
        if (ff > f) {
            dr = dm;
        } else {
            dl = dm + 1;
        }
    }
    return dl;
}

int main() {
    i64 T, f, d, b, ff, dd, bb;
    scanf("%lld", &T);
    while (T --) {
        scanf("%lld%lld%lld", &f, &d, &b);
        ff = get_f(d, b);
        ff = ff >= INF32 ? -1 : ff - 1;
        dd = get_d(f, b);
        bb = get_b(f, d);
        printf("%lld %lld %lld\n", ff, dd, bb);
    }
    return 0;
}