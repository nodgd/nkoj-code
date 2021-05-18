#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 2500 + 5;
const int MAX_E = 3000000 + 5;
const int INF32 = 1e9;

int N, M, ans;
int S, T, E, elast[MAX_N], ecur[MAX_N];
int dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, cap, next;
} e[MAX_E];

inline void add_edge(int x, int y, int cap) {
    e[E].y = y;
    e[E].cap = cap;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].cap = 0;
    e[E].next = elast[y];
    elast[y] = E ++;
}
int isap(int u, int flow) {
    if (u == T) return flow;
    int flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].cap && dis[u] == dis[v] + 1) {
            int f = isap(v, min(flow - flow_now, e[j].cap));
            flow_now += f, e[j].cap -= f, e[j ^ 1].cap += f;
            if (flow == flow_now || dis[S] >= T) return flow_now;
        }
    }
    if (!-- gap[dis[u]]) dis[S] = T;
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    N = read_int(), M = read_int();
    E = 2, S = N + M + 1, T = S + 1;
    for (int i = 1; i <= N; i ++) {
        int x = read_int(), t = read_int();
        add_edge(S, i, x);
        dis[i] = 2;
        for (ans += x; t --;) {
            int a = read_int(), b = read_int();
            add_edge(i, a + N, b);
        }
    }
    for (int i = 1; i <= M; i ++) {
        int y = read_int();
        dis[i + N] = 1;
        add_edge(i + N, T, y);
    }
    dis[S] = 3, gap[1] = M, gap[2] = N, gap[3] = 1;
    for (int i = 1; i <= T; i ++) {
        ecur[i] = elast[i];
    }
    for (; dis[S] < T; ans -= isap(S, INF32));
    printf("%d\n", ans);
    return 0;
}