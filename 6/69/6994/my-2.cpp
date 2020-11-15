#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 40 + 5;
const int MAX_F = 3e7;

int N, a[MAX_N], vis[MAX_N];
int bn[MAX_N], bm[MAX_N][MAX_N], bl[MAX_N][MAX_N], bi[MAX_N][MAX_N];
int bt[MAX_N][MAX_N];
int f_[MAX_F], *fh = f_, *f[MAX_N];
i64 g_[MAX_F], *gh = g_, *g[MAX_N];

inline void update(int &a, i64 &b, int a_, i64 b_) {
    if (a > a_) {
        a = a_, b = b_;
    } else if (a == a_) {
        b += b_;
    }
}
int dt, ai, *bt0, *bt1, *bm0, *bl0, *bi1, *f0, *f1;
i64 *g0, *g1;
void dfs_dp(int j, int s, int t, int df) {
    if (j == 0) {
        update(f1[t], g1[t], f0[s], g0[s]);
        update(f1[t + dt], g1[t + dt], f0[s] + df, g0[s]);
        // printf("s=%d, t=%d, t+dt=%d, df=%d, [s]=%d,%lld, [t]=%d,%lld, [t+dt]=%d,%lld\n", 
        //     s, t, t + dt, df,
        //     f0[s], g0[s], f1[t], g1[t], f1[t + dt], g1[t + dt]);
        // fflush(stdout);
        return;
    }
    int l = bl0[j], j_ = bi1[l];
    for (int k = 0; k < bm0[j]; k ++) {
        dfs_dp(j - 1, s + k * bt0[j - 1], t + k * bt1[j_ - 1], df + (l > ai ? k : 0));
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        vis[a[i]] = 1;
        bt[i][0] = 1;
        for (int j = 1, k, &n = bn[i]; j <= N; j = k) {
            for (; j <= N && !vis[j]; j ++);
            if (j > N) break;
            n ++;
            bl[i][n] = j;
            for (k = j; k <= N && vis[k]; k ++) {
                bi[i][k] = n;
            }
            bm[i][n] = k - j + 1;
            bt[i][n] = bt[i][n - 1] * (k - j + 1);
        }
        int n = bt[i][bn[i]];
        for (int s = 0; s < n; s ++) {
            fh[s] = 9999, gh[s] = 0;
        }
        f[i] = fh, fh += n;
        g[i] = gh, gh += n;
    }
    fprintf(stderr, "%d\n", gh - g_);
    f[1][0] = 0, g[1][0] = 1;
    f[1][1] = 0, g[1][1] = 1;
    for (int i = 2; i <= N; i ++) {
        dt = bt[i][bi[i][a[i]] - 1];
        ai = a[i];
        bt0 = bt[i - 1];
        bt1 = bt[i];
        bm0 = bm[i - 1];
        bl0 = bl[i - 1];
        bi1 = bi[i];
        f0 = f[i - 1];
        f1 = f[i];
        g0 = g[i - 1];
        g1 = g[i];
        dfs_dp(bn[i - 1], 0, 0, 0);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d %lld\n", f[N][i], g[N][i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}