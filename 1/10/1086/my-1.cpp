#include <cstdio>
#include <queue>

using namespace std;

const int MAX_N = 500 + 5;

int N, M;
char a[MAX_N][MAX_N];

void bfs(int sx, int sy) {
    static int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    queue<pair<int, int>> que;
    que.push(make_pair(sx, sy));
    a[sx][sy] = '0';
    while (!que.empty()) {
        auto p = que.front();
        que.pop();
        for (int d = 0; d < 4; d ++) {
            auto q = make_pair(p.first + dx[d], p.second + dy[d]);
            if (q.first >= 1 && q.first <= N && q.second >= 1 && q.second <= M && a[q.first][q.second] != '0') {
                a[q.first][q.second] = '0';
                que.push(q);
            }
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] != '0') {
                ans ++;
                bfs(i, j);
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}