#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    i64 T, n, x, y, t, m;
    for (scanf("%lld", &T); T --; ) {
        scanf("%lld%lld%lld", &n, &x, &y);
        for (m = 0; x != y; y -= t, m ++) {
            if (x == y) break;
            if (x > y) swap(x, y);
            t = n % y;
            if (!t) {
                m = -1;
                break;
            }
        }
        printf("%lld\n", m);
    }
    return 0;
}