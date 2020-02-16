#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;
const int MAX_V = 2500 + 10;
const int MAX_E = 50000 + 5;
const int INF32 = 999999999;

int N, M, S, T, E;
int a[MAX_N][MAX_N];
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int u, int v, int c) {
    e[E].y = v;
    e[E].c = c;
    e[E].next = elast[u];
    elast[u] = E ++;
    e[E].y = u;
    e[E].c = 0;
    e[E].next = elast[v];
    elast[v] = E ++;
}

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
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
        ecur[i] = elast[i];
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
            if (flow == flow_now || dis[S] == T) {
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
    while (scanf("%d%d", &N, &M) == 2) {
        int ans = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                scanf("%d", &a[i][j]);
                ans += a[i][j];
            }
        }
        S = N * M + 1;
        T = S + 1;
        E = 2;
        #define id(x, y) ((x - 1) * M + y)
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (i + j & 1) {
                    add_edge(S, id(i, j), a[i][j]);
                    static int dx[] = {-1, 1, 0, 0};
                    static int dy[] = {0, 0, -1, 1};
                    for (int k = 0; k < 4; k ++) {
                        int x = i + dx[k];
                        int y = j + dy[k];
                        if (1 <= x && x <= N && 1 <= y && y <= M) {
                            add_edge(id(i, j), id(x, y), INF32);
                        }
                    }
                } else {
                    add_edge(id(i, j), T, a[i][j]);
                }
            }
        }
        for (bfs(); dis[S] < T; ans -= isap(S, INF32));
        printf("%d\n", ans);
        for (int i = 0; i <= T; i ++) {
            elast[i] = 0;
            gap[i] = 0;
        }
    }
    return 0;
}