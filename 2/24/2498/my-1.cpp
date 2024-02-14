#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30 + 5;
const int MAX_V = 3600 + 5;
const int MAX_E = 14400 + 5;
const int dx[4] = {0, -1, 0, 1}, dy[4] = {1, 0, -1, 0};
const int INF32 = 1e9;

int N, M, Q;
int mp[MAX_N][MAX_N];
int id[MAX_N][MAX_N][4];
int V, E, E_, S, T;
int elast[MAX_V];
struct Edge {
    int y, z, next;
} e[MAX_E];

void add_edge(int x, int y, int z) {
    e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E ++;
}

int bfs(int sx, int sy, int tx, int ty) {
    static int dis[MAX_N][MAX_N];
    static int q[MAX_V], qh, qt;
    if (sx == tx && sy == ty) {
        return 0;
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            dis[x][y] = INF32;
        }
    }
    dis[sx][sy] = 0;
    q[0] = sx << 8 | sy;
    qh = 0, qt = 1;
    while (qh != qt) {
        int x = q[qh] >> 8, y = q[qh] & 0xff;
        qh ++;
        for (int k = 0; k < 4; k ++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (mp[nx][ny] && dis[nx][ny] > dis[x][y] + 1) {
                dis[nx][ny] = dis[x][y] + 1;
                q[qt ++] = nx << 8 | ny;
                if (nx == tx && ny == ty) {
                    return dis[tx][ty];
                }
            }
        }
    }
    return -1;
}

void init_graph() {
    E = 2;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            if (mp[x][y]) {
                for (int k = 0; k < 4; k ++) {
                    int nx = x + dx[k], ny = y + dy[k];
                    if (mp[nx][ny]) {
                        id[x][y][k] = ++ V;
                    }
                }
            }
        }
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            if (mp[x][y]) {
                for (int k = 0; k < 4; k ++) {
                    if (int u = id[x][y][k]) {
                        add_edge(u, id[x + dx[k]][y + dy[k]][k ^ 2], 1);
                        for (int kk = 0; kk < k; kk ++) {
                            if (int v = id[x][y][kk]) {
                                mp[x][y] = 0;
                                int d = bfs(x + dx[k], y + dy[k], x + dx[kk], y + dy[kk]);
                                if (d != -1) add_edge(u, v, d);
                                mp[x][y] = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    S = ++ V, T = ++ V, E_ = E;
}

void dijkstra() {
    static int dis[MAX_V];
    priority_queue<pair<int,int>> pq;
    for (int i = 1; i <= V; i ++) {
        dis[i] = INF32;
    }
    dis[S] = 0;
    pq.push(make_pair(0, S));
    while (pq.size()) {
        auto tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (dis[u] != -tmp.first) continue;
        if (u == T) break;
        for (int j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].y] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
    printf("%d\n", dis[T] < INF32 ? dis[T] : -1);
}

void solve_one() {
    int ex, ey, sx, sy, tx, ty;
    scanf("%d%d%d%d%d%d", &ex, &ey, &sx, &sy, &tx, &ty);
    if (!mp[ex][ey] || !mp[sx][sy] || !mp[tx][ty]) {
        printf("-1\n");
    } else if (sx == tx && sy == ty) {
        printf("0\n");
    } else {
        for (int k = 0; k < 4; k ++) {
            if (int u = id[sx][sy][k]) {
                mp[sx][sy] = 0;
                int d = bfs(ex, ey, sx + dx[k], sy + dy[k]);
                if (d != -1) add_edge(S, u, d);
                mp[sx][sy] = 1;
            }
        }
        for (int k = 0; k < 4; k ++) {
            if (int u = id[tx][ty][k]) {
                add_edge(u, T, 0);
            }
        }
        dijkstra();
    }
}

int main() {
    scanf("%d%d%d", &N, &M, &Q);
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            scanf("%d", &mp[x][y]);
        }
    }
    init_graph();
    for (; Q --; ) {
        solve_one();
        while (E > E_) {
            E -= 2;
            elast[e[E + 1].y] = e[E].next;
            elast[e[E].y] = e[E + 1].next;
        }
    }
    return 0;
}