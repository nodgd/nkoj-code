#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200 + 5;
const int MAX_V = 400 + 15;
const int MAX_E = 200000 + 5;
const int INF32 = 999999999;
const i64 INF64 = 999999999999999999ll;

int N, ax[MAX_N], ay[MAX_N];
int S, T, E, Flow;
i64 Cost, dis[MAX_V];
int elast[MAX_V], pre[MAX_V], inq[MAX_V];
struct Edge {
    int y, cap, next;
    i64 cost;
} e[MAX_E];

inline void add_edge(int a, int b, int cap, i64 cost) {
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
        dis[i] = -INF64;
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
    if (dis[T] <= 0) {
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
        scanf("%d%d", &ax[i], &ay[i]);
    }
    S = 1;
    T = N * 2 + 2;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i << 1, 1, 0);
        add_edge(i << 1 | 1, T, 1, 0);
        for (int j = 1; j <= N; j ++) {
            i64 t = 1ll * (ax[i] - ax[j]) * (ay[i] - ay[j]);
            if (t > 0) {
                add_edge(i << 1, j << 1 | 1, 1, t);
            }
        }
    }
    while (spfa());
    printf("%lld\n", Cost >> 1);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}