#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_P = 2000 + 5;
const int MAX_V = 400 + 5;
const int MAX_E = 100000 + 5;
const f64 EPS = 1e-12;

int M, D;
int P, pw[MAX_P];
int is_prime[MAX_P], id[MAX_P];
f64 log_p[MAX_P], ans;

void init_prime() {
    for (int i = 2; i <= P; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2, k = 0; i <= P; i ++) {
        if (is_prime[i]) {
            log_p[i] = log(i);
            for (int j = i + i; j <= P; j += i) {
                is_prime[j] = 0;
            }
        }
    }
}

int V, E, S, T, Flow;
int elast[MAX_V], pre[MAX_V];
f64 dis[MAX_V], Cost;
struct Edge {
    int y, cap, next;
    f64 cost;
} e[MAX_E];
void add_edge(int x, int y, int cap, f64 cost) {
    e[E].y = y, e[E].cap = cap, e[E].cost = cost;
    e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].cap = 0, e[E].cost = -cost;
    e[E].next = elast[y], elast[y] = E ++;
}
bool spfa_flow() {
    static int qh, qt, q[MAX_V], inq[MAX_V];
    for (int i = 1; i <= T; i ++) {
        dis[i] = -1e9;
        pre[i] = 0;
        inq[i] = 0;
    }
    dis[S] = 0;
    qh = 0, qt = 1, q[0] = S;
    while (qh != qt) {
        int u = q[qh];
        qh = ++ qh == MAX_V ? 0 : qh;
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] < dis[u] + e[j].cost - EPS) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] ++;
                    q[qt] = v;
                    qt = ++ qt == MAX_V ? 0 : qt;
                }
            }
        }
    }
    if (dis[T] <= 0) return 0;
    int flow = 1e9;
    for (int u = T; u != S; u = e[pre[u] ^ 1].y) {
        flow = min(flow, e[pre[u]].cap);
    }
    Flow += flow;
    Cost += flow * dis[T];
    for (int u = T; u != S; u = e[pre[u] ^ 1].y) {
        e[pre[u]].cap -= flow;
        e[pre[u] ^ 1].cap += flow;
    }
    return 1;
}

int main() {
    scanf("%d%d", &M, &D);
    for (int i = 1; i <= D; i ++) {
        int p, q;
        scanf("%d%d", &p, &q);
        P = max(P, p);
        pw[p] = q;
    }
    init_prime();

    V = 0;
    for (int i = 2, k = 0; i <= P; i ++) {
        if (!is_prime[i]) continue;
        if (pw[i] || ++ k <= D) {
            id[i] = ++ V;
        }
    }
    E = 2, S = V * 2 + 1, T = S + 1;
    for (int i = 2; i <= P; i ++) {
        if (!id[i]) continue;
        add_edge(S, id[i], 1, 0);
        add_edge(id[i] + V, T, 1, 0);
        for (int j = i + 1; j <= P; j ++) {
            if (!id[j] || pw[i] >= pw[j]) continue;
            f64 w = (pw[j] - pw[i]) * (log_p[j] - log_p[i]);
            add_edge(id[i], id[j] + V, 1, w);
            add_edge(id[j], id[i] + V, 1, w);
        }
    }
    Flow = 0, Cost = 0;
    while (spfa_flow());
    
    ans = 0;
    for (int i = 2; i <= P; i ++) {
        ans += pw[i] * log_p[i];
    }
    ans -= Cost * 0.5;
    printf("%.4lf\n", ans);
    return 0;
}