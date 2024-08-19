#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int P = 998244353;

int c[MAX_N][MAX_N], f[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_comb(int n) {
    c[0][0] = 1;
    for (int i = 1; i <= n; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
}
int solve(int N, int M, int K) {
    for (int k = 0, m = M - K; k <= K; k ++, m ++) {
        f[k] = (N + k + 1ll - m) * power_mod(N + k + 1, m - 1) % P;
        for (int x = 1, pw = 1; x <= k; x ++) {
            int t = (k + 1ll - x) * pw % P;
            pw = pw * (k + 1ll) % P;
            t = 1ll * t * c[m][x] % P;
            t = 1ll * t * f[k - x] % P;
            f[k] -= t, f[k] += f[k] < 0 ? P : 0;
        }
    }
    return f[K];
}

int main() {
    int T, N, M, K;
    init_comb(1000);
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d%d", &N, &M, &K);
        int ans = solve(N, M, K) - solve(N, M, K - 1);
        ans += ans < 0 ? P : 0;
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}