#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 250 + 5;
const int INF32 = 1e9;

int N, M, K;
int c[MAX_N], p[MAX_N];
int mp[MAX_N][MAX_N], ans[MAX_N][MAX_N];

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &c[i]);
        p[i] = i;
    }
    sort(p + 1, p + 1 + N, [&] (int i, int j) { return c[i] < c[j]; });
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            mp[i][j] = INF32;
            ans[i][j] = INF32;
        }
        mp[i][i] = 0;
        ans[i][i] = c[i];
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        mp[x][y] = min(mp[x][y], z);
        mp[y][x] = min(mp[x][y], z);
    }
    for (int k = 1; k <= N; k ++) {
        int kk = p[k];
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                mp[i][j] = min(mp[i][j], mp[i][kk] + mp[kk][j]);
                ans[i][j] = min(ans[i][j], mp[i][j] + max(max(c[i], c[j]), c[kk]));
            }
        }
    }
    while (K --) {
        int x, y;
        scanf("%d%d", &x, &y);
        printf("%d\n", ans[x][y]);
    }
    return 0;
}