#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 500 + 5;
const int MAX_M = 5000 + 5;
const int MAX_V = 5500 + 15;
const int MAX_E = 50000 + 5;
const f64 INF = 1e9;

int N, M, a[MAX_N];
struct {
    int a, b, v;
} b[MAX_M];

int S, T, E;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, next;
    f64 c;
} e[MAX_E];

inline void add_edge(int a, int b) {
    e[E].y = b;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].next = elast[b];
    elast[b] = E ++;
}

inline void reset_edge(f64 c) {
    e[E ++].c = c;
    e[E ++].c = 0;
} 

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    gap[0] = 0;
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

f64 isap(int u, f64 flow) {
    if (u == T) {
        return flow;
    }
    f64 flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c > 0 && dis[u] == dis[v] + 1) {
            f64 f = isap(v, min(flow - flow_now, e[j].c));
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

bool check(f64 K) {
    E = 2;
    for (int i = 1; i <= N; i ++) {
        reset_edge(a[i] * K);
    }
    f64 res = 0;
    for (int i = 1; i <= M; i ++) {
        reset_edge(INF);
        reset_edge(INF);
        reset_edge(b[i].v);
        res += b[i].v;
    }
    for (bfs(); dis[S] < T; res -= isap(S, INF));
    return res > 1e-10;
}

int main() {
    scanf("%d%d", &N, &M);
    int min_a = 100;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        min_a = min(min_a, a[i]);
    }
    int sum_v = 0;
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &b[i].a, &b[i].b, &b[i].v);
        sum_v += b[i].v;
    }
    S = N + M + 1;
    T = S + 1;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i);
    }
    for (int i = 1; i <= M; i ++) {
        add_edge(b[i].a, i + N);
        add_edge(b[i].b, i + N);
        add_edge(i + N, T);
    }
    f64 l = 0, r = 1.0 * sum_v / min_a;
    while (r - l > 1e-7) {
        f64 mid = (l + r) * 0.5;
        if (check(mid)) {
            l = mid;
        } else {
            r = mid;
        }
    }
    printf("%.4lf\n", (l + r) * 0.5);
    return 0;
}