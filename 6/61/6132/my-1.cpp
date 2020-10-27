#include <bits/stdc++.h>

using namespace std;

const int INF32 = 1e9;
const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};

int N, M, ans;
char a[55][55];
int dis[55][55];

void bfs(int x, int y) {
    deque<int> q;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            dis[i][j] = INF32;
        }
    }
    dis[x][y] = 1;
    q.push_back(x << 8 | y);
    int res = 0;
    while (!q.empty()) {
        x = q.front() >> 8;
        y = q.front() & 255;
        q.pop_front();
        for (int k = 0; k < 4; k ++) {
            int nx = x + dx[k];
            int ny = y + dy[k];
            if (1 <= nx && nx <= N && 1 <= ny && ny <= M) {
                int v = a[nx][ny] != a[x][y];
                if (dis[nx][ny] > dis[x][y] + v) {
                    dis[nx][ny] = dis[x][y] + v;
                    if (a[nx][ny] == '1') {
                        res = max(res, dis[nx][ny]);
                        if (res > ans) {
                            return;
                        }
                    }
                    if (v) {
                        q.push_back(nx << 8 | ny);
                    } else {
                        q.push_front(nx << 8 | ny);
                    }
                }
            }
        }
    }
    ans = min(ans, res);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= M; j ++) {
            ans += a[i][j] == '1';
        }
    }
    if (ans == 0) {
        printf("0\n");
        return 0;
    }
    ans = INF32;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            bfs(i, j);
        }
    }
    printf("%d\n", ans);
    return 0;
}