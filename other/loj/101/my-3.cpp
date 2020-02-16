#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 10000 + 5;

int N, M, S, T;
struct Edge {
    int y, next;
    long long c;
} e[MAX_M];
int elast[MAX_N], ecur[MAX_N];
int dis[MAX_N];
long long flow;

void add_edge(int j, int u, int v, int c) {
    e[j].y = v;
    e[j].c = c;
    e[j].next = elast[u];
    elast[u] = j;
}

bool bfs() {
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
            if (e[j ^ 1].c > 0 && dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        ecur[i] = elast[i];
    }
    return dis[S] < N;
}

long long dfs(int u, long long flow) {
    if (u == T) {
        return flow;
    }
    long long flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c > 0 && dis[u] == dis[v] + 1) {
            long long f = dfs(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow) {
                break;
            }
        }
    }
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
    while (bfs()) {
        flow += dfs(S, 1e18);
    }
    printf("%lld\n", flow);
    return 0;
}