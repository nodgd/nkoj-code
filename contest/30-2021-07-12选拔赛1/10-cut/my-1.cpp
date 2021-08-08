#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100 + 5;
const int MAX_E = 10000 + 5;
const i64 INF64 = 1e18;

int N, M, S, T;
struct Edge0 {
    int x, y, flag;
    i64 z;
} e0[MAX_E];
int E, elast[MAX_N], ecur[MAX_N];
int dis[MAX_N], gap[MAX_N], vis[MAX_N];
struct Edge {
    int y, next;
    i64 c;
} e[MAX_E];
i64 Flow, ans1, ans2;

void add_edge(int x, int y, i64 c) {
    e[E].y = y;
    e[E].c = c;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].c = 0;
    e[E].next = elast[y];
    elast[y] = E ++;
}
void bfs_init() {
    for (int i = 1; i <= N; i ++) dis[i] = N, gap[i] = 0;
    static int q[MAX_N], qh, qt;
    q[0] = T, qh = 0, qt = 1, dis[T] = 0;
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].y] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q[qt ++] = v;
            }
        }
    }
    for (int i = 1; i <= N; i ++) ecur[i] = elast[i], gap[dis[i]] ++;
}
i64 dfs_isap(int u, i64 flow) {
    if (u == T) return flow;
    i64 flow_now = 0;
    for (int &j = ecur[u], v; j; j = e[j].next) {
        if (e[j].c && dis[u] == dis[v = e[j].y] + 1) {
            i64 f = dfs_isap(v, min(e[j].c, flow - flow_now));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (dis[S] >= N || flow == flow_now) return flow_now;
        }
    }
    if (-- gap[dis[u]] == 0) dis[S] = N;
    ++ gap[++ dis[u]], ecur[u] = elast[u];
    return flow_now;
}
void dfs_vis(int u) {
    vis[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (e[j].c && !vis[v = e[j].y]) {
            dfs_vis(v);
        }
    }
}
void run_maxflow() {
    E = 2, Flow = 0;
    for (int i = 0; i <= N; i ++) elast[i] = 0;
    for (int i = 1; i <= M; i ++) add_edge(e0[i].x, e0[i].y, e0[i].z);
    for (bfs_init(); dis[S] <= N; Flow += dfs_isap(S, INF64));
}

int main() {
    scanf("%d%d%d%d", &N, &M, &S, &T);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%lld", &e0[i].x, &e0[i].y, &e0[i].z);
    }
    run_maxflow();
    ans1 = Flow, ans2 = INF64;
    dfs_vis(S);
    for (int j = 2; j < E; j += 2) {
        if (vis[e[j ^ 1].y] && !vis[e[j].y] && e[j].c == 0) {
            e0[j >> 1].flag = 1;
        }
    }
    for (int i = 1; i <= M; i ++) {
        if (!e0[i].flag) {
            ans2 = min(ans2, ans1 + e0[i].z);
        }
    }
    for (int i = 1; i <= M; i ++) {
        if (e0[i].flag && (e0[i].x != S || e0[i].y != T)) {
            i64 z = e0[i].z;
            e0[i].z = INF64;
            run_maxflow();
            e0[i].z = z;
            ans2 = min(ans2, Flow);
        }
    }
    printf("%lld\n%lld\n", ans1, ans2);
    return 0;
}