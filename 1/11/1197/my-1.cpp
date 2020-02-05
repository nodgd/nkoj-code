#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m, p, ans = 0;
    scanf("%d%d%d", &n, &m, &p);
    for (int y = 1; y < m; y ++) {
        int x1 = (n * y - 1) / m + 1;
        x1 += n * y - x1 * m >= 0;
        int x2 = p + (n - p) * y / m;
        x2 -= (x2 - p) * m - (n - p) * y >= 0;
        ans += max(x2 - x1 + 1, 0);
    }
    printf("%d\n", ans);
    return 0;
}