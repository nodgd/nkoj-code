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

const int MAX_N = 40 + 5;
const int MAX_V = 40 * 40 * 41 + 15;
const int MAX_E = 1000000 + 5;
const int INF32 = 999999999;

int P, Q, R, D, ans;
int v[MAX_N][MAX_N][MAX_N], vmin[MAX_N][MAX_N];
// #define id(x, y, z) (((z) * P + (x)) * Q + (y) + 1)
#define id(x, y, z) (((x) * Q + (y))* (R + 1) + (z) + 1)

int S, T, E;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c1, int c2 = 0) {
    e[E].y = b;
    e[E].c = c1;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = c2;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    gap[0] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].c && dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= T; i ++) {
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
            if (flow_now == flow || dis[S] == T) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = T;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    P = read_int();
    Q = read_int();
    R = read_int();
    D = read_int();
    S = P * Q * (R + 1) + 1;
    T = S + 1;
    E = 2;
    for (int x = 0; x < P; x ++) {
        for (int y = 0; y < Q; y ++) {
            vmin[x][y] = INF32;
        }
    }
    for (int z = 0; z < R; z ++) {
        for (int x = 0; x < P; x ++) {
            for (int y = 0; y < Q; y ++) {
                v[z][x][y] = read_int();
                vmin[x][y] = min(vmin[x][y], v[z][x][y]);
            }
        }
    }
    for (int x = 0; x < P; x ++) {
        for (int y = 0; y < Q; y ++) {
            ans += vmin[x][y];
        }
    }
    static int dx[] = {-1, 1, 0, 0};
    static int dy[] = {0, 0, -1, 1};
    for (int x = 0; x < P; x ++) {
        for (int y = 0; y < Q; y ++) {
            for (int z = 0; z < R; z ++) {
                if (z >= D) {
                    for (int d = 0; d < 4; d ++) {
                        int xx = x + dx[d];
                        int yy = y + dy[d];
                        if (0 <= xx && xx < P && 0 <= yy && yy < Q) {
                            add_edge(id(x, y, z), id(xx, yy, z - D), INF32);
                        }
                    }
                }
                int v2 = vmin[x][y];
                int v1 = v[z][x][y] - v2;
                add_edge(id(x, y, z), id(x, y, z + 1), v1, v2);
            }
        }
    }
    for (int x = 0; x < P; x ++) {
        for (int y = 0; y < Q; y ++) {
            add_edge(S, id(x, y, 0), INF32);
            add_edge(id(x, y, R), T, INF32);
        }
    }
    for (bfs(); dis[S] < T; ans += isap(S, INF32));
    printf("%d\n", ans);
    return 0;
}