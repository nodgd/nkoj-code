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

const int MAX_N = 500 + 5;
const int MAX_V = 1000 + 15;
const int MAX_E = 600000 + 5;
const int INF32 = 999999999;

int N, M, K;
int a[MAX_N][MAX_N][2];
int S, T, V, E, Flow, fio[MAX_V];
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

inline void add_edge(int a, int b, int cd, int cu) {
    fio[a] -= cd;
    fio[b] += cd;
    if (cu - cd) {
        add_edge(a, b, cu - cd);
    }
}

void bfs() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = V;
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
            int f = isap(v, min(flow - flow_now, e[j].c));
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

int main() {
    N = read_int();
    M = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        int c = read_int();
        while (c --) {
            int j = read_int();
            a[i][j][1] ++;
        }
    }
    int F = read_int();
    while (F --) {
        int i = read_int();
        int j = read_int();
        a[i][j][0] = 1;
    }
    S = N + M + 1, T = S + 1, E = 2;
    add_edge(T, S, INF32);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            add_edge(i, j + N, a[i][j][0], a[i][j][1]);
        }
    }
    for (int j = 1; j <= M; j ++) {
        int x = read_int();
        add_edge(j + N, T, x);
    }
    for (int i = 1; i <= N; i ++) {
        int u = read_int();
        int d = read_int();
        add_edge(S, i, d, u);
    }
    S = N + M + 3, T = S + 1;
    for (int i = 1; i <= S - 1; i ++) {
        if (fio[i] > 0) {
            add_edge(S, i, fio[i]);
        } else if (fio[i] < 0) {
            add_edge(i, T, -fio[i]);
        }
    }
    for (V = T, bfs(); Flow < K && dis[S] < V; Flow += isap(S, K - Flow));
    e[2].c = e[3].c = 0;
    for (int j = elast[S]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    for (int j = elast[T]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    S = N + M + 1, T = S + 1;
    for (V = T, bfs(); Flow < K && dis[S] < V; Flow += isap(S, K - Flow));
    printf("%d\n", Flow);
    return 0;
}