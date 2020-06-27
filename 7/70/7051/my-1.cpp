#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N, M, ans, a[MAX_N], b[MAX_N];
int f[MAX_N][MAX_N], g[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &b[i]);
    }
    for (int i = 1; i <= N; i ++) {
        int mf = 0;
        for (int j = 1; j <= M; j ++) {
            f[i][j] = f[i - 1][j];
            if (a[i] == b[j]) {
                f[i][j] = mf + 1;
            } else if (a[i] > b[j]) {
                mf = max(mf, f[i - 1][j]);
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        int mg = 0;
        for (int j = M; j >= 1; j --) {
            g[i][j] = g[i + 1][j];
            if (a[i] == b[j]) {
                g[i][j] = mg + 1;
            } else if (a[i] > b[j]) {
                mg = max(mg, g[i + 1][j]);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (a[i] == b[j]) {
                ans = max(ans, f[i][j] + g[i][j] - 1);
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}