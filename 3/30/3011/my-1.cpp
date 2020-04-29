#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 50 + 5;
const int MAX_LOG = 10;
const int MAX_V = 200000 + 5;
const int MAX_E = 2000000 + 5;
const int INF32 = 999999999;

int N, M, R, ans;
int V, E, S, T;
int st[MAX_N][MAX_N][MAX_LOG][MAX_LOG][2], lg[MAX_N];
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];
#define id(x, y) ((x - 1) * M + (y - 1) + 3)

inline void add_edge(int x, int y, int c) {
    e[E].y = y;
    e[E].c = c;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].c = 0;
    e[E].next = elast[y];
    elast[y] = E ++;
}

void sparse_table_init() {
    for (int i = 2; i <= N || i <= M; i ++) {
        lg[i] = lg[i >> 1] + 1;
    }
    for (int i = 0; 1 << i <= N; i ++) {
        for (int j = 0; 1 << j <= M; j ++) {
            for (int x = N + 1 - (1 << i); x >= 1; x --) {
                for (int y = M + 1 - (1 << j); y >= 1; y --) {
                    if (i == 0 && j == 0) {
                        st[x][y][i][j][0] = id(x, y);
                        st[x][y][i][j][1] = id(x, y);
                    } else {
                        st[x][y][i][j][0] = ++ V;
                        if (i) {
                            add_edge(V, st[x][y][i - 1][j][0], INF32);
                            add_edge(V, st[x + (1 << i - 1)][y][i - 1][j][0], INF32);
                        } else {
                            add_edge(V, st[x][y][i][j - 1][0], INF32);
                            add_edge(V, st[x][y + (1 << j - 1)][i][j - 1][0], INF32);
                        }
                        st[x][y][i][j][1] = ++ V;
                        if (i) {
                            add_edge(st[x][y][i - 1][j][1], V, INF32);
                            add_edge(st[x + (1 << i - 1)][y][i - 1][j][1], V, INF32);
                        } else {
                            add_edge(st[x][y][i][j - 1][1], V, INF32);
                            add_edge(st[x][y + (1 << j - 1)][i][j - 1][1], V, INF32);
                        }
                    }
                }
            }
        }
    }
}

void bfs() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = V;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= V; i ++) {
        gap[dis[i]] ++;
    }
}

int isap(int u, int flow) {
    if (u == T) {
        return flow;
    }
    int flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = isap(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow || dis[S] == V) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = V;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    N = read_int();
    M = read_int();
    R = read_int();
    V = N * M + 2;
    E = 2;
    S = 1;
    T = 2;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = read_int();
            ans += x;
            add_edge(S, id(i, j), x);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = read_int();
            ans += x;
            add_edge(id(i, j), T, x);
        }
    }
    sparse_table_init();
    for (int k = 1; k <= R; k ++) {
        int r1 = read_int();
        int c1 = read_int();
        int r2 = read_int();
        int c2 = read_int();
        int ty = read_int() ^ 1;
        int x = read_int();
        int p = ++ V;
        ans += x;
        int i = lg[r2 - r1 + 1];
        int j = lg[c2 - c1 + 1];
        int p0 = st[r1][c1][i][j][ty];
        int p1 = st[r2 + 1 - (1 << i)][c1][i][j][ty];
        int p2 = st[r1][c2 + 1 - (1 << j)][i][j][ty];
        int p3 = st[r2 + 1 - (1 << i)][c2 + 1 - (1 << j)][i][j][ty];
        if (ty) {
            add_edge(p, T, x);
            add_edge(p0, p, INF32);
            add_edge(p1, p, INF32);
            add_edge(p2, p, INF32);
            add_edge(p3, p, INF32);
        } else {
            add_edge(S, p, x);
            add_edge(p, p0, INF32);
            add_edge(p, p1, INF32);
            add_edge(p, p2, INF32);
            add_edge(p, p3, INF32);
        }
    }
    for (bfs(); dis[S] < V; ans -= isap(S, INF32));
    printf("%d\n", ans);
    return 0;
}