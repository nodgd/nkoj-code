#include <cstdio>
#include <cmath>
#include <algorithm>

using namespace std;

void solve(int n, long long p, int &x, int &y) {
    x = 0, y = 0;
    if (n == 0) return;
    int m = 1 << n - 1;
    int q = p / (1ll * m * m);
    long long r = p % (1ll * m * m);
    solve(n - 1, r, x, y);
    if (q == 0) swap(x, y);
    if (q == 1) y += m;
    if (q == 2) x += m, y += m;
    if (q == 3) swap(x, y), x = m + m - 1 - x, y = m - 1 - y;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T --) {
        int N, x1, y1, x2, y2;
        long long A, B, d;
        scanf("%d%lld%lld", &N, &A, &B);
        solve(N, A - 1, x1, y1);
        solve(N, B - 1, x2, y2);
        d = sqrt(1ll * (x1 - x2) * (x1 - x2) + 1ll * (y1 - y2) * (y1 - y2)) * 10 + 0.5;
        printf("%lld\n", d);
    }
    return 0;
}