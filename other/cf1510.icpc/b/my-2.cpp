#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 10 | 5;
const int MAX_V = MAX_N * 2;
const int MAX_E = MAX_N * MAX_N;
const int INF32 = 1e9;

int N, D, ans;
int pc[MAX_N], a[MAX_N];
int E, S, T, Flow, Cost;
int dis[MAX_V], pre[MAX_V], elast[MAX_V], inq[MAX_V];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];
vector<int> op;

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
int spfa_flow() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = -INF32, pre[i] = 0, inq[i] = 0;
    }
    dis[S] = 0, inq[S] = 1;
    queue<int> q;
    q.push(S);
    while (!q.empty()) {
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
    if (dis[T] < 0) return 0;
    int f = INF32;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f, Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return f;
}
int dfs(int u, int flow, int x, int y) {
    if (u == T) {
        inq[x] = y - N;
        pre[y - N] = x;
        return flow;
    }
    int flow_now = 0;
    for (int &j = elast[u]; j; j = e[j].next) {
        if ((~j & 1) && e[j ^ 1].cap > 0) {
            int f = dfs(e[j].y, min(flow, e[j ^ 1].cap), u <= N ? u : x, u > N ? u : y);
            flow_now += f;
            e[j ^ 1].cap -= f;
            e[j].cap += f;
            if (flow == flow_now) break;
        }
    }
    return flow_now;
}

int main() {
    scanf("%d%d", &D, &N);
    for (int i = 1; i < 1 << D; i ++) {
        pc[i] = pc[i >> 1] + (i & 1);
    }
    for (int i = 1; i <= N; i ++) {
        static char buf[15];
        scanf("%s", buf);
        int x = 0;
        for (int j = D - 1; j >= 0; j --) {
            x = x << 1 | buf[j] - '0';
        }
        a[x] = 1, ans += pc[x] + 1;
    }
    N = 1 << D;
    E = 2, S = N + N + 1, T = S + 1;
    for (int x = 1; x <= N; x ++) {
        if (a[x]) {
            add_edge(S, x, 1, pc[x] + 1);
            add_edge(x + N, T, 1, 0);
        }
        for (int j = 0; j < D; j ++) {
            if (~x >> j & 1) {
                int y = x | 1 << j;
                add_edge(x, y + N, INF32, 0);
                add_edge(x + N, y + N, INF32, 0);
            }
        }
    }
    while (spfa_flow());
    ans -= Cost + 1;
    for (int i = 1; i <= N; i ++) {
        pre[i] = inq[i] = 0;
    }
    dfs(S, Flow, 0, 0);
    for (int i = 1; i <= N; i ++) {
        if (!a[i] || pre[i]) continue;
        for (int x = 0, y = i; y; x = y, y = inq[y]) {
            for (int j = 0; j < D; j ++) {
                if (y - x >> j & 1) {
                    op.push_back(j);
                }
            }
        }
        op.push_back(-1);
    }
    op.pop_back();
    // assert(ans == (int)op.size());
    // printf("%d\n", ans);
    printf("%d\n", (int)op.size());
    // return 0;
    for (int i = 0; i < (int)op.size(); i ++) {
        if (op[i] == -1) {
            printf("R");
        } else {
            printf("%d", op[i]);
        }
        printf("%c", i + 1 < (int)op.size() ? ' ' : '\n');
    }
    return 0;
}