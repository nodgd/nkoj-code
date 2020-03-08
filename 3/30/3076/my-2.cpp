#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200 + 5;
const int MAX_V = 400 + 15;
const int MAX_E = 200000 + 5;
const int INF32 = 999999999;
const i64 INF64 = 999999999999999999ll;

int N, ax[MAX_N], ay[MAX_N];
int S, T, E, Flow;
i64 Cost, dis[MAX_V];
int elast[MAX_V], vis[MAX_V], vis_;
struct Edge {
    int y, cap, next;
    i64 cost;
} e[MAX_E];

inline void add_edge(int a, int b, int cap, i64 cost) {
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

void spfa() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = -INF64;
    }
    vis_ ++;
    dis[T] = 0;
    queue<int> q;
    q.push(T);
    vis[T] = vis_;
    while (q.size()) {
        int u = q.front();
        q.pop();
        vis[u] = vis_ - 1;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].cap && dis[v] < dis[u] + e[j ^ 1].cost) {
                dis[v] = dis[u] + e[j ^ 1].cost;
                if (vis[v] != vis_) {
                    vis[v] = vis_;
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
        // printf("Flow=%d, Cost=%lld, dis[S]=%lld\n", Flow, Cost, dis[S]);
        return flow;
    }
    vis[u] = vis_;
    int flow_now = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (vis[v] != vis_ && e[j].cap && dis[u] == dis[v] + e[j].cost) {
            int f = dfs(v, min(flow - flow_now, e[j].cap));
            flow_now += f;
            e[j].cap -= f;
            e[j ^ 1].cap += f;
            if (flow_now == flow) {
                break;
            }
        }
    }
    return flow_now;
}

bool maintain() {
    i64 d = -INF64;
    for (int u = 1; u <= T; u ++) {
        if (vis[u] == vis_) {
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (vis[v] != vis_ && e[j].cap && d < dis[v] + e[j].cost - dis[u]) {
                    d = dis[v] + e[j].cost - dis[u];
                }
            }
        }
    }
    if (dis[S] + d <= 0 ) {
        return false;
    }
    for (int u = 1; u <= T; u ++) {
        if (vis[u] == vis_) {
            dis[u] += d;
        }
    }
    return true;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &ax[i], &ay[i]);
    }
    S = 1;
    T = N * 2 + 2;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i << 1, 1, 0);
        add_edge(i << 1 | 1, T, 1, 0);
        for (int j = 1; j <= N; j ++) {
            i64 t = 1ll * (ax[i] - ax[j]) * (ay[i] - ay[j]);
            if (t > 0) {
                add_edge(i << 1, j << 1 | 1, 1, t);
            }
        }
    }
    spfa();
    do {
        do {
            vis_ ++;
        } while (dfs(S, INF32));
    } while (maintain());
    printf("%lld\n", Cost >> 1);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}