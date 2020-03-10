#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 100 + 5;
const int MAX_V = 200 + 15;
const int MAX_E = 30000 + 5;
const int INF32 = 999999999;

int N;
f64 a[MAX_N][MAX_N];
int arf[MAX_N], arc[MAX_N], acf[MAX_N], acc[MAX_N];
int S, T, V, E, Flow;
int fio[MAX_V], elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c) {
    e[E].y = b;
    e[E].c = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = 0;
    e[E].next = elast[b];
    elast[b] = E ++;
}

inline void add_edge(int a, int b, int cd, int cu) {
    fio[a] -= cd;
    fio[b] += cd;
    if (cu -= cd) {
        add_edge(a, b, cu);
    }
}

void bfs() {
    for (int i = 1; i <= V; i ++)  {
        dis[i] = V;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    gap[0] = 0;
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
    for (int i = 1; i <= V; i ++) {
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
            if (flow_now == flow || dis[S] == V) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = V;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%lf", &a[i][j]);
        }
    }
    if (a[N][N] <= -1 || a[N][N] >= 1) {
        printf("No\n");
        return 0;
    }
    S = 1, T = N * 2, E = 2;
    add_edge(T, S, INF32);
    for (int i = 1; i < N; i ++) {
        for (int j = 1; j < N; j ++) {
            int tf = floor(a[i][j]);
            int tc = ceil(a[i][j]);
            add_edge(i + 1, j + N, tf, tc);
            arf[i] += tf;
            arc[i] += tc;
            acf[j] += tf;
            acc[j] += tc;
        }
    }
    for (int i = 1; i < N; i ++) {
        int tf = floor(a[i][N]);
        int tc = ceil(a[i][N]);
        add_edge(S, i + 1, tf, tc);
    }
    for (int j = 1; j < N; j ++) {
        int tf = floor(a[N][j]);
        int tc = ceil(a[N][j]);
        add_edge(j + N, T, tf, tc);
    }
    S = N + N + 1, T = N + N + 2;
    int flow0 = 0;
    for (int i = 1; i <= N + N; i ++) {
        if (fio[i] > 0) {
            flow0 += fio[i];
            add_edge(S, i, fio[i]);
        } else {
            add_edge(i, T, -fio[i]);
        }
    }
    for (V = T, bfs(); dis[S] < V; Flow += isap(S, INF32));
    if (Flow != flow0) {
        printf("No\n");
        return 0;
    }
    Flow = e[3].c;
    e[2].c = e[3].c = 0;
    for (int j = elast[S]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    for (int j = elast[T]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    S = 1, T = N + N;
    for (V = T, bfs(); dis[S] < V; Flow += isap(S, INF32));
    printf("%d\n", Flow * 3);
    return 0;
}
