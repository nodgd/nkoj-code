#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;

int main() {
    int n, m, ans = 0;
    scanf("%d%d", &n, &m);
    if (n > m) swap(n, m);
    int t = (n * (n + 1ll) >> 1) % P; 
    ans = (ans + 1ll * t * t) % P;
    ans = (ans + (n + 1ll) * (m + 1ll) % P * t) % P;
    t = n * (n + 1ll) * (n << 1 | 1) / 6 % P;
    ans = (ans - (n + m + 2ll) * t % P + P) % P;
    printf("%d\n", ans);
    return 0;
}