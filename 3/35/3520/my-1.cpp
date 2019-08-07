#include <cstdio>
#include <cmath>

using namespace std;

void solve(long long n, long long p, long long &x, long long &y) {
    if (n == 0) return (void)(x = 0, y = 0);
    long long m = 1ll << n - 1;
    long long q = p / (m * m), r = p % (m * m);
    if (q == 0) solve(n - 1, r, y, x);
    if (q == 1) solve(n - 1, r, x, y), y += m;
    if (q == 2) solve(n - 1, r, x, y), x += m, y += m;
    if (q == 3) solve(n - 1, r, y, x), x = m + m - 1 - x, y = m - 1 - y;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T --) {
        long long N, A, B, x1, y1, x2, y2, d;
        scanf("%lld%lld%lld", &N, &A, &B);
        solve(N, A - 1, x1, y1);
        solve(N, B - 1, x2, y2);
        d = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)) * 10 + 0.5;
        printf("%lld\n", d);
    }
    return 0;
}