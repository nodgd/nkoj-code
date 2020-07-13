#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 600 + 15;
const int MAX_E = 5000 + 5;
const int INF32 = 1e9;

int N, K;
int S, T, V, E, Flow, Cost;
int elast[MAX_N], dis[MAX_N], pre[MAX_N], inq[MAX_N];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

inline void add_edge(int x, int y, int cap, int cost) {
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
        dis[i] = -INF32;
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
    if (dis[T] == -INF32) {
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
    scanf("%d%d", &N, &K);
    S = N * 3 + 1, T = S + 1, E = 2;
    add_edge(S, 1, K, 0);
    for (int i = 1, v; i <= N * 3; i ++) {
        scanf("%d", &v);
        add_edge(i, i + N <= N * 3 ? i + N : T, 1, v);
        add_edge(i, i + 1 <= N * 3 ? i + 1 : T, K, 0);
    }
    while (spfa());
    printf("%d\n", Cost);
    return 0;
}