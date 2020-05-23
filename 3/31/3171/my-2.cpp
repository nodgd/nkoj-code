#include <bits/stdc++.h>

using namespace std;

int N, M, a[25][25];
int min_step[25][25];   //从起点到x,y，步数最少的一次的步数
int ans = 999999;

void dfs(int x, int y, int step) {
    if (x == N && y == M) {
        ans = min(ans, step);
        return;
    }
    if (step + N + M - x - y >= ans) return;
    if (step >= min_step[x][y]) return;
    min_step[x][y] = step;
    a[x][y] = 1;
    if (x < N && a[x + 1][y] == 0) dfs(x + 1, y, step + 1);
    if (x > 1 && a[x - 1][y] == 0) dfs(x - 1, y, step + 1);
    if (y > 1 && a[x][y - 1] == 0) dfs(x, y - 1, step + 1);
    if (y < M && a[x][y + 1] == 0) dfs(x, y + 1, step + 1);
    a[x][y] = 0;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            scanf("%d", &a[i][j]);
            min_step[i][j] = 99999;
        }
    }
    dfs(1, 1, 0);
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}