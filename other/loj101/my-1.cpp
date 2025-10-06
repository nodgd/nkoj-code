#include <bits/stdc++.h>

using namespace std;

const int MAX_V = 1200 + 5;
const int MAX_E = 240000 + 5;

struct Edge {
    int y, next;
    long long c;
} e[MAX_E];

int N, M, S, T;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];

void add_edge(int j, int u, int v, int c) {
    e[j].y = v;
    e[j].c = c;
    e[j].next = elast[u];
    elast[u] = j;
}

void init_bfs() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = N;
    }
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
        ecur[i] = elast[i];
    }
}

long long isap(int u, long long flow) {
    if (u == T) {
        return flow;
    }
    long long flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = isap(v, min(e[j].c, flow - flow_now));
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

int main() {
    scanf("%d%d", &N, &M);
    scanf("%d%d", &S, &T);
    for (int i = 1, j = 2; i <= M; i ++) {
        int u, v, c;
        scanf("%d%d%d", &u, &v, &c);
        add_edge(j ++, u, v, c);
        add_edge(j ++, v, u, 0);
    }
    init_bfs();
    long long flow = 0;
    while (dis[S] < N) {
        flow += isap(S, 1e18);
    }
    printf("%lld\n", flow);
    return 0;
}