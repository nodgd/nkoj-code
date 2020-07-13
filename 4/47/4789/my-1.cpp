#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300 + 15;
const int MAX_M = 1000 + 5;
const int MAX_E = 1000000 + 5;
const int INF32 = 1e9;

int N, M;
int fath[MAX_N], depth[MAX_N], fpa[MAX_N];
int ES, es[MAX_M][2], etlast[MAX_N];
struct TreeEdge {
    int y, next, id;
} et[MAX_N << 1];
int S, T, E, Flow, Cost;
int elast[MAX_M], dis[MAX_M], pre[MAX_M], inq[MAX_M];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

inline void add_tree_edge(int &j, int x, int y, int k) {
    et[j].y = y;
    et[j].id = k;
    et[j].next = etlast[x];
    etlast[x] = j ++;
    et[j].y = x;
    et[j].id = k;
    et[j].next = etlast[y];
    etlast[y] = j ++;
}
void dfs_init(int u, int fa) {
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    for (int j = etlast[u]; j; j = et[j].next) {
        int v = et[j].y;
        if (v != fa) {
            fpa[v] = et[j].id;
            dfs_init(v, u);
        }
    }
}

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
    scanf("%d%d", &N, &M);
    S = M + 1, T = S + 1, E = 2;
    for (int i = 1, j = 1; i <= M; i ++) {
        int u, v, w, f, a, b;
        scanf("%d%d%d%d%d%d", &es[i][0], &es[i][1], &w, &f, &a, &b);
        if (f == 1) {
            add_tree_edge(j, es[i][0], es[i][1], i);
            add_edge(S, i, b, w);
            es[i][0] = es[i][1] = 0;
        } else {
            add_edge(i, T, a, -w);
        }
    }
    dfs_init(1, 0);
    for (int i = 1; i <= M; i ++) {
        int u = es[i][0], v = es[i][1];
        if (u && v) {
            swap(u, depth[u] < depth[v] ? v : u);
            for (; depth[u] > depth[v]; u = fath[u]) {
                add_edge(fpa[u], i, INF32, 0);
            }
            for (; u != v; u = fath[u], v = fath[v]) {
                add_edge(fpa[u], i, INF32, 0);
                add_edge(fpa[v], i, INF32, 0);
            }
        }
    }
    while (spfa());
    printf("%d\n", Cost);
    return 0;
}