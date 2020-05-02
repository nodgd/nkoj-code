#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n, m, s, ans;
    scanf("%lld%lld%lld", &n, &m, &s);
    s = n * m - s;
    ans = n + m;
    for (int a = 1; a <= n; a ++) {
        ans = min(ans, n - a + max(0ll, m - s / a));
    }
    printf("%lld\n", ans);
    return 0;
}