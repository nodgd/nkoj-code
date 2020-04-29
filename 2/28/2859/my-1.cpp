#include <bits/stdc++.h>

using namespace std;

const int MAX_V = 2000 + 15;
const int MAX_E = 40000 + 5;
const int INF32 = 999999999;

int N, M, S, T, E, ans;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int x, int y, int c) {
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
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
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
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= T; i ++) {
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
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = isap(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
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
    S = N + M + 1;
    T = S + 1;
    E = 2;
    for (int i = 1, v; i <= M; i ++) {
        scanf("%d", &v);
        add_edge(S, i, v);
    }
    for (int i = 1, x, c; i <= N; i ++) {
        scanf("%d%d", &c, &x);
        ans += c;
        add_edge(i + M, T, c);
        for (int j = 1, k; j <= x; j ++) {
            scanf("%d", &k);
            add_edge(k, i + M, INF32);
        }
    }
    for (bfs(); dis[S] < T; ans -= isap(S, INF32));
    printf("%d\n", ans);
    return 0;
}