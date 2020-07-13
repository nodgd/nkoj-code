#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 300 + 5;
const int MAX_V = 600 + 15;
const int MAX_E = 200000 + 5;
const int INF32 = 1e9;
const i64 INF48 = 1e12;
const i64 INF64 = 1e18;

int N;
int S, T, V, E;
i64 ans;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, next;
    i64 c;
} e[MAX_E];

inline void add_edge(int x, int y, i64 c) {
    e[E].y = y;
    e[E].c = c;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].c = 0;
    e[E].next = elast[y];
    elast[y] = E ++;
}

void bfs() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = V;
    }
    queue<int> q;
    q.push(T);
    dis[T] = 0;
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= V; i ++) {
        gap[dis[i]] ++;
        ecur[i] = elast[i];
    }
}

i64 isap(int u, i64 flow) {
    if (u == T) {
        return flow;
    }
    i64 flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            i64 f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow || dis[S] == V) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = V + 1;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    scanf("%d", &N);
    S = N + N + 1, V = T = S + 1, E = 2;
    for (int i = 1, j, k; i <= N; i ++) {
        scanf("%d", &k);
        while (k --) {
            scanf("%d", &j);
            add_edge(i, j + N, INF48);
        }
    }
    ans = 1ll * INF32 * N;
    for (int i = 1, p; i <= N; i ++) {
        scanf("%d", &p);
        ans -= p;
        add_edge(S, i, INF32 - p);
        add_edge(i + N, T, INF32);
    }
    for (bfs(); dis[S] < V; ans -= isap(S, INF64));
    printf("%lld\n", -ans);
    return 0;
}