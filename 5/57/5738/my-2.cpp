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
    bool operator < (const BadGuy &t) const {
        return c < t.c;
    }
} a[MAX_N];
int seg[MAX_SEG];

int V, E, S, T;
int elast[MAX_V];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

int Flow, Cost;
int dis[MAX_V], dd[MAX_V], pre[MAX_V];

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
    dis[S] = 0, inq[S] = 1;
    q[0] = S, qhead = 0, qtail = 1;
    while (qhead != qtail) {
        int u = q[qhead ++];
        qhead = qhead < V ? qhead : 0;
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] < dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                if (!inq[v]) {
                    inq[v] = 1;
                    q[qtail ++] = v;
                    qtail = qtail < V ? qtail : 0;
                }
            }
        }
    }
}

bool dijkstra() {
    priority_queue<pair<int,int> > pq;
    for (int i = 1; i <= V; i ++) {
        dis[i] += dd[i];
        dd[i] = -INF32;
    }
    dd[S] = 0;
    pq.push(make_pair(0, S));
    while (!pq.empty()) {
        pair<int,int> tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (tmp.first != dd[u]) continue;
        if (u == T) break;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y, w = dis[u] + e[j].cost - dis[v];
            if (e[j].cap && dd[v] < dd[u] + w) {
                dd[v] = dd[u] + w;
                pre[v] = j;
                pq.push(make_pair(dd[v], v));
            }
        }
    }
    if (dd[T] == -INF32) {
        return 0;
    }
    int flow = INF32;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        flow = min(flow, e[pre[v]].cap);
    }
    Flow += flow, Cost += flow * (dis[T] + dd[T]);
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= flow;
        e[pre[v] ^ 1].cap += flow;
    }
    return 1;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i].a, &a[i].b, &a[i].c);
        B = max(B, -- a[i].b);
    }
    // sort(a + 1, a + 1 + N);
    S = N + 1, V = T = N + 2, E = 2;
    segment_build(1, 1, B);
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1, a[i].c);
        if (a[i].a <= a[i].b) {
            segment_add_edge(1, 1, B, a[i].a, a[i].b, i);
        }
    }
    fprintf(stderr, "V=%d, E=%d\n", V, E);
    for (spfa(); dijkstra(););
    printf("%d\n", Cost);
    fprintf(stderr, "Flow=%d, clock=%d\n", Flow, clock());
    return 0;
}