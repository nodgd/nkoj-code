#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_V = 200 + 15;
const int MAX_E = 30000 + 5;
const int INF32 = 999999999;

int N, M;
int S, T, E, Flow, Cost;
int elast[MAX_V], dis[MAX_V], pre[MAX_V], inq[MAX_V];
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
    for (int i = 1; i <= T; i ++) {
        dis[i] = INF32;
    }
    dis[S] = 0;
    queue<int> q;
    q.push(S);
    inq[S] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] > dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = 1;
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
    scanf("%d%d", &M, &N);
    S = M + N + 1;
    T = S + 1;
    E = 2;
    for (int i = 1, a; i <= M; i ++) {
        scanf("%d", &a);
        add_edge(S, i, a, 0);
    }
    for (int i = 1, b; i <= N; i ++) {
        scanf("%d", &b);
        add_edge(i + M, T, b, 0);
    }
    for (int i = 1; i <= M; i ++) {
        for (int j = 1, c; j <= N; j ++) {
            scanf("%d", &c);
            add_edge(i, j + M, INF32, c);
        }
    }
    while (spfa());
    printf("%d\n", Cost);
    for (int i = 2; i < E; i += 2) {
        e[i].cap += e[i ^ 1].cap;
        e[i ^ 1].cap = 0;
        e[i].cost *= -1;
        e[i ^ 1].cost *= -1;
    }
    Flow = Cost = 0;
    while (spfa());
    printf("%d\n", -Cost);
    return 0;
}