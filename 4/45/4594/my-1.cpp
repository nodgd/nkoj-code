#include <bits/stdc++.h>

using namespace std;

const int INF32 = 1e9;
const int dx[] = {0, 0, -1, 1}, dy[] = {1, -1, 0, 0};

int N, M, D, ans;
int val[9], sval[1 << 9 | 5];
char mp[12][12];
int lset[12][12];
int f[12][12][1 << 9 | 5];

void bfs(int x0, int y0) {
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            for (int S = 0; S < 1 << D; S ++) {
                f[x][y][S] = INF32;
            }
        }
    }
    f[x0][y0][0] = 0;
    queue<int> q;
    q.push(x0 << 14 | y0 << 10 | 0);
    while (q.size()) {
        int tmp = q.front();
        q.pop();
        int x = tmp >> 14 & 15;
        int y = tmp >> 10 & 15;
        int S = tmp & 511;
        for (int d = 0; d < 4; d ++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (mp[nx][ny] == '0') {
                int T = S ^ (d < 2 ? 0 : d == 2 ? lset[x][y] : lset[x + 1][y]);
                if (f[nx][ny][T] > f[x][y][S] + 1) {
                    f[nx][ny][T] = f[x][y][S] + 1;
                    q.push(nx << 14 | ny << 10 | T);
                }
            }
        }
    }
    for (int S = 0; S < 1 << D; S ++) {
        ans = max(ans, sval[S] - f[x0][y0][S]);
    }
}

int main() {
    scanf("%d%d%d", &N, &M, &D);
    for (int i = 0; i < D; i ++) {
        scanf("%d", &val[i]);
        sval[1 << i] = val[i];
    }
    for (int S = 1; S < 1 << D; S ++) {
        sval[S] = sval[S & S - 1] + sval[S & -S];
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%s", mp[i] + 1);
        for (int j = 1; j <= M; j ++) {
            lset[i][j] = lset[i][j - 1];
            if ('1' <= mp[i][j] && mp[i][j] <= '9') {
                int k = mp[i][j] - '1';
                mp[i][j] = '#';
                lset[i][j] |= 1 << k;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (mp[i][j] == '0') {
                bfs(i, j);
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}