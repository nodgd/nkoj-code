#include <stdio.h>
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

const int MAX_N = 100000 + 5;
const int MAX_V = 200000 + 15;
const int MAX_E = 1000000 + 5;
const int INF32 = 999999999;

int R, C, N, ans;
int ylast[MAX_N];
struct Grid {
    int x, y, w;
    int group;
    inline bool operator < (const Grid &g) const {
        return x < g.x || (x == g.x && y < g.y);
    }
} a[MAX_N];

int S, T, E = 2;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c) {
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

int main() {
    C = read_int();
    R = read_int();
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].y = read_int();
        a[i].w = read_int();
        a[i].group = a[i].y & 1 ? a[i].x & 3 : 1 - a[i].x & 3;
    }
    sort(a + 1, a + 1 + N);
    S = 1;
    T = N * 2 + 2;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        int j = i - 1;
        if (j && a[i].y == a[j].y + 1) {
            if (a[i].group + 1 == a[j].group) {
                add_edge(i << 1 | 1, j << 1, INF32);
            } else if (a[i].group == a[j].group + 1){
                add_edge(j << 1 | 1, i << 1, INF32);
            }
        }
        j = ylast[a[i].y];
        ylast[a[i].y] = i;
        if (j && a[i].x == a[j].x + 1) {
            if (a[i].group + 1 == a[j].group) {
                add_edge(i << 1 | 1, j << 1, INF32);
            } else if (a[i].group == a[j].group + 1) {
                add_edge(j << 1 | 1, i << 1, INF32);
            }
        }
        if (a[i].group == 0) {
            add_edge(S, i << 1 | 1, a[i].w);
        } else if (a[i].group == 3) {
            add_edge(i << 1, T, a[i].w);
        } else {
            add_edge(i << 1, i << 1 | 1, a[i].w);
        }
    }
    for (bfs(); dis[S] < T; ans += isap(S, INF32));
    printf("%d\n", ans);
    return 0;
}