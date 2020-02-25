#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 850 + 5;
const int MAX_N2 = 850 * 850 / 2 + 5;
const int MAX_E = 20000 + 5;
const int INF32 = 999999999;

int N, M;
int n, a[MAX_N2];
int S, T, E;
int ans[MAX_N][MAX_N];
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, c0, c, next;
} e[MAX_E];

void add_edge(int a, int b, int c) {
    e[E].y = b;
    e[E].c0 = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c0 = c;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void bfs() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = N;
        gap[i] = 0;
        ecur[i] = elast[i];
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
        if (dis[i] <= N) {
            gap[dis[i]] ++;
        }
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
            if (flow == flow_now || dis[S] == N) {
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

void dfs(int u) {
    dis[u] = -1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[v] != -1) {
            dfs(v);
        }
    }
}

void solve() {
    for (int i = 2; i < E; i ++) {
        e[i].c = e[i].c0;
    }
    int flow = 0;
    for (bfs(); dis[S] < N; flow += isap(S, INF32));
    a[++ n] = flow;
    dfs(S);
    for (int i = 1; i <= N; i ++) {
        if (dis[i] == -1) {
            for (int j = 1; j <= N; j ++) {
                if (dis[j] != -1) {
                    int x = min(i, j), y = max(i, j);
                    ans[x][y] = min(ans[x][y], flow);
                }
            }
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        add_edge(a, b, c);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            ans[i][j] = INF32;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (ans[i][j] == INF32) {
                S = i;
                T = j;
                solve();
            }
        }
    }
    sort(a + 1, a + 1 + n);
    n = unique(a + 1, a + 1 + n) - a - 1;
    printf("%d\n", n);
    return 0;
}