#include <cstdio>
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int exgcd(int a, int b, int &x, int &y) {
    if (!b) {
        x = 1, y = 0;
        return a;
    } else {
        int c = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return c;
    }
}

int main() {
    int T;
    for (scanf("%d", &T); T --; ) {
        int X, Y, P, Q, A, B, a, b, c, x, y;
        scanf("%d%d%d%d", &X, &Y, &P, &Q);
        A = P + Q, B = X + Y + X + Y;
        c = exgcd(A, B, x, y);
        a = A / c, b = B / c, y = -y;
        if (x < 0 || y < 0) x += b, y += a;

        // [1] x * A - y * b = c
        // [2] b * A - a * B = 0
        // [?] k * A - m * B = t - s
        // s \in [P, P + Q)
        // t \in [X, X + Y)
        long long ans = LONG_LONG_MAX;
        // Case 1: s = P
        i64 s = P, t = X - X % c + P % c, k;
        t += t < X ? c : 0;
        k = (t - P) / c * x % b;
        k += k < 0 ? b : 0;
        for (; t < X + Y; t += c) {
            ans = min(ans, k * A + P);
            k += x, k -= k >= b ? b : 0;
        }
        // Case 2: t = X
        s = P - P % c + X % c;
        s += s < P ? c : 0;
        k = (X - s) / c * x % b;
        k += k < 0 ? b : 0;
        for (; s < P + Q; s += c) {
            ans = min(ans, k * A + s);
            k -= x, k += k < 0 ? b : 0;
        }
        if (ans == LONG_LONG_MAX) ans = -1;
        printf("%lld\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
