#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 150 + 5;
const int MAX_E = 6000 + 5;
const i64 INF64 = 999999999;

int Tt, N, M, Q;
int fath[MAX_N], vis[MAX_N], vis_;
i64 ans[MAX_N][MAX_N];
int S, T, E;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, c0, next;
    i64 c;
} e[MAX_E];

int get_fath(int u) {
    return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
}

inline void add_edge(int a, int b, int c) {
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
        gap[dis[i]] ++;
    }
}

i64 isap(int u, i64 flow) {
    if (u == T) {
        return flow;
    }
    i64 flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            i64 f = isap(v, min(flow - flow_now, e[j].c));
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

void dfs(int u) {
    vis[u] = vis_;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (vis[v] != vis_ && e[j].c) {
            dfs(v);
        }
    }
}

void solve() {
    for (int i = 2; i < E; i ++) {
        e[i].c = e[i].c0;
    }
    i64 flow = 0;
    for (bfs(); dis[S] < N; flow += isap(S, INF64));
    // printf("S=%d,T=%d,flow=%d\n", S, T, flow);
    vis_ ++;
    dfs(S);
    for (int i = 1; i <= N; i ++) {
        if (vis[i] == vis_) {
            for (int j = 1; j <= N; j ++) {
                if (vis[j] != vis_ && fath[i] == fath[j]) {
                    int x = min(i, j), y = max(i, j);
                    ans[x][y] = min(ans[x][y], flow);
                }
            }
        }
    }
}

int main() {
    scanf("%d", &Tt);
    while (Tt --) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
            for (int j = i + 1; j <= N; j ++) {
                ans[i][j] = INF64;
            }
        }
        E = 2;
        for (int i = 1; i <= M; i ++) {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            add_edge(a, b, c);
            fath[get_fath(a)] = get_fath(b);
        }
        for (int i = 1; i <= N; i ++) {
            get_fath(i);
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                if (fath[i] != fath[j]) {
                    ans[i][j] = 0;
                } else if (ans[i][j] == INF64) {
                    S = i;
                    T = j;
                    solve();
                }
            }
        }
        scanf("%d", &Q);
        while (Q --) {
            int x, res = 0;
            scanf("%d", &x);
            for (int i = 1; i <= N; i ++) {
                for (int j = i + 1; j <= N; j ++) {
                    res += ans[i][j] <= x;
                }
            }
            printf("%d\n", res);
        }
        if (Tt) {
            printf("\n");
        }

        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
            for (int j = 1; j <= N; j ++) {
                ans[i][j] = 0;
            }
        }
    }
    return 0;
}