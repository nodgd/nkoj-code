#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_D = 2000000 + 5;

i64 N, K;
int D;
struct Division {
    i64 bl, br, c, dl, dr;
    void init(i64 b) {
        bl = b, c = N / b, br = N / c;
        dl = N % br, dr = N % bl;
    }
} d[MAX_D];

i64 counting(i64 x) {
    i64 cnt = 0;
    for (int i = 1; i <= D; i ++) {
        if (d[i].dr <= x) {
            cnt += d[i].br - d[i].bl + 1;
        } else if (d[i].dl <= x) {
            cnt += (x - d[i].dl) / d[i].c + 1;
        }
    }
    return cnt;
}

int main() {
    scanf("%lld%lld", &N, &K);
    for (i64 i = 1; i <= N; i = N / (N / i) + 1) {
        d[++ D].init(i);
    }
    i64 l = 0, r = N - 1 >> 1;
    while (l < r) {
        i64 mid = l + r >> 1;
        if (counting(mid) < K) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    K -= counting(l - 1);
    for (int i = 1; i <= D; i ++) {
        if (d[i].dl <= l && l <= d[i].dr && (l - d[i].dl) % d[i].c == 0) {
            if (-- K == 0) {
                printf("%lld mod %lld = %lld\n", N, (N - l) / d[i].c, l);
                break;
            }
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}