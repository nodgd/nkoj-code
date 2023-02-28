#include <bits/stdc++.h>

using namespace std;

const int MAX_K = 500 + 5;
const int P = 998244353;

int N, K, a0, ans;
int a[MAX_K];
int c[MAX_K][MAX_K], f[MAX_K][MAX_K];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d%d", &N, &K, &a0);
    for (int i = 0; i < K; i ++) {
        scanf("%d", &a[i]);
        a[i] = (a0 - a[i] + N) % N;
    }
    sort(a, a + K), a[K] = N;
    for (int i = 0; i <= K; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= K; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    f[0][0] = 1;
    int inv_N = power_mod(N, P - 2);
    for (int i = 1; i < K; i ++) {
        int d = 1ll * (a[i + 1] - a[i]) * inv_N % P;
        for (int j = 0; j <= i; j ++) {
            for (int k = 0, pd = 1; k <= j; k ++) {
                if (j - k <= i - 1) {
                    f[i][j] = (f[i][j] + 1ll * f[i - 1][j - k] * c[j][k] % P * pd) % P;
                }
                pd = 1ll * pd * d % P;
            }
        }
    }
    for (int j = 0; j < K; j ++) {
        ans += f[K - 1][j];
        ans -= ans >= P ? P : 0;
    }
    printf("%lld\n", ans);
    return 0;
}