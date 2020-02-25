#include <bits/stdc++.h>

using namespace std;

const int MAX_V = 1100 + 5;
const int MAX_E = 1000000 + 5;
const int INF32 = 999999999;

int K, N, S, T, E, ans;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int a, int b, int c1, int c2 = 0) {
    e[E].y = b;
    e[E].c = c1;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = c2;
    e[E].next = elast[b];
    elast[b] = E ++; 
}

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        ecur[i] = elast[i];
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
    for (int i = 1; i <= T; i ++) {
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
            if (flow == flow_now || dis[S] == T) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = T;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    scanf("%d%d", &K, &N);
    S = N + K + 1;
    T = S + 1;
    E = 2;
    for (int i = 1; i <= K; i ++) {
        int x;
        scanf("%d", &x);
        ans += x;
        add_edge(S, i, x);
    }
    for (int i = 1; i <= N; i ++) {
        int p, x;
        scanf("%d", &p);
        while (p --) {
            scanf("%d", &x);
            add_edge(x, i + K, 1);
        }
        add_edge(i + K, T, 1);
    }
    for (bfs(); dis[S] < T; ans -= isap(S, INF32));
    printf(ans ? "No Solution!\n" : "YES\n");
    return 0;
}