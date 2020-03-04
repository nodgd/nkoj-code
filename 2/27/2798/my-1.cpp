#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_V = 2000 + 15;
const int MAX_E = 10000 + 5;
const int INF32 = 999999999;

int N, ans;
int ax[MAX_N], bx[MAX_N], ay[MAX_N], by[MAX_N];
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

bool dijkstra() {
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
    if (dis[T] < 0) {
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
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &ax[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &bx[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &ay[i]);
        ans += ay[i];
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &by[i]);
        ans += by[i];
    }
    S = N + N + 1;
    T = S + 1;
    E = 2;
    for (int i = 1, j; i <= N; i ++) {
        add_edge(S, i, 1, 0);
        add_edge(i + N, T, 1, 0);
        if (bx[j = ax[i]] == i) {
            add_edge(i, j + N, 1, ay[i] + by[j]);
        } else {
            add_edge(i, j + N, 1, ay[i]);
        }
        if (ax[j = bx[i]] != i) {
            add_edge(j, i + N, 1, by[i]);
        }
    }
    while (dijkstra());
    printf("%d\n", ans - Cost);
    return 0;
}