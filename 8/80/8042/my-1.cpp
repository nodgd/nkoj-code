#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int P = 998244353;

i64 sgcd1(i64 n, i64 a, i64 b, i64 c) {
    i64 res = 0;
    if (a >= c || b >= c) {
        res += (a / c) * (n * (n + 1) >> 1) % P;
        res += (b / c) * (n + 1) % P;
        res += sgcd1(n, a % c, b % c, c);
    } else if (a * n + b >= c) {
        i64 m = (a * n + b) / c - 1;
        res += (n + 1) * (m + 1) % P;
        res += P - sgcd1(m, c, c + a - b - 1, a);
    }
    return res % P;
}
i64 sgcd2(i64 n, i64 a, i64 b, i64 c) {
    i64 res = 0;

    return res % P;
}
    
i64 sgcd3(i64 n, i64 a, i64 b, i64 c) {
    i64 res = 0;
    return res % P;
}

int main() {
    int T, n, a, b, c;
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d%d%d", &n, &a, &b, &c);
        int s1 = sgcd1(n, a, b, c);
        int s2 = sgcd2(n, a, b, c);
        int s3 = sgcd3(n, a, b, c);
        printf("%d %d %d\n", s1, s2, s3);
    }
    return 0;
}