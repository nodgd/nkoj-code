#include <bits/stdc++.h>

using namespace std;

typedef double f64;

int N, a[105][105], b[105][105];
int S, T, E, Flow;
f64 Cost, dis[222];
int elast[222], vis[222], vis_;
struct Edge {
    int y, cap, next;
    f64 cost;
} e[22222];

inline void add_edge(int x, int y, int cap, f64 cost) {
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

void spfa() {
    static char inq[222];
    for (int i = 1; i <= T; i ++) {
        dis[i] = -1e10;
    }
    queue<int> q;
    q.push(T);
    dis[T] = 0;
    inq[T] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].cap && dis[v] < dis[u] + e[j ^ 1].cost) {
                dis[v] = dis[u] + e[j ^ 1].cost;
                if (!inq[v]) {
                    inq[v] = 1;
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
        if (e[j].cap && vis[v] != vis_ && abs(dis[u] - dis[v] - e[j].cost) < 1e-6) {
            int f = dfs(v, min(e[j].cap, flow - flow_now));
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
bool modify_dis() {
    f64 delta = -1e10;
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
    // printf("modify_dis: delta=%.6lf\n", delta);
    if (delta == -1e10) {
        return false;
    }
    for (int u = 1; u <= T; u ++) {
        if (vis[u] == vis_) {
            dis[u] += delta;
        }
    }
    return true;
}

bool check(f64 K) {
    // printf("K=%.6lf\n", K);
    S = N + N + 1;
    T = S + 1;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1, 0);
        add_edge(i + N, T, 1, 0);
        for (int j = 1; j <= N; j ++) {
            add_edge(i, j + N, 1, a[i][j] - K * b[i][j]);
        }
    }
    Flow = 0;
    Cost = 0;
    
    spfa();
    do do vis_ ++;
    while (dfs(S, 1e9));
    while (modify_dis());

    for (int i = 1; i <= T; i ++) {
        elast[i] = 0;
    }
    return Cost >= 0;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &b[i][j]);
        }
    }
    f64 l = 0, r = 1e4;
    while (r - l > 1e-8) {
        f64 mid = (l + r) * 0.5;
        if (check(mid)) {
            l = mid;
        } else {
            r = mid;
        }
    }
    printf("%.6lf\n", (l + r) * 0.5);
    return 0;
}