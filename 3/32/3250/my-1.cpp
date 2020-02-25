#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1000 + 15;
const int MAX_E = 500000 + 5;
const i64 INF64 = 999999999999999999;

int N, M;
i64 dis0[2][MAX_N];

int S, T, E;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, next;
    i64 c;
} e0[MAX_E], e1[MAX_E];

inline void add_edge(Edge e[], int a, int b, i64 c1, i64 c2 = 0) {
    e[E].y = b;
    e[E].c = c1;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = c2;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void dijkstra(int s, i64 d[]) {
    for (int i = 1; i <= N; i ++) {
        d[i] = INF64;
    }
    d[s] = 0;
    for (int i = 1; i <= N; i ++) {
        i64 du = INF64;
        int u = 0;
        for (int j = 1; j <= N; j ++) {
            if (gap[j] != s && du > d[j]) {
                du = d[j];
                u = j;
            }
        }
        gap[u] = s;
        for (int j = elast[u]; j; j = e0[j].next) {
            int v = e0[j].y;
            if (d[v] > d[u] + e0[j].c) {
                d[v] = d[u] + e0[j].c;
            }
        }
    }
}

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e1[j].next) {
            int v = e1[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= T; i ++) {
        gap[dis[i]] ++;
    }
}

i64 isap(int u, i64 flow) {
    if (u == T) {
        return flow;
    }
    i64 flow_now = 0;
    for (int &j = ecur[u]; j; j = e1[j].next) {
        int v = e1[j].y;
        if (e1[j].c && dis[u] == dis[v] + 1) {
            i64 f = isap(v, min(flow - flow_now, e1[j].c));
            flow_now += f;
            e1[j].c -= f;
            e1[j ^ 1].c += f;
            if (flow_now == flow || dis[S] == T) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = T;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    scanf("%d%d", &N, &M);
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        add_edge(e0, a, b, c, c);
    }
    dijkstra(1, dis0[0]);
    dijkstra(N, dis0[1]);
    S = 1;
    T = N + N;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
        elast[i + N] = 0;
        i64 c;
        scanf("%lld", &c);
        c = i == 1 || i == N ? INF64 : c;
        add_edge(e1, i, i + N, c);
    }
    for (int i = 1, j = 2; i <= M; i ++, j += 2) {
        int a = e0[j ^ 1].y;
        int b = e0[j].y;
        int d = e0[j].c;
        if (dis0[0][a] + dis0[1][b] + d == dis0[0][N]) {
            add_edge(e1, a + N, b, INF64);
        }
        if (dis0[0][b] + dis0[1][a] + d == dis0[0][N]) {
            add_edge(e1, b + N, a, INF64);
        }
    }
    i64 flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF64));
    printf("%lld\n", flow);
    return 0;
}