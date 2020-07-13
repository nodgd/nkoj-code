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

const int MAX_N = 100 + 5;
const int MAX_A = 1000 + 5;
const int MAX_V = 10000 + 5;
const int MAX_E = 100000 + 5;
const int INF32 = 999999999;

int N, M;
int S, T, V, E, Flow;
int vid[MAX_N][MAX_N], aid[MAX_A];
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

void bfs() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = INF32;
        ecur[i] = elast[i];
    }
    queue<int> q;
    q.push(T);
    dis[T] = 0;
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
    for (int i = 1; i <= V; i ++) {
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
            int f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow == flow_now || dis[S] >= V) {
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

int main() {
    N = read_int();
    M = read_int();
    for (int j = 0; j < N; j ++) {
        for (int i = 1; i + j <= N; i ++) {
            vid[i][i + j] = ++ V;
        }
    }
    S = ++ V, T = ++ V, E = 2;
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        if (M) {
            if (!aid[a]) {
                aid[a] = ++ V;
                add_edge(V, T, a * a);
            }
            add_edge(vid[i][i], aid[a], INF32);
        }
        add_edge(vid[i][i], T, a);
    }
    for (int i = 1; i <= N; i ++) {
        int d = read_int();
        if (d > 0) {
            Flow += d;
            add_edge(S, vid[i][i], d);
        } else {
            add_edge(vid[i][i], T, -d);
        }
        for (int j = i + 1; j <= N; j ++) {
            add_edge(vid[i][j], vid[i][j - 1], INF32);
            add_edge(vid[i][j], vid[i + 1][j], INF32);
            int d = read_int();
            if (d > 0) {
                Flow += d;
                add_edge(S, vid[i][j], d);
            } else {
                add_edge(vid[i][j], T, -d);
            }
        }
    }
    for (bfs(); dis[S] < V; Flow -= isap(S, INF32));
    printf("%d\n", Flow);
    return 0;
}