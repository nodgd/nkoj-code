#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200 + 5;
const int MAX_E = 160000 + 5;
const int INF32 = 999999999;

int N, M, K;
int S, T, E, max_flow;
i64 min_cost;
int elast[MAX_N], dis[MAX_N], vis[MAX_N], vis_;
struct Edge {
    int y, c, d, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c, int d) {
    e[E].y = b;
    e[E].c = c;
    e[E].d = d;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = 0;
    e[E].d = -d;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void spfa() {
    vis_ ++;
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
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
            if (e[j ^ 1].c && dis[v] > dis[u] + e[j ^ 1].d) {
                dis[v] = dis[u] + e[j ^ 1].d;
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
        max_flow += flow;
        min_cost += 1ll * flow * dis[S];
        return flow;
    }
    vis[u] = vis_;
    int flow_now = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (vis[v] != vis_ && e[j].c && dis[u] == dis[v] + e[j].d) {
            int f = dfs(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow == flow_now) {
                break;
            }
        }
    }
    return flow_now;
}

bool inc_dis() {
    int d = INF32;
    for (int u = 1; u <= N; u ++) {
        if (vis[u] == vis_) {
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (e[j].c && vis[v] != vis_) {
                    d = min(d, dis[v] + e[j].d - dis[u]);
                }
            }
        }
    }
    if (d == INF32) {
        return false;
    }
    for (int u = 1; u <= N; u ++) {
        if (vis[u] == vis_) {
            dis[u] += d;
        }
    }
    return true;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    T = N;
    S = ++ N;
    E = 2;
    add_edge(S, 1, K, 0);
    for (int i = 1; i <= M; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        add_edge(a, b, 1, c);
        add_edge(b, a, 1, c);
    }
    spfa();
    do {
        do {
            vis_ ++;
        } while (dfs(S, INF32));
    } while (inc_dis());
    printf("%lld\n", min_cost);
    return 0;
}