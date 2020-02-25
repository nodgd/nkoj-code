#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;
const int MAX_E = 80000 + 5;
const int INF32 = 999999999;

int N, M, K;
int S, T, E;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, z, c, next;
} e[MAX_E];

inline void add_edge(int a, int b, int z) {
    e[E].y = b;
    e[E].z = z;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].z = z;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void bfs() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = N;
        ecur[i] = elast[i];
        gap[i] = 0;
    }
    gap[0] = 0;
    dis[T] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        gap[dis[i]] ++;
    }
}

int isap(int u, int flow) {
    if (u == T) {
        return flow;
    }
    int flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = isap(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow || dis[S] == N) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = N;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

bool check(int zm) {
    for (int i = 2; i < E; i ++) {
        e[i].c = e[i].z <= zm;
    }
    int flow = 0;
    for (bfs(); flow < K && dis[S] < N; flow += isap(S, INF32));
    return flow >= K;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    S = 1;
    T = N;
    E = 2;
    int max_edge = 0;
    for (int i = 1; i <= M; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        add_edge(a, b, c);
        max_edge = max(max_edge, c);
    }
    int l = 1, r = max_edge;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}