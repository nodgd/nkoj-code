#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;
const int MAX_V = 5000 + 15;
const int MAX_E = 20000 + 5;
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
        dis[i] = -INF32;
    }
    dis[S] = 0;
    queue<int> q;
    q.push(S);
    inq[S] = true;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = false;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] < dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = true;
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
    scanf("%d%d", &N, &M);
    S = 2;
    T = N * M * 2 + 1;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int k = (i - 1) * M + j, x;
            scanf("%d", &x);
            add_edge(k << 1, k << 1 | 1, i + j == 2 || i + j == N + M ? 2 : 1, x);
            if (i < N) {
                add_edge(k << 1 | 1, k + M << 1, 1, 0);
            }
            if (j < M) {
                add_edge(k << 1 | 1, k + 1 << 1, 1, 0);
            }
        }
    }
    while (spfa());
    printf("%d\n", Cost);
    return 0;
}