#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 40 + 5;
const int MAX_V = 1600 + 15;
const int MAX_E = 200000 + 5;
const int INF32 = 999999999;

int N, a[MAX_N];
char m[MAX_N][MAX_N];
int E, S, T;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void bfs_init() {
    for (int i = 2; i <= N; i ++) {
        dis[i] = INF32;
    }
    queue<int> q;
    q.push(1);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int v = 1; v <= N; v ++) {
            if (m[u][v] == 'Y' && dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
}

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
            if (flow == flow_now || dis[S] >= T) {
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
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", m[i] + 1);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    bfs_init();
    #define id(d, v) ((d) * (N - 1) + (v) - 1)
    E = 2;
    for (int d = 1; d <= N - 1; d ++) {
        for (int i = 2; i <= N; i ++) {
            add_edge(id(d - 1, i), id(d, i), d <= dis[i] ? (d - a[i]) * (d - a[i]) : INF32);
        }
        for (int i = 2; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                if (m[i][j] == 'Y') {
                    add_edge(id(d, i), id(d - 1, j), INF32);
                    add_edge(id(d, j), id(d - 1, i), INF32);
                }
            }
        }
    }
    S = id(N - 1, N) + 1;
    T = S + 1;
    for (int i = 2; i <= N; i ++) {
        add_edge(S, id(0, i), INF32);
        add_edge(id(N - 1, i), T, INF32);
    }
    int ans = a[1] * a[1];
    for (bfs(); dis[S] < T; ans += isap(S, INF32));
    printf("%d\n", ans);
    return 0;
}