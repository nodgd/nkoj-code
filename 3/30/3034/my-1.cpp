#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;
const int inv6 = (P + 1) / 6;

int solve_one(int n) {
    int res = 0;
    for (int i = 1, ii; i <= n; i = ii + 1) {
        ii = n / (n / i);
        res = (res + ((i + ii) * (ii - i + 1ll) >> 1) % P * (n / i)) % P;
    }
    res = (1ll * n * n - res + P) % P;
    return res;
}
int solve_two(int n, int m) {
    swap(n, n < m ? n : m);
    int res = 0;
    for (int i = 1, ii; i <= n; i = ii + 1) {
        ii = min(n / (n / i), m / (m / i));
        int t = (ii * (ii + 1ll) % P * (ii << 1 | 1) - (i - 1ll) * i % P * ((i << 1) - 1)) % P * inv6 % P + P;
        res = (res + 1ll * t * (n / i) % P * (m / i)) % P;
        t = (1ll * (n / i) * m + 1ll * (m / i) * n) % P;
        res = (res - ((i + ii) * (ii - i + 1ll) >> 1) % P * t) % P;
    }
    res = (res + P + 1ll * n * n % P * m) % P;
    return res;
}

int main() {
    int N, M;
    scanf("%d%d", &N, &M);
    int s1 = solve_one(N);
    int s2 = solve_one(M);
    int s3 = solve_two(N, M);
    int ans = (1ll * s1 * s2 - s3 + P) % P;
    printf("%d\n", ans);
    return 0;
}