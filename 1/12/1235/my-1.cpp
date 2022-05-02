#include <bits/stdc++.h>

using namespace std;

int T, N;
int X, Y, dx[105], dy[105];
char vis[205][205];

bool check() {
    for (int x = 0; x <= X << 1; x ++) {
        for (int y = 0; y <= Y << 1; y ++) {
            vis[x][y] = 0;
        }
    }
    vis[X][Y] = 1;
    queue<int> q;
    q.push(X << 16 | Y);
    while (q.size()) {
        int x = q.front() >> 16;
        int y = q.front() & 255;
        q.pop();
        for (int i = 1; i <= N; i ++) {
            int nx = x + dx[i], ny = y + dy[i];
            if (0 <= nx && nx <= X << 1 && 0 <= ny && ny <= Y << 1 && !vis[nx][ny]) {
                vis[nx][ny] = 1;
                q.push(nx << 16 | ny);
            }
        }
        if (vis[X - 1][Y] && vis[X][Y - 1] && vis[X + 1][Y] && vis[X][Y + 1])  {
            return 1;
        }
    }
    return 0;
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        X = Y = 0;
        for (int i = 1; i <= N; i ++) {
            scanf("%d%d", &dx[i], &dy[i]);
            X = max(X, abs(dx[i]));
            Y = max(Y, abs(dy[i]));
        }
        printf(check() ? "TAK\n" : "NIE\n");
    }
    return 0;
}