#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 16 + 5;
const int MAX_2N = 1 << 16 | 5;
const int INF32 = 1e9;

int N, M, R, C;
int a[MAX_N][MAX_N];
int pc[MAX_2N], f[MAX_N][MAX_N], ans;

void dp(int s) {
    for (int i = 0; i < N; i ++) {
        int si = 0;
        for (int j = 0, t = 0; j < M; j ++) {
            if (s >> j & 1) {
                if (t) si += abs(a[i][j] - t);
                t = a[i][j];
            }
        }
        f[i][1] = si;
        for (int r = 2; r <= i + 1 && r <= R; r ++) {
            f[i][r] = INF32;
            for (int k = i - 1; k >= r - 2 && k >= 0; k --) {
                int t = 0;
                for (int j = 0; j < M; j ++) {
                    if (s >> j & 1) t += abs(a[i][j] - a[k][j]);
                }
                t += f[k][r - 1] + f[i][1];
                f[i][r] = min(f[i][r], t);
            }
        }
        if (R <= i + 1) ans = min(ans, f[i][R]);
    }
}
void dfs(int j, int s, int c) {
    if (j == M) return dp(s);
    if (c < C) dfs(j + 1, s | 1 << j, c + 1);
    if (c + M - j - 1 >= C) dfs(j + 1, s, c);
}
int main() {
    scanf("%d%d%d%d", &N, &M, &R, &C);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    ans = INF32;
    dfs(0, 0, 0);
    printf("%d\n", ans);
    return 0;
}