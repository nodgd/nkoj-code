#include <bits/stdc++.h>

using namespace std;

const int MAX_n = 50 + 5;
const int MAX_N = 2500 + 5;
const int P = 1000000007;

int n, a[MAX_n][MAX_n], b[MAX_n][MAX_n];
int N, c[MAX_N][MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

void solve() {
    N = n * n;
    // for (int i = 1; i <= n; i ++) {
    //     for (int i = 1; i <= n; i ++) {
    //         scanf("%d", &a[i][j]);
    //     }
    // }
    // for (int i = 1; i <= n; i ++) {
    //     for (int j = 1; j <= n; j ++) {
    //         scanf("%d", &b[i][j]);
    //     }
    // }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            int ij = (i - 1) * n + j;
            int ba = b[i][j] - a[i][j];
            c[ij][N + 1] = ba >= 0 ? ba : ba + P;
            for (int k = 1; k <= n; k ++) {
                c[ij][(i - 1) * n + k] = 1;
                c[ij][(k - 1) * n + j] = 1;
            }
        }
    }
    int cnt = 0;
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !c[k][i]; k ++);
        if (k > N) { cnt ++; continue; }
        if (k != i) swap(c[i], c[k]);
        int t = power_mod(c[i][i], P - 2);
        for (int j = N + 1; j >= 1; j --) {
            c[i][j] = 1ll * c[i][j] * t % P;
        }
        for (k = i + 1; k <= N; k ++) {
            int t = P - c[k][i];
            for (int j = N + 1; j >= i; j --) {
                c[k][j] = (c[k][j] + 1ll * t * c[i][j]) % P;
            }
        }
    }
    printf("n=%d, cnt=%d\n", n, cnt);
}

int main() {
    for (n = 2; n <= 50; n ++) {
        solve();
    }
    return 0;
}