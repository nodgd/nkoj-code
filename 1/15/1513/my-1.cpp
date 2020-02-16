#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_M = 20 + 5;
const int MAX_V = 1020 + 10;
const int MAX_E = 50000 + 5;
const int INF32 = 999999999;

int N, M, K,  S, T, E, ans;
int a[MAX_N][MAX_M], b[MAX_M];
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

bool check(int l, int r) {
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1);
    }
    for (int j = 1; j <= M; j ++) {
        add_edge(j + N, T, b[j]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int k = l; k <= r; k ++) {
            int j = a[i][k];
            add_edge(i, j + N, 1);
        }
    }
    int flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF32));
    for (int i = 0; i <= T; i ++) {
        elast[i] = 0;
        gap[i] = 0;
    }
    return flow == N;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int j = 1; j <= M; j ++) {
        scanf("%d", &b[j]);
    }
    S = N + M + 1;
    T = S + 1;
    int ans = N;
    for (int l = 1, r = 1; r <= M;) {
        if (check(l, r)) {
            ans = min(ans, r - l + 1);
            l ++;
            r = max(l, r);
        } else {
            r ++;
            l = max(l, r - ans);
        }
    }
    printf("%d\n", ans);
    return 0;
}