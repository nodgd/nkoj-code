#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 15;
const int MAX_M = 10000 + 5;
const int MAX_E = 30000 + 5;
const int INF32 = 999999999;

int N, M;
int a[MAX_N], bs[MAX_M], bt[MAX_M], bc[MAX_M];
int S, T, E, Flow, Cost;
int elast[MAX_N], dis[MAX_N], pre[MAX_N], lev[MAX_N];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

inline void add_edge(int a, int b, int cap, int cost) {
    e[E].y = b;
    e[E].cap = cap;
    e[E].cost = cost;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].cap = 0;
    e[E].cost = -cost;
    e[E].next = elast[b];
    elast[b] = E ++;
}

bool dijkstra() {
    for (int i = 1; i <= T; i ++) {
        lev[i] = min(lev[i] + dis[i], INF32);
        dis[i] = INF32;
    }
    dis[S] = 0;
    priority_queue<pair<int,int>> pq;
    pq.push(make_pair(-dis[S], S));
    while (pq.size()) {
        auto tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (tmp.first != -dis[u]) {
            continue;
        }
        if (u == T) {
            break;
        }
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] + lev[v] > dis[u] + lev[u] + e[j].cost) {
                dis[v] = dis[u] + lev[u] + e[j].cost - lev[v];
                pre[v] = j;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
    if (dis[T] == INF32) {
        return false;
    }
    int f = INF32;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * (dis[T] + lev[T]);
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return true;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &bs[i], &bt[i], &bc[i]);
    }
    S = N + 2;
    T = S + 1;
    E = 2;
    for (int i = 1; i <= N + 1; i ++) {
        if (a[i] - a[i - 1] > 0) {
            add_edge(S, i, a[i] - a[i - 1], 0);
        } else if (a[i] - a[i - 1] < 0) {
            add_edge(i, T, a[i - 1] - a[i], 0);
        }
        if (i <= N) {
            add_edge(i + 1, i, INF32, 0);
        }
    }
    for (int i = 1; i <= M; i ++) {
        add_edge(bs[i], bt[i] + 1, INF32, bc[i]);
    }
    while (dijkstra());
    printf("%d\n", Cost);
    return 0;
}