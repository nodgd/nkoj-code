#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 40 + 5;
const int MAX_S = 7000000 + 5;

int N, a[MAX_N], vis[MAX_N];
int bn[MAX_N], bm[MAX_N][MAX_N], bl[MAX_N][MAX_N];
int bt[MAX_N][MAX_N];
vector<int> f[MAX_N];
vector<i64> g[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        vis[a[i]] = 1;
        bt[i][0] = 1;
        // printf("i=%d\n", i);
        for (int j = 1, k, &n = bn[i]; j <= N; j = k) {
            for (; j <= N && !vis[j]; j ++);
            if (j > N) break;
            for (k = j; k <= N && vis[k]; k ++);
            n ++;
            bm[i][n] = k - j + 1;
            bt[i][n] = bt[i][n - 1] * (k - j + 1);
            bl[i][n] = j;
            // printf("(bm=%d, bt=%d, bl=%d)\n", bm[i][n], bt[i][n], bl[i][n]);
        }
        // printf("\n");
        f[i].resize(bt[i][bn[i]], 9999);
        g[i].resize(bt[i][bn[i]], 0);
    }
    f[1][0] = 0, g[1][0] = 1;
    f[1][1] = 0, g[1][1] = 1;
    auto update = [&] (int &a, i64 &b, int a_, i64 b_) {
        if (a > a_) {
            a = a_, b = b_;
        } else if (a == a_) {
            b += b_;
        }
    };
    for (int i = 2; i <= N; i ++) {
        int dt;
        for (int j_ = bn[i]; j_ >= 1; j_ --) {
            if (bl[i][j_] <= a[i]) {
                dt = bt[i][j_ - 1];
                break;
            }
        }
        // printf("i=%d, dt=%d\n", i, dt);
        for (int s = 0, S = bt[i - 1][bn[i - 1]]; s < S; s ++) {
            int t = 0, df = 0;
            for (int j = 1, j_ = 1; j <= bn[i - 1]; j ++) {
                int c = s / bt[i - 1][j - 1] % bm[i - 1][j];
                // printf("[%d]", c);
                df += a[i] < bl[i - 1][j] ? c : 0;
                for (; j_ < bn[i] && bl[i][j_ + 1] <= bl[i - 1][j]; j_ ++);
                t += c * bt[i][j_ - 1];
            }
            update(f[i][t], g[i][t], f[i - 1][s], g[i - 1][s]);
            update(f[i][t + dt], g[i][t + dt], f[i - 1][s] + df, g[i - 1][s]);
            // printf("s=%d, t=%d, t+dt=%d, df=%d, [s]=%d,%lld, [t]=%d,%lld, [t+dt]=%d,%lld\n", 
            //     s, t, t + dt, df,
            //     f[i - 1][s], g[i - 1][s], f[i][t], g[i][t], f[i][t + dt], g[i][t + dt]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d %lld\n", f[N][i], g[N][i]);
    }
    return 0;
}