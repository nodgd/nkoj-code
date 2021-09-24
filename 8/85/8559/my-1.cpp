#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;

i64 N, S, L, h[MAX_N], a[MAX_N];

bool check(i64 t) {
    i64 s = 0;
    for (int i = 1; i <= N; i ++) {
        i64 x = h[i] + t * a[i];
        if (h[i] + 1.0 * t * a[i] > 2e18) x = 2e18;
        if (x >= L) s += x;
        if (s >= S) return true;
    }
    return false;
}

int main() {
    scanf("%lld%lld%lld", &N, &S, &L);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &h[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    i64 l = 0, r = max(S, L);
    while (l < r) {
        i64 mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%lld\n", l);
    return 0;
}