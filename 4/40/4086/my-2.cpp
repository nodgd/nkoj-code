#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 100 + 5;
const int MAX_V = 200 + 15;
const int MAX_E = 30000 + 5;
const f64 INF = 1e100;

int N, a[MAX_N][MAX_N], b[MAX_N][MAX_N];
int S, T, E, Flow;
int elast[MAX_V], pre[MAX_V], inq[MAX_V];
f64 Cost, dis[MAX_V];
struct Edge {
    int y, cap, next;
    f64 cost;
} e[MAX_E];

inline void add_edge(int x, int y, int cap, f64 cost) {
    e[E].y = y;
    e[E].cap = cap;
    e[E].cost = cost;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].cap = 0;
    e[E].cost = -cost;
    e[E].next = elast[y];
    elast[y] = E ++;
}

bool spfa() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = -INF;
    }
    queue<int> q;
    q.push(S);
    dis[S] = 0;
    inq[S] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] < dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = 1;
                    q.push(v);
                }
            }
        }
    }
    if (dis[T] == -INF) {
        return false;
    }
    int f = 1e9;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return true;
}

f64 check(f64 K) {
    S = N + N + 1, T = S + 1, E = 2;
    for (int i = 1; i <= T; i ++) {
        elast[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            add_edge(i, j + N, 1, a[i][j] - K * b[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1, 0);
        add_edge(i + N, T, 1, 0);
    }
    Flow = 0, Cost = 0;
    while (spfa());
    f64 sum_a = 0, sum_b = 0;
    for (int i = 1, k = 2; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (e[k].cap == 0) {
                sum_a += a[i][j];
                sum_b += b[i][j];
            }
            k += 2;
        }
    }
    return sum_a / sum_b;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &b[i][j]);
        }
    }
    f64 ans = 1;
    for (int i = 1; i <= 100; i ++) {
        f64 tmp = ans;
        ans = check(ans);
        if (abs(tmp - ans) < 1e-7) {
            break;
        }
    }
    printf("%.6lf\n", ans);
    return 0;
}