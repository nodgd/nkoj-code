#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 15;
const int MAX_E = 3000 + 5;
const int INF32 = 999999999;

int N, M;
int S, T, V, E, Flow, Cost;
int elast[MAX_N], dis[MAX_N], pre[MAX_N], inq[MAX_N];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

inline void add_edge(int a, int b, int cap, int cost) {
    e[E].y = b;
    e[E].cap = cap;
    e[E].cost = cost;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].cap = 0;
    e[E].cost = -cost;
    e[E].next = elast[b];
    elast[b] = E ++;
}

bool spfa() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = INF32;
    }
    dis[S] = 0;
    pre[S] = 0;
    queue<int> q;
    q.push(S);
    inq[S] = true;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = false;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] > dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = true;
                    q.push(v);
                }
            }
        }
    }
    if (dis[T] == INF32) {
        return false;
    }
    int f = INF32;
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

int main() {
    scanf("%d%d", &N, &M);
    S = N + 1;
    T = N + 2;
    V = N + 2;
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        if (d < 0) {
            dis[a] -= c;
            dis[b] += c;
            Cost += c * d;
            add_edge(b, a, c, -d);
        } else {
            add_edge(a, b, c, d);
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (dis[i] > 0) {
            add_edge(S, i, dis[i], 0);
        } else if (dis[i] < 0) {
            add_edge(i, T, -dis[i], 0);
        }
        dis[i] = 0;
    }
    while (spfa());
    S = 1;
    T = N;
    Flow = 0;
    while (spfa());
    printf("%d\n", Flow);
    printf("%d\n", Cost);
    return 0;
}