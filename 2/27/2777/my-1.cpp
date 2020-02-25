#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 15;
const int MAX_E = 10000 + 5;
const int INF32 = 999999999;

int N;
int a1, a2, an, b1, b2, bn;
char m[MAX_N][MAX_N];

int S, T, E;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int a, int b, int c) {
    e[E].y = b;
    e[E].c = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = 0;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    gap[0] = 0;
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
            if (flow_now == flow || dis[S] == T) {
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

bool solve() {
    S = N + 1;
    T = S + 1;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (m[i][j] == 'O') {
                add_edge(i, j, 1);
            } else if (m[i][j] == 'N') {
                add_edge(i, j, INF32);
            }
        }
    }
    add_edge(S, a1 + 1, an);
    add_edge(S, b1 + 1, bn);
    add_edge(a2 + 1, T, an);
    add_edge(b2 + 1, T, bn);
    int flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF32));
    for (int i = 1; i <= T; i ++) {
        elast[i] = 0;
    }
    return flow == an + bn;
}

int main() {
    while (scanf("%d", &N) == 1) {
        scanf("%d%d%d", &a1, &a2, &an);
        scanf("%d%d%d", &b1, &b2, &bn);
        for (int i = 1; i <= N; i ++) {
            scanf("%s", m[i] + 1);
        }
        bool ans = solve();
        if (ans) {
            swap(b1, b2);
            ans = solve();
        }
        printf(ans ? "Yes\n" : "No\n");
    }
    return 0;
}