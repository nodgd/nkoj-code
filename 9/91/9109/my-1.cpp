#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, x, y, a, b, c, d, ans = 0;
    a = b = 1e9, c = d = -1e9;
    for (scanf("%d", &N); N --; ) {
        scanf("%d%d", &x, &y);
        ans = max(ans, x + y - a);
        ans = max(ans, x - y - b);
        ans = max(ans, c - x - y);
        ans = max(ans, d - x + y);
        a = min(a, x + y);
        b = min(b, x - y);
        c = max(c, x + y);
        d = max(d, x - y);
    }
    printf("%d\n", ans);
    return 0;
}