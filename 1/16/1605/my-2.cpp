#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200 + 5;
const int MAX_E = 160000 + 5;
const int INF32 = 999999999;

int N, M, K;
int S, T, E, max_flow, min_cost;
int elast[MAX_N], dis[MAX_N], pre[MAX_N];
bool inq[MAX_N];
struct Edge {
    int y, c, d, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c, int d) {
    e[E].y = b;
    e[E].c = c;
    e[E].d = d;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = 0;
    e[E].d = -d;
    e[E].next = elast[b];
    elast[b] = E ++;
}

bool spfa() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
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
            if (e[j].c && dis[v] > max(dis[u], e[j].d)) {
                dis[v] = max(dis[u], e[j].d);
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = true;
                    q.push(v);
                }
            }
        }
    }
    if (dis[T] >= INF32) {
        return false;
    }
    int f = INF32;
    for (int u = T, j; j = pre[u]; u = e[j ^ 1].y) {
        f = min(f, e[j].c);
    }
    max_flow += f;
    min_cost = max(min_cost, dis[T]);
    for (int u = T, j; j = pre[u]; u = e[j ^ 1].y) {
        e[j].c -= f;
        e[j ^ 1].c += f;
    }
    return true;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    T = N;
    S = ++ N;
    E = 2;
    add_edge(S, 1, K, 0);
    for (int i = 1; i <= M; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        add_edge(a, b, 1, c);
        add_edge(b, a, 1, c);
    }
    while (spfa());
    printf("%lld\n", min_cost);
    return 0;
}