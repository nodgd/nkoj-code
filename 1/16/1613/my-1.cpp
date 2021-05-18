#include <bits/stdc++.h>

using namespace std;

const int MAX_V = 500 + 5;
const int MAX_E = 100000 + 5;

int N, M, A;
int S, T, E, Flow;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int x, int y, int cap) {
    e[E].y = y;
    e[E].c = cap;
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
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (flow == flow_now || dis[S] >= T) return flow_now;
        }
    }
    if (!-- gap[dis[u]]) dis[S] = T;
    ++ gap[++ dis[u]], ecur[u] = elast[u];
    return flow_now;
}

int main() {
    scanf("%d%d", &M, &N);
    S = N + M + 1, T = S + 1, E = 2;
    for (int i = 1, a; i <= M; i ++) {
        scanf("%d", &a), add_edge(S, i, a), A += a;
    }
    for (int i = 1; i <= M; i ++) {
        for (int j = 1; j <= N; j ++) {
            add_edge(i, M + j, 1);
        }
    }
    for (int i = 1, b; i <= N; i ++) {
        scanf("%d", &b), add_edge(M + i, T, b);
    }
    for (gap[0] = T; dis[S] < T; Flow += isap(S, 1e9));
    printf("%d\n", Flow == A);
    return 0;
}