#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 14 | 5;

int N, M;
char m[MAX_N];
int vis[MAX_N], vis_;

void mark_en(int x, int y) {
    vis[x * M + y] = -vis_;
    for (int nx = x; nx >= 0 && m[nx * M + y] == 'O'; nx --) vis[nx * M + y] = -vis_;
    for (int nx = x; nx <  N && m[nx * M + y] == 'O'; nx ++) vis[nx * M + y] = -vis_;
    for (int ny = y; ny >= 0 && m[x * M + ny] == 'O'; ny --) vis[x * M + ny] = -vis_;
    for (int ny = y; ny <  M && m[x * M + ny] == 'O'; ny ++) vis[x * M + ny] = -vis_;
    for (int nx = x, ny = y; nx >= 0 && ny >= 0 && m[nx * M + ny] == 'O'; nx --, ny --) vis[nx * M + ny] = -vis_;
    for (int nx = x, ny = y; nx >= 0 && ny <  M && m[nx * M + ny] == 'O'; nx --, ny ++) vis[nx * M + ny] = -vis_;
    for (int nx = x, ny = y; nx <  N && ny >= 0 && m[nx * M + ny] == 'O'; nx ++, ny --) vis[nx * M + ny] = -vis_;
    for (int nx = x, ny = y; nx <  N && ny <  M && m[nx * M + ny] == 'O'; nx ++, ny ++) vis[nx * M + ny] = -vis_;
}

int bfs(int en, int st) {
    vis_ ++;
    mark_en(en / M, en % M);
    if (vis[st] == -vis_) {
        return 0;
    }
    queue<int> q;
    q.push(st | 0 << 16);
    vis[st] = vis_;
    static int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    while (q.size()) {
        int u = q.front() & 0xffff;
        int ud = q.front() >> 16;
        int ux = u / M, uy = u % M;
        q.pop();
        for (int k = 0; k < 4; k ++) {
            int vx = ux + dx[k], vy = uy + dy[k];
            if (0 <= vx && vx < N && 0 <= vy && vy < M) {
                int v = vx * M + vy;
                if (m[v] == 'O') {
                    if (vis[v] == -vis_) {
                        return ud + 1;
                    } else if (vis[v] != vis_) {
                        q.push(v | ud + 1 << 16);
                        vis[v] = vis_;
                    }
                }
            }
        }
    }
    return -1;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        scanf("%s", m + i * M);
    }
    while (true) {
        int x1, y1, x2, y2;
        scanf("%d%d%d%d", &x1, &y1, &x2, &y2);
        if (!x1 && !y1 && !x2 && !y2) {
            break;
        }
        int ans = bfs((x1 - 1) * M + y1 - 1, (x2 - 1) * M + y2 - 1);
        if (ans == -1) {
            printf("Poor Harry\n");
        } else {
            printf("%d\n", ans);
        }
    }
    return 0;
}