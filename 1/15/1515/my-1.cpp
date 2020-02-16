#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_V = 100 + 10;
const int MAX_E = 2000 + 5;
const int INF32 = 999999999;

int N, M, K,  S, T, E, ans;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int u, int v, int c1, int c2 = 0) {
    e[E].y = v;
    e[E].c = c1;
    e[E].next = elast[u];
    elast[u] = E ++;
    e[E].y = u;
    e[E].c = c2;
    e[E].next = elast[v];
    elast[v] = E ++;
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
    S = 1;
    T = N + 1;
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        add_edge(a, b, c, c);
    }
    scanf("%d", &K);
    for (int i = 1; i <= K; i ++) {
        int a;
        scanf("%d", &a);
        add_edge(a, T, INF32);
    }
    int ans = 0;
    for (bfs(); dis[S] < T; ans += isap(S, INF32));
    printf("%d\n", ans);
    return 0;
}