#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

int N;
i64 a[MAX_N], b[MAX_N];

i64 exgcd(i64 a, i64 b, i64 &x, i64 &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    } else {
        i64 d = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
}

i64 lcm(i64 a, i64 b) {
    i64 x, y, d;
    d = exgcd(a, b, x, y);
    if ((double)a / d * b > 1e18) {
        return 2e18;
    } else {
        return a / d * b;
    }
}

i64 multi_mod(i64 a, i64 b, i64 p) {
    i64 c = 0;
    int u=0;
    if (a < 0) {
        u ^= 1;
        a = -a;
    }
    if (b < 0) {
        u ^= 1;
        b = -b;
    }
    while (b) {
        if (b & 1) {
            c = (c + a) % p;
        }
        a = (a + a) % p;
        b >>= 1;
    }
    return u?-c:c;
}

i64 exCRT() {
    i64 x = b[1], lcm_a = a[1];
    for (int i = 2; i <= N; i ++) {
        i64 k, t, d, c = (b[i] - x % a[i] + a[i]) % a[i];
        d = exgcd(lcm_a, a[i], k, t);
        k = (k + a[i] / d) % (a[i] / d);
        if (c % d != 0) {
            return -1;
        }
        i64 bei = c / d;
        k = multi_mod(k, bei, a[i] / d);
        x = x + k * lcm_a;
        lcm_a = lcm(lcm_a, a[i]);
        if (lcm_a > 1e18) {
            break;
        }
    }
    return x;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld%lld", &a[i], &b[i]);
    }
    i64 ans = exCRT();    
    printf("%lld\n", ans);
    return 0;
}