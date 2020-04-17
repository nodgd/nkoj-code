#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;
const int MAX_V = 400 + 15;
const int MAX_E = 100000 + 5;
const int INF32 = 999999999;

int N, M, BL, BR;
int ar[MAX_N], ac[MAX_N];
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

bool check(int K) {
    S = N + M + 1, T = S + 1, E = 2;
    add_edge(T, S, INF32);
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, ar[i] - K, ar[i] + K);
    }
    for (int j = 1; j <= M; j ++) {
        add_edge(j + N, T, ac[j] - K, ac[j] + K);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            add_edge(i, j + N, BL, BR);
        }
    }
    S = N + M + 3, T = S + 1;
    int flow0 = 0;
    for (int i = 1; i <= N + M + 2; i ++) {
        if (fio[i] > 0) {
            flow0 += fio[i];
            add_edge(S, i, fio[i]);
        } else if (fio[i] < 0) {
            add_edge(i, T, -fio[i]);
        }
    }
    for (V = T, Flow = 0, bfs(); dis[S] < V; Flow += isap(S, INF32));
    for (int i = 1; i <= V; i ++) {
        elast[i] = 0;
        fio[i] = 0;
    }
    return Flow == flow0;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1, a; j <= M; j ++) {
            scanf("%d", &a);
            ar[i] += a;
            ac[j] += a;
        }
    }
    scanf("%d%d", &BL, &BR);
    int l = 0, r = 0;
    for (int i = 1; i <= N; i ++) {
        r = max(r, abs(ar[i] - BL * M));
    }
    for (int j = 1; j <= M; j ++) {
        r = max(r, abs(ac[j] - BL * N));
    }
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}