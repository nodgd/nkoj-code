#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int MAX_SEG = 1 << 14 | 5;
const int MAX_V = 30000 + 5;
const int MAX_E = 300000 + 5;
const int INF32 = 1e9;

int N, B;
struct BadGuy {
    int a, b, c;
} a[MAX_N];
int seg[MAX_SEG];

int V, E, S, T;
int elast[MAX_V];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

int Flow, Cost;
int dis[MAX_V], vis[MAX_V], vis_;

inline void add_edge(int x, int y, int cap, int cost) {
    e[E].y = y;
    e[E].cap = cap;
    e[E].cost = cost;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].cap = 0;
    e[E].cost = -cost;
    e[E].next = elast[y];
    elast[y] = E ++;
}

void segment_build(int i, int l, int r) {
    seg[i] = ++ V;
    if (l == r) {
        add_edge(seg[i], T, 1, 0);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        add_edge(seg[i], seg[i << 1], mid - l + 1, 0);
        add_edge(seg[i], seg[i << 1 | 1], r - mid, 0);
    }
}
void segment_add_edge(int i, int l, int r, int yl, int yr, int x) {
    if (yl <= l && r <= yr) {
        add_edge(x, seg[i], 1, 0);
        return;
    }
    int mid = l + r >> 1;
    if (yl <= mid) {
        segment_add_edge(i << 1, l, mid, yl, yr, x);
    }
    if (mid + 1 <= yr) {
        segment_add_edge(i << 1 | 1, mid + 1, r, yl, yr, x);
    }
}

void spfa() {
    static int q[MAX_V], qhead, qtail, inq[MAX_V];
    for (int i = 1; i <= V; i ++) {
        dis[i] = -INF32;
    }
    dis[T] = 0, inq[T] = 1;
    q[0] = T, qhead = 0, qtail = 1;
    while (qhead != qtail) {
        int u = q[qhead ++];
        qhead = qhead < V ? qhead : 0;
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].cap && dis[v] < dis[u] + e[j ^ 1].cost) {
                dis[v] = dis[u] + e[j ^ 1].cost;
                if (!inq[v]) {
                    inq[v] = 1;
                    q[qtail ++] = v;
                    qtail = qtail < V ? qtail : 0;
                }
            }
        }
    }
}
int dfs(int u, int flow) {
    if (u == T) {
        Flow += flow;
        Cost += flow * dis[S];
        return flow;
    }
    int flow_now = 0;
    vis[u] = vis_;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (vis[v] != vis_ && e[j].cap && dis[u] == dis[v] + e[j].cost) {
            int f = dfs(v, min(flow - flow_now, e[j].cap));
            flow_now += f;
            e[j].cap -= f;
            e[j ^ 1].cap += f;
            if (flow == flow_now) {
                break;
            }
        }
    }
    return flow_now;
}
bool add_dis() {
    int d = -INF32;
    for (int u = 1; u <= V; u ++) {
        if (vis[u] == vis_) {
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (vis[v] != vis_ && e[j].cap) {
                    d = max(d, dis[v] + e[j].cost - dis[u]);
                }
            }
        }
    }
    if (d == -INF32) return 0;
    for (int u = 1; u <= V; u ++) {
        if (vis[u] == vis_) {
            dis[u] += d;
        }
    }
    return 1;
}


int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i].a, &a[i].b, &a[i].c);
        B = max(B, -- a[i].b);
    }
    S = N + 1, V = T = N + 2, E = 2;
    segment_build(1, 1, B);
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1, a[i].c);
        if (a[i].a <= a[i].b) {
            segment_add_edge(1, 1, B, a[i].a, a[i].b, i);
        }
    }
    fprintf(stderr, "V=%d, E=%d\n", V, E);
    spfa();
    do do vis_ ++;
    while (dfs(S, INF32));
    while (add_dis());
    printf("%d\n", Cost);
    fprintf(stderr, "Flow=%d, clock=%d\n", Flow, clock());
    return 0;
}