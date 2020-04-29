#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;
const int MAX_H = 16 + 5;
const int P = 1000000000;

int N, H;
int g[MAX_H][2];
int f[MAX_H][MAX_N];

int main() {
    N = 3000;
    g[0][0] = g[0][1] = 0;
    for (H = -1; g[H + 1][0] <= N;) {
        H ++;
        g[H + 1][0] = 1 + g[H - 1][0] + g[H][0];
        g[H + 1][1] = g[H][1] << 1 | 1;
    }
    f[0][0] = 1;
    for (int h = 1; h <= H; h ++) {
        for (int n = g[h][0]; n <= g[h][1] && n <= 3000; n ++) {
            int n1_min = max(g[h - 2][0], n - 1 - g[h - 1][1]);
            int n1_max = min(n - 1 - g[h - 2][0], g[h - 1][1]);
            for (int n1 = n1_min; n1 <= n1_max; n1 ++) {
                int n2 = n - 1 - n1;
                f[h][n] = (f[h][n] + 
                    (h >= 2 ? 
                        1ll * f[h - 2][n1] * f[h - 1][n2] + 
                        1ll * f[h - 1][n1] * f[h - 2][n2]
                        : 0) +
                    1ll * f[h - 1][n1] * f[h - 1][n2]
                ) % P;
            }
        }
    }
    while (scanf("%d", &N) == 1 && N) {
        long long ans = 0;
        for (int h = 1; h <= H; h ++) {
            ans += f[h][N];
        }
        printf(N < 38 ? "%lld\n" : "%09lld\n", ans % P);
    }
    return 0;
}