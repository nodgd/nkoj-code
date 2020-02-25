#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20 + 5;
const int MAX_V = 1200 + 15;
const int MAX_E = 10000 + 5;
const int INF32 = 999999999;

int N, M, K, K2;
char a0[MAX_N][MAX_N], a1[MAX_N][MAX_N], a2[MAX_N][MAX_N];

int S, T, E, max_flow, min_cost;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], vis[MAX_V], vis_;
struct Edge {
    int y, c, d, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c, int d) {
    if (c == 0) {
        return;
    }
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

void spfa() {
    vis_ ++;
    for (int i = 1; i <= T; i ++) {
        dis[i] = INF32;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    vis[T] = vis_;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        vis[u] = vis_ - 1;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].c && dis[v] > dis[u] + e[j ^ 1].d) {
                dis[v] = dis[u] + e[j ^ 1].d;
                if (vis[v] != vis_) {
                    vis[v] = vis_;
                    q.push(v);
                }
            }
        }
    }
}

int dfs(int u, int flow) {
    if (u == T) {
        max_flow += flow;
        min_cost += flow * dis[S];
        return flow;
    }
    vis[u] = vis_;
    int flow_now = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (vis[v] != vis_ && e[j].c && dis[u] == dis[v] + e[j].d) {
            int f = dfs(v, min(flow - flow_now, e[j].c));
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

bool inc_dis() {
    int d = INF32;
    for (int u = 1; u <= T; u ++) {
        ecur[u] = elast[u];
        if (vis[u] == vis_) {
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (e[j].c && vis[v] != vis_) {
                    d = min(d, dis[v] + e[j].d - dis[u]);
                }
            }
        }
    }
    if (d == INF32) {
        return false;
    }
    for (int u = 1; u <= T; u ++) {
        if (vis[u] == vis_) {
            dis[u] += d;
        }
    }
    return true;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a0[i] + 1);
        for (int j = 1; j <= M; j ++) {
            K += a0[i][j] == '1';
        }
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a1[i] + 1);
        for (int j = 1; j <= M; j ++) {
            K2 += a1[i][j] == '1';
        }
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a2[i] + 1);
    }
    if (K != K2) {
        printf("-1\n");
        return 0;
    }
    #define id(i, j, k) ((i - 1) * M * 3 + (j - 1) * 3 + (k))
    S = N * M * 3 + 1;
    T = S + 1;
    E = 2;
    static int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            add_edge(S, id(i, j, 2), a0[i][j] - '0', 0);
            add_edge(id(i, j, 2), T, a1[i][j] - '0', 0);
            int s12 = a2[i][j] - '0' + (a0[i][j] < a1[i][j]) >> 1;
            int s23 = a2[i][j] - '0' + (a0[i][j] > a1[i][j]) >> 1;
            add_edge(id(i, j, 1), id(i, j, 2), s12, 0);
            add_edge(id(i, j, 2), id(i, j, 3), s23, 0);
            for (int d = 0; d < 8; d ++) {
                int x = i + dx[d], y = j + dy[d];
                if (1 <= x && x <= N && 1 <= y && y <= M) {
                    add_edge(id(i, j, 3), id(x, y, 1), INF32, 1);
                }
            }
        }
    }
    spfa();
    do {
        do {
            vis_ ++;
        } while (dfs(S, INF32));
    } while (inc_dis());
    if (max_flow < K) {
        printf("-1\n");
    } else {
        printf("%d\n", min_cost);
    }
    return 0;
}