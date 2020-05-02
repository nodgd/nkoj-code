#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n, m, s, ans;
    scanf("%lld%lld%lld", &n, &m, &s);
    swap(n, n < m ? n : m);
    if (s == 0) {
        ans = 0;
    } else if (s < n) {
        ans = -1;
    } else if (s < m) {
        ans = (s - 1) / n + 1;
    } else {
        ans = (s - 1) / m + 1;
    }
    printf("%lld\n", ans);
    return 0;
}