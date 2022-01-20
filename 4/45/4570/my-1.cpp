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

const int MAX_N = 10000 + 5;
const int MAX_V = 30000 + 15;
const int MAX_E = 30000000 + 5;
const int INF32 = 1e9;

int N, M;
int trb[MAX_N], trs[MAX_N], dfn[MAX_N][2], dfn_;
void dfs_init(int u) {
    dfn[u][0] = ++ dfn_;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_init(v);
    }
    dfn[u][1] = dfn_;
}

struct Point {
    int x[2];
} po[MAX_N];
int D;
inline bool cmp_by_d(const Point &a, const Point &b) {
    return a.x[D] < b.x[D] || a.x[D] == b.x[D] && a.x[D ^ 1] < b.x[D ^ 1];
}
inline bool check(const Point &a, const Point &b) {
    return a.x[0] <= b.x[0] && a.x[1] <= b.x[1];
}
struct Node {
    Point po, ld, ru;
} node[MAX_N];

inline void umin(int &a, int b) {
    a = a > b ? b : a;
}
inline void umax(int &a, int b) {
    a = a < b ? b : a;
}
void update_range(Node &a, Node &b) {
    umin(a.ld.x[0], b.ld.x[0]);
    umin(a.ld.x[1], b.ld.x[1]);
    umax(a.ru.x[0], b.ru.x[0]);
    umax(a.ru.x[1], b.ru.x[1]);
}
void add_edge(int x, int y, int c);
int kdtree_build(int l, int r, int d) {
    int i = l + r >> 1, j;
    D = d, nth_element(po + l, po + i, po + 1 + r, cmp_by_d);
    node[i].po = node[i].ld = node[i].ru = po[i];
    if (l < i) {
        j = kdtree_build(l, i - 1, d ^ 1);
        add_edge(j * 2, i * 2, INF32);
        update_range(node[i], node[j]);
    }
    if (i < r) {
        j = kdtree_build(i + 1, r, d ^ 1);
        add_edge(j * 2, i * 2, INF32);
        update_range(node[i], node[j]);
    }
    return i;
}
void kdtree_add_edge(int l, int r, Point &ld, Point &ru, int u) {
    int i = l + r >> 1;
    if (!check(ld, node[i].ru) || !check(node[i].ld, ru)) return;
    if (check(ld, node[i].ld) && check(node[i].ru, ru)) return add_edge(i * 2, u, INF32);
    if (check(ld, node[i].po) && check(node[i].po, ru)) add_edge(i * 2 - 1, u, 1);
    if (l < i) kdtree_add_edge(l, i - 1, ld, ru, u);
    if (i < r) kdtree_add_edge(i + 1, r, ld, ru, u);
}

int V, E, S, T, Flow;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int a, int b, int c) {
    e[E].y = b, e[E].c = c, e[E].next = elast[a], elast[a] = E ++;
    e[E].y = a, e[E].c = 0, e[E].next = elast[b], elast[b] = E ++;
}
void bfs_init() {
    for (int i = 1; i <= V; i ++) dis[i] = V;
    static int q[MAX_V], qh, qt;
    q[qh = 0] = T, qt = 1, dis[T] = 0;
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].y] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q[qt ++] = v;
            }
        }
    }
    for (int i = 1; i <= V; i ++) gap[dis[i]] ++;
    for (int i = 1; i <= V; i ++) ecur[i] = elast[i];
}
int isap(int u, int flow) {
    if (u == T) return flow;
    int flow_now = 0;
    for (int &j = ecur[u], v; j; j = e[j].next) {
        if (e[j].c && dis[v = e[j].y] == dis[u] - 1) {
            int f = isap(v, min(e[j].c, flow - flow_now));
            e[j].c -= f, e[j ^ 1].c += f, flow_now += f;
            if (flow == flow_now || dis[S] > V) return flow_now;
        }
    }
    if (!-- gap[dis[u]]) dis[S] = V;
    ++ gap[++ dis[u]], ecur[u] = elast[u];
    return flow_now;
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 2, fa; i <= N; i ++) {
        trb[i] = trs[fa = read_int()], trs[fa] = i;
    }
    dfs_init(1);
    for (int i = 1; i <= N; i ++) {
        po[i].x[0] = dfn[i][0], po[i].x[1] = read_int();
    }
    S = N * 2 + M + 1, T = S + 1, V = T, E = 2;
    kdtree_build(1, N, 0);
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i * 2 - 1, 1);
        add_edge(i * 2 - 1, i * 2, 1);
    }
    for (int i = 1; i <= M; i ++) {
        Point ld, ru;
        ld.x[1] = read_int(), ru.x[1] = read_int();
        int d = read_int(), t = read_int();
        ld.x[0] = dfn[d][0], ru.x[0] = dfn[d][1];
        add_edge(N * 2 + i, T, t);
        kdtree_add_edge(1, N, ld, ru, N * 2 + i);
    }
    for (bfs_init(); dis[S] < V; Flow += isap(S, INF32));
    printf("%d\n", Flow);
    return 0;
}