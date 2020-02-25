#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 13 + 5;
const int MAX_M = 22 + 5;
const int MAX_V = 20000 + 5;
const int MAX_E = 1000000 + 5;
const int INF32 = 999999999;

int K, M, N, S, T, E, ans;
struct Ship {
    int p, r, v[MAX_N];
} s[MAX_M];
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

bool check(int tim) {
    S = (tim + 1) * (N + 2) + 1;
    T = S + 1;
    E = 2;
    for (int t = 0; t < tim; t ++) {
        for (int i = 1; i <= N + 2; i ++) {
            add_edge(t * (N + 2) + i, (t + 1) * (N + 2) + i, INF32);
        }
        for (int i = 1; i <= M; i ++) {
            int a = s[i].v[t % s[i].r];
            int b = s[i].v[(t + 1) % s[i].r];
            add_edge(t * (N + 2) + a, (t + 1) * (N + 2) + b, s[i].p);
        }
    }
    add_edge(S, N + 1, K);
    add_edge(tim * (N + 2) + N + 2, T, K);
    int flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF32));
    for (int i = 0; i <= T; i ++) {
        elast[i] = 0;
        gap[i] = 0;
    }
    return flow == K;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d", &s[i].p, &s[i].r);
        for (int j = 0, x; j < s[i].r; j ++) {
            scanf("%d", &x);
            x = x >= 1 ? x : x ? N + 2 : N + 1;
            s[i].v[j] = x;
        }
    }
    int l = 1, r = 64;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    l = l == 64 ? 0 : l;
    printf("%d\n", l);
    return 0;
}