#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 15;
const int MAX_E = 20000 + 5;
const int INF32 = 999999999;

int N;
int S, T, V, E, Flow;
int fio[MAX_N], elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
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
    S = N + 1, T = N + 2, E = 2;
    add_edge(T, S, INF32);
    for (int i = 1; i <= N; i ++) {
        int m, j;
        scanf("%d", &m);
        fio[i] -= m;
        while (m --) {
            scanf("%d", &j);
            fio[j] ++;
            add_edge(i, j, INF32);
        }
        add_edge(S, i, INF32);
        add_edge(i, T, INF32);
    }
    S = N + 3, T = N + 4;
    for (int i = 1; i <= N; i ++) {
        if (fio[i] > 0) {
            add_edge(S, i, fio[i]);
        } else if (fio[i] < 0) {
            add_edge(i, T, -fio[i]);
        }
    }
    for (V = N + 4, bfs(); dis[S] < V; Flow += isap(S, INF32));
    Flow = e[3].c;
    e[2].c = e[3].c = 0;
    for (int j = elast[S]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    for (int j = elast[T]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    S = N + 2, T = N + 1;
    for (V = N + 2, bfs(); dis[S] < V; Flow -= isap(S, INF32));
    printf("%d\n", Flow);
    return 0;
}