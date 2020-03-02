#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 13 + 5;
const int MAX_V = 50 + 5;
const int MAX_E = 1000 + 5;
const int INF32 = 999999999;

int N, M, K;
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
    while (scanf("%d%d%d", &N, &M, &K) == 3) {
        S = N + M + 1;
        T = S + 1;
        E = 2;
        for (int i = 1; i <= N; i ++) {
            add_edge(S, i, 1, 0);
        }
        int sum_b = 0;
        for (int i = 1, b; i <= M; i ++) {
            scanf("%d", &b);
            sum_b += b;
            add_edge(i + N, T, b / K, K);
            if (b %= K) {
                add_edge(i + N, T, 1, b);
            }
        }
        for (int i = 1; i <= M; i ++) {
            for (int j = 1, k; j <= N; j ++) {
                scanf("%d", &k);
                if (k) {
                    add_edge(j, i + N, 1, 0);
                }
            }
        }
        Flow = Cost = 0;
        while (spfa());
        if (Cost + N - Flow >= sum_b) {
            printf("YES\n");
        } else {
            printf("NO\n");
        }
        memset(elast + 1, 0, sizeof(int) * T);
    }
    return 0;
}