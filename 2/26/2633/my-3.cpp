#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 15;
const int MAX_M = 10000 + 15;
const int MAX_E = 100000 + 5;
const int INF32 = 1e9;

int N, M, c0[MAX_N], d0[MAX_M][3];
int S, T, E, Flow, Cost;
int elast[MAX_N], dis[MAX_N], vis[MAX_N], vis_;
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
    q.push(T);
    dis[T] = 0;
    vis[T] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].cap && dis[v] < dis[u] + e[j ^ 1].cost) {
                dis[v] = dis[u] + e[j ^ 1].cost;
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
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
                return flow_now;
            }
        }
    }
    return flow_now;
}
bool modify_dis() {
    int delta = -INF32;
    for (int u = 1; u <= T; u ++) {
        if (vis[u] == vis_) {
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (vis[v] != vis_ && e[j].cap) {
                    delta = max(delta, dis[v] + e[j].cost - dis[u]);
                }
            }
        }
    }
    if (delta == -INF32) {
        return false;
    }
    for (int u = 1; u <= T; u ++) {
        if (vis[u] == vis_) {
            dis[u] += delta;
        }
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
    do do vis_ ++;
    while (dfs(S, INF32));
    while (modify_dis());
    printf("%d\n", Cost);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}