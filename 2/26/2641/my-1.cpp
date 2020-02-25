#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 100 + 5;
const int MAX_E = 2000 + 5;
const f64 INF = 1e9;

int N, M, P;
int S, T, E;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, next, c0;
    f64 c;
} e[MAX_E];

inline void add_edge(int a, int b, int c) {
    e[E].y = b;
    e[E].c0 = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].next = elast[b];
    elast[b] = E ++;
}
inline void reset_edge(f64 cm) {
    e[E].c = min(cm, (f64) e[E].c0);
    E ++;
    e[E ++].c = 0;
}

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        ecur[i] = elast[i];
        gap[i] = 0;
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
        if (e[j].c > 1e-10 && dis[u] == dis[v] + 1) {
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

f64 run_max_flow(f64 cm) {
    E = 2;
    for (int i = 1; i <= M; i ++) {
        reset_edge(cm);
    }
    f64 flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF));
    return flow;
}

int main() {
    scanf("%d%d%d", &N, &M, &P);
    S = 1;
    T = N;
    E = 2;
    int max_c = 0;
    for (int i = 1; i <= M; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        add_edge(a, b, c);
        max_c = max(max_c, c);
    }
    f64 max_flow = run_max_flow(INF);
    printf("%.0lf\n", max_flow);
    f64 l = 0, r = max_c + 1;
    while (r - l > 1e-10) {
        f64 mid = (l + r) * 0.5;
        f64 flow = run_max_flow(mid);
        if (flow + 1e-10 < max_flow) {
            l = mid;
        } else {
            r = mid;
        }
    }
    f64 ans = (l + r) * 0.5 * P;
    printf("%.4lf\n", ans);
    return 0;
}