#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 41 + 5;

int T, N;
int mp[MAX_N][MAX_N];

void dfs(int x, int y) {
    mp[x][y] = 0;
    if (x > 1 && mp[x - 1][y]) dfs(x - 1, y);
    if (x < N && mp[x + 1][y]) dfs(x + 1, y);
    if (y > 1 && mp[x][y - 1]) dfs(x, y - 1);
    if (y < N && mp[x][y + 1]) dfs(x, y + 1);
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        N = N * 2 + 1;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                scanf("%d", &mp[i][j]);
            }
        }
        int ans = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (mp[i][j]) {
                    ans ++;
                    dfs(i, j);
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}