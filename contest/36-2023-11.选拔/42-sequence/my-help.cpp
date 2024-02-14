#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;

int M, op[MAX_N][2];
i64 S;

i64 check(i64 n) {
    i64 t = 0;
    for (int i = 1; i <= M; i ++) {
        if (op[i][0] == 1) {
            t = min(t + op[i][1], n);
        } else {
            t = max(t - op[i][1], 0ll);
        }
    }
    return t;
}

int main() {
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d", &op[i][0], &op[i][1]);
    }
    scanf("%lld", &S);

    i64 l = S, r = M * 1e9 + 2333;
    while (l < r) {
        i64 mid = l + r >> 1;
        i64 res = check(mid);
        if (res < S) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    if (l > M * 1e9) l = -1;
    printf("%lld\n", l);

    l = S, r = M * 1e9 + 2333;
    while (l < r) {
        i64 mid = l + r + 1 >> 1;
        i64 res = check(mid);
        if (res <= S) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    if (l > M * 1e9) l = 1e18;
    printf("%lld\n", l);
    return 0;
}