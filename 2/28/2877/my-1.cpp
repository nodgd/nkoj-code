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
bool rm[MAX_N];
int ans_cost, ans_cnt, ans_rm[MAX_N];

int S, T, E;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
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

int dp() {
    for (int i = 1; i <= N; i ++) {
        if (rm[i]) {
            fl[i] = 0;
            continue;
        }
        fl[i] = 1;
        for (int j = i - 1; j >= 1; j --) {
            if (a[j] < a[i] && fl[i] <= fl[j]) {
                fl[i] = fl[j] + 1;
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        if (rm[i]) {
            fr[i] = 0;
            continue;
        }
        fr[i] = 1;
        for (int j = i + 1; j <= N; j ++) {
            if (a[i] < a[j] && fr[i] <= fr[j]) {
                fr[i] = fr[j] + 1;
            }
        }
    }
    int lis = 1;
    for (int i = 1; i <= N; i ++) {
        lis = max(lis, fl[i]);
    }
    return lis;
}

i64 solve() {
    S = 1;
    T = N + N + 2;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        if (rm[i]) {
            continue;
        }
        if (fl[i] + fr[i] == LIS + 1) {
            add_edge(
                fl[i] == 1 ? S : i << 1,
                fr[i] == 1 ? T : i << 1 | 1, 
                b[i]
            );
        }
        for (int j = i + 1; j <= N; j ++) {
            if (a[i] < a[j] && fl[i] + fr[j] == LIS) {
                add_edge(i << 1 | 1, j << 1, INF64);
            }
        }
    }
    i64 flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF64));
    for (int i = 1; i <= T; i ++) {
        elast[i] = 0;
    }
    return flow;
}

void solve_lexorder() {
    for (int i = 1; i <= N; i ++) {
        ci[i] = i;
    }
    sort(ci + 1, ci + 1 + N, [&] (int i, int j) {
        return c[i] < c[j];
    });
    ans_cnt = 0;
    i64 rm_cost = 0;
    for (int i = 1; i <= N; i ++) {
        int k = ci[i];
        rm[k] = true;
        dp();
        rm[k] = solve() + b[k] + rm_cost == ans_cost;
        if (rm[k]) {
            ans_rm[++ ans_cnt] = k;
            rm_cost += b[k];
        }
    }
    sort(ans_rm + 1, ans_rm + 1 + ans_cnt);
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
        LIS = dp();
        ans_cost = solve();
        solve_lexorder();
        printf("%lld %d\n", ans_cost, ans_cnt);
        for (int i = 1; i <= ans_cnt; i ++) {
            printf("%d%c", ans_rm[i], i < ans_cnt ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            rm[i] = false;
        }
    }
    return 0;
}