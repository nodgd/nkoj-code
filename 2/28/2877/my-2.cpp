#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 700 + 5;
const int MAX_V = 1500 + 5;
const int MAX_E = 1000000 + 5;
const i64 INF64 = 999999999999999999ll;

int N;
int a[MAX_N], b[MAX_N], c[MAX_N], ci[MAX_N];
int fl[MAX_N], fr[MAX_N], LIS;
int ans_cost, ans_cnt, ans_rm[MAX_N];

int S, T, V, E;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
int edge_id[MAX_N];
struct Edge {
    int y, next;
    i64 c;
} e[MAX_E];

inline void add_edge(int a, int b, i64 c) {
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
    for (int i = 1; i <= V; i ++) {
        dis[i] = V;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    gap[0] = 0;
    static int q[MAX_V], q_head, q_tail;
    q[0] = T;
    q_head = 0;
    q_tail = 1;
    while (q_head != q_tail) {
        int u = q[q_head ++];
        if (dis[u] == dis[S]) {
            break;
        }
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].c && dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                if (v == S) {
                    break;
                }
                q[q_tail ++] = v;
            }
        }
    }
    for (int i = 1; i <= V; i ++) {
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
            i64 f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow || dis[S] == V) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = V;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

void dp() {
    for (int i = 1; i <= N; i ++) {
        fl[i] = 1;
        for (int j = i - 1; j >= 1; j --) {
            if (a[j] < a[i] && fl[i] <= fl[j]) {
                fl[i] = fl[j] + 1;
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        fr[i] = 1;
        for (int j = i + 1; j <= N; j ++) {
            if (a[i] < a[j] && fr[i] <= fr[j]) {
                fr[i] = fr[j] + 1;
            }
        }
    }
    LIS = 1;
    for (int i = 1; i <= N; i ++) {
        LIS = max(LIS, fl[i]);
    }
}

i64 solve_mincost() {
    S = 1;
    T = N + N + 2;
    V = T;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        if (fl[i] + fr[i] == LIS + 1) {
            edge_id[i] = E;
            add_edge(
                i << 1,
                i << 1 | 1, 
                b[i]
            );
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (fl[i] == 1) {
            add_edge(S, i << 1, INF64);
        }
        if (fr[i] == 1) {
            add_edge(i << 1 | 1, T, INF64);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (a[i] < a[j] && fl[i] + fr[j] == LIS) {
                add_edge(i << 1 | 1, j << 1, INF64);
            }
        }
    }
    i64 flow = 0;
    for (bfs(); dis[S] < V; flow += isap(S, INF64));
    return flow;
}

int c1, c2;
void solve_lexorder() {
    c1 -= clock();
    for (int i = 1; i <= N; i ++) {
        ci[i] = i;
    }
    sort(ci + 1, ci + 1 + N, [&] (int i, int j) {
        return c[i] < c[j];
    });
    ans_cnt = 0;
    for (int i = 1; i <= N; i ++) {
        int k = ci[i];
        if (fl[k] + fr[k] == LIS + 1) {
            int j = edge_id[k];
            if (e[j].c == 0) {
                S = k << 1;
                T = k << 1 | 1;
                e[j ^ 1].c = 0;
                bfs();
                if (dis[S] == V) {
                    ans_rm[++ ans_cnt] = k;
                    c2 -= clock();
                    i64 flow = b[k];
                    S = V;
                    T = k << 1 | 1;
                    for (bfs(); flow && dis[S] < V; flow -= isap(S, flow));
                    flow = b[k];
                    S = k << 1; 
                    T = 1;
                    for (bfs(); flow && dis[S] < V; flow -= isap(S, flow));

                    c2 += clock();
                } else {
                    e[j].c = 0;
                    e[j ^ 1].c = b[k];
                }
            }
        }
    }
    sort(ans_rm + 1, ans_rm + 1 + ans_cnt);
    c1 += clock();
}

int main() {
    int Tt;
    scanf("%d", &Tt);
    while (Tt --) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &b[i]);
        }
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &c[i]);
        }
        dp();
        ans_cost = solve_mincost();
        solve_lexorder();
        printf("%lld %d\n", ans_cost, ans_cnt);
        for (int i = 1; i <= ans_cnt; i ++) {
            printf("%d%c", ans_rm[i], i < ans_cnt ? ' ' : '\n');
        }
        for (int i = 1; i <= V; i ++) {
            elast[i] = 0;
        }
    }
    fprintf(stderr, "c1=%d, c2=%d\n", c1, c2);
    return 0;
}