#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_E = 30000 + 5;
const int INF32 = 999999999;

int N, M, K;
int S, T, E, Flow, Cost;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N], pre[MAX_N], inq[MAX_N];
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

void bfs() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = N;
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
                dis[v] = dis[u]  +1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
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
        if (e[j].cap && dis[u] == dis[v] + 1) {
            int f = isap(v, min(flow - flow_now, e[j].cap));
            flow_now += f;
            e[j].cap -= f;
            e[j ^ 1].cap += f;
            if (flow_now == flow || dis[S] == N) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = N;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

bool spfa() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
    dis[S] = 0;
    queue<int> q;
    q.push(S);
    inq[S] = true;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = false;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] > dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = true;
                    q.push(v);
                }
            }
        }
    }
    if (dis[T] == INF32) {
        return false;
    }
    int f = K - Flow;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return Flow < K;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    S = 1;
    T = N;
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        add_edge(a, b, c, d);
    }
    for (bfs(); dis[S] < N; Flow += isap(S, INF32));
    printf("%d ", Flow);
    Flow = 0;
    for (int i = E - 2; i >= 2; i -= 2) {
        add_edge(e[i ^ 1].y, e[i].y, K, e[i].cost);
        e[i].cost = 0;
        e[i ^ 1].cost = 0;
    }
    while (spfa());
    printf("%d\n", Cost);
    return 0;
}