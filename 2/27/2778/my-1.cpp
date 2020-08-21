#include <bits/stdc++.h>

using namespace std;

int n, m, g[1005][1005];
long long ans;

int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    scanf("%d%d", &n, &m);
    ans = (n + 1) * (m + 1);
    ans = ans * (ans - 1) * (ans - 2) / 6;
    ans -= (n + 1ll) * n * (n - 1) / 6 * (m + 1);
    ans -= (m + 1ll) * m * (m - 1) / 6 * (n + 1);
    for (int h = 1; h <= n; h ++) {
        g[h][1] = 1;
    }
    for (int w = 1; w <= m; w ++) {
        g[1][w] = 1;
    }
    for (int h = 2; h <= n; h ++) {
        for (int w = 2; w <= m; w ++) {
            g[h][w] = h == w ? h : h > w ? g[h - w][w] : g[h][w - h];
            ans -= (n - h + 1) * (m - w + 1) * (g[h][w] - 1) * 2;
        }
    }
    printf("%lld\n", ans);
    return 0;
}