#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 205;
const int INF32 = 1e9;

int T, N = 200;
int dis[MAX_N][MAX_N][4];

const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

struct Node {
    int x, y, k;
};

void init() {
    int n = 100, N = 200;
    for (int x = 0; x <= N; x ++) {
        for (int y = 0; y <= N; y ++) {
            for (int k = 0; k < 4; k ++) {
                dis[x][y][k] = INF32;
            }
        }
    }
    queue<Node> q;
    for (int k = 0; k < 4; k ++) {
        dis[n][n][k] = 0;
        q.push((Node){n, n, k});
    }
    while (q.size()) {
        auto a = q.front();
        q.pop();
        int t = dis[a.x][a.y][a.k] + 1;
        for (int k = 0; k < 4; k ++) {
            int x = a.x + dx[k], y = a.y + dy[k];
            if (x < 0 || x > N || y < 0 || y > N) {
                continue;
            }
            if (k != a.k && dis[x][y][k] > t) {
                dis[x][y][k] = t;
                q.push((Node){x, y, k});
            }
        }
        for (int k = 0; k < 4; k ++) {
            if (dis[a.x][a.y][k] > t) {
                dis[a.x][a.y][k] = t;
                q.push((Node){a.x, a.y, k});
            }
        }
    }
}

int main() {
    init();
    for (scanf("%d", &T); T --; ) {
        int x, y;
        scanf("%d%d", &x, &y);
        int res = INF32;
        x += 100, y += 100;
        for (int k = 0; k < 4; k ++) {
            res = min(res, dis[x][y][k]);
        }
        printf("%d\n", res);
    }
    return 0;
}