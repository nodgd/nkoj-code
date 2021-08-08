#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;
const int MAX_V = 400 + 5;
const int MAX_E = 100000 + 5;
const int INF32 = 1e9;

int N;
char a[MAX_N][MAX_N];
int E, S, T;
int elast[MAX_V], ecur[MAX_V], gap[MAX_V], dis[MAX_V];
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
int isap(int u, int flow) {
    if (u == T) return flow;
    int flow_now = 0;
    for (int &j = ecur[u], v; j; j = e[j].next) {
        if (e[j].c && dis[u] == dis[v = e[j].y] + 1) {
            int f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (flow == flow_now || dis[S] >= T) return flow_now;
        }
    }
    if (!-- gap[dis[u]]) dis[S] = T;
    ++ gap[++ dis[u]], ecur[u] = elast[u];
    return flow_now;
}
int run_maxflow(int flow) {
    for (int i = 1; i <= N; i ++) {
        dis[i] = 2, dis[i + N] = 1;
    }
    dis[S] = 3, dis[T] = 0;
    for (int i = 1; i <= T; i ++) {
        ecur[i] = elast[i];
        gap[i] = 0;
    }
    gap[0] = 1, gap[1] = gap[2] = N, gap[3] = 1;
    int f = 0;
    for (; f < flow && dis[S] <= T; f += isap(S, flow - f));
    return f;
}

int main() {
    scanf("%d", &N);
    S = N * 2 + 1, T = S + 1, E = 2;
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= N; j ++) {
            if (a[i][j] == '.') {
                add_edge(i, j + N, 1);
            }
        }
    }
    int E_ = E, flow = 0;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1);
        add_edge(i + N, T, 1);
    }
    flow += run_maxflow(N);
    for (int i = E_; i < E; i += 2) {
        e[i].c = 1, e[i ^ 1].c = 0;
    }
    flow += run_maxflow(N >> 1);
    if (flow < N + (N >> 1)) {
        printf("-1\n");
    } else {
        printf("%d\n", flow);
        for (int i = 2; i < E; i += 2) {
            int x = e[i ^ 1].y, y = e[i].y - N;
            if (1 <= x && x <= N && 1 <= y && y <= N && e[i].c == 0) {
                a[x][y] = 'X';
            }
        }
        for (int i = 1; i <= N; i ++) {
            printf("%s\n", a[i] + 1);
        }
    }
    return 0;
}