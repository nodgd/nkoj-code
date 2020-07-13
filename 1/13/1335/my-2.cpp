#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

const i64 BA = 1e18;
const i128 BASE = (i128)(BA) * (i128)(BA);

struct BigInt {
    i128 x0, x1;
    inline BigInt operator + (register const BigInt &b) const {
        register BigInt c;
        c.x0 = x0 + b.x0;
        c.x1 = x1 + b.x1 +(c.x0 >= BASE);
        c.x0 -= c.x0 >= BASE ? BASE : 0;
        return c;
    }
    void print() {
        if (x1 >= BA) {
            printf("%lld%018lld%018lld%018lld\n", (i64)(x1 / BA), (i64)(x1 % BA), (i64)(x0 / BA), (i64)(x0 % BA));
        } else if (x1) {
            printf("%lld%018lld%018lld\n", (i64)(x1 % BA), (i64)(x0 / BA), (i64)(x0 % BA));
        } else if (x0 >= BA) {
            printf("%lld%018lld\n", (i64)(x0 / BA), (i64)(x0 % BA));
        } else {
            printf("%lld\n", (i64)(x0 % BA));
        }
    }
} f[5000005];

int N;
vector<int> n;

int main() {
    for (int x; scanf("%d", &x) == 1; x >>= 1, N = N < x ? x : N, n.push_back(x));
    f[0].x0 = 1;
    for (int i = 1; i <= N; i ++) {
        f[i] = f[i - 1] + f[i >> 1];
    }
    for (int x: n) {
        f[x].print();
    }
    return 0;
}