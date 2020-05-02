#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n, m, s, ans;
    scanf("%lld%lld%lld", &n, &m, &s);
    n = max(n, m);
    ans = (s - 1 + n) / n;
    printf("%lld\n", ans);
    return 0;
}