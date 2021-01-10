#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 40 + 5;
const int MAX_V = 850 + 5;
const int MAX_E = 10000 + 5;
const int INF32 = 1e9;

int N, K, A;
int a[MAX_N][MAX_N], id[MAX_N][MAX_N];
int V, E, S, T, ans, cnt;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

inline void add_edge(int x, int y, int c) {
    e[E].y = y;
    e[E].c = c;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].c = 0;
    e[E].next = elast[y];
    elast[y] = E ++;
}
void init_bfs() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = INF32;
        ecur[i] = elast[i];
    }
    queue<int> q;
    q.push(T);
    dis[T] = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        gap[dis[u]] ++;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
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
            int f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (flow == flow_now || dis[S] > V) {
                return flow_now;
            }
        }
    }
    if (! -- gap[dis[u]]) {
        dis[S] = V + 1;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}
void dfs_collect(int u) {
    dis[u] = -1;
    cnt += u < S;
    printf("    dfs_collect: u=%d\n", u);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[v] >= 0) {
            dfs_collect(v);
        }
    }
}
int check(int val) {
    E = 2;
    ans = cnt = 0;
    for (int i = 1; i < N; i ++) {
        for (int j = 1; j <= i; j ++) {
            if (a[i][j] - val >= 0) {
                ans += a[i][j] - val;
                add_edge(S, id[i][j], a[i][j] - val);
            } else {
                add_edge(id[i][j], T, val - a[i][j]);
            }
        }
        if (i < N) {
            for (int j = 1; j <= i; j ++) {
                add_edge(id[i + 1][j], id[i][j], INF32);
                add_edge(id[i + 1][j + 1], id[i][j], INF32);
            }
        }
    }
    printf("val=%d, ans0=%d\n", val, ans);
    for (init_bfs(); dis[S] <= V; ans -= isap(S, INF32));
    dfs_collect(S);

    printf("val=%d, ans=%d, cnt=%d\n", val, ans, cnt);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            if (dis[id[i][j]] == -1) {
                printf("[%d]", a[i][j]);
            } else {
                printf(" %d ", a[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
    for (int i = 1; i <= V; i ++) {
        elast[i] = 0;
    }
    return cnt;
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            scanf("%d", &a[i][j]);
            A = max(A, a[i][j]);
            id[i][j] = ++ V;
        }
    }
    S = ++ V, T = ++ V;
    int l = 0, r = A;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid) <= K) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    check(l);
    printf("%d\n", ans + K * l);
    return 0;
}