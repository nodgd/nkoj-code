#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 15;
const int MAX_M = 10000 + 15;
const int MAX_E = 100000 + 5;
const int INF32 = 1e9;

int N, M, c0[MAX_N];
int S, T, E, Flow, Cost;
int elast[MAX_N], dis[MAX_N], pre[MAX_N], inq[MAX_N], ddis[MAX_N];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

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
void spfa_init() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = -INF32;
    }
    queue<int> q;
    q.push(S);
    dis[S] = 0;
    inq[S] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] < dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                if (!inq[v]) {
                    inq[v] = 1;
                    q.push(v);
                }
            }
        }
    }
}
bool dijkstra() {
    for (int i = 1; i <= T; i ++) {
        dis[i] += ddis[i];
        ddis[i] = -INF32;
    }
    priority_queue<pair<int,int>> pq;
    pq.push(make_pair(0, S));
    ddis[S] = 0;
    while (pq.size()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();
        if (ddis[u] != d) {
            continue;
        }
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y, w = dis[u] + e[j].cost - dis[v];
            if (e[j].cap && ddis[v] < ddis[u] + w) {
                ddis[v] = ddis[u] + w;
                pre[v] = j;
                pq.push(make_pair(ddis[v], v));
            }
        }
    }
    if (ddis[T] == -INF32) {
        return false;
    }
    int f = INF32;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * (dis[T] + ddis[T]);
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return true;
}

int main() {
    scanf("%d%d", &N, &M);
    S = N + 2, T = S + 1, E = 2;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &c0[i]);
        add_edge(i, i + 1, INF32, 0);
    }
    for (int i = 1; i <= N + 1; i ++) {
        int tmp = c0[i] - c0[i - 1];
        if (tmp > 0) {
            add_edge(S, i, tmp, 0);
        } else {
            add_edge(i, T, -tmp, 0);
        }
    }
    for (int i = 1; i <= M; i ++) {
        int l, r, d;
        scanf("%d%d%d", &l, &r, &d);
        add_edge(l, r + 1, INF32, d);
    }
    spfa_init();
    while (dijkstra());
    printf("%d\n", Cost);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}